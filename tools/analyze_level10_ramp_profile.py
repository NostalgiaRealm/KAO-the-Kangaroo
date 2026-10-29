"""Read saved static query intervals; do not initialize or step a world."""
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
QUERY = ROOT / 'evidence/browser/level10-ramp-gate-and-landing-C4EJp4cE.json'
SCENE = ROOT / '.local/reference/validated-C4EJp4cE-site/assets/scenes/level.10.json'
OUTPUT = ROOT / 'evidence/browser/level10-ramp-edge-C4EJp4cE.json'
assert not OUTPUT.exists(), 'Refusing to overwrite evidence'
query = json.loads(QUERY.read_text())
scene_bytes = SCENE.read_bytes()
assert hashlib.sha256(scene_bytes).hexdigest() == query['sources'][str(SCENE)]
scene = json.loads(scene_bytes)
line = next(c for c in query['cases'] if c['name'] == 'postcrest-straight-support-only')
segment = line['segments'][0]
end_t = max(r['interval'][1] for r in segment['projectedMaterial3Intervals'] if r['owner'] == 310676)
a, b = segment['a'], segment['b']
x, z = [a[i] + (b[i] - a[i]) * end_t for i in range(2)]
layers = []
for part in scene['collisions']:
    for i, kind in enumerate(part['types']):
        plane = part['planes'][i]
        if (kind & 60) >> 2 != 3 or plane[1] < .25:
            continue
        vertices = [part['positions'][j*3:j*3+3] for j in part['indices'][i*3:i*3+3]]
        cross = [(vertices[(n+1)%3][0]-vertices[n][0])*(z-vertices[n][2]) -
                 (vertices[(n+1)%3][2]-vertices[n][2])*(x-vertices[n][0]) for n in range(3)]
        if min(cross) < -.001 and max(cross) > .001:
            continue
        layers.append({'owner': part['sourceOffset'], 'face': part['faceIndices'][i],
                       'y': -(plane[0]*x + plane[2]*z + plane[3])/plane[1],
                       'normalY': plane[1]})
ramp = max((v for v in layers if v['owner'] == 310676), key=lambda v: v['y'])
low = max((v for v in layers if v['owner'] != 310676), key=lambda v: v['y'])
report = {'bundle': query['bundle'], 'scope': 'Saved-query/source-plane analysis only. Exact projected ramp edge along the proposed gate-to-coin direction, then vertical separation to underlying track. Not a trajectory, velocity, landing or earned observation.',
          'query': str(QUERY.relative_to(ROOT)), 'querySha256': hashlib.sha256(QUERY.read_bytes()).hexdigest(),
          'scene': str(SCENE.relative_to(ROOT)), 'sceneSha256': hashlib.sha256(scene_bytes).hexdigest(),
          'tool': str(Path(__file__).resolve().relative_to(ROOT)),
          'toolSha256': hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
          'segment': {'a': a, 'b': b}, 'edge': {'t': end_t, 'x': x, 'z': z, 'ramp': ramp, 'underlyingTrack': low, 'verticalDrop': ramp['y']-low['y']},
          'coincidentLayers': layers}
OUTPUT.write_text(json.dumps(report, indent=2)+'\n')
print(json.dumps({'output': str(OUTPUT.relative_to(ROOT)), 'edge': report['edge']}, indent=2))
