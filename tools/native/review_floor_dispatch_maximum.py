#!/usr/bin/env python3
"""Original floor dispatcher over every Level1 static owner, four controlled Y values.

This isolates caller maximum setup, not per-face arithmetic or live gameplay.
Other owner categories are explicitly empty; native initialization builds masks.
"""
import argparse
import hashlib
import json
from pathlib import Path
import struct

from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EIP, UC_X86_REG_ESP, UC_X86_REG_FPCW
from emulate_particle_scheduler import machine

EXPECTED = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'

def sha(path): return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def f32(value): return struct.unpack('<f', struct.pack('<f', value))[0]
def bits(value): return struct.unpack('<I', struct.pack('<f', value))[0]
def adjacent(value, upward):
    integer = bits(value) + (1 if (value > 0) == upward else -1)
    return struct.unpack('<f', struct.pack('<I', integer))[0]

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    if args.output.exists(): raise FileExistsError(args.output)
    exe = Path('recovered-source/inputs/installed-kao.exe/kao.exe')
    assert sha(exe) == EXPECTED
    scene_path = Path('public/assets/scenes/level.01.json')
    map_path = Path('extracted/world/level.01/map-win.bin')
    prior_path = Path('evidence/native/map-floor-queries-original-20261026.json')
    scene = json.loads(scene_path.read_text()); raw = map_path.read_bytes()
    parts = [part for part in scene['collisions'] if part['kind'] == 'static']
    case = next(c for c in json.loads(prior_path.read_text())['cases']
                if c['scene'] == 'level.01' and c['sourceOffset'] == 4850 and c['face'] == 10)
    center = next(q for q in case['queries'] if q['point'] == 'centroid')
    assert len(parts) == 137 and center['accepted']
    u, put, word, _, _ = machine(exe.read_bytes())
    base = 0x33000000; u.mem_map(base, 0x1000000)
    cursor = base + len(parts) * 0x200
    query, result, finish, stack = 0x30002000, 0x30003000, 0x30000000, 0x100ff000

    def run(address, *arguments):
        put(stack, finish, *arguments); u.reg_write(UC_X86_REG_ESP, stack)
        u.emu_start(address, finish, timeout=10000000, count=5000000)
        if u.reg_read(UC_X86_REG_EIP) != finish:
            raise RuntimeError(f'Original {address:08x} did not return within bounded instruction/time budget')
        assert u.reg_read(UC_X86_REG_FPCW) == 0x007f
        return u.reg_read(UC_X86_REG_EAX)

    # Native444d60 category order: static, moving, pushable, proxy.
    put(0x635738, len(parts)); put(0x63573c, base)
    for address in [0x635740, 0x635744, 0x635748, 0x63574c, 0x635750, 0x635754]: put(address, 0)
    put(0x635794, base); put(0x635798, len(parts)); put(0x4d2d48, 2)
    owners, face_ids, regions = [], {}, []
    for index, part in enumerate(parts):
        owner = base + index * 0x200; offset = part['sourceOffset']
        flags, damage, vertex_count, count1, count2 = struct.unpack_from('<5I', raw, offset)
        vertex_offset = offset + 88; face_offset = vertex_offset + vertex_count * 16
        assert flags == part['flags'] and damage == part['damage']
        assert count1 + count2 == len(part['polygons'])
        source_vertices = raw[vertex_offset:face_offset]
        assert [v for i in range(vertex_count)
                for v in (lambda p: [p[0], p[1], -p[2]])(struct.unpack_from('<3f', source_vertices, i*16))] == part['positions']
        vertex_address = cursor; u.mem_write(cursor, source_vertices); cursor += len(source_vertices)
        face_address = cursor
        for face_index in range(count1 + count2):
            face = bytearray(raw[face_offset+face_index*32:face_offset+(face_index+1)*32])
            px, py, pz, d, a, b, c, e, face_type, _ = struct.unpack('<4f4H2I', face)
            ids = [a,b,c,e][:4 if face_type & 0x40 else 3]
            assert list(reversed(ids)) == part['polygons'][face_index]
            triangle_index = part['faceIndices'].index(face_index)
            assert [px,py,-pz,d] == part['planes'][triangle_index]
            # Exact loader455a60 mutations; geometry and planes remain original.
            struct.pack_into('<H', face, 0x18, face_type & 0xbfff)
            struct.pack_into('<H', face, 0x1a, 0xffff)
            u.mem_write(cursor, bytes(face)); face_ids[cursor] = {'owner':offset,'face':face_index}; cursor += 32
        put(owner+0x1c, 0); put(owner+0x20, 0x4acd50) # Authentic source static callback, original RET.
        put(owner+0x34, flags); put(owner+0x38, vertex_address); put(owner+0x44, vertex_count)
        put(owner+0x4c, face_address); put(owner+0x50, count1); put(owner+0x54, count2); put(owner+0x58, count1+count2)
        put(owner+0x80, damage)
        regions.extend([(vertex_address,len(source_vertices)),(face_address,(count1+count2)*32)])
        owners.append({'address':owner,'sourceOffset':offset,'vertexOffset':vertex_offset,'faceOffset':face_offset,
                       'vertexCount':vertex_count,'faceCount':count1+count2,'sourceFlags':flags})
    # Install before initialization translates the shared original callback.
    observation = None
    def callback_observer(uc, address, size, user):
        if observation is not None:
            owner = word(uc.reg_read(UC_X86_REG_ESP)+4)
            observation['callbackOwners'].append(owners[(owner-base)//0x200]['sourceOffset'])
    u.hook_add(UC_HOOK_CODE, callback_observer, begin=0x4acd50, end=0x4acd50)
    # Both original initialization routines execute without replacing calls.
    run(0x4a8310); run(0x4a7e80)
    for owner, part in zip(owners, parts):
        address = owner['address']; b = list(struct.unpack('<6f',u.mem_read(address+4,24)))
        owner.update(runtimeFlags=word(address), noGrid=word(address+0x1bc), nativeBounds=b)
        owner['preparedBoundsEqual'] = {'min':[b[0],b[1],-b[5]],'max':[b[3],b[4],-b[2]]} == part['bounds']
        assert owner['noGrid'] == 0
    def geometry_digest():
        digest = hashlib.sha256()
        for address, size in regions: digest.update(u.mem_read(address,size))
        return digest.hexdigest()
    initialized_geometry = geometry_digest()
    base_y = f32(center['height']-50)
    values = [('below-two-ulps',adjacent(adjacent(base_y,False),False)),('candidate-below-one-ulp',adjacent(base_y,False)),
              ('base',base_y),('above-one-ulp',adjacent(base_y,True))]
    cases = []
    for label, y in values:
        position = [center['nativePosition'][0],y,center['nativePosition'][2]]
        u.mem_write(query, struct.pack('<3f',*position)); u.mem_write(result,bytes(28))
        observation = {'callbackOwners':[]}; accepted = run(0x444d60,query,result,9,bits(50))
        assert accepted in [0,1]
        selected = face_ids.get(word(result+0x10)) if accepted else None
        assert not accepted or selected is not None
        cases.append({'name':label,'nativePosition':position,'above':50,'objectMask':9,
                      'portDoubleMaximum':y+50,'nativeMaximum':struct.unpack('<f',u.mem_read(0x54dd64,4))[0],
                      'accepted':bool(accepted),'height':struct.unpack('<f',u.mem_read(query+4,4))[0] if accepted else None,
                      'heightBits':word(query+4) if accepted else None,'selected':selected,
                      'category':word(result+0x14) if accepted else None,'callbackOwners':observation['callbackOwners']})
        assert geometry_digest() == initialized_geometry
    paths = [exe,scene_path,map_path,prior_path,Path(__file__),Path('tools/native/emulate_particle_scheduler.py')]
    export = Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')
    for address in ['00444d60','00444e90','00444990','00444b50','004a8310','004a7e80','004a7cf0','004a7c70','004a7a50','004acd50','004ad5c0','00455a60']:
        for directory, extension in [('functions','c'),('assembly','asm')]: paths.append(export/directory/(address+'.'+extension))
    report = {'schema':1,'scope':__doc__,'fpcw':'007f','originalSha256':EXPECTED,
              'scene':'level.01','sourceCase':{'report':str(prior_path),'sourceOffset':4850,'face':10},
              'categoryCounts':{'static':len(owners),'moving':0,'pushable':0,'proxy':0},'owners':owners,'cases':cases,
              'initializedGeometrySha256':initialized_geometry,'geometryUnchangedDuringQueries':True,
              'inputs':{str(path):sha(path) for path in paths},
              'limitations':['Controlled static-world query, not complete original scene or live player/campaign evidence.',
                             'All137 static owners and their original source order/faces are retained. Moving/pushable/proxy lists are explicitly empty.',
                             'Difficulty2 reset flags are initialized by original4a8310; level scripts and zone suppression are not run.',
                             'Host reconstructs loader-owned structs/pointers and exact455a60 face flag mutations; original4a7e80 computes all owner bounds and spatial masks.',
                             'Original44d60/44e90 and their original face kernels execute with authentic4acd50 callbacks; no instructions, callback results or face eligibility are replaced.',
                             'Four float32 Y inputs are controlled neighbors of a retained supplied-face centroid; no invented geometry.']}
    with args.output.open('x') as handle: json.dump(report,handle,indent=2); handle.write('\n')
    print(json.dumps({'output':str(args.output),'sha256':sha(args.output),'owners':len(owners),'faces':sum(o['faceCount']for o in owners),'cases':cases},indent=2))

if __name__ == '__main__': main()
