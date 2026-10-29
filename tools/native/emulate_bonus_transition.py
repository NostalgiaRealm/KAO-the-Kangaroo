#!/usr/bin/env python3
"""Execute the original vBonus transition guard/copy/timer, not its renderer.

Only the leave-animation/mask side effects at 402810 and 403099 are captured. The guard
41b7a0 runs unchanged. Every authored target is tried with/without an existing
transition, a parent bonus archive, and the optional mask effect.
"""
import argparse, hashlib, json
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine


def capture(binary, target, pending, archive, mask_enabled):
    u, put, word, ret, call = machine(binary)
    events = []
    pointer = 0x30001000
    u.mem_write(pointer, target.encode('ascii') + b'\0')
    u.mem_write(0x557d08, b'previous\0')
    put(0x557d38, pending)
    put(0x523664, 0x30002000 if archive else 0)
    put(0x5581b0, 999)
    put(0x55a0c8, mask_enabled)

    def hook(uc, address, size, data):
        sp = u.reg_read(UC_X86_REG_ESP)
        if address == 0x402810:
            events.append({'call': '402810', 'args': [word(sp + 4)]})
            ret()
        elif address == 0x403099:
            events.append({'call': '403099', 'args': [word(sp + 4), word(sp + 8)]})
            ret()

    u.hook_add(UC_HOOK_CODE, hook)
    call(0x44cf00, pointer)
    return {'target': target, 'pending': pending, 'bonusArchive': bool(archive), 'maskEnabled': bool(mask_enabled),
            'native': {'state': word(0x557d38), 'remainingTicks': word(0x5581b0),
                       'target': bytes(u.mem_read(0x557d08, 48)).split(b'\0')[0].decode('ascii'), 'events': events}}


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('exe', type=Path)
    args = parser.parse_args()
    binary = args.exe.read_bytes()
    metadata = json.loads(Path('public/assets/progression.json').read_text())
    targets = sorted({target for level in metadata['levels'] for target in level.get('bonusScenes', [])})
    cases = [capture(binary, target, pending, archive, mask_enabled)
             for target in targets for pending in [0, 5] for archive in [False, True] for mask_enabled in [False, True]]
    result = {'binarySha256': hashlib.sha256(binary).hexdigest(), 'function': '0044cf00',
              'scope': 'Original transition and bonus-archive guards, target copy, state12 and125-tick fade. Leave-animation/mask side effects captured; no scene load, route, physics or bonus completion is executed.',
              'cases': cases}
    Path('evidence/native/bonus-transition-emulated.json').write_text(json.dumps(result, indent=2) + '\n')
    print(f'Captured {len(cases)} original transition cases across {len(targets)} authored bonus targets')
