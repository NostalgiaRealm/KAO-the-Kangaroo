#!/usr/bin/env python3
"""Bounded original hero consumer phase gates, independent of movement math.

Executes 46a929 normalization then 46aeef..46b18f: original angel frame,
glove/pickup/input call order and checkpoint conditions. The three called
subsystems are observed leaves; input supplies the held checkpoint flag.
Also executes whole4264b0 with key-query leaves and45f731..45f9e3 floor
phase gate with a no-sea query. No complete-controller/native-pixel claim.
"""
import argparse, hashlib, json, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_EBP, UC_X86_REG_EBX, UC_X86_REG_ESI, UC_X86_REG_EDI, UC_X86_REG_FPSW, UC_X86_REG_FPTAG
from emulate_particle_scheduler import machine


def capture(binary, case):
    u, put, word, ret, call = machine(binary)
    u.reg_write(UC_X86_REG_FPSW, 0); u.reg_write(UC_X86_REG_FPTAG, 0xffff)
    trace = []; keys = []; sea = []
    for a, v in [(0x557d3c, case['tick']), (0x566b40, case['phase']),
                 (0x578d78, 1), (0x578d68, 10), (0x565ab0, 10),
                 (0x566a18, 0), (0x566b74, 1), (0x4daad0, 100),
                 (0x566198, 1), (0x566bb0, case.get('cooldown', 0)),
                 (0x635758, 0), (0x557d38, 0), (0x566bb4, 0),
                 (0x565c70, 0), (0x52486c, 0), (0x52482c, 0),
                 (0x524930, 0), (0x524934, 0), (0x55b068, 0)]:
        put(a, v)
    u.mem_write(0x56608c, struct.pack('<f', case.get('normalY', 1)))
    u.mem_write(0x55a888, case.get('scene', 'level.01').encode()+b'\0')

    def hook(uc, a, size, user):
        if a in [0x465cb0, 0x4678f0, 0x45d6f0, 0x46ba60]:
            trace.append({0x465cb0:'glove', 0x4678f0:'pickups', 0x45d6f0:'sample-input', 0x46ba60:'apply-input'}[a])
            if a == 0x45d6f0: put(0x566a18, int(case.get('checkpointHeld', True)))
            ret()
        elif a == 0x4a5600:
            keys.append(word(u.reg_read(UC_X86_REG_ESP)+4)); ret()
        elif a == 0x4a09f0:
            sea.append('query'); ret()
    u.hook_add(UC_HOOK_CODE, hook)
    u.reg_write(UC_X86_REG_ESP, 0x100ff000)
    u.reg_write(UC_X86_REG_EBX, 0); u.reg_write(UC_X86_REG_ESI, 1)
    u.emu_start(0x46a929, 0x46a93e, count=20)
    assert u.reg_read(UC_X86_REG_EIP) == 0x46a93e
    quarter = bool(u.reg_read(UC_X86_REG_EBP)); phase = word(0x566b40)
    end = 0x46b18f if quarter else 0x46b538
    u.emu_start(0x46aeef, end, count=10000)
    assert u.reg_read(UC_X86_REG_EIP) == end
    result = {'phase':phase, 'quarterStep':quarter, 'calls':trace,
              'checkpointRequest':word(0x557d38), 'nextCheckpointTick':word(0x566bb0),
              'angelFrame':word(0x578d68), 'speedupFrames':word(0x565ab0)}
    call(0x4264b0)
    result['cameraKeyQueries'] = keys
    # Isolate the exact phase==0 floor/sea branch: no-water resets fall count.
    put(0x578d84, 7); u.reg_write(UC_X86_REG_EDI, 0)
    u.reg_write(UC_X86_REG_ESP, 0x100ff000)
    u.emu_start(0x45f731, 0x45f9e3, count=10000)
    assert u.reg_read(UC_X86_REG_EIP) == 0x45f9e3
    result['floorSeaQueries'] = len(sea); result['fallCounter'] = word(0x578d84)
    return {**case, 'native':result}


def freeze(binary, count):
    u, put, word, ret, call = machine(binary)
    put(0x513c30, 0); put(0x51f444, count); put(0x51f448, 99)
    call(0x40c800, 0)
    return {'before':count, 'after':word(0x51f444), 'frozen':bool(word(0x51f448))}


if __name__ == '__main__':
    p = argparse.ArgumentParser(); p.add_argument('exe', type=Path); args = p.parse_args()
    binary = args.exe.read_bytes()
    cases = [{'name':f'world{tick}-phase{phase}', 'tick':tick, 'phase':phase}
             for tick in [0,125,126,127,128] for phase in range(6)]
    cases += [{'name':name, 'tick':125, 'phase':4, **values} for name, values in [
        ('checkpoint-cooldown-before', {'cooldown':126}), ('checkpoint-cooldown-equal', {'cooldown':125}),
        ('checkpoint-not-held', {'checkpointHeld':False}), ('boss-checkpoint-rejected', {'scene':'boss.05'}),
        ('slope-below', {'normalY':.799}), ('slope-equal', {'normalY':.8})]]
    result = {'binarySha256':hashlib.sha256(binary).hexdigest(), 'fpcw':'007f', 'scope':__doc__,
              'cases':[capture(binary, case) for case in cases],
              'enemyFreeze':[freeze(binary, count) for count in [0,1,2,999,1000]]}
    Path('evidence/native/player-phase-consumers-emulated.json').write_text(json.dumps(result,indent=2)+'\n')
    print(f'Captured {len(cases)} hero consumer cases and5 original enemy freeze branches')
