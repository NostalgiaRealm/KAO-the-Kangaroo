#!/usr/bin/env python3
"""Plot retained isolated Level10 candidates against their authored geometry."""
from pathlib import Path
import hashlib
import json
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.collections import PolyCollection

root = Path(__file__).resolve().parents[1]
names = [
    '.local/reference/validated-C4EJp4cE-site/assets/scenes/level.10.json',
    'evidence/browser/level10-authored-first-descent-C4EJp4cE.json',
    'evidence/browser/level10-authored-first-descent-right-corridor-C4EJp4cE.json',
]
scene, failed, revised = [json.loads((root / p).read_text()) for p in names]
output = root / 'evidence/browser/level10-opening-candidates-C4EJp4cE'
if any(output.with_suffix(s).exists() for s in ('.png', '.json')):
    raise SystemExit('Refusing to overwrite retained evidence')
fig, ax = plt.subplots(figsize=(8, 9), layout='constrained')
floor, obstacles = [], []
for part in scene['collisions']:
    for i, kind in enumerate(part['types']):
        vertices = [part['positions'][3*v:3*v+3] for v in part['indices'][3*i:3*i+3]]
        if all(v[0] < 5000 or v[0] > 8000 or v[2] < -7200 or v[2] > -3900 for v in vertices):
            continue
        polygon = [[v[0], v[2]] for v in vertices]
        (floor if (kind & 60) >> 2 == 3 else obstacles).append(polygon)
ax.add_collection(PolyCollection(floor, facecolor='#e3edf2', edgecolor='#c4d0d6', linewidth=.3))
ax.add_collection(PolyCollection(obstacles, facecolor='#aaa49d', edgecolor='none', alpha=.7))
trees = [p['position'] for p in scene['proxies'] if p['model'] == 'DRZEWO4']
ax.scatter([p[0] for p in trees], [p[2] for p in trees], c='#446d35', s=25, marker='^', label='Tree origins (not bounds)', zorder=4)
for report, color, label in [(failed, '#bb3f34', 'Failed left approach'), (revised, '#1466b0', 'Revised approach')]:
    samples = report['samples'] + [report['result']['end']]
    ax.plot([s['position']['x'] for s in samples], [s['position']['z'] for s in samples], c=color, lw=2, label=label, zorder=5)
    end = report['result']['end']['position']
    ax.scatter([end['x']], [end['z']], c=color, marker='x', s=60, zorder=6)
    for i, target in enumerate(report['controls']['waypoints']):
        ax.scatter([target[0]], [target[1]], c=color, s=12, facecolors='none', zorder=5)
coin = scene['bonuses'][3]['position']
ax.scatter([coin[0]], [coin[2]], c='#e8b800', edgecolors='black', s=90, marker='*', label='Ten-coin item3 (uncollected)', zorder=6)
ax.annotate('Fatal sign contact\ntick504', (6018.0166, -5381.6685), xytext=(5410, -5570), arrowprops={'arrowstyle':'->'}, fontsize=9)
ax.annotate('End913, health100\n0 coins, still moving', (7437.2319, -6687.3384), xytext=(6650, -7010), arrowprops={'arrowstyle':'->'}, fontsize=9)
ax.set_xlim(5200, 7900)
ax.set_ylim(-7200, -3900)
ax.set_aspect('equal')
ax.set_xlabel('Prepared X')
ax.set_ylabel('Prepared Z = −native Z')
ax.set_title('Level10 isolated source-model candidates\nNo earned traversal or native parity claim')
ax.legend(loc='upper right', fontsize=8)
ax.grid(alpha=.15)
fig.savefig(output.with_suffix('.png'), dpi=150)
plt.close(fig)
def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()
record = {'scope':'Plot of two previously retained CPU candidates; no simulation rerun. Authored static geometry and tree origins before initialization are a visual background, not a clearance guarantee. Paths are sampled every4ticks, not continuous collision proofs.',
          'sources':{name:sha(root/name) for name in names}, 'toolSha256':sha(Path(__file__)), 'imageSha256':sha(output.with_suffix('.png'))}
output.with_suffix('.json').write_text(json.dumps(record, indent=2)+'\n')
print(output.with_suffix('.png'))
