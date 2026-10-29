#!/usr/bin/env python3
"""Inspect an existing Level10 candidate without rerunning its simulation.

The whole candidate failed. Its healthy two-pickup prefix remains useful for
planning an earlier boundary; it is neither a new successful run nor live play.
"""
from pathlib import Path
import hashlib
import json
import math

root = Path(__file__).resolve().parents[1]
source = root / 'evidence/browser/level10-authored-first-descent-two-tens-C4EJp4cE.json'
output = root / 'evidence/browser/level10-second-pickup-prefix-C4EJp4cE.json'
if output.exists():
    raise SystemExit('Refusing to replace retained analysis')
report = json.loads(source.read_text())
assert report['result']['reason'] == 'damage' and not report['result']['ok']
target = report['controls']['waypoints'][-1]
distance = lambda row: math.hypot(row['position']['x'] - target[0], row['position']['z'] - target[1])
first = next(s for s in report['samples'] if s['coins'] == 20)
near = min((s for s in report['samples'] if s['tick'] >= first['tick']), key=distance)
boundary = next(s for s in report['samples'] if s['coins'] == 20 and distance(s) < 35 and s['grounded'])
prefix = [s for s in report['samples'] if s['tick'] <= boundary['tick']]
assert all(s['health'] == 100 and s['fallTicks'] == 0 for s in prefix)
assert all(not s['vehicle']['lastDetach'] for s in prefix)
def compact(s):
    return {**{k: s[k] for k in ('tick', 'position', 'coins', 'health', 'grounded', 'groundObject', 'surfaceMaterial')},
            'targetDistance': distance(s)}
def record(path):
    return {'path': str(path.relative_to(root)), 'sha256': hashlib.sha256(path.read_bytes()).hexdigest()}
result = {'scope': __doc__, 'originalResult': report['result']['reason'],
          'firstObserved20Coins': compact(first), 'nearestObservedTarget': compact(near),
          'proposedBoundaryFromExistingTrace': compact(boundary),
          'boundaryRule': 'Stop this source-only prefix at the first observed grounded20coins and target distance<35; no braking-stop or later traversal claim.',
          'prefix': {'samples': len(prefix), 'minHealth': min(s['health'] for s in prefix),
                     'maxFall': max(s['fallTicks'] for s in prefix), 'noDetach': True,
                     'keyEventsThroughBoundary': [k for k in report['keyChanges'] if k['tick'] < boundary['tick']]},
          'laterFailure': {'tick': report['result']['end']['tick'],
                           'detach': report['result']['end']['vehicle']['lastDetach']},
          'limits': ['The entire executed candidate still failed; the earlier boundary is a read-only analysis of its retained prefix.',
                     'The proposed35unit arrival radius is external route-controller policy, not a modified pickup or game rule.',
                     'The board remains in motion. Future live execution requires actual observations and ordinary pause; no state injection is authorized by this model.',
                     'No full Level10 course, native comparison, build or test rerun occurred.'],
          'sources': [record(source), record(Path(__file__))]}
output.write_text(json.dumps(result, indent=2) + '\n')
print(json.dumps({k: result[k] for k in ('originalResult', 'firstObserved20Coins',
                                       'nearestObservedTarget', 'proposedBoundaryFromExistingTrace', 'laterFailure')}, indent=2))
