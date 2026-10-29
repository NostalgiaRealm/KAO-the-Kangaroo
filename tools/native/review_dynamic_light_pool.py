#!/usr/bin/env python3
"""Bounded original light-pool lifecycle and resulting vertex-color evidence."""
import argparse, hashlib, json, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

EXPECTED = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
POOL, COUNT = 0x63d4b0, 0x6357ac

def fixture(binary):
    u, put, word, ret, call = machine(binary)
    heap = 0x20000000; u.mem_map(heap, 0x100000)
    owner, vertices, baked, colors, point = [heap + n for n in [0, 1024, 2048, 4096, 8192]]
    def floats(at, values): u.mem_write(at, struct.pack('<' + 'f' * len(values), *values))
    def floatword(value): return struct.unpack('<I', struct.pack('<f', value))[0]
    # One controlled world vertex, with original restore/selection/lighting code.
    for at in [0x635738, 0x635740, 0x635748, 0x635750, 0x635760, 0x635768, 0x635770, COUNT]: put(at, 0)
    u.mem_write(POOL, bytes(128 * 160)); put(0x4dfa44, 1)
    put(0x635738, 1); put(0x63573c, owner)
    floats(owner + 4, [-1000, -1000, -1000, 1000, 1000, 1000])
    put(owner + 0x34, 0); put(owner + 0x5c, 1); put(owner + 0x38, vertices)
    put(owner + 0x44, 1); put(owner + 0x118, baked); put(owner + 0x11c, colors)
    floats(vertices, [0, 0, 0, 0]); u.mem_write(baked, bytes([60, 40, 20, 255]))
    admitted = []; camera_visible = True
    def hook(uc, address, size, data):
        sp = u.reg_read(UC_X86_REG_ESP)
        if address == 0x4a5800: ret(int(camera_visible))
        elif address == 0x499a60:
            at = word(sp + 4)
            admitted.append({'slot': (at - POOL) // 160, 'allocated': word(at + 0x9c), 'enabled': word(at + 0x34)})
    u.hook_add(UC_HOOK_CODE, hook)
    def slot(i):
        at = POOL + i * 160
        return {'slot': i, 'allocated': word(at + 0x9c), 'enabled': word(at + 0x34),
                'position': list(struct.unpack('<3f', u.mem_read(at + 4, 12))),
                'color_BGR': list(struct.unpack('<3f', u.mem_read(at + 0x10, 12))),
                'radius': struct.unpack('<f', u.mem_read(at + 0x28, 4))[0]}
    def render(label):
        admitted.clear(); call(0x499720)
        return {'label': label, 'high_water': word(COUNT), 'slots': [slot(i) for i in range(2)],
                'admitted': admitted.copy(), 'vertex_RGB': list(reversed(u.mem_read(colors, 3)))}
    a, b = call(0x499e10), call(0x499e10)
    assert [a, b] == [0, 1]
    for i, xyz, radius, color in [(a, [0, 0, 0], 100, [100, 0, 0]), (b, [10000, 0, 0], 1, [0, 100, 0])]:
        floats(point, xyz); call(0x499f90, i, point); call(0x499f60, i, floatword(radius)); call(0x499f20, i, *map(floatword, color))
    rows = [render('two allocated lights')]
    call(0x499eb0, a); rows.append(render('release nonlast slot0'))
    call(0x499eb0, b); rows.append(render('release last slot1 leaves high_water1'))
    camera_visible = False; rows.append(render('same freed slot rejected by controlled camera'))
    camera_visible = True; call(0x499ef0, a, 0); rows.append(render('explicitly disable freed slot0'))
    reused = call(0x499e10); rows.append(render('reuse slot0 resets RGB and enable but retains radius/position'))
    call(0x499eb0, reused); rows.append(render('release current last slot0'))
    assert rows[1]['vertex_RGB'] == [120, 40, 60] and rows[1]['admitted'][0]['allocated'] == 0
    assert rows[2]['vertex_RGB'] == [120, 40, 60] and rows[2]['high_water'] == 1
    assert rows[3]['vertex_RGB'] == rows[4]['vertex_RGB'] == rows[6]['vertex_RGB'] == [20, 40, 60]
    assert reused == 0 and rows[5]['slots'][0]['radius'] == 100 and rows[5]['vertex_RGB'] == [255, 255, 255]
    return rows

def capacity(binary):
    u, put, word, ret, call = machine(binary); put(COUNT, 0); u.mem_write(POOL, bytes(128 * 160))
    ids = [call(0x499e10) for _ in range(129)]
    assert ids == list(range(128)) + [0xffffffff]
    call(0x499eb0, 17); reused = call(0x499e10)
    assert reused == 17 and word(COUNT) == 128
    return {'initial_ids': ids, 'freed': 17, 'reused': reused, 'high_water': word(COUNT)}

def actor(binary):
    u, put, word, ret, call = machine(binary); u.mem_map(0x20000000, 0x100000); cursor = 0x20000000
    put(COUNT, 0); u.mem_write(POOL, bytes(128 * 160)); put(0x53eb78, 0)
    def hook(uc, address, size, data):
        nonlocal cursor
        if address == 0x49a380:
            result = cursor; cursor += max(16, (word(u.reg_read(UC_X86_REG_ESP) + 4) + 15) & ~15); ret(result)
        elif address in [0x45abb0, 0x45b020, 0x49a740, 0x45b050]: ret()
    u.hook_add(UC_HOOK_CODE, hook)
    ids = [call(0x43bac0, 0, 0, enabled, 0xffffffff, 0, 0, 0) for enabled in [0, 1, 1]]
    handles = [word(0x52b420 + i * 400) for i in ids]
    before = word(COUNT); call(0x43b820)
    assert handles == [0xffffffff, 0, 1] and before == 2 and word(COUNT) == 1
    return {'character_ids': ids, 'light_requested': [False, True, True], 'light_handles': handles,
            'high_water_before_cleanup': before, 'high_water_after_ascending_character_cleanup': word(COUNT),
            'allocation_flags_after': [word(POOL + i * 160 + 0x9c) for i in range(2)],
            'enable_flags_after': [word(POOL + i * 160 + 0x34) for i in range(2)],
            'controlled_boundaries': ['heap allocation/free', 'character animation initialization/ranges/release']}

if __name__ == '__main__':
    parser = argparse.ArgumentParser(); parser.add_argument('exe', type=Path); parser.add_argument('--out', type=Path, required=True); args = parser.parse_args()
    binary = args.exe.read_bytes(); sha = hashlib.sha256(binary).hexdigest(); assert sha == EXPECTED
    result = {'binary_sha256': sha, 'fpcw': '007f', 'scope': 'Original allocator/release/setters/render-loop/vertex lighting and actor light ownership execute unchanged. One controlled world vertex. Camera sphere admission return is supplied; no gameplay/browser/native-runtime claim.',
              'pool_render_lifecycle': fixture(binary), 'capacity': capacity(binary), 'actor_ownership': actor(binary)}
    with args.out.open('x') as stream: json.dump(result, stream, indent=2); stream.write('\n')
    print(json.dumps({'output': str(args.out), 'render_cases': len(result['pool_render_lifecycle']), 'source_defect_reproduced': True}))
