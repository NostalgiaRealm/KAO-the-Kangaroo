#!/usr/bin/env python3
"""Bounded, read-only animation-level reachability; never executes game code.

This is a deliberately limited grounded/material-0 control language, not a
player, collision, RNG-stream, particle-pool or original-instruction emulator.
Every animation state comes from the authored entry and ordered transition
rules. Random idle choices are a disclosed legal-choice overapproximation.
"""
import argparse
import hashlib
import itertools
import json
import re
import time
from pathlib import Path

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--output', required=True)
parser.add_argument('--max-states', type=int, default=100000)
parser.add_argument('--max-edges', type=int, default=3000000)
parser.add_argument('--max-seconds', type=float, default=90)
parser.add_argument('--max-rss-mib', type=int, default=512)
args = parser.parse_args()
output = Path(args.output)
assert not output.exists(), 'Evidence output must be fresh.'
assert 1 <= args.max_states <= 100000 and 1 <= args.max_edges <= 3000000
assert 0 < args.max_seconds <= 120 and 0 < args.max_rss_mib <= 768
sha = lambda path: hashlib.sha256(Path(path).read_bytes()).hexdigest()
design_path = 'evidence/native/footprint-legal-motion-search-design-20261026.json'
design = json.loads(Path(design_path).read_text())
inputs = dict(design['inputs'])
inputs[design_path] = sha(design_path)
inputs[str(Path(__file__).resolve().relative_to(Path.cwd()))] = sha(__file__)
for path, digest in inputs.items():
    assert sha(path) == digest, path

definition_path = 'public/assets/text/charact/denis.win/anim3.def'
model = json.loads(Path('public/assets/models/charact/denis.win/output.bin.json').read_text())
names = [motion['name'].lower() for motion in model['motions']]
ids = {name: i for i, name in enumerate(names)}
counts = [motion['frameCount'] for motion in model['motions']]
rules, aliases, config = [], {}, {}
for number, raw in enumerate(Path(definition_path).read_text().splitlines(), 1):
    line = re.split(r'//|;', raw)[0].strip()
    if not line:
        continue
    alias = re.fullmatch(r'alias\s+(\S+)\s+(\S+)', line, re.I)
    prop = re.fullmatch(r'(\w+)\s*=\s*(.*)', line)
    if alias:
        aliases[ids[alias[1].lower()]] = ids[alias[2].lower()]
    elif prop:
        config[prop[1]] = prop[2].strip()
    else:
        fields = [part.strip() for part in line.split(',')]
        if len(fields) == 12:
            source, at, target, frame, blend, condition = fields[:6]
            rules.append({'source': ids.get(source.lower(), -1), 'at': at.lower(),
                          'target': ids[target.lower()], 'frame': int(frame),
                          'blend': int(blend), 'conditions': condition.upper().split('&'),
                          'line': number, 'text': line})
stop, enter = ids['stop'], ids['enter']
idle_names = [part.strip().split(':')[0].lower() for part in config['IdleAnims'].split(',')]
idle_ids = [ids[name] for name in idle_names]
delays = tuple(range(int(config['IdleCountMin']), int(config['IdleCountMax']) + 1))
idle_blend, floor_blend = int(config['IdleNumIFrames']), int(config['FloorChangeIFrames'])
allowed = {ids[name] for name in design['frameCounts']}
for name, count in design['frameCounts'].items():
    assert counts[ids[name]] == count
assert delays == (4, 5, 6, 7) and idle_blend == 2 and floor_blend == 7

# All raw six-key combinations are normalized exactly by opposite cancellation.
pairs = [('FORW', 'BACK'), ('TRNL', 'TRNR'), ('STRL', 'STRR')]
action_names = {'FORW': 'forward', 'BACK': 'backward', 'TRNL': 'turnLeft',
                'TRNR': 'turnRight', 'STRL': 'strafeLeft', 'STRR': 'strafeRight'}
raw_keys = [key for pair in pairs for key in pair]
control_flags = set()
for bits in range(64):
    flags = {key for i, key in enumerate(raw_keys) if bits & (1 << i)}
    for a, b in pairs:
        if a in flags and b in flags:
            flags.difference_update((a, b))
    if not flags:
        flags.add('STOP')
    flags.update(('NONE', 'ONGND', 'GNDXX', 'ANIM0'))
    control_flags.add(tuple(sorted(flags)))
controls = [frozenset(row) for row in sorted(control_flags)]
assert len(controls) == 27
control_rows = [{'id': i, 'held': [action_names[key] for key in raw_keys if key in row],
                 'flags': sorted(row)} for i, row in enumerate(controls)]
conditions_match = lambda rule, flags: all(
    (condition[1:] not in flags) if condition.startswith('!') else (condition in flags)
    for condition in rule['conditions'])
control_rules = [[rule for rule in rules if conditions_match(rule, flags)] for flags in controls]
selected_rules = [rule for rule in rules if rule['source'] in allowed or rule['source'] == -1]
# In this subset all selected alias rules have 'all', so native alias frame
# scaling cannot be silently replaced by direct source-frame matching.
assert all(rule['at'] == 'all' for rule in rules if rule['source'] == stop)
assert all(rule['at'] in ('all', 'end') for rule in selected_rules)

# State animation fields: source, sourceFrame, target, targetFrame,
# blendLength, blendProgress, idleCounter, idleDelay. When idleCounter=-1,
# delay is observationally dead until a stop transition reseeds it: quotient0.
def normalize(state):
    if state[6] == -1:
        state = (*state[:7], 0)
    assert state[0] in allowed and state[2] in allowed, ('unexpected selected exit', state)
    assert 0 <= state[1] < counts[state[0]] and 0 <= state[3] < counts[state[2]]
    return state

def advance_frame(state):
    source, sf, target, tf, blend, progress, idle, delay = state
    old_target_count = counts[target]
    variants = []
    if blend:
        progress += 1
        if progress == blend:
            source, sf, blend, progress = target, tf, 0, 0
        else:
            sf = (sf + 1) % counts[source]
    else:
        sf = (sf + 1) % counts[source]
        if sf == 0:
            alias_target = aliases.get(target, target)
            if idle >= 0:
                idle += 1
                if idle == delay:
                    for selected, new_delay in itertools.product(idle_ids, delays):
                        variants.append(((source, sf, selected, (tf + 1) % old_target_count,
                                          idle_blend, progress, 0, new_delay),
                                         f'idle:{names[selected]}:delay{new_delay}'))
                    return variants
            if alias_target != source:
                target, blend = alias_target, floor_blend
    return [((source, sf, target, (tf + 1) % old_target_count, blend, progress, idle, delay), None)]

transition_cache = {}
used_rules = set()
def successors(animation):
    cached = transition_cache.get(animation)
    if cached is not None:
        return cached
    results = []
    for advanced, idle_choice in advance_frame(animation):
        for control_id, candidates in enumerate(control_rules):
            work = [(advanced, [], idle_choice)]
            # Preserve file order: a zero-blend rule may change the source for
            # subsequent rows. Positive blends exclude later nonnegative rows.
            for rule in candidates:
                next_work = []
                for state, lines, choice in work:
                    source, sf, target, tf, blend, progress, idle, delay = state
                    alias = aliases.get(source)
                    matches = rule['source'] in (source, alias, -1)
                    if rule['source'] != source and rule['source'] == alias and source == rule['target']:
                        matches = False
                    if blend and rule['blend'] >= 0:
                        matches = False
                    if rule['at'] == 'end' and sf != counts[source] - 1:
                        matches = False
                    if not matches:
                        next_work.append((state, lines, choice))
                        continue
                    used_rules.add(rule['line'])
                    target, tf, blend, progress = rule['target'], rule['frame'], max(0, rule['blend']), 0
                    if not blend:
                        source, sf = target, tf
                        tf = (tf + 1) % counts[target]
                    if target == stop:
                        for new_delay in delays:
                            next_work.append(((source, sf, target, tf, blend, progress, 0, new_delay),
                                              lines + [rule['line']], (choice or '') + f';stop-delay{new_delay}'))
                    else:
                        next_work.append(((source, sf, target, tf, blend, progress, -1, 0),
                                          lines + [rule['line']], choice))
                work = next_work
            for state, lines, choice in work:
                results.append((normalize(state), control_id, tuple(lines), choice))
    # Multiple raw controls/outcomes can have the identical animation result.
    # Retain one witness per result; count every normalized control edge below.
    transition_cache[animation] = results
    return results

trigger_pairs = [(ids[config[key].lower()], pair) for key, pair in
                 [('RunAni', (0, 7)), ('RStrafeAni', (0, 11)),
                  ('LStrafeAni', (9, 0)), ('BackAni', (0, 9))]]
def footprint(state):
    source, sf, target, tf = state[:4]
    previous_animation, previous_foot = state[8:10]
    if not 5 <= source <= 7 and 5 <= previous_animation <= 7:
        return True, 2, previous_foot, 'landing-two'
    for motion, frames in trigger_pairs:
        for observed_motion, frame in ((source, sf), (target, tf)):
            if observed_motion == motion:
                for trigger in frames:
                    if frame == trigger and previous_foot != frame:
                        return True, source, frame, f'{names[motion]}:{frame}'
    return False, source, previous_foot, 'renew'

# Concrete phase-only prefixes show why the macro-state is the PRIOR draw
# snapshot at each particle visit. They execute no product code. Ignore the
# reset tick's retained pre-reset draw; first visit follows a real update.
phase_prefixes = []
for reset_tick in range(4):
    phase, graph_count, draw = 0, 0, None
    events = []
    for world_tick in range(reset_tick, reset_tick + 17):
        if world_tick % 4 == 0 and draw is not None:
            events.append({'worldTick': world_tick, 'particleReadsPriorDraw': dict(draw),
                           'nextPlayerLivePhase': phase})
        if phase >= 4:
            phase = 0
            graph_count += 1
        draw = {'playerTick': world_tick, 'drawPhase': phase, 'graphAdvances': graph_count}
        phase += 1
    assert events[0]['particleReadsPriorDraw']['graphAdvances'] == 0
    assert all(b['particleReadsPriorDraw']['graphAdvances'] - a['particleReadsPriorDraw']['graphAdvances'] == 1
               for a, b in zip(events, events[1:]))
    phase_prefixes.append({'resetWorldResidue': reset_tick, 'visits': events})

started = time.monotonic()
def current_rss_mib():
    # Linux ru_maxrss survives exec and can include the launching host's high
    # water mark. Bound this process's actual resident pages instead.
    status = Path('/proc/self/status').read_text()
    return int(re.search(r'^VmRSS:\s+(\d+)\s+kB$', status, re.M)[1]) / 1024
peak_observed_rss = current_rss_mib()
states, index, predecessors = [], {}, []
for delay in delays:
    state = (enter, 0, enter, 1, 0, 0, 0, delay, 0, 0, 0)
    index[state] = len(states)
    states.append(state)
    predecessors.append(None)
cursor, edges, max_streak, best, candidate, reason = 0, 0, 0, None, None, None
edge_hash = hashlib.sha256()
emission_visits = renewal_visits = 0
while cursor < len(states):
    if time.monotonic() - started >= args.max_seconds:
        reason = 'wall-time cap'
        break
    if cursor % 100 == 0:
        peak_observed_rss = max(peak_observed_rss, current_rss_mib())
    if peak_observed_rss >= args.max_rss_mib:
        reason = 'resident-memory cap'
        break
    state = states[cursor]
    emitting, previous_animation, previous_foot, emission = footprint(state)
    streak = state[10] + 1 if emitting else 0
    if emitting:
        emission_visits += 1
    else:
        renewal_visits += 1
    if streak > max_streak:
        max_streak, best = streak, cursor
    if streak >= 26:
        candidate, reason = cursor, 'conservative26 emitting visits reached'
        break
    for animation, control_id, lines, choice in successors(state[:8]):
        next_state = (*animation, previous_animation, previous_foot, streak)
        if edges >= args.max_edges:
            reason = 'edge cap'
            break
        edges += 1
        destination = index.get(next_state)
        if destination is None:
            if len(states) >= args.max_states:
                reason = 'state cap'
                break
            destination = len(states)
            index[next_state] = destination
            states.append(next_state)
            predecessors.append((cursor, control_id, lines, choice))
        edge_hash.update(f'{cursor},{destination},{control_id};'.encode())
    if reason:
        break
    cursor += 1
    if cursor % 10000 == 0:
        print(json.dumps({'expanded': cursor, 'discovered': len(states), 'edges': edges,
                          'maxConsecutiveEmissions': max_streak}), flush=True)

def describe_state(state):
    return {'source': names[state[0]], 'sourceId': state[0], 'sourceFrame': state[1],
            'target': names[state[2]], 'targetId': state[2], 'targetFrame': state[3],
            'blendLength': state[4], 'blendProgress': state[5], 'idleCount': state[6],
            'idleDelay': state[7], 'previousAnimation': state[8], 'previousFootFrame': state[9],
            'emittingVisitsBeforeThisVisit': state[10]}

def witness(destination):
    path = []
    while destination is not None:
        state = states[destination]
        emitting, _, _, event = footprint(state)
        predecessor = predecessors[destination]
        path.append({'stateIndex': destination, 'state': describe_state(state),
                     'particleVisit': event, 'emits': emitting,
                     'precedingInput': None if predecessor is None else {
                         'controlId': predecessor[1], 'authoredRuleLines': predecessor[2],
                         'nondeterministicChoice': predecessor[3]}})
        destination = None if predecessor is None else predecessor[0]
    return list(reversed(path))

closed = reason is None and cursor == len(states)
elapsed = time.monotonic() - started
state_hash = hashlib.sha256()
for state in states:
    state_hash.update((','.join(map(str, state)) + ';').encode())
for path, digest in inputs.items():
    assert sha(path) == digest, ('input changed during audit', path)
record = {
    'schema': 1,
    'status': ('Subset closure: no26-consecutive-emission path.' if closed else
               'Animation-level candidate; actual-player/native-chain replay required.' if candidate is not None else
               'Truncated bounded search; no unreachable claim.'),
    'scope': __doc__, 'design': {'path': design_path, 'sha256': sha(design_path)},
    'bounds': vars(args),
    'result': {'closed': closed, 'stopReason': reason, 'discoveredStates': len(states),
               'fullyExpandedStates': cursor, 'controlAndIdleChoiceEdges': edges,
               'animationCacheStates': len(transition_cache), 'maxConsecutiveEmittingVisits': max_streak,
               'candidateFound': candidate is not None, 'emittingStatesVisited': emission_visits,
               'renewalStatesVisited': renewal_visits, 'elapsedSeconds': elapsed,
               'peakObservedCurrentRssMiB': max(peak_observed_rss, current_rss_mib()),
               'discoveryStateSha256': state_hash.hexdigest(), 'edgeStreamSha256': edge_hash.hexdigest()},
    'controls': control_rows, 'frameCounts': design['frameCounts'],
    'selectedRuleLines': [rule for rule in rules if rule['line'] in used_rules],
    'phaseBoundary': {'prefixes': phase_prefixes,
                      'quotient': 'Four alignments merge after their first valid prior-draw observation: one legal graph update per following particle interval. Control changes between sample ticks do not affect this subset graph. Source/target values remain prior-draw snapshots, not next graph values.'},
    'maximumWitness': witness(best) if best is not None else [],
    'normalizations': ['Idle delay is0 only while idleCount=-1, when it is never read before a stop transition reseeds it.',
                       'No RNG seed assigned: every legal idle choice/delay is nondeterministic, only at the original admission point.',
                       'The first valid post-reset enter0/1 draw is the seed; pre-first-draw retained reset snapshot is excluded.',
                       'Position/floor geometry and look-blocked idle are outside this stable material0, six-direction-control subset.'],
    'limits': ['This tool independently interprets the original graph/controller semantics; no product or original instruction execution, tests, browser, Wine, campaign or save writes.',
               'A complete subset closure is not a universal gameplay proof. Jump/attack/hurt/ice/powers/push/vehicle/script/reset interruption paths remain excluded.',
               'A positive path is only a candidate. Exact child scheduling, expiration, retained-slot reuse, a real RNG witness and a foreign producer require later separately designed replay.',
               'No source defect or original-bug classification follows from a truncated search or merely from foreign-class coexistence.',
               'The historical injected0/7 overflow fixture was neither used as a seed nor rerun.'],
    'failures': [{'attempt': 'evidence/native/footprint-legal-motion-search-20261026.json',
                  'sha256': sha('evidence/native/footprint-legal-motion-search-20261026.json'),
                  'helperSnapshot': 'evidence/native/footprint-legal-motion-helper-attempt-a-20261026.py',
                  'helperSha256': sha('evidence/native/footprint-legal-motion-helper-attempt-a-20261026.py'),
                  'description': 'The initial run stopped before expanding any state: Linux ru_maxrss carried an inherited7092.96MiB high-water mark across exec. Only the memory observer changed to this process VmRSS; first output/helper are retained unchanged.'}],
    'inputs': inputs,
}
with output.open('x') as handle:
    json.dump(record, handle, indent=2)
    handle.write('\n')
print(json.dumps({'path': str(output), 'sha256': sha(output), **record['result']}))
