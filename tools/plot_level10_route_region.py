"""Read-only top-down extracted snow geometry; not a collision certificate."""
import argparse
import json
from pathlib import Path

import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.collections import PolyCollection

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('output')
parser.add_argument('bounds', nargs=4, type=float, metavar='BOUND')
parser.add_argument('--trace')
args = parser.parse_args()
output = Path(args.output)
if output.exists():
    raise SystemExit('Refusing to overwrite geometry view')
xmin, xmax, zmin, zmax = args.bounds
data = json.loads(Path('.local/reference/validated-CRP2wjzP-site/assets/scenes/level.10.json').read_text())
polygons, colors = [], []
for part in data['collisions']:
    for i, kind in enumerate(part['types']):
        if (kind & 60) >> 2 != 3 or part['planes'][i][1] < .25:
            continue
        vertices = [part['positions'][3*j:3*j+3] for j in part['indices'][3*i:3*i+3]]
        if max(v[0] for v in vertices) < xmin or min(v[0] for v in vertices) > xmax or max(v[2] for v in vertices) < zmin or min(v[2] for v in vertices) > zmax:
            continue
        polygons.append([(v[0], v[2]) for v in vertices])
        colors.append(sum(v[1] for v in vertices) / 3)
fig, ax = plt.subplots(figsize=(13, 10))
collection = PolyCollection(polygons, array=colors, cmap='terrain', edgecolors='#aaaaaa', linewidth=.3)
ax.add_collection(collection)
for proxy in data['proxies']:
    x, _, z = proxy['position']
    if xmin < x < xmax and zmin < z < zmax:
        ax.scatter(x, z, s=20, c='red')
        ax.annotate(str(proxy['sourceOffset']), [x, z], fontsize=7)
for i, item in enumerate(data['bonuses']):
    x, _, z = item['position']
    if xmin < x < xmax and zmin < z < zmax:
        ax.scatter(x, z, c='gold', edgecolors='black', s=90)
        ax.annotate(f'item {i}', [x, z], fontsize=9)
if args.trace:
    trace = json.loads(Path(args.trace).read_text())
    points = [s.get('position', s.get('state')) for s in trace['samples']]
    ax.plot([p['x'] for p in points], [p['z'] for p in points], color='magenta')
ax.set(xlim=(xmin, xmax), ylim=(zmin, zmax), aspect='equal', xlabel='X', ylabel='Z')
ax.grid()
fig.colorbar(collection, ax=ax, label='Triangle mean Y')
fig.savefig(output, dpi=120)
