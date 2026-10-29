#!/usr/bin/env python3
"""Original speed-power animation selection and quarter-step timer boundaries.

Executes complete 464b90 with shipped motion counts/aliases and either no graph
rules or one controlled rule. The separate 46a7b0 quarter slice captures the
real decrement-before-pickup/input order; unrelated consumers are observer leaves.
This is not a whole controller, collision, pickup geometry or native live run.
"""
import argparse, hashlib, json, re, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_EBX, UC_X86_REG_ESI
from emulate_particle_scheduler import machine


def animation(binary, case, model, definition):
    u, put, word, ret, call = machine(binary)
    motions = model['motions']; ids = {m['name']: i for i, m in enumerate(motions)}
    aliases = dict(re.findall(r'^alias\s+(\w+)\s+(\w+)', definition, re.M | re.I))
    for i, m in enumerate(motions):
        put(0x565d5c + i * 4, m['frameCount'])
        u.mem_write(0x566bcc + i, bytes([ids[aliases.get(m['name'], m['name'])]]))
        u.mem_write(0x56624c + i * 16, bytes([i]) * 16)
    source = case.get('source', 'run'); target = case.get('target', source)
    values = {
        0x5660a4: ids[source], 0x5660ac: ids[target],
        0x578d08: case.get('sourceFrame', 0), 0x578d0c: case.get('targetFrame', 1),
        0x566b70: case.get('blend', 0), 0x578d18: case.get('progress', 0),
        0x565ab0: case.get('counter', 0), 0x5660a8: ids['run'], 0x5669e8: ids['speedup'],
        0x565ffc: ids['falldie'], 0x566244: ids['pusse'], 0x565fe0: ids['stop'],
        0x56592c: -1, 0x566190: 7, 0x565a68: 0,
    }
    for address, value in values.items(): put(address, value)
    def floats(address, *values): u.mem_write(address, struct.pack('<' + 'f' * len(values), *values))
    floats(0x565950, .625)
    for address in [0x566bbc, 0x565fe8, 0x566b60, 0x566a24]: floats(address, 1)
    rule = case.get('rule')
    if rule:
        put(0x565a68, 1)
        base = 0x569cb4
        put(base - 24, rule.get('at', -1), 0, rule.get('frame', 0), rule.get('blend', 5), 0, 0,
            ids[rule.get('source', source)], ids[rule.get('target', 'run')])
        floats(base + 8, 1, 0, 0, 1, .7)
        put(base + 28, 1)
    rows = []
    for step in range(case.get('steps', 1)):
        if 'counterAtStep' in case: put(0x565ab0, case['counterAtStep'][step])
        call(0x464b90, 0)
        rows.append({
            'source': motions[word(0x5660a4)]['name'], 'target': motions[word(0x5660ac)]['name'],
            'sourceFrame': word(0x578d08), 'targetFrame': word(0x578d0c),
            'blend': word(0x566b70), 'progress': word(0x578d18),
            'counter': word(0x565ab0), 'rootScale': struct.unpack('<f', u.mem_read(0x565950, 4))[0],
        })
    return rows


def timer(binary, case):
    u, put, word, ret, call = machine(binary); trace = []
    for address, value in [(0x566b40, case['phase']), (0x565ab0, case['counter']),
                           (0x578d78, 1), (0x578d68, 10), (0x4daad0, 100)]: put(address, value)
    u.mem_write(0x55a888, b'level.01\0')
    def hook(uc, address, size, data):
        if address in [0x465cb0, 0x4678f0, 0x45d6f0, 0x46ba60]:
            trace.append({'consumer': {0x465cb0: 'attack', 0x4678f0: 'pickup', 0x45d6f0: 'input', 0x46ba60: 'apply-input'}[address],
                          'counter': word(0x565ab0)})
            if address == 0x4678f0: put(0x565ab0, word(0x565ab0) + case.get('pickupAdd', 0))
            ret()
    u.hook_add(UC_HOOK_CODE, hook)
    u.reg_write(UC_X86_REG_ESP, 0x100ff000); u.reg_write(UC_X86_REG_EBX, 0); u.reg_write(UC_X86_REG_ESI, 1)
    u.emu_start(0x46a929, 0x46a93e, count=20)
    end = 0x46b18f if case['phase'] >= 4 else 0x46b538
    u.emu_start(0x46aeef, end, count=10000)
    assert u.reg_read(UC_X86_REG_EIP) == end
    return {'counter': word(0x565ab0), 'trace': trace}


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('exe', type=Path); args = ap.parse_args()
    binary = args.exe.read_bytes()
    model = json.loads(Path('public/assets/models/charact/denis.win/output.bin.json').read_text())
    definition = Path('public/assets/text/charact/denis.win/anim3.def').read_text()
    count = {m['name']: m['frameCount'] for m in model['motions']}
    cases = []
    for source in ['run', 'speedup', 'stop', 'jmp2']:
        for counter in [0, 1, 218]:
            for frame in [0, count[source] - 2, count[source] - 1]:
                cases.append({'name': f'{source}-{frame}-power{counter}', 'source': source, 'sourceFrame': frame,
                              'targetFrame': (frame + 1) % count[source], 'counter': counter})
    for blend in [0, 5, -1]:
        for frame in [0, 1, 7, 14]:
            for counter in [0, 1]:
                cases.append({'name': f'stop-rule-run-frame{frame}-blend{blend}-power{counter}', 'source': 'stop',
                              'counter': counter, 'rule': {'frame': frame, 'blend': blend}})
    cases += [
        {'name': 'run-powered-three-wraps', 'source': 'run', 'sourceFrame': 14, 'targetFrame': 0, 'counter': 218, 'steps': 50},
        {'name': 'power-expires-inside-speedup', 'source': 'speedup', 'sourceFrame': 3, 'targetFrame': 4, 'steps': 30,
         'counterAtStep': [1] + [0] * 29},
        {'name': 'active-transition-into-run', 'source': 'stop', 'target': 'run', 'blend': 5, 'progress': 3,
         'counter': 218, 'steps': 24},
    ]
    for counter in [0, 1]:
        for frame in [12, 13]:
            cases.append({'name': f'speedup-alias-stop-frame{frame}-power{counter}', 'source': 'speedup',
                          'sourceFrame': frame, 'targetFrame': (frame + 1) % 14, 'counter': counter,
                          'rule': {'source': 'run', 'target': 'stop', 'blend': 5}, 'steps': 4 if frame == 13 else 1})
    cases.append({'name': 'alias-cannot-select-its-current-source', 'source': 'speedup', 'sourceFrame': 4,
                  'targetFrame': 5, 'counter': 1, 'rule': {'source': 'run', 'target': 'speedup', 'blend': 0}})
    for at in [13, 14]:
        cases.append({'name': f'alias-frame-{at}', 'source': 'speedup', 'sourceFrame': 12, 'targetFrame': 13,
                      'counter': 1, 'rule': {'source': 'run', 'target': 'jmp1', 'blend': 0, 'at': at}})
    cases.append({'name': 'expiry-during-self-blend-preserves-stop-gate', 'source': 'run', 'sourceFrame': 14,
                  'targetFrame': 0, 'steps': 4, 'counterAtStep': [1, 0, 0, 0],
                  'rule': {'source': 'run', 'target': 'stop', 'blend': 5}})
    for case in cases: case['native'] = animation(binary, case, model, definition)
    timers = [{'phase': phase, 'counter': count, 'pickupAdd': add}
              for phase in range(6) for count in [0, 1, 218] for add in [0, 218]]
    for case in timers: case['native'] = timer(binary, case)
    result = {'binarySha256': hashlib.sha256(binary).hexdigest(), 'fpcw': '007f', 'scope': __doc__,
              'cases': cases, 'timers': timers}
    Path('evidence/native/player-speedup-emulated.json').write_text(json.dumps(result, indent=2) + '\n')
    print('Captured', sum(len(c['native']) for c in cases), 'original animation updates and', len(timers), 'timer cases')


if __name__ == '__main__': main()
