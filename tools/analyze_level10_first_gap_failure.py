"""Read retained C4 traces; never run a player or alter the source reports."""
import hashlib
import json
import math
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
INPUT = ROOT / 'evidence/browser/level10-authored-first-descent-first-gap-crossing-C4EJp4cE.json'
PREFIX = ROOT / 'evidence/browser/level10-authored-first-descent-first-gap-approach-C4EJp4cE.json'
OUTPUT = ROOT / 'evidence/browser/level10-first-gap-failure-analysis-C4EJp4cE.json'
if OUTPUT.exists():
    raise SystemExit('Refusing to overwrite evidence')
failed = json.loads(INPUT.read_text())
prefix = json.loads(PREFIX.read_text())
assert not failed['result']['ok'] and failed['result']['reason'] == 'damage'
assert prefix['result']['ok'] and prefix['result']['end']['tick'] == 3473
assert [s for s in failed['samples'] if s['tick'] <= 3473] == prefix['samples']
assert failed['result']['end']['vehicle']['lastDetach']['contacts'][0]['sourceOffset'] == 302356
target = failed['controls']['waypoints'][21]
turn = next(k for k in failed['keyChanges'] if k.get('waypoint') == 21)
rows = [s for s in failed['samples'] if s['tick'] >= turn['tick']]
nearest = min(rows, key=lambda s: math.hypot(s['position']['x'] - target[0], s['position']['z'] - target[1]))
first_air = next(s for s in rows if not s['grounded'])
east = next(s for s in rows if s['vehicle']['motion']['velocity']['x'] >= 0)
def brief(s):
    return {k: s[k] for k in ('tick', 'position', 'grounded', 'health', 'coins', 'surfaceMaterial')}
report = {
    'scope': 'Read-only analysis of a failed synthetic C4 route. No new simulation, native or earned result, and no product-defect conclusion.',
    'sources': {str(p.relative_to(ROOT)): hashlib.sha256(p.read_bytes()).hexdigest() for p in (INPUT, PREFIX, Path(__file__))},
    'prefixThrough3473Identical': True,
    'target': target,
    'rightTurnStarts': turn,
    'firstObservedNonnegativeXVelocity': brief(east),
    'observedDirectionLagTicks': east['tick'] - turn['tick'],
    'nearestTarget': {**brief(nearest), 'distance': math.hypot(nearest['position']['x'] - target[0], nearest['position']['z'] - target[1])},
    'firstObservedAirborne': brief(first_air),
    'fatalDetach': failed['result']['end']['vehicle']['lastDetach'],
    'interpretation': 'The waypoint controller starts an eastward turn while residual steering/velocity still carries the board west. It never enters the next 50-unit waypoint radius, loses the western track edge and hits the authored detach surface. Static centreline support does not guarantee dynamic steering feasibility. A revised approach must begin turning earlier and account for retained steering; original physics remain unchanged.',
}
OUTPUT.write_text(json.dumps(report, indent=2) + '\n')
print(json.dumps(report, indent=2))
