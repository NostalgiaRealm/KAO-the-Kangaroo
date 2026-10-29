#!/usr/bin/env python3
"""Bounded original426eb0 hole loop and4a6260 XZ predicate.

Input/candidate generation, tracking and final composition are hooked to keep
this independent of world collisions and camera projection. The original
follow/fall/tracking gates, zone iteration, predicate and height clamp execute.
"""
import argparse, hashlib, json, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary, case):
    u, put, word, ret, call = machine(binary)
    u.mem_map(0x20000000, 0x10000)
    def floats(address, values):
        u.mem_write(address, struct.pack('<'+'f'*len(values), *values))
    def vector(address):
        return list(struct.unpack('<3f', u.mem_read(address, 12)))
    put(0x635758, len(case['zones'])); put(0x63575c, 0x20000000)
    for index, zone in enumerate(case['zones']):
        address = 0x20000000 + index*0x4c
        floats(address+0x20, zone['min']); floats(address+0x2c, zone['max'])
        put(address+0x40, zone['type'])
        u.mem_write(address+0x48, bytes([int(zone.get('enabled', True))]))
    hero = case['hero']; endpoint = case['endpoint']
    floats(0x578d24, hero); floats(0x524910, endpoint)
    put(0x55b1b4, int(case.get('disabled', False)))
    put(0x524838, 0x20008000 if case.get('tracking') else 0)
    put(0x4cf684, 0)  # No smoothing; inspect the original endpoint itself.
    calls = {'candidate':0, 'tracking':0, 'insideXZ':0}
    def hook(uc, address, size, data):
        sp = u.reg_read(UC_X86_REG_ESP)
        if address in [0x4264b0, 0x4262b0, 0x4b364e, 0x426e90]: ret()
        elif address == 0x46d050:
            floats(word(sp+4), [hero[0], hero[1]+60, hero[2]])
            floats(word(sp+8), [hero[1]+200])
            ret(0 if case.get('falling') else 1)
        elif address == 0x4273e0:
            calls['candidate'] += 1; floats(0x524910, endpoint); ret()
        elif address == 0x426aa0:
            calls['tracking'] += 1; floats(0x524910, endpoint); ret()
        elif address == 0x4a6260: calls['insideXZ'] += 1
    u.hook_add(UC_HOOK_CODE, hook)
    call(0x426eb0)
    return {'endpoint':vector(0x524910), 'calls':calls}

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exe',type=Path); args=parser.parse_args()
    binary=args.exe.read_bytes()
    digest=hashlib.sha256(binary).hexdigest()
    if digest!='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754':
        raise ValueError('Unexpected reference binary')
    zone={'min':[-10,-10,-20], 'max':[10,300,20], 'type':0x100}
    cases=[]
    for y in [-10000,0,10000]:
        for x,z in [(0,0),(-10,-20),(10,20),(-10.01,0),(10.01,0),(0,-20.01),(0,20.01)]:
            cases.append({'name':f'XZ_{x}_{z}_Y_{y}', 'hero':[x,y,z], 'endpoint':[40,100,50], 'zones':[zone]})
    for change in [{'enabled':False},{'type':0},{'type':0x110}]:
        cases.append({'name':f'zone_flags_{change}', 'hero':[0,0,0], 'endpoint':[40,100,50], 'zones':[{**zone,**change}]})
    for gate in ['falling','tracking','disabled']:
        cases.append({'name':gate, 'hero':[0,0,0], 'endpoint':[40,100,50], 'zones':[zone], gate:True})
    cases.extend([
        {'name':'never_lower_endpoint','hero':[0,0,0],'endpoint':[40,400,50],'zones':[zone]},
        {'name':'overlap_maximum','hero':[0,0,0],'endpoint':[40,100,50],'zones':[{**zone,'max':[10,500,20]},zone]},
        {'name':'empty','hero':[0,0,0],'endpoint':[40,100,50],'zones':[]}
    ])
    authored=[]
    for p in sorted(Path('public/assets/scenes').rglob('*.json')):
        data=json.loads(p.read_text())
        for z in data.get('zones',[]):
            if not z['name'].lower().startswith('zone_hole'): continue
            # The native loader-derived bit is independently verified by the
            # zone-type fixture. Here it supplies the actual runtime record.
            runtime={**z,'type':(z.get('type',0)&~0x3e0)|0x100}
            hero=[(z['min'][0]+z['max'][0])/2,z['max'][1]+1000,(z['min'][2]+z['max'][2])/2]
            case={'name':f'{data["id"]}:{z["name"]}','scene':data['id'],'zoneSource':str(p),'hero':hero,'endpoint':[hero[0],z['max'][1]-25,hero[2]],'zones':[runtime]}
            authored.append(case)
    for case in cases+authored: case['native']=run(binary,case)
    output=Path('evidence/native/camera-hole-zones-emulated.json')
    report={'scope':__doc__,'binarySha256':digest,'fpcw':'007f','cases':cases,'authored':authored,
            'sourceHashes':{str(p):hashlib.sha256(p.read_bytes()).hexdigest() for p in [Path(__file__),Path('tools/native/emulate_particle_scheduler.py'),Path('evidence/native/pseudocode/00426eb0.c'),Path('evidence/native/pseudocode/004a6260.c')]}}
    with output.open('x') as f: json.dump(report,f,indent=2);f.write('\n')
    print(json.dumps({'output':str(output),'controlled':len(cases),'authored':len(authored),'sceneCount':len(set(c['scene'] for c in authored))}))

if __name__=='__main__': main()
