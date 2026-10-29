#!/usr/bin/env python3
"""Bounded original cached-bounds/sphere admission on the shipped Level8 bridge.

Two integer endpoint poses execute original4ac6e0/4a7cf0. Host floor/ceil
constructs their signed-short cache entries as specified by4ad250. Original
4aa890 selects that cache, and original425240/4253d0/425820 execute queries
against unchanged retained fractional vertices/planes. No instruction patched.
"""
import argparse
import hashlib
import json
import math
from pathlib import Path
import struct
from emulate_particle_scheduler import machine
from unicorn import UC_HOOK_CODE

SHA = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
def sha(p): return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def f32(x): return struct.unpack('<f', struct.pack('<f', x))[0]
def bits(x): return struct.unpack('<I', struct.pack('<f', x))[0]
def frombits(x): return struct.unpack('<f', struct.pack('<I', x))[0]


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--output', type=Path, required=True); args = ap.parse_args()
    if args.output.exists(): raise FileExistsError(args.output)
    original = Path('recovered-source/inputs/installed-kao.exe/kao.exe'); assert sha(original) == SHA
    planes_path = Path('evidence/native/proxy-collision-planes-original-20261026.json')
    poses_path = Path('evidence/native/proxy-pose-arithmetic-original-20261026.json')
    planes_report = json.loads(planes_path.read_text()); poses_report = json.loads(poses_path.read_text())
    case = planes_report['cases'][3]; source_case = poses_report['cases'][3]
    assert case['scene'] == 'level.08' and case['name'] == 'kladka_1' and case['frame'] == 0 and case['quarter'] == 1
    model_path = Path(case['modelPath']); assert sha(model_path) == poses_report['inputs'][str(model_path)]
    model_data = json.loads(model_path.read_text()); placement = case['placement']
    sine = Path('evidence/reference/native-sine-table.bin'); assert sha(sine) == poses_report['inputs'][str(sine)]
    u, put, word, ret, call = machine(original.read_bytes()); u.mem_map(0x20000000, 0x1000000); cursor = 0x20000000
    callbacks = []
    def hook(uc, address, size, unused):
        if address == 0x4ac6e0: callbacks.append(address)
    # Install before any translation of the pose function, so reused Unicorn
    # translated blocks retain the callback observation hook.
    u.hook_add(UC_HOOK_CODE, hook)
    def alloc(size):
        nonlocal cursor
        at = cursor; cursor += (size + 15) & ~15
        assert cursor < 0x21000000
        return at
    def floats(at, values): u.mem_write(at, struct.pack('<' + 'f' * len(values), *values))
    def readfloats(at, count): return list(struct.unpack('<' + 'f' * count, u.mem_read(at, count * 4)))
    owner, model = alloc(0x200), alloc(0x200)
    objects, motions = alloc(len(model_data['objects']) * 0x60), alloc(len(model_data['motions']) * 40)
    raw_keys = b''.join(struct.pack('<BB3H3f', *key) for motion in model_data['motions'] for row in motion['keys'] for key in row)
    keys = alloc(len(raw_keys)); u.mem_write(keys, raw_keys)
    count = len(case['nativeWorldVertices']); vertices = alloc((count + 1) * 16)
    faces = alloc(len(case['faceIndices']) * 32)
    for i, obj in enumerate(model_data['objects']):
        buf = alloc((sum(len(group) for group in obj['groups']) + 1) * 16)
        floats(buf, [v for group in obj['groups'] for point in group for v in [*point, 1]])
        put(objects + i * 0x60, obj['vertexCount']); put(objects + i * 0x60 + 0x2c, buf)
    prefix = 0
    for i, motion in enumerate(model_data['motions']):
        put(motions + i * 40, motion['frameCount']); put(motions + i * 40 + 36, prefix); prefix += motion['frameCount']
    put(model + 0x38, motions, len(model_data['objects']), objects, keys, 0)
    put(owner + 0x1c, 3, 0x4ac6e0); put(owner + 0x18c, model); put(owner + 0x38, vertices)
    put(owner + 0x44, count); put(owner + 0xf8, len(model_data['motions'])); put(owner + 0x34, placement['flags'] | 0x100000)
    put(owner + 0x144, 6); u.mem_write(owner + 0x148, struct.pack('<3H', *placement['rotationRaw']))
    floats(owner + 0x178, [placement['position'][0], placement['position'][1], -placement['position'][2]])
    floats(owner + 0x188, [placement['scale']]); u.mem_write(0x628c7c, sine.read_bytes())
    endpoint_rows = []
    for frame in [0, 1]:
        put(owner + 0x28, -1, -1, -1); put(owner + 0x100, frame, 0, 0, 0); put(0x557d3c, 0)
        call(0x4ac6e0, owner, 0); call(0x4a7cf0, owner)
        raw = readfloats(owner + 4, 6); short = [math.floor(v) if i < 3 else math.ceil(v) for i, v in enumerate(raw)]
        assert all(-32767 <= v <= 32767 for v in short)
        endpoint_rows.append({'frame': frame, 'rawBounds': raw, 'shortBounds': short,
                              'nativeVertices': [readfloats(vertices + i * 16, 3) for i in range(count)]})
    assert endpoint_rows[0]['nativeVertices'] == poses_report['cases'][2]['nativeWorldVertices']
    # The unneeded cache rows remain zero, and no query selects them.
    table = alloc(len(model_data['motions']) * 4); short_table = alloc(model_data['motions'][0]['frameCount'] * 12)
    put(table, short_table)
    for row in endpoint_rows: u.mem_write(short_table + row['frame'] * 12, struct.pack('<6h', *row['shortBounds']))
    put(owner + 0x24, table); put(owner + 0x100, 0, 0, 0, 0); put(0x557d3c, 1)
    call(0x4aa890, owner); cached_bounds = readfloats(owner + 4, 6)
    expected = [min(row['shortBounds'][a] for row in endpoint_rows) for a in range(3)] + [max(row['shortBounds'][a] for row in endpoint_rows) for a in range(3, 6)]
    assert cached_bounds == expected
    # Install retained exact current pose and planes, with matching source cache.
    for i, point in enumerate(case['nativeWorldVertices']): floats(vertices + i * 16, [*point, 1])
    for i, (indices, plane, kind) in enumerate(zip(case['faceIndices'], case['nativePlanes'], case['faceTypes'])):
        u.mem_write(faces + i * 32, struct.pack('<4f4H2I', *plane, indices[0], indices[2], indices[1], 0, kind, 0))
    put(owner + 0x4c, faces); put(owner + 0x58, len(case['faceIndices'])); put(owner + 0x1bc, 1); put(owner + 0x28, 0, 0, 1)
    for at in [0x635738, 0x635740, 0x635748]: put(at, 0)
    put(0x635750, 1); put(0x635754, owner)
    query, result = alloc(16), alloc(0x10000)
    instant = [min(p[a] for p in case['nativeWorldVertices']) for a in range(3)] + [max(p[a] for p in case['nativeWorldVertices']) for a in range(3)]
    corners = [case['nativeWorldVertices'][index] for index in case['faceIndices'][11]]
    center = [f32(sum(p[a] for p in corners) / 3) for a in range(3)]; center[1] = f32(instant[4] + 16)
    observations = []
    pose_bytes = bytes(u.mem_read(vertices, count * 16)); plane_bytes = bytes(u.mem_read(faces, len(case['faceIndices']) * 32))
    for label, y in [('inside-1', f32(center[1] - 1)), ('inside-ulp', frombits(bits(center[1]) + 1)), ('tangent', center[1]), ('outside-ulp', frombits(bits(center[1]) - 1)), ('outside-1', f32(center[1] + 1))]:
        point = [center[0], y, center[2]]; row = {'name': label, 'nativePosition': point, 'radius': 16, 'results': {}}
        floats(query, point)
        for mode, box in [('nativeCached', cached_bounds), ('instantaneousOnlyCounterfactual', instant)]:
            floats(owner + 4, box); callbacks.clear()
            contacts = call(0x425240, result, 100, query, bits(16), 1)
            assert contacts <= len(case['faceIndices'])
            row['results'][mode] = {'contactCount': contacts, 'faces': [(word(result + i * 36 + 16) - faces) // 32 for i in range(contacts)], 'originalPoseCallbackCount': len(callbacks)}
            assert bytes(u.mem_read(vertices, count * 16)) == pose_bytes
            assert bytes(u.mem_read(faces, len(case['faceIndices']) * 32)) == plane_bytes
        observations.append(row)
    paths = {original, planes_path, poses_path, model_path, sine, Path(__file__), Path('tools/native/emulate_particle_scheduler.py'), Path('src/proxy-collision.js'), Path('src/game/collision.js'), Path('src/game/native-camera-collision.js')}
    export = Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')
    for address in ['004ad250','004a7cf0','004aa890','004aab00','004ac6e0','004485b0','00425240','004253d0','00425820','00444e90']:
        for folder, ext in [('functions', 'c'), ('assembly', 'asm')]: paths.add(export / folder / f'{address}.{ext}')
    report = {'schema': 1, 'scope': __doc__, 'originalSha256': SHA, 'fpcw': '007f', 'sourceCase': {'report': str(planes_path), 'case': 3},
              'scene': case['scene'], 'name': case['name'], 'frame': 0, 'quarter': 1, 'radius': 16,
              'endpointPoses': endpoint_rows, 'cachedBounds': cached_bounds, 'instantaneousBounds': instant,
              'cacheRounding': 'Host floor/ceil, directly specified by original4ad250; original CRT rounding calls not executed.',
              'queries': observations, 'geometryAndPlanesUnchangedByQueries': True,
              'inputs': {str(path): sha(path) for path in sorted(paths)},
              'limitations': ['One supplied bridge and two required integer endpoint frames; not all motions/scenes.', 'Five controlled sphere centers are not observed player positions.', 'Original query executes against a complete retained current pose/plane cache; full loader and gameplay scheduling are not executed.', 'No browser, Wine, campaign, projection or visibility result.', 'Instantaneous-only query is a deliberate owner-bound counterfactual, not an assertion that original code sets those bounds.']}
    args.output.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps({'output': str(args.output), 'sha256': sha(args.output), 'queries': observations}, indent=2))


if __name__ == '__main__': main()
