#!/usr/bin/env python3
"""Bounded original40b420 contact-before-shrink timing with Level09 ESKIMOS.

Runs the real407b50 bounds query,466840 rotation and463690 damage gates.
Only movement, world-floor, model/particle presentation and HUD leaves are
controlled. This is not a route, full enemy AI replay or actual glove flight.
"""
import argparse, hashlib, json, math, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_EAX
from emulate_particle_scheduler import machine

ROOT = Path(__file__).resolve().parents[2]
ACTOR = 0x513c40
MODEL = ROOT / 'public/assets/models/charact/eskimos/output.bin.json'
SCENE = ROOT / 'public/assets/scenes/level.09.json'
DEFINITION = ROOT / 'public/assets/text/charact/eskimos/enemy.def'
SINE = ROOT / 'evidence/reference/native-sine-table.bin'
SLOTS = [1, 0, 2, 2, -1, -1, -1, -1]
SPEEDS = [2, 3, 0, 0, 0, 0, 2, 0]

def f(value):
    return struct.unpack('<f', struct.pack('<f', value))[0]

def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

class Kernel:
    def __init__(self, binary, model, case):
        self.u, self.put, self.word, self.ret, self.call = machine(binary)
        self.model, self.case, self.events, self.bounds = model, case, [], []
        self.damage_return = None
        u = self.u
        u.mem_write(0x628c7c, SINE.read_bytes())
        u.mem_write(ACTOR, bytes(0x2e0))
        self.put(ACTOR, 0, 1)
        self.floats(ACTOR + 8, *case['position'])
        self.put(ACTOR + 0x18, case['yawIndex'])
        self.floats(ACTOR + 0x20, case['scale'], case['yawDegrees'])
        slot, frame = case['slot'], case['frame']
        motion = SLOTS[slot]
        self.put(ACTOR + 0x30, motion, frame, model['motions'][motion]['frameCount'], motion, frame)
        self.put(ACTOR + 0x58, case['cooldown'], case['contactCooldown'])
        u.mem_write(ACTOR + 0x60, bytes([1 if case['state'] == 6 else case['state']]))
        self.floats(ACTOR + 0x64, *case['center'], case['range'])
        self.floats(ACTOR + 0x74, SPEEDS[slot], 0)
        for i, value in enumerate(SLOTS):
            self.put(ACTOR + 0x84 + i * 4, value)
            self.put(ACTOR + 0xa4 + i * 4, 8)
        self.floats(ACTOR + 0xc4, *SPEEDS)
        self.put(ACTOR + 0x104, 1200)
        self.put(ACTOR + 0x10c, 28, 125)
        self.put(ACTOR + 0x118, case['attackPower'])
        self.put(ACTOR + 0x120, 1, 0, 317)
        self.floats(ACTOR + 0x12c, 1)
        self.put(ACTOR + 0x140, case['flags'], 255)
        self.floats(ACTOR + 0x150, 300, 0)
        self.put(ACTOR + 0x174, -1)
        self.put(ACTOR + 0x228, slot, slot)
        self.put(ACTOR + 0x2a4, 1)
        self.put(ACTOR + 0x2ac, 0)
        self.put(0x4d2d48, 2)
        self.put(0x4cd5b8, 0x8c016377)
        self.put(0x566998, case['contactTicks'])
        self.put(0x4daad0, 100)
        self.put(0x557d44, 1)
        self.put(0x557d3c, case['tick'])
        self.put(0x565a84, case['lastDamageTick'])
        self.put(0x56621c, 62)
        self.put(0x566014, 0)
        self.put(0x5661c0, 0)
        self.put(0x578d4c, 0)
        self.put(0x578d1c, case['playerYaw'] << 16)
        self.floats(0x578d24, *case['playerPosition'])
        u.hook_add(UC_HOOK_CODE, self.hook)
        if case['state'] == 6:
            self.call(0x40f150, ACTOR)  # Actual glove-defeat endpoint, not flight.
            assert self.read(0x60, 'B') == 6 and self.read(0x2ac) == 1

    def floats(self, address, *values):
        self.u.mem_write(address, struct.pack('<' + 'f' * len(values), *values))

    def values(self, address, count):
        return list(struct.unpack('<' + 'f' * count, self.u.mem_read(address, count * 4)))

    def read(self, offset, fmt='I'):
        return struct.unpack('<' + fmt, self.u.mem_read(ACTOR + offset, struct.calcsize('<' + fmt)))[0]

    def contact_state(self):
        return {'frame': self.read(0x34), 'state': self.read(0x60, 'B'),
                'scale': self.read(0x20, 'f'), 'cooldown': self.read(0x58),
                'contactCooldown': self.read(0x5c), 'contactTicks': self.word(0x566998),
                'health': self.word(0x4daad0), 'lastDamageTick': self.word(0x565a84)}

    def hook(self, uc, address, size, data):
        sp = self.u.reg_read(UC_X86_REG_ESP)
        if self.damage_return and address == self.damage_return[0]:
            self.damage_return[1].update(result=self.u.reg_read(UC_X86_REG_EAX), after=self.contact_state())
            self.damage_return = None
        if address == 0x43c500:
            self.ret(self.model['motions'][self.word(sp + 8)]['frameCount'])
        elif address == 0x43c540:
            motion, frame = self.word(sp + 16), self.word(sp + 20)
            bounds = self.model['motions'][motion]['frameBoundsRaw'][frame][:6]
            self.bounds.append({'motion': motion, 'frame': frame, 'scale': self.read(0x20, 'f'), 'bounds': bounds})
            self.floats(self.word(sp + 8), *bounds[:3])
            self.floats(self.word(sp + 12), *bounds[3:])
            self.ret()
        elif address == 0x4764e0:
            self.events.append({'type': 'particle', 'classId': self.word(sp + 4),
                                'position': self.values(self.word(sp + 8), 3), 'at': self.contact_state()})
            self.ret(7)
        elif address == 0x463690:
            event = {'type': 'damage', 'direction': self.word(sp + 4) & 65535,
                     'power': self.word(sp + 8), 'mode': self.word(sp + 12), 'before': self.contact_state()}
            self.events.append(event)
            self.damage_return = (self.word(sp), event)  # Execute original damage function.
        elif address == 0x421b70:
            self.events.append({'type': 'contact-sound-check', 'at': self.contact_state()})
            # Execute original helper: ordinary specialType0 emits no sound.
        elif address in [0x4099c0, 0x409dc0]:
            self.events.append({'type': 'movement-leaf', 'kind': 'patrol' if address == 0x4099c0 else 'chase', 'at': self.contact_state()})
            self.ret()
        elif address == 0x43d170:
            self.events.append({'type': 'model-visible', 'value': self.word(sp + 8), 'at': self.contact_state()})
            self.ret()
        elif address == 0x408000:
            self.ret(0)  # Controlled no chase admission; not a visibility fixture.
        elif address == 0x444d60:
            self.ret(0)  # Miss retains current Y, avoiding unrelated floor behavior.
        elif address in [0x43be50, 0x43bdb0, 0x40b1d0, 0x41aea0]:
            self.ret()
        elif address == 0x42ec60:
            raise RuntimeError('Unexpected native engine error')

    def run(self):
        rows = []
        for step in range(self.case['steps']):
            tick = self.case['tick'] + step
            self.put(0x557d3c, tick)
            # The outer global countdown is controlled explicitly, not claimed
            # as an executed40c800/player prefix in this component fixture.
            if step and self.word(0x566998):
                self.put(0x566998, self.word(0x566998) - 1)
            self.events, self.bounds = [], []
            try:
                self.call(0x40b420, ACTOR, 0, (self.case['subtick'] + step) & 3)
            except Exception as error:
                raise RuntimeError(f"{self.case['name']} at {self.u.reg_read(UC_X86_REG_EIP):08x}") from error
            rows.append({**self.contact_state(), 'tick': tick, 'flags': self.read(0x140),
                         'sourceFrame': self.read(0x40), 'motion': self.read(0x30),
                         'hurtDirection': self.word(0x566014), 'position': self.values(ACTOR + 8, 3),
                         'events': self.events, 'boundsQueries': self.bounds})
        return rows

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exe', type=Path)
    parser.add_argument('--output', type=Path, default=ROOT / 'evidence/native/enemy-contact-timing-emulated.json')
    args = parser.parse_args()
    binary, model = args.exe.read_bytes(), json.loads(MODEL.read_text())
    actors = [a for a in json.loads(SCENE.read_text())['enemies'] if a['id'] == 'eskimos']
    cases = []
    def add(actor, name, **overrides):
        position = [f(actor['path'][0][0]), f(actor['path'][0][1]), f(-actor['path'][0][2])]
        yaw = f(actor['angle'] % 360)
        case = {'name': actor['enemyname'] + '-' + name, 'actor': actor['enemyname'],
                'position': position, 'center': [f(actor['position'][0]), f(actor['position'][1]), f(-actor['position'][2])],
                'range': actor['range'], 'yawDegrees': yaw, 'yawIndex': math.trunc(f(yaw * f(8192 / 360))) & 8191,
                'playerPosition': position.copy(), 'playerYaw': 0, 'state': 1, 'slot': 0, 'frame': 4,
                'scale': 1, 'flags': 3, 'cooldown': 0, 'contactCooldown': 0, 'contactTicks': 0,
                'attackPower': 20, 'tick': 1000, 'lastDamageTick': 0, 'subtick': 0, 'steps': 1, **overrides}
        case['native'] = Kernel(binary, model, case).run()
        cases.append(case)
    for actor in actors:
        for state in [1, 5, 6, 255]:
            for declined in [False, True]:
                add(actor, f'state{state}-' + ('declined' if declined else 'accepted'), state=state,
                    cooldown=100 if state == 255 else 0, lastDamageTick=999 if declined else 0)
        add(actor, 'state6-small-scale', state=6, scale=.125)
        add(actor, 'state6-attack-motion', state=6, slot=1, frame=0)
    actor = actors[0]
    for state in [1, 6]:
        for cooldown in [1, 2]:
            add(actor, f'state{state}-cooldown{cooldown}-then-contact', state=state, contactCooldown=cooldown, steps=2)
        add(actor, f'state{state}-shared-cooldown', state=state, contactTicks=1)
        add(actor, f'state{state}-zero-power', state=state, attackPower=0)
        position = [f(actor['path'][0][0] + 500), f(actor['path'][0][1]), f(-actor['path'][0][2])]
        add(actor, f'state{state}-outside', state=state, playerPosition=position)
    for sub in [1, 2, 3]:
        add(actor, f'state6-subtick{sub}', state=6, frame=0, subtick=sub)
    report = {'schema': 1, 'binarySha256': hashlib.sha256(binary).hexdigest(), 'fpcw': '007f',
              'sineTable': {'path': str(SINE.relative_to(ROOT)), 'sha256': sha(SINE), 'scope': 'Measured native table initialized before gameplay at027f'},
              'inputs': [{'path': str(p.relative_to(ROOT)), 'sha256': sha(p)} for p in [MODEL, SCENE, DEFINITION]],
              'scope': 'Original40b420 +407b50/466840 +463690 +421b70; state6 initialized through actual40f150 glove-defeat endpoint. Shipped Level09 ESKIMOS bounds. Patrol/chase, floor, presentation, HUD leaves controlled; no glove flight or full fight. External shared-counter countdown explicitly decremented between sequence rows.',
              'placements': actors, 'cases': cases}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps({'output': str(args.output), 'cases': len(cases), 'updates': sum(len(c['native']) for c in cases),
                      'contactCalls': sum(sum(e['type'] == 'damage' for e in r['events']) for c in cases for r in c['native'])}))

if __name__ == '__main__':
    main()
