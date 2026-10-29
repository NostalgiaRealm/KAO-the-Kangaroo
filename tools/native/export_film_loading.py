#!/usr/bin/env python3
"""Retain bounded static film loading/cut instructions from the verified disc PE.

This does not execute the game or establish presentation/audio synchronization.
"""
import argparse, hashlib, json
from pathlib import Path
import capstone, pefile

ROOT=Path(__file__).resolve().parents[2]
SHA='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('exe',type=Path)
args=parser.parse_args()
binary=args.exe.read_bytes()
assert hashlib.sha256(binary).hexdigest()==SHA
pe=pefile.PE(data=binary)
decoder=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
ranges={
    '45c630':(0x45c630,0x45c6f6),
    '45c740':(0x45c740,0x45cd38),
    '44a7f0':(0x44a7f0,0x44a9b7),
    '451a30':(0x451a30,0x451c37),
    '45b0b0':(0x45b0b0,0x45b200),
    '443340':(0x443340,0x4434b6),
    '4549c0':(0x4549c0,0x454da8),
    '475260':(0x475260,0x4752c0),
    '429eb0':(0x429eb0,0x429ee1),
    '428ac0':(0x428ac0,0x428b24),
    'dispatch':(0x44b0ab,0x44b12f),
    'bootstrap':(0x44b1e9,0x44b2cb),
    'tail':(0x44b345,0x44b449),
    '448490':(0x448490,0x4484a0),
    'timer':(0x4a4c90,0x4a4d18),
}
files=[]
for name,(start,end) in ranges.items():
    lines=[]
    for ins in decoder.disasm(pe.get_data(start-0x400000,end-start),start):
        suffix=''
        if ins.mnemonic=='call' and ins.op_str.startswith('0x40'):
            address=int(ins.op_str,16)
            thunk=next(decoder.disasm(pe.get_data(address-0x400000,6),address))
            if thunk.mnemonic=='jmp':suffix=f' ; thunk => {thunk.op_str}'
        lines.append(f'{ins.address:08x} {ins.mnemonic} {ins.op_str}{suffix}')
    path=ROOT/'evidence/native'/f'film-load-{name}.asm'
    path.write_text('\n'.join(lines)+'\n')
    files.append({'path':str(path.relative_to(ROOT)),'start':hex(start),'endExclusive':hex(end),'sha256':hashlib.sha256(path.read_bytes()).hexdigest()})

manifest=json.loads((ROOT/'public/assets/manifest.json').read_text())
films={}
for kind in ['intro','outro']:
    first=None;shots=[]
    for shot in manifest[kind]:
        path=ROOT/'public/assets/scenes'/f'{shot["scene"]}.json'
        data=json.loads(path.read_text());props=data['config']
        first=props if first is None else first
        changed={key:{'film':first.get(key),'unusedShotValue':props.get(key)} for key in sorted(set(first)|set(props)) if first.get(key)!=props.get(key)}
        shots.append({'scene':shot['scene'],'sourceSha256':hashlib.sha256(path.read_bytes()).hexdigest(),'unusedConfigDifferences':changed,'ordinaryEnemies':len(data['enemies']),'initialScript':data['scripts']['prog_ini'],'runningScript':data['scripts']['prog_run']})
    films[kind]=shots
report={'scope':'Static original instruction and prepared-asset inspection; no native execution, browser run or audiovisual comparison. First-shot settings follow the full-loader-only branch; later shot settings are not reread. Native state15 resets scene state after selecting the cached shot.',
    'binarySha256':SHA,'instructions':files,'films':films}
output=ROOT/'evidence/native/film-loading-static.json'
output.write_text(json.dumps(report,indent=2)+'\n')
print(output)
