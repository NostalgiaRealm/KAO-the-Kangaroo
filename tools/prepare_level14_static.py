#!/usr/bin/env python3
"""Small authored-data survey, point queries and overview; no game simulation."""
import hashlib
import json
from pathlib import Path
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[1]
SCENE = '.local/reference/validated-CcNev4b6-site/assets/scenes/level.14.json'
OUT = ROOT / 'evidence/native'


def digest(path):
    data = (ROOT / path).read_bytes()
    return {'path': path, 'bytes': len(data), 'sha256': hashlib.sha256(data).hexdigest()}


def write(path, data):
    with (ROOT / path).open('x') as handle:
        json.dump(data, handle, indent=2)
        handle.write('\n')


def main():
    scene = json.loads((ROOT / SCENE).read_text())
    index_path = 'evidence/browser/CcNev4b6-validation-index.json'
    index = json.loads((ROOT / index_path).read_text())
    entry = next(x for x in index['runtime']['files'] if x['archive'] == SCENE)
    assert digest(SCENE)['sha256'] == entry['sha256']
    faces = []
    for collision in scene['collisions']:
        if collision['kind'] != 'static' or not collision['flags'] & 2 or collision['flags'] & 0x20:
            continue
        for i, plane in enumerate(collision['planes']):
            if plane[1] < .7 or collision['types'][i] & 0x4000:
                continue
            vertices = [collision['positions'][v*3:v*3+3] for v in collision['indices'][i*3:i*3+3]]
            faces.append((collision, i, plane, vertices))

    def floors(x, z, maximum_y):
        found = {}
        for c, i, plane, vertices in faces:
            sides = [(b[0]-a[0])*(z-a[2])-(b[2]-a[2])*(x-a[0]) for a, b in zip(vertices, vertices[1:]+vertices[:1])]
            if not (all(v >= 0 for v in sides) or all(v <= 0 for v in sides)):
                continue
            y = -(plane[0]*x+plane[2]*z+plane[3])/plane[1]
            if y <= maximum_y:
                found[(c['sourceOffset'], round(y, 5))] = {'name': c['name'], 'owner': c['sourceOffset'], 'y': y,
                    'normalY': plane[1], 'damage': c['damage'], 'sourceFlags': c['flags'], 'surfaceType': c['types'][i]}
        return sorted(found.values(), key=lambda item: item['y'], reverse=True)

    points = [('spawn', 2563.36865234375, -3613.657958984375, 100),
              ('opening-stage', 2580, -3650, 100), ('first-small-pier', 2585, -3865, 100),
              ('second-dock', 2592, -4100, 100), ('dock-west-end', 2011, -4385, 100),
              ('west-small-pier', 1780, -4420, 100), ('patrol-dock', 1491, -4420, 100),
              ('bridge-pier-east', 931, -4420, 100), ('bridge-pier-mid', 717, -4424, 100),
              ('bridge-pier-west', 475, -4420, 100), ('bridge-pier-last', 236, -4413, 100),
              ('western-dock', -176, -4400, 100), ('west-dock-end', -330, -3865, 100),
              ('checkpoint-island', -1058, -3544, 100), ('exit-center', 6087, -544, 100)]
    samples = [{'name': name, 'xz': [x, z], 'maximumY': y, 'geometricHits': floors(x, z, y)} for name, x, z, y in points]
    assert all(next(row for row in samples if row['name'] == key)['geometricHits'] for key in ['spawn', 'opening-stage', 'first-small-pier', 'second-dock'])
    pushables = [o for o in scene['objectStates'] if o['kind'] == 'pushable']
    movers = [{**{k: v for k, v in m.items() if k != 'tracks'}, 'tracks': [{k: v for k, v in t.items() if k != 'groups'} for t in m['tracks']]} for m in scene['motionObjects']]
    enemies = [{**e, 'normalAuthored': bool(e['enabledWin'] and e['difficultyMask'] & 2)} for e in scene['enemies']]
    survey = {'scope': 'Frozen Cc authored data and 15 isolated static point queries only. No player/AI traversal, continuous support, body clearance, route timing or runtime evidence.',
              'source': digest(SCENE), 'index': digest(index_path), 'tool': digest('tools/prepare_level14_static.py'),
              'coordinates': 'Prepared world XYZ, Y up; raw particle text has native opposite Z. Authored camera record retains native coordinates.',
              'counts': {key: len(scene[key]) for key in ['collisions', 'proxies', 'zones', 'bonuses', 'motionObjects', 'objectStates', 'enemies']},
              'spawn': scene['spawn'], 'config': scene['config'], 'zones': scene['zones'], 'movers': movers, 'pushables': pushables,
              'bonuses': [{'index': i, **b} for i, b in enumerate(scene['bonuses'])], 'enemies': enemies,
              'damageProxies': [{k: p[k] for k in ['sourceOffset', 'name', 'model', 'position', 'scale', 'flags', 'damage']} for p in scene['proxies'] if p['damage']],
              'scripts': {key: scene['scripts'][key] for key in ['prog_ini', 'prog_run', 'bonus']},
              'staticPointQueries': samples,
              'pointQueryLimits': 'Normal source flags, static only, upward source planes with normalY>=.7, source noncolliding/no-floor flags excluded. Does not execute zone suppression, moving/proxy/pushable collision, native float rounding or the player solver. Large initial zone_trig1 hides part of later geometry.'}
    write('evidence/native/level14-static-survey-20261026.json', survey)

    # Diagram polygons are authored geometry, not edited game screenshots.
    picture = Image.new('RGB', (1700, 1400), '#10212d')
    draw = ImageDraw.Draw(picture)
    def xy(p):
        return (int(55+(p[0]+2100)*.151), int(70+(p[2]+5300)*.151))
    for c, i, plane, vertices in sorted(faces, key=lambda row: sum(p[1] for p in row[3])):
        y = sum(v[1] for v in vertices)/3
        color = '#36566a' if y < 20 else '#52794f' if y < 100 else '#8b8b51' if y < 200 else '#9c7654'
        if c['damage']: color = '#c34a4a'
        draw.polygon([xy(v) for v in vertices], fill=color)
    for o in pushables:
        draw.rectangle([xy(o['bounds']['min']), xy(o['bounds']['max'])], outline='#e673e1', width=2)
    for i, b in enumerate(scene['bonuses']):
        if not b['difficulty'] & 2: continue
        x, z = xy(b['position']);color = '#ffe58a' if b['type'] == 0 else '#56e0ff'
        draw.ellipse((x-2,z-2,x+2,z+2), fill=color)
        if b['type'] != 0: draw.text((x+4,z-7), f'B{i}', fill=color)
    for label, position in [('START',scene['spawn']['position']), ('EXIT',[6087,0,-544]), ('PLATE',[7,83,-1769])]:
        x,z=xy(position);draw.ellipse((x-5,z-5,x+5,z+5),outline='white',width=2);draw.text((x+7,z-7),label,fill='white')
    draw.text((30,20),'Level14: authored upward static surfaces + pickups (not traversed)',fill='white')
    draw.text((30,40),'Blue low / green 20..100 / yellow 100..200 / brown >200; magenta push boxes; coordinates X right, Z down',fill='white')
    draw.text((30,1365),'Initial zone suppression and dynamic hazards are not rendered. No continuous route or safe landing is implied.',fill='white')
    picture.save(OUT / 'level14-authored-overview.png')
    print(json.dumps({'survey': digest('evidence/native/level14-static-survey-20261026.json'), 'overview': digest('evidence/native/level14-authored-overview.png'),
                      'points': [{**p, 'geometricHits': p['geometricHits'][:1]} for p in samples]}))


if __name__ == '__main__':
    main()
