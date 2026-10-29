#!/usr/bin/env python3
"""Execute original444990 triangle floor queries on retained PD017 geometry.

Controlled per-face queries; no owner broadphase, callback scheduling, map
quadrilaterals, live player contact or campaign traversal is exercised.
"""
import argparse
import hashlib
import json
from pathlib import Path
import struct

from emulate_particle_scheduler import machine


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def f32(value):
    return struct.unpack('<f', struct.pack('<f', value))[0]


def bits(value):
    return struct.unpack('<I', struct.pack('<f', value))[0]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    if args.output.exists():
        raise FileExistsError(args.output)
    source = Path('evidence/native/proxy-collision-planes-original-20261026.json')
    original = json.loads(source.read_text())
    exe = Path('recovered-source/inputs/installed-kao.exe/kao.exe')
    assert sha(exe) == original['originalSha256']
    native = Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')
    paths = [source, exe, Path(__file__), Path('tools/native/emulate_particle_scheduler.py')]
    paths += [native / kind / (address + extension)
              for address in ['00444990', '00444e90']
              for kind, extension in [('functions', '.c'), ('assembly', '.asm')]]
    u, put, word, ret, call = machine(exe.read_bytes())
    vertices, face, query, result = 0x20000000, 0x20010000, 0x20011000, 0x20012000
    u.mem_map(vertices, 0x100000)
    put(0x54dd68, query)
    put(0x54dd70, result)
    cases = []
    for case_index, case in enumerate(original['cases']):
        for index, vertex in enumerate(case['nativeWorldVertices']):
            u.mem_write(vertices + index * 16, struct.pack('<4f', *vertex, 1))
        rows = []
        for face_index, (indices, plane, face_type) in enumerate(zip(case['faceIndices'], case['nativePlanes'], case['faceTypes'])):
            # Caller00444e90 admits upward faces or source two-sided downward
            # faces, then selects index reversal by normalY. No gate is patched.
            if face_type & 0x4000 or not (plane[1] > f32(1e-5) or (face_type & 0x80 and plane[1] < -f32(1e-5))):
                continue
            corners = [case['nativeWorldVertices'][index] for index in indices]
            u.mem_write(face, struct.pack('<4f3H', *plane, indices[0], indices[2], indices[1]))
            points = [('centroid', [f32(sum(v[axis] for v in corners) / 3) for axis in range(3)])]
            points += [('edge' + str(i), [f32((corners[i][axis] + corners[(i+1) % 3][axis]) / 2) for axis in range(3)]) for i in range(3)]
            points += [('vertex' + str(i), corner) for i, corner in enumerate(corners)]
            points += [('outside', [f32(2*corners[0][axis] - corners[1][axis]) for axis in range(3)])]
            for label, point in points:
                u.mem_write(query, struct.pack('<3f', *point))
                put(0x54dd6c, bits(-1e30))
                put(0x54dd64, bits(1e30))
                u.mem_write(result, bytes(28))
                accepted = call(0x444990, face, face, 0x12345678, vertices, int(plane[1] < 0), 0x56781234)
                assert accepted in [0, 1]
                height = struct.unpack('<f', u.mem_read(0x54dd6c, 4))[0] if accepted else None
                rows.append({'face': face_index, 'point': label, 'nativePosition': point,
                             'maximumY': f32(1e30), 'accepted': bool(accepted), 'height': height,
                             'heightBits': word(0x54dd6c) if accepted else None})
        cases.append({'inputCase': case_index, 'scene': case['scene'], 'name': case['name'],
                      'controlledInput': case.get('controlledInput'), 'queries': rows})
    report = {'schema': 1, 'scope': __doc__, 'originalSha256': sha(exe), 'fpcw': '007f',
              'caseCount': len(cases), 'queryCount': sum(len(c['queries']) for c in cases),
              'acceptedCount': sum(q['accepted'] for c in cases for q in c['queries']),
              'cases': cases, 'inputs': {str(path): sha(path) for path in paths},
              'limitations': ['Retained original planes and vertices; no pose or plane kernel rerun.',
                              'Controlled per-face centroid/edge/vertex/outside queries are not observed player positions.',
                              'Caller normal/type eligibility is source-reviewed; owner broadphase and floor ranking are not executed.',
                              'No map quad, vehicle, live gameplay, rendering or campaign claim.']}
    with args.output.open('x') as handle:
        json.dump(report, handle, indent=2)
        handle.write('\n')
    print(json.dumps({'output': str(args.output), 'queries': report['queryCount'], 'accepted': report['acceptedCount'], 'sha256': sha(args.output)}))


if __name__ == '__main__':
    main()
