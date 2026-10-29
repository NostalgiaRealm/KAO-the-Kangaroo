#!/usr/bin/env python3
"""Bounded read-only jump/attack footprint negative-screen overapproximation.

Independent authored-rule interpreter only. No product/native execution, pool
emulation, physics, tests, browser, game process, or save writes.
"""
import argparse
import gzip
import hashlib
import itertools
import json
import re
import time
from pathlib import Path

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--output', required=True)
args = parser.parse_args()
output = Path(args.output)
assert not output.exists(), 'Use a fresh immutable output.'
sha = lambda p: hashlib.sha256(Path(p).read_bytes()).hexdigest()
design_path = 'evidence/native/footprint-jump-attack-extension-design-20261026.json'
review_path = 'evidence/native/footprint-jump-attack-extension-independent-design-review-20261026.json'
design = json.loads(Path(design_path).read_text())
assert sha(design_path) == '56792cfa26ac6b93773ddafa49f1b0cb6504ef204e167f4eea29a5ff4bd28850'
assert sha(review_path) == 'e7874537e108ba9946f78b017ef676cec8f7f40857be04ba69fd54f51eacd969'
quotient_path = 'evidence/native/footprint-jump-attack-history-quotient-design-20261026.json'
quotient_review_path = 'evidence/native/footprint-jump-attack-history-quotient-independent-design-review-20261026.json'
assert sha(quotient_path) == '991c22b179e20ffae07fc08dc5ef9df3561a7eae03875c5043d25d1b15bc935c'
assert sha(quotient_review_path) == '72726b3cb5e9617daecabcfa83da9ad69d2f49810e293f5755e7ac8f0ae798f7'
first_output_path = 'evidence/native/footprint-jump-attack-search-20261026.json'
first_output = json.loads(Path(first_output_path).read_text())
inputs = dict(design['inputs'])
inputs.update({path:sha(path) for path in [quotient_path, quotient_review_path, first_output_path]})
inputs.update({p: sha(p) for p in [design_path, review_path,
                                 str(Path(__file__).resolve().relative_to(Path.cwd()))]})
for p, digest in inputs.items():
    assert sha(p) == digest, p
bounds = design['seedAndAlgorithm']['hardBounds']
MAX_STATES, MAX_EDGES = bounds['totalDiscoveredStates'], bounds['uniqueSuccessorEdges']
MAX_SECONDS, MAX_RSS, GOAL = bounds['wallSeconds'], bounds['currentRssMiB'], bounds['perWalkGoal']
started = time.monotonic()
def rss():
    return int(re.search(r'^VmRSS:\s+(\d+)\s+kB$', Path('/proc/self/status').read_text(), re.M)[1]) / 1024
peak_rss = rss()
def external_cap():
    global peak_rss
    peak_rss = max(peak_rss, rss())
    if time.monotonic() - started >= MAX_SECONDS:
        return 'wall-time cap'
    if peak_rss >= MAX_RSS:
        return 'current resident-memory cap'
    return None

definition = Path('public/assets/text/charact/denis.win/anim3.def').read_text()
model = json.loads(Path('public/assets/models/charact/denis.win/output.bin.json').read_text())
names = [m['name'].lower() for m in model['motions']]
ids = {name: i for i, name in enumerate(names)}
counts = [m['frameCount'] for m in model['motions']]
aliases, config, rules = {}, {}, []
for number, raw in enumerate(definition.splitlines(), 1):
    line = re.split(r'//|;', raw)[0].strip()
    alias = re.fullmatch(r'alias\s+(\S+)\s+(\S+)', line, re.I)
    prop = re.fullmatch(r'(\w+)\s*=\s*(.*)', line)
    fields = [part.strip() for part in line.split(',')]
    if alias:
        aliases[ids[alias[1].lower()]] = ids[alias[2].lower()]
    elif prop:
        config[prop[1]] = prop[2].strip()
    elif len(fields) == 12:
        source, at, target, tf, blend, condition = fields[:6]
        rules.append({'source': ids.get(source.lower(), -1), 'at': at.lower(),
                      'target': ids[target.lower()], 'frame': int(tf), 'blend': int(blend),
                      'conditions': condition.upper().split('&'), 'line': number, 'text': line})
stop, enter = ids['stop'], ids['enter']
prior = json.loads(Path('evidence/native/footprint-legal-motion-search-design-20261026.json').read_text())
allowed_names = set(prior['frameCounts']) | set(design['minimalExtension']['addMotions'])
allowed = {ids[name] for name in allowed_names}
idle_ids = [ids[item.strip().split(':')[0].lower()] for item in config['IdleAnims'].split(',')]
delays = tuple(range(int(config['IdleCountMin']), int(config['IdleCountMax']) + 1))
idle_blend, floor_blend = int(config['IdleNumIFrames']), int(config['FloorChangeIFrames'])
for name, count in {**prior['frameCounts'], **design['minimalExtension']['addMotions']}.items():
    assert counts[ids[name]] == count
assert delays == (4, 5, 6, 7)
assert all(rule['at'] == 'all' for rule in rules if rule['source'] == stop)
assert all(rule['at'] in ('all', 'end') or rule['at'].isdigit()
           for rule in rules if rule['source'] in allowed or rule['source'] == -1)

# Each bit denotes one exact condition-vector equivalence class. Keeping its
# full alphabet multiplicity does not pretend physically independent ground
# events are realizable together. They are explicitly a negative-screen superset.
pairs = [('FORW', 'BACK'), ('TRNL', 'TRNR'), ('STRL', 'STRR')]
action_names = {'FORW': 'forward', 'BACK': 'backward', 'TRNL': 'turnLeft',
                'TRNR': 'turnRight', 'STRL': 'strafeLeft', 'STRR': 'strafeRight',
                'JUMP': 'jump', 'FIRE1': 'punch', 'FIRE2': 'tail'}
def matches_conditions(rule, flags):
    return all((c[1:] not in flags) if c.startswith('!') else (c in flags) for c in rule['conditions'])
input_classes, input_index = [], {}
alphabet_digest = hashlib.sha256()
for directional in itertools.product((0, 1, 2), repeat=3):
    movement = {pairs[i][choice - 1] for i, choice in enumerate(directional) if choice}
    for actions in itertools.product((False, True), repeat=3):
        effective = movement | {name for name, on in zip(('JUMP', 'FIRE1', 'FIRE2'), actions) if on}
        for events in itertools.product((False, True), repeat=4):
            for threshold in ('none', 'NOGND1', 'NOGND2', 'NOGND3'):
                flags = effective | {'NONE', 'ANIM0'}
                if not effective:
                    flags.add('STOP')
                flags |= {name for name, on in zip(('ONGND', 'GNDXX', 'NOGND', 'ANIMBREAK'), events) if on}
                if threshold != 'none':
                    flags.add(threshold)
                signature = tuple(i for i, rule in enumerate(rules) if matches_conditions(rule, flags))
                alphabet_digest.update((','.join(sorted(flags)) + ';').encode())
                position = input_index.get(signature)
                if position is None:
                    position = len(input_classes)
                    input_index[signature] = position
                    input_classes.append({'id': position, 'matchedRuleIndices': signature,
                                          'representativeFlags': sorted(flags),
                                          'heldRepresentative': [action_names[k] for k in action_names if k in effective],
                                          'alphabetMultiplicity': 0})
                input_classes[position]['alphabetMultiplicity'] += 1
assert sum(row['alphabetMultiplicity'] for row in input_classes) == 216 * 64
all_inputs = (1 << len(input_classes)) - 1
rule_masks = [sum(1 << row['id'] for row in input_classes if i in row['matchedRuleIndices'])
              for i in range(len(rules))]

def normalize(state):
    if state[6] == -1:
        state = (*state[:7], 0)
    if state[0] not in allowed or state[2] not in allowed:
        raise ValueError(('unexpected authored exit', state))
    if not (0 <= state[1] < counts[state[0]] and 0 <= state[3] < counts[state[2]]):
        raise ValueError(('unrepresented frame', state))
    return state

def advance(state):
    s, sf, t, tf, blend, progress, idle, delay = state
    old_target_count = counts[t]
    if blend:
        progress += 1
        if progress == blend:
            s, sf, blend, progress = t, tf, 0, 0
        else:
            sf = (sf + 1) % counts[s]
        return [((s, sf, t, (tf + 1) % old_target_count, blend, progress, idle, delay), None)]
    sf = (sf + 1) % counts[s]
    if sf:
        return [((s, sf, t, (tf + 1) % old_target_count, blend, progress, idle, delay), None)]
    alias_target = aliases.get(t, t)
    # Blocked branch is separate and does not increment idleCount.
    choices = [(idle, 'idle-blocked')] if idle >= 0 else [(idle, None)]
    if idle >= 0:
        choices.append((idle + 1, 'idle-unblocked'))
    result = []
    for next_idle, label in choices:
        if idle >= 0 and label == 'idle-unblocked' and next_idle == delay:
            for selected, new_delay in itertools.product(idle_ids, delays):
                result.append(((s, sf, selected, (tf + 1) % old_target_count,
                                idle_blend, progress, 0, new_delay),
                               f'idle:{names[selected]}:delay{new_delay}'))
        else:
            target, length = (alias_target, floor_blend) if alias_target != s else (t, blend)
            result.append(((s, sf, target, (tf + 1) % old_target_count, length, progress, next_idle, delay), label))
    return result

used_rules = set()
def successors(state):
    result = {}
    for advanced, idle_choice in advance(state):
        work = [(advanced, all_inputs, (), () if idle_choice is None else (idle_choice,))]
        for ri, rule in enumerate(rules):
            if not rule_masks[ri]:
                continue
            next_work = []
            for current, mask, lines, choices in work:
                s, sf, t, tf, blend, progress, idle, delay = current
                alias = aliases.get(s)
                eligible = rule['source'] in (s, alias, -1)
                if rule['source'] != s and rule['source'] == alias and s == rule['target']:
                    eligible = False
                if blend and rule['blend'] >= 0:
                    eligible = False
                at = rule['at']
                if eligible and at == 'end' and sf != counts[s] - 1:
                    eligible = False
                elif eligible and at.isdigit():
                    compared_frame = sf if rule['source'] == s else sf * counts[alias] // counts[s]
                    if compared_frame != int(at):
                        eligible = False
                take = mask & rule_masks[ri] if eligible else 0
                leave = mask ^ take
                if leave:
                    next_work.append((current, leave, lines, choices))
                if not take:
                    continue
                used_rules.add(rule['line'])
                t, tf, blend, progress = rule['target'], rule['frame'], max(0, rule['blend']), 0
                if not blend:
                    s, sf, tf = t, tf, (tf + 1) % counts[t]
                if t == stop:
                    for new_delay in delays:
                        next_work.append(((s, sf, t, tf, blend, progress, 0, new_delay), take,
                                          lines + (rule['line'],), choices + (f'stop-delay{new_delay}',)))
                else:
                    next_work.append(((s, sf, t, tf, blend, progress, -1, 0), take,
                                      lines + (rule['line'],), choices))
            work = next_work
        for current, mask, lines, choices in work:
            current = normalize(current)
            control_id = (mask & -mask).bit_length() - 1
            # Equal successor grouping is existential; the retained witness
            # belongs to this actual symbolic branch, not a blended label.
            result.setdefault(current, (control_id, lines, choices))
    return list(result.items())

trigger_pairs = [(ids[config[key].lower()], pair) for key, pair in
                 [('RunAni', (0, 7)), ('RStrafeAni', (0, 11)),
                  ('LStrafeAni', (9, 0)), ('BackAni', (0, 9))]]
def footprint(animation, previous_in_jump, previous_foot):
    source, sf, target, tf = animation[:4]
    current_in_jump = 5 <= source <= 7
    if not current_in_jump and previous_in_jump:
        return True, False, previous_foot, 'landing-two'
    for motion, frames in trigger_pairs:
        for observed_motion, frame in ((source, sf), (target, tf)):
            if observed_motion == motion:
                for trigger in frames:
                    if frame == trigger and previous_foot != frame:
                        return True, current_in_jump, frame, f'{names[motion]}:{frame}'
    return False, current_in_jump, previous_foot, 'renew'

# Phase A stores only animation states reachable by authored transitions.
animations, animation_index, animation_predecessors, adjacency = [], {}, [], []
for delay in delays:
    state = (enter, 0, enter, 1, 0, 0, 0, delay)
    animation_index[state] = len(animations)
    animations.append(state)
    animation_predecessors.append(None)
phase_a_cursor, edge_count, phase_a_reason = 0, 0, None
edge_digest = hashlib.sha256()
while phase_a_cursor < len(animations):
    if phase_a_cursor % 100 == 0:
        phase_a_reason = external_cap()
        if phase_a_reason:
            break
    try:
        next_rows = successors(animations[phase_a_cursor])
    except ValueError as error:
        phase_a_reason = str(error)
        break
    edges = []
    for state, label in next_rows:
        if edge_count >= MAX_EDGES:
            phase_a_reason = 'shared edge cap'
            break
        target = animation_index.get(state)
        if target is None:
            if len(animations) >= MAX_STATES:
                phase_a_reason = 'shared discovered-state cap'
                break
            target = len(animations)
            animation_index[state] = target
            animations.append(state)
            animation_predecessors.append((phase_a_cursor, label))
        edges.append((target, label))
        edge_digest.update(f'A{phase_a_cursor},{target},{label};'.encode())
        edge_count += 1
    adjacency.append(edges)
    if phase_a_reason:
        break
    phase_a_cursor += 1
    if phase_a_cursor % 10000 == 0:
        print(json.dumps({'phase': 'A', 'expanded': phase_a_cursor, 'states': len(animations),
                          'edges': edge_count}), flush=True)
phase_a_closed = phase_a_reason is None and phase_a_cursor == len(animations)

# Preserve the necessary re-derived Phase A for later reuse. The first attempt
# serialized only a combined state digest and the complete A-only edge digest.
phase_a_artifact = None
phase_a_identity = None
dual_trigger = None
def animation_prefix(aid):
    result = []
    while aid is not None:
        predecessor = animation_predecessors[aid]
        result.append({'animationId':aid, 'state':animations[aid], 'precedingTransition':predecessor})
        aid = None if predecessor is None else predecessor[0]
    return list(reversed(result))
if phase_a_closed:
    expected = first_output['phaseA']['discoveredAnimationStates']
    assert len(animations) == expected == phase_a_cursor
    assert edge_count == first_output['statistics']['uniqueSuccessorEdges']
    assert edge_digest.hexdigest() == first_output['statistics']['edgeStreamSha256']
    # Reconstruct the first retained seed prefix without storing or expanding
    # it, so its combined A+B digest also independently binds identical A state
    # identities/order. This bookkeeping is included in the wall/RSS bounds.
    prior_digest = hashlib.sha256()
    for state in animations:
        prior_digest.update(f'A{state};'.encode())
    prior_seed_count = 0
    expected_prefix = first_output['phaseB']['discoveredEmittingStates']
    for aid, animation in enumerate(animations):
        for old_jump, old_foot in itertools.product((False,True),(0,7,9,11,-1)):
            if not footprint(animation,old_jump,old_foot)[0]:
                continue
            if prior_seed_count == expected_prefix:
                break
            state = (aid,old_jump,old_foot,0)
            prior_digest.update(f'B{state};'.encode())
            prior_seed_count += 1
        if prior_seed_count == expected_prefix:
            break
    assert prior_digest.hexdigest() == first_output['statistics']['stateDiscoverySha256']
    phase_a_identity = {'sameAnimationCount':len(animations), 'sameUniqueEdges':edge_count,
                        'sameEdgeSha256':edge_digest.hexdigest(), 'samePriorCombinedStateSha256':prior_digest.hexdigest(),
                        'priorSeedPrefixStatesReconstructedWithoutRetention':prior_seed_count,
                        'reason':'First run did not serialize its actual animation graph; re-derivation was necessary and exact count/edge/state-prefix identity was checked.'}
    for aid, animation in enumerate(animations):
        hits = []
        for motion,frames in trigger_pairs:
            for observed_motion,frame in ((animation[0],animation[1]),(animation[2],animation[3])):
                if observed_motion == motion and frame in frames:
                    hits.append((motion,frame))
        if len({frame for motion,frame in hits}) > 1:
            dual_trigger = {'animationId':aid,'state':animation,'eligibleTriggers':hits,
                            'prefix':animation_prefix(aid),
                            'qualification':'Authored graph predecessor under the disclosed effective-input/ground-event overapproximation; no forced frame seed, actual player replay, hidden draw or pool execution.'}
            break
    phase_a_path = output.with_suffix('.phase-a.json.gz')
    assert not phase_a_path.exists()
    payload = json.dumps({'schema':1,'inputs':inputs,'animations':animations,
                          'predecessors':animation_predecessors,'adjacency':adjacency,
                          'inputClasses':input_classes,'identity':phase_a_identity},separators=(',',':')).encode()
    with phase_a_path.open('xb') as handle:
        handle.write(gzip.compress(payload,mtime=0))
    phase_a_artifact = {'path':str(phase_a_path),'sha256':sha(phase_a_path),
                        'compressedBytes':phase_a_path.stat().st_size,'uncompressedBytes':len(payload)}
    del payload

# Phase B includes streak in its visited key, so repeated emitting cycles cannot
# disappear under an ordinary visited-state optimization. Non-emitting seeds
# are classified then cut; no descendants are omitted because every Phase A
# animation is independently seeded with every latch quotient.
walks, walk_index, walk_predecessors = [], {}, []
phase_b_reason, phase_b_cursor, seeds_checked, renewal_seeds = None, 0, 0, 0
maximum, best, candidate = 0, None, None
all_seeds_admitted = False
def admit_walk(state, predecessor):
    global phase_b_reason
    target = walk_index.get(state)
    if target is None:
        if len(animations) + len(walks) >= MAX_STATES:
            phase_b_reason = 'shared discovered-state cap'
            return None
        target = len(walks)
        walk_index[state] = target
        walks.append(state)
        walk_predecessors.append(predecessor)
    return target

if phase_a_closed:
    for animation_id, animation in enumerate(animations):
        if animation_id % 100 == 0:
            phase_b_reason = external_cap()
            if phase_b_reason:
                break
        for previous_in_jump, previous_foot in itertools.product((False,), (0, 7, 9, 11, -1)):
            seeds_checked += 1
            emitting, _, _, _ = footprint(animation, previous_in_jump, previous_foot)
            if not emitting:
                renewal_seeds += 1
                continue
            admit_walk((animation_id, previous_in_jump, previous_foot, 0), None)
            if phase_b_reason:
                break
        if phase_b_reason:
            break
    all_seeds_admitted = phase_b_reason is None
    # Even a seed cap permits a useful bounded prefix, but it does not become
    # a negative conclusion. Keep the seed-cap reason through traversal.
    seed_cap = phase_b_reason
    while phase_b_cursor < len(walks) and not phase_b_reason:
        if phase_b_cursor % 100 == 0:
            phase_b_reason = external_cap()
            if phase_b_reason:
                break
        aid, old_jump, old_foot, prior_streak = walks[phase_b_cursor]
        emitting, new_jump, new_foot, event = footprint(animations[aid], old_jump, old_foot)
        assert emitting
        streak = prior_streak + 1
        if streak > maximum:
            maximum, best = streak, phase_b_cursor
        if streak >= GOAL:
            candidate, phase_b_reason = phase_b_cursor, 'conservative26 emitting visits reached'
            break
        for next_aid, label in adjacency[aid]:
            if edge_count >= MAX_EDGES:
                phase_b_reason = 'shared edge cap'
                break
            edge_count += 1
            next_emitting, _, _, _ = footprint(animations[next_aid], new_jump, new_foot)
            if next_emitting:
                target = admit_walk((next_aid, new_jump, new_foot, streak), (phase_b_cursor, label))
                if phase_b_reason:
                    break
                edge_digest.update(f'B{phase_b_cursor},{target},{label};'.encode())
            else:
                edge_digest.update(f'B{phase_b_cursor},renew,{next_aid},{label};'.encode())
        if phase_b_reason:
            break
        phase_b_cursor += 1
        if phase_b_cursor % 10000 == 0:
            print(json.dumps({'phase': 'B', 'expanded': phase_b_cursor, 'states': len(walks),
                              'maxConsecutiveEmissions': maximum, 'edges': edge_count}), flush=True)
else:
    phase_b_reason = 'not started: Phase A incomplete'
phase_b_closed = phase_a_closed and all_seeds_admitted and phase_b_reason is None and phase_b_cursor == len(walks)

def animation_description(state):
    return {'source': names[state[0]], 'sourceFrame': state[1], 'target': names[state[2]],
            'targetFrame': state[3], 'blendLength': state[4], 'blendProgress': state[5],
            'idleCount': state[6], 'idleDelay': state[7]}
def label_description(label):
    if label is None:
        return None
    token, lines, choices = label
    return {'inputClass': token, 'flags': input_classes[token]['representativeFlags'],
            'heldRepresentative': input_classes[token]['heldRepresentative'],
            'authoredRuleLines': lines, 'idleChoices': choices}
def make_witness(index):
    if index is None:
        return None
    rows = []
    while index is not None:
        aid, jump, foot, streak = walks[index]
        pred = walk_predecessors[index]
        rows.append({'walkIndex': index, 'animationId': aid, 'animation': animation_description(animations[aid]),
                     'previousAnimationClass': '5..7' if jump else 'outside5..7',
                     'previousFootFrame': 'OTHER' if foot == -1 else foot,
                     'precedingEmittingVisits': streak, 'event': footprint(animations[aid], jump, foot)[3],
                     'precedingInput': None if pred is None else label_description(pred[1])})
        index = None if pred is None else pred[0]
    rows.reverse()
    aid = rows[0]['animationId']
    prefix = []
    while aid is not None:
        pred = animation_predecessors[aid]
        prefix.append({'animationId': aid, 'animation': animation_description(animations[aid]),
                       'precedingInput': None if pred is None else label_description(pred[1])})
        aid = None if pred is None else pred[0]
    return {'animationReachabilityPrefix': list(reversed(prefix)), 'emittingWalk': rows,
            'qualification': 'Prefix has abstract ground/RNG events; history at walk start is independently overapproximated. Neither is an actual-player or stale-slot witness.'}

for p, digest in inputs.items():
    assert sha(p) == digest, ('input changed', p)
state_digest = hashlib.sha256()
for state in animations:
    state_digest.update(f'A{state};'.encode())
for state in walks:
    state_digest.update(f'B{state};'.encode())
all_history_upper_bound = maximum + 1 if phase_b_closed else None
negative_screen = phase_b_closed and all_history_upper_bound < GOAL
record = {
    'schema': 1, 'status': ('Complete negative-screen closure: all-history upper bound below26.' if negative_screen else
                           'Core closed but conservative history bound reaches26; inconclusive without landing-prefix refinement.' if phase_b_closed else
                           'Candidate only; actual-player/original-chain replay required.' if candidate is not None else
                           'Truncated/unsupported bounded search; no unreachable claim.'),
    'scope': __doc__, 'prospectiveDesign': {'path': design_path, 'sha256': sha(design_path)},
    'prospectiveReview': {'path': review_path, 'sha256': sha(review_path), 'decision': 'No material blocker for bounded negative-screen execution.'},
    'historyQuotientDesign':{'path':quotient_path,'sha256':sha(quotient_path)},
    'historyQuotientReview':{'path':quotient_review_path,'sha256':sha(quotient_review_path)},
    'phaseAReDerivation':phase_a_identity, 'phaseAArtifact':phase_a_artifact,
    'dualTriggerReachability':dual_trigger,
    'bounds': bounds,
    'phaseA': {'closed': phase_a_closed, 'reason': phase_a_reason, 'discoveredAnimationStates': len(animations),
               'fullyExpandedStates': phase_a_cursor},
    'phaseB': {'closed': phase_b_closed, 'reason': phase_b_reason, 'allCoreSeedCategoriesAdmitted': all_seeds_admitted,
               'seedsClassified': seeds_checked, 'renewalSeedCuts': renewal_seeds,
               'discoveredEmittingStates': len(walks), 'fullyExpandedStates': phase_b_cursor,
               'maxConsecutiveEmissionsObserved': maximum, 'candidateFound': candidate is not None,
               'historySeedClassesExplicitlySearched':'previousAnimation outside5..7 x5foot-latch categories',
               'allHistoryConservativeUpperBound':all_history_upper_bound,
               'allHistoryBoundMeaning':'1+M by the prospectively reviewed initial-landing lemma; not a claim that the bound is attained.'},
    'statistics': {'totalDiscoveredStates': len(animations) + len(walks), 'uniqueSuccessorEdges': edge_count,
                   'elapsedSeconds': time.monotonic() - started, 'peakObservedCurrentRssMiB': max(peak_rss, rss()),
                   'stateDiscoverySha256': state_digest.hexdigest(), 'edgeStreamSha256': edge_digest.hexdigest()},
    'inputAlphabet': {'effectiveControls': 216, 'groundEventCombinations': 64,
                      'unquotientedCombinations': 216 * 64, 'conditionVectorClasses': len(input_classes),
                      'alphabetSha256': alphabet_digest.hexdigest(), 'classes': input_classes},
    'actualUsedRules': [rule for rule in rules if rule['line'] in used_rules],
    'maximumWitness': make_witness(best),
    'limits': ['Ground-event and inherited-history choices are sound negative-screen overapproximations, not physical/legal-player reachability claims.',
               'Literal splash30, aliases, old target-count advancement, ordered immediate chaining and landing-two-as-one-visit are preserved.',
               'Frozen draw/player-disabled, vehicle, hurt, ice, powers, glove, turnaround and reset-in-streak paths remain excluded.',
               'No particle lifetime/pool, original instructions, NativePlayer implementation, browser or campaign ran.',
               'A cap/unsupported stop leaves that phase incomplete. No product defect, stale slot or original-game bug follows from this audit alone.'],
    'priorAttempt':{'path':first_output_path,'sha256':sha(first_output_path),
                    'status':'PhaseA closed; PhaseB seed materialization reached100000state cap before any walks. Preserved unchanged.'},
    'failures': [], 'inputs': inputs,
}
with output.open('x') as handle:
    json.dump(record, handle, indent=2)
    handle.write('\n')
print(json.dumps({'path': str(output), 'sha256': sha(output), 'phaseA': record['phaseA'],
                  'phaseB': record['phaseB'], 'statistics': record['statistics']}))
