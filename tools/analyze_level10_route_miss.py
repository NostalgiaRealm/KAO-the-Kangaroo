"""Diagnose one missed route target from retained traces, without simulation."""
import hashlib
import json
import math
from pathlib import Path
import sys

if len(sys.argv) != 5:
    raise SystemExit('REPORT PREVIOUS_PASS WAYPOINT_INDEX NEW_OUTPUT')
source, previous, index, output = Path(sys.argv[1]), Path(sys.argv[2]), int(sys.argv[3]), Path(sys.argv[4])
if output.exists():
    raise SystemExit('Refusing to overwrite evidence')
d, p = json.loads(source.read_text()), json.loads(previous.read_text())
assert not d['result']['ok'] and p['result']['ok']
assert d['bundle'] == p['bundle']
through = p['result']['end']['tick']
assert [s for s in d['samples'] if s['tick'] <= through] == p['samples']
start = next(s for s in d['milestones'] if s.get('waypoint') == index - 1)
target = d['controls']['waypoints'][index]
rows = [s for s in d['samples'] if s['tick'] >= start['tick']]
distance = lambda s: math.hypot(s['position']['x'] - target[0], s['position']['z'] - target[1])
nearest = rows[0]
first_recede = None
for s in rows[1:]:
    if distance(s) < distance(nearest):
        nearest = s
    else:
        first_recede = s
        break
def brief(s):
    return {**{k: s[k] for k in ('tick', 'position', 'grounded', 'health', 'coins', 'surfaceMaterial', 'fallTicks')},
            'distanceToTarget': distance(s), 'motion': s['vehicle']['motion']}
report = {
    'scope': 'Read-only analysis of a failed synthetic route. First-pass healthy observations do not reclassify the failed run as success. No new simulation or earned state.',
    'sources': {str(f): hashlib.sha256(f.read_bytes()).hexdigest() for f in (source, previous, Path(__file__))},
    'prefixExactlyMatchesThroughTick': through,
    'waypoint': index, 'target': target, 'starts': brief(start),
    'firstLocalMinimum': brief(nearest),
    'firstRecedingSample': brief(first_recede) if first_recede else None,
    'recordedFailure': d['result'],
}
output.write_text(json.dumps(report, indent=2) + '\n')
print(json.dumps({k: report[k] for k in ('prefixExactlyMatchesThroughTick', 'waypoint', 'target', 'firstLocalMinimum')}, indent=2))
