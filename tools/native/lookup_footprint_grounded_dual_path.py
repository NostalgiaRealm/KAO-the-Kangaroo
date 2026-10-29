#!/usr/bin/env python3
"""Bounded source-rule/retained-edge lookup of a grounded dual-trigger path.

Exactly four initial idle-delay cases x38 authored graph advances. This does
not import/execute NativePlayer, original machine code, physics or a game.
"""
import gzip
import hashlib
import json
import re
from pathlib import Path

sha = lambda p: hashlib.sha256(Path(p).read_bytes()).hexdigest()
graph_path = 'evidence/native/footprint-jump-attack-history-search-20261026.phase-a.json.gz'
search_path = 'evidence/native/footprint-jump-attack-history-search-20261026.json'
definition_path = 'public/assets/text/charact/denis.win/anim3.def'
model_path = 'public/assets/models/charact/denis.win/output.bin.json'
paths = [str(Path(__file__).resolve().relative_to(Path.cwd())), graph_path, search_path,
         definition_path, model_path, 'src/game/player.js', 'src/game/player-input-state.js',
         'src/game/player-particles.js', 'docs/native-player-phase.md',
         'evidence/native/footprint-jump-attack-history-independent-final-review-20261026.json']
base = 'recovered-source/modules/installed-kao.exe/attempt-0003/export'
for address in ['00464b90', '004695f0', '0048d6b0']:
    paths += [f'{base}/functions/{address}.c', f'{base}/assembly/{address}.asm']
inputs = {path: sha(path) for path in paths}
assert sha(graph_path) == '1b552182578680bea389cb317062791385ca44c2e9a2224f6c933b489fcf98d1'
search = json.loads(Path(search_path).read_text())
assert search['phaseA']['closed'] and search['phaseB']['closed']
graph = json.loads(gzip.decompress(Path(graph_path).read_bytes()))
states = [tuple(row) for row in graph['animations']]
index = {state: i for i, state in enumerate(states)}
assert len(states) == len(index) == 25369
model = json.loads(Path(model_path).read_text())
names = [m['name'].lower() for m in model['motions']]
ids = {name: i for i, name in enumerate(names)}
counts = [m['frameCount'] for m in model['motions']]
rules = []
for number, raw in enumerate(Path(definition_path).read_text().splitlines(), 1):
    line = re.split(r'//|;', raw)[0].strip()
    fields = [field.strip() for field in line.split(',')]
    if len(fields) != 12:
        continue
    source, at, target, frame, blend, condition = fields[:6]
    rules.append({'source': ids.get(source.lower(), -1), 'at': at.lower(),
                  'target': ids[target.lower()], 'frame': int(frame), 'blend': int(blend),
                  'conditions': condition.upper().split('&'), 'line': number})
def condition_match(rule, flags):
    return all((c[1:] not in flags) if c.startswith('!') else (c in flags) for c in rule['conditions'])
flagsets = {'forward': {'FORW', 'ONGND', 'GNDXX', 'NONE', 'ANIM0'},
            'backward': {'BACK', 'ONGND', 'GNDXX', 'NONE', 'ANIM0'}}
input_classes = {}
for action, flags in flagsets.items():
    signature = [i for i, rule in enumerate(rules) if condition_match(rule, flags)]
    matching = [row for row in graph['inputClasses'] if row['matchedRuleIndices'] == signature]
    assert len(matching) == 1
    input_classes[action] = matching[0]['id']

def step(state, action):
    s, sf, t, tf, blend, progress, idle, delay = state
    # This finite path never takes an unblended animation wrap/idle choice.
    # Assert that fact rather than supplying a guessed idle/RNG transition.
    if blend:
        progress += 1
        if progress == blend:
            s, sf, blend, progress = t, tf, 0, 0
        else:
            sf = (sf + 1) % counts[s]
    else:
        sf = (sf + 1) % counts[s]
        assert sf != 0, 'This lookup does not model a wrap; preserve an explicit boundary.'
    tf = (tf + 1) % counts[state[2]]
    lines = []
    for rule in rules:
        if rule['source'] not in (s, -1) or not condition_match(rule, flagsets[action]):
            continue
        if blend and rule['blend'] >= 0:
            continue
        if rule['at'] == 'end' and sf != counts[s] - 1:
            continue
        if rule['at'].isdigit() and sf != int(rule['at']):
            continue
        assert rule['at'] in ('all', 'end') or rule['at'].isdigit()
        t, tf, blend, progress = rule['target'], rule['frame'], max(0, rule['blend']), 0
        if not blend:
            s, sf, tf = t, tf, (tf + 1) % counts[t]
        if t == ids['stop']:
            idle, delay = 0, 4  # One legal draw; next same-pass run rule kills its relevance.
        else:
            idle, delay = -1, 0
        lines.append(rule['line'])
    assert names[s] in ('enter', 'stop', 'run', 'back')
    assert names[t] in ('enter', 'stop', 'run', 'back')
    return (s, sf, t, tf, blend, progress, idle, delay), lines

cases, all_traces = [], []
for delay in (4, 5, 6, 7):
    state = (ids['enter'], 0, ids['enter'], 1, 0, 0, 0, delay)
    aid = index[state]
    trace = [{'advance': 0, 'animationId': aid, 'state': state, 'held': [], 'appliedRuleLines': []}]
    for advance in range(1, 39):
        action = 'forward' if advance <= 37 else 'backward'
        next_state, lines = step(state, action)
        next_id = index[next_state]
        retained = [row for row in graph['adjacency'][aid] if row[0] == next_id]
        assert len(retained) == 1, (advance, state, next_state)
        # The original graph groups equal successors and stores only one
        # representative input. Independently check this stable-ground input
        # against the actual authored rows, then require the retained edge.
        trace.append({'advance': advance, 'animationId': next_id, 'state': next_state,
                      'held': [action], 'inputClass': input_classes[action], 'flags': sorted(flagsets[action]),
                      'appliedRuleLines': lines, 'retainedEdgeFrom': aid,
                      'retainedEdgeRepresentative': retained[0][1]})
        state, aid = next_state, next_id
    assert state == (ids['run'], 7, ids['back'], 0, 7, 0, -1, 0)
    assert trace[30]['appliedRuleLines'] == [15, 16]
    assert trace[38]['appliedRuleLines'] == [77]
    assert not any(row['appliedRuleLines'] for row in trace[31:38])
    cases.append({'initialIdleDelay': delay, 'retainedStateIds': [row['animationId'] for row in trace],
                  'finalState': state, 'retainedEdgesChecked': 38})
    all_traces.append(trace)
assert all([row['state'] for row in trace[30:]] == [row['state'] for row in all_traces[0][30:]]
           for trace in all_traces)
for path, digest in inputs.items():
    assert sha(path) == digest, path
record = {
    'schema': 1, 'status': 'Stable-ground directional-input graph candidate established by152 bounded source-rule steps, each matching a retained PhaseA edge. No actual-player/original-chain or freeze execution.',
    'scope': __doc__,
    'inputSequence': [{'graphAdvances': '1..37', 'held': ['forward']},
                      {'graphAdvances': '38', 'held': ['backward'], 'release': ['forward']}],
    'groundAssumptions': 'Each sample is ordinary grounded material0 on a stable walkable floor:ONGND/GNDXX/ANIM0 true; NOGND,ANIMBREAK,all jump/attack/ice/power/script flags absent. No diagonal/opposed keys. This supplies a real-input candidate, not a physical traversal proof.',
    'transitionAuthority': [{'graphAdvance': 30, 'sourceRows': [15, 16], 'behavior': 'enter end→stop0 immediately; same ordered pass stop→run0 with5-frame blend.'},
                            {'graphAdvance': 35, 'behavior': 'Blend completes: sourceRun4,targetRun5.'},
                            {'graphAdvance': 37, 'behavior': 'SourceRun6,targetRun7.'},
                            {'graphAdvance': 38, 'sourceRows': [77], 'behavior': 'Frame advances toRun7, then BACK selects targetBack0,blend7/progress0.'}],
    'initialDelayCases': cases, 'fullTraceForDelay4': all_traces[0],
    'finalDualTrigger': {'source': 'run', 'sourceFrame': 7, 'target': 'back', 'targetFrame': 0,
                         'blendLength': 7, 'blendProgress': 0, 'retainedAnimationId': cases[0]['retainedStateIds'][-1]},
    'timingForFreshResetAtWorld0': {'firstGraphAdvanceTick': 4, 'advance37Tick': 148, 'advance38Tick': 152,
                                   'legalInputChangeWindow': 'After the148 sample and before the152 sample: release forward and hold backward.',
                                   'particle152': 'Runs before player152 and reads previous completed draw, so it cannot read the new dual snapshot yet.',
                                   'firstOrdinaryParticleReadOfDualSnapshotTick': 156,
                                   'qualification': 'Source phase/dispatcher schedule only; no simulation or native call was executed. Other reset residues shift the player sample relative to world quarters.'},
    'historyAndFreezeLimits': ['No post-initial source or target frame was assigned: all38 updates follow authored advancement/rules and retained edges.',
                              'The old39-snapshot abstract predecessor remains unchanged. Its more general flags are not relabeled as this grounded path.',
                              'Initial idle-delay4..7 changes only early quotient metadata. The stop-delay RNG draw at30 becomes irrelevant to this animation path after same-pass run selection; no RNG-stream equality claimed.',
                              'Both configured trigger frames7/0 exist in the final snapshot. Whether a selected hidden/disabled-player path retains it while controller41 runs remains a separate original-chain investigation.',
                              'No footprint lifetime, allocation/reuse, stale alias, original defect or visible gameplay result is established here.'],
    'inputs': inputs,
}
output = Path('evidence/native/footprint-grounded-dual-trigger-path-20261026.json')
with output.open('x') as handle:
    json.dump(record, handle, indent=2)
    handle.write('\n')
print(json.dumps({'path': str(output), 'sha256': sha(output), 'cases': len(cases),
                  'retainedEdgesChecked': 152, 'finalAnimationId': record['finalDualTrigger']['retainedAnimationId']}))
