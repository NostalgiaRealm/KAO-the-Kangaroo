#!/usr/bin/env python3
"""Bounded original triangle/quad floor queries on unmodified static map bytes.

Select six admitted triangle faces and six quad faces in each of Level1/8.
These are controlled per-face positions, not observed player contacts.
"""
import argparse
import hashlib
import json
from pathlib import Path
import struct

from emulate_particle_scheduler import machine

EXPECTED = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def f32(value):
    return struct.unpack('<f', struct.pack('<f', value))[0]


def bits(value):
    return struct.unpack('<I', struct.pack('<f', value))[0]


def adjacent(value, upward):
    if value == 0:
        return struct.unpack('<f', struct.pack('<I', 1 if upward else 0x80000001))[0]
    integer = bits(value) + (1 if (value > 0) == upward else -1)
    return struct.unpack('<f', struct.pack('<I', integer))[0]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    if args.output.exists():
        raise FileExistsError(args.output)
    exe = Path('recovered-source/inputs/installed-kao.exe/kao.exe')
    assert sha(exe) == EXPECTED
    paths = {exe, Path(__file__), Path('tools/native/emulate_particle_scheduler.py'), Path('tools/kao_formats.py')}
    native = Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')
    for address in ['00444990', '00444b50', '00444e90']:
        paths.add(native / 'functions' / (address + '.c'))
        paths.add(native / 'assembly' / (address + '.asm'))
    u, put, word, ret, call = machine(exe.read_bytes())
    vertices, face, query, result = 0x20000000, 0x20080000, 0x20081000, 0x20082000
    u.mem_map(vertices, 0x100000)
    put(0x54dd68, query)
    put(0x54dd70, result)
    cases = []
    for scene_id in ['level.01', 'level.08']:
        scene_path = Path('public/assets/scenes') / (scene_id + '.json')
        map_path = Path('extracted/world') / scene_id / 'map-win.bin'
        paths.update([scene_path, map_path])
        scene = json.loads(scene_path.read_text())
        data = map_path.read_bytes()
        selected = {3: 0, 4: 0}
        for part_index, part in enumerate(scene['collisions']):
            if part['kind'] != 'static':
                continue
            offset = part['sourceOffset']
            flags, damage, count, n1, n2 = struct.unpack_from('<5I', data, offset)
            assert flags == part['flags']
            vertex_offset = offset + 88
            raw_vertices = [list(struct.unpack_from('<3f', data, vertex_offset + i*16)) for i in range(count)]
            prepared = [[x,y,-z] for x,y,z in raw_vertices]
            assert [v for row in prepared for v in row] == part['positions']
            face_offset = vertex_offset + count*16
            for face_index in range(n1+n2):
                raw_face = data[face_offset+face_index*32:face_offset+(face_index+1)*32]
                px,py,pz,d,a,b,c,e,face_type,_ = struct.unpack('<4f4H2I', raw_face)
                corners_count = 4 if face_type & 0x40 else 3
                if selected[corners_count] >= 6 or face_type & 0x4000:
                    continue
                if not (py > f32(.05) or (face_type & 0x80 and py < -f32(.05))):
                    continue
                indices = [a,b,c,e][:corners_count]
                assert list(reversed(indices)) == part['polygons'][face_index]
                triangle_index = part['faceIndices'].index(face_index)
                assert [px,py,-pz,d] == part['planes'][triangle_index]
                corners = [raw_vertices[i] for i in indices]
                u.mem_write(vertices, data[vertex_offset:vertex_offset+count*16])
                u.mem_write(face, raw_face)
                entry = 0x444b50 if corners_count == 4 else 0x444990
                points = [('centroid', [f32(sum(v[axis] for v in corners)/corners_count) for axis in range(3)])]
                points += [('edge'+str(i), [f32((corners[i][axis]+corners[(i+1)%corners_count][axis])/2) for axis in range(3)]) for i in range(corners_count)]
                points += [('vertex'+str(i), corner) for i,corner in enumerate(corners)]
                points += [('outside', [f32(2*corners[0][axis]-corners[1][axis]) for axis in range(3)])]
                if corners_count == 4:
                    points += [('display-diagonal', [f32((corners[0][axis]+corners[2][axis])/2) for axis in range(3)])]
                rows = []
                def run(label, position, maximum):
                    u.mem_write(query, struct.pack('<3f', *position))
                    put(0x54dd6c, bits(-1e30)); put(0x54dd64, bits(maximum))
                    u.mem_write(result, bytes(28))
                    accepted = call(entry, face, face, 0x12345678, vertices, int(py < 0), 0x56781234)
                    assert accepted in [0,1]
                    height = struct.unpack('<f', u.mem_read(0x54dd6c,4))[0] if accepted else None
                    row = {'point': label, 'nativePosition': position, 'maximumY': maximum, 'accepted': bool(accepted),
                           'height': height, 'heightBits': word(0x54dd6c) if accepted else None}
                    rows.append(row)
                    return row
                for label, position in points:
                    run(label, position, f32(1e30))
                center = rows[0]
                if center['accepted']:
                    for label, maximum in [('maximum-equal', center['height']),('maximum-below', adjacent(center['height'],False)),('maximum-above',adjacent(center['height'],True))]:
                        run(label, center['nativePosition'], maximum)
                cases.append({'scene':scene_id,'partIndex':part_index,'sourceOffset':offset,'name':part['name'],
                              'face':face_index,'kind':'quad' if corners_count==4 else 'triangle','entry':f'{entry:08x}',
                              'rawFaceOffset':face_offset+face_index*32,'rawFaceHex':raw_face.hex(),'nativeCorners':corners,
                              'nativePlane':[px,py,pz,d],'type':face_type,'queries':rows})
                selected[corners_count] += 1
            if selected == {3:6,4:6}:
                break
        assert selected == {3:6,4:6}
    report = {'schema':1,'scope':__doc__,'originalSha256':EXPECTED,'fpcw':'007f','cases':cases,
              'caseCount':len(cases),'queryCount':sum(len(c['queries']) for c in cases),
              'inputs':{str(p):sha(p) for p in sorted(paths)},
              'limitations':['Unmodified original face and vertex bytes are copied from the supplied map; no original code is patched.',
                             'Only per-face444990/444b50 executes; owner masks, spatial admission and competing-face ranking are outside scope.',
                             'Source map/plane correspondence is checked for selected owners/faces; not an all-scene audit.',
                             'Centroid/edge/vertex/diagonal/outside/maximum boundaries are controlled positions, not live contacts.']}
    with args.output.open('x') as handle:
        json.dump(report,handle,indent=2); handle.write('\n')
    print(json.dumps({'output':str(args.output),'faces':len(cases),'queries':report['queryCount'],'sha256':sha(args.output)}))


if __name__ == '__main__':
    main()
