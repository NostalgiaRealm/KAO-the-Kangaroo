#!/usr/bin/env python3
"""Execute only original ordinary-proxy plane refresh on retained PD016 vertices.

Starts at004acae5 after pose/caching, with the original loop's explicit input
registers and saved-stack layout. No original instruction/result is replaced.
Timing/cache behavior is a separate source review, not inferred by this probe.
"""
import argparse
import hashlib
import json
from pathlib import Path
import struct

from emulate_particle_scheduler import machine
from unicorn.x86_const import UC_X86_REG_EBX, UC_X86_REG_EDI, UC_X86_REG_ESP, UC_X86_REG_EIP

EXPECTED = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--output',type=Path,required=True)
    args=parser.parse_args()
    if args.output.exists():
        raise FileExistsError(args.output)
    exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe')
    assert sha(exe)==EXPECTED
    reports=[Path('evidence/native/proxy-pose-arithmetic-original-20261026.json'),Path('evidence/native/proxy-pose-arithmetic-boundaries-original-20261026.json')]
    files={exe,Path(__file__),Path('tools/native/emulate_particle_scheduler.py'),*reports}
    cases=[]
    for report_path in reports:
        report=json.loads(report_path.read_text())
        for case_index,case in enumerate(report['cases']):
            model_path=Path(case['modelPath']);files.add(model_path)
            assert sha(model_path)==report['inputs'][str(model_path)]
            model=json.loads(model_path.read_text())
            u,put,word,ret,call=machine(exe.read_bytes())
            owner,vertices,faces=0x20000000,0x20001000,0x20010000
            u.mem_map(owner,0x100000)
            for i,vertex in enumerate(case['nativeWorldVertices']):
                u.mem_write(vertices+i*16,struct.pack('<4f',*vertex,1))
            for i,face in enumerate(model['facesRaw']):
                #004554c0 stores raw A,C,B as native plane corner indices.
                u.mem_write(faces+i*32+16,struct.pack('<3H',face[0],face[4],face[2]))
            put(owner+0x38,vertices);put(owner+0x4c,faces);put(owner+0x58,len(model['facesRaw']))
            stack,finish=0x100ff000,0x30000000
            #4acbef pops EDI,ESI,EBP,EBX then adds12 before RET.
            put(stack,0,0,0,0,0,0,0,finish)
            u.reg_write(UC_X86_REG_ESP,stack)
            u.reg_write(UC_X86_REG_EBX,owner)
            u.reg_write(UC_X86_REG_EDI,0)
            u.emu_start(0x4acae5,finish,count=250000,timeout=3000000)
            assert u.reg_read(UC_X86_REG_EIP)==finish
            assert word(owner+0x1bc)==1
            planes=[list(struct.unpack('<4f',u.mem_read(faces+i*32,16)))for i in range(len(model['facesRaw']))]
            cases.append({
                'inputReport':str(report_path),'inputCase':case_index,
                'scene':case['scene'],'name':case['name'],'modelPath':str(model_path),
                'placement':case['placement'],'frame':case['frame'],'quarter':case['quarter'],
                'reverse':case['reverse'],'paused':case['paused'],
                'controlledInput':case.get('controlledInput'),
                'nativeWorldVertices':case['nativeWorldVertices'],
                'faceIndices':[[face[0],face[2],face[4]]for face in model['facesRaw']],
                'faceTypes':[(0x80 if face[6]&1 else 0)|(0x4000 if face[6]&4 else 0)for face in model['facesRaw']],
                'nativePlanes':planes,
                'preparedPlanes':[[x,y,-z,d]for x,y,z,d in planes],
            })
    native=Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')
    for address in ['004ac6e0','004ad5c0','004ad250','004554c0','004a9f30','004a7e80','00466f50']:
        files.add(native/'functions'/f'{address}.c')
        files.add(native/'assembly'/f'{address}.asm')
    report={
        'schema':1,'scope':__doc__,'originalSha256':EXPECTED,'fpcw':'007f',
        'codeStart':'004acae5','codeEndInclusive':'004acbf6',
        'cases':cases,'caseCount':len(cases),'faceCount':sum(len(c['nativePlanes'])for c in cases),
        'inputs':{str(p):sha(p)for p in sorted(files)},
        'limitations':['Canonical world vertices are reused from retained21-case PD016 original captures; no pose or gameplay rerun.','This component starts after the ordinary pose/cache branch and does not establish callback timing.','No vehicle branch, static map plane change, full collision query, live contact, camera or campaign outcome is tested.'],
    }
    with args.output.open('x')as f:
        json.dump(report,f,indent=2);f.write('\n')
    print(json.dumps({'output':str(args.output),'cases':report['caseCount'],'faces':report['faceCount'],'sha256':sha(args.output)}))


if __name__=='__main__':
    main()
