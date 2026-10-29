#!/usr/bin/env python3
"""Eight supplied-face contacts through original423820; sphere list controlled.

All clipping, perimeter construction/direction, root predicates, separation,
sort and final narrowphase execute original instructions. Read-only observers
capture422fd0/452370 inputs/outputs; no numerical result is substituted.
"""
import argparse, hashlib, json, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EIP, UC_X86_REG_ESP, UC_X86_REG_FPCW
from emulate_particle_scheduler import machine

EXPECTED='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
def sha(p): return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def floats(u,p,n): return list(struct.unpack('<'+'f'*n,u.mem_read(p,n*4)))
def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--output',type=Path,required=True);args=ap.parse_args()
    if args.output.exists(): raise FileExistsError(args.output)
    exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe');assert sha(exe)==EXPECTED
    intake_path=Path('evidence/native/player-perimeter-probe-inputs-20261026.json')
    design_path=Path('evidence/native/player-perimeter-probe-design-20261026.json')
    intake=json.loads(intake_path.read_text());design=json.loads(design_path.read_text())
    assert design['inputs'][str(Path(__file__).relative_to(Path.cwd()))]==sha(__file__)
    assert design['inputs'][str(intake_path)]==sha(intake_path)
    scene_path=Path('public/assets/scenes/level.01.json');map_path=Path('extracted/world/level.01/map-win.bin')
    scene=json.loads(scene_path.read_text());raw=map_path.read_bytes();binary=exe.read_bytes()
    for p in [scene_path,map_path,exe]:
        assert design['inputs'][str(p)]==sha(p)
    cases=[]
    for c in intake['cases']:
        part=next(p for p in scene['collisions'] if p['sourceOffset']==c['sourceOffset'])
        assert part['kind']=='static'
        flags,damage,nverts,n1,n2=struct.unpack_from('<5I',raw,c['sourceOffset'])
        voff=c['sourceOffset']+88;foff=voff+nverts*16+c['faceIndex']*32
        vertices=raw[voff:voff+nverts*16];face=bytearray(raw[foff:foff+32])
        px,py,pz,d,a,b,cc,e,face_type,_=struct.unpack('<4f4H2I',face)
        ids=[a,b,cc,e][:4 if face_type&0x40 else 3]
        ti=part['faceIndices'].index(c['faceIndex'])
        assert list(reversed(ids))==part['polygons'][c['faceIndex']]
        assert [px,py,-pz,d]==part['planes'][ti]
        assert [v for i in range(nverts) for v in (lambda v:[v[0],v[1],-v[2]])(struct.unpack_from('<3f',vertices,i*16))]==part['positions']
        # Original loader455a60 collision flags; no geometry or plane change.
        struct.pack_into('<H',face,24,face_type&0xbfff);struct.pack_into('<H',face,26,0xffff)
        assert (face_type&0xbfff)==part['types'][ti]
        u,put,word,returned,_=machine(binary);u.mem_map(0x33000000,0x100000)
        vp,fp,owner=0x33000000,0x33080000,0x33081000
        current,previous,result,callback=0x33082000,0x33082010,0x33082020,0x30001000
        u.mem_write(vp,vertices);u.mem_write(fp,bytes(face));u.mem_write(callback,b'\xc3')
        u.mem_write(current,struct.pack('<3f',*c['nativeCurrent']));u.mem_write(previous,struct.pack('<3f',*c['nativePrevious']))
        record=struct.pack('<4f5I',px,py,pz,d,fp,vp,owner,0,0)
        traces=[];pending=[];contacts=[];sphere_calls=[];perimeter_entries=0
        def observe(uc,address,size,user):
            nonlocal perimeter_entries
            sp=uc.reg_read(UC_X86_REG_ESP)
            if pending and address==pending[-1]['returnAddress'] and sp==pending[-1]['stack']+4:
                t=pending.pop();t['output']=floats(uc,t['outputAddress'],3)
                if t['function']=='00452370':t['accepted']=bool(uc.reg_read(UC_X86_REG_EAX))
            if address==0x425240:
                out,capacity=word(sp+4),word(sp+8);assert capacity>=1
                sphere_calls.append({'center':floats(uc,word(sp+12),3),'radius':floats(uc,sp+16,1)[0],'objectMask':word(sp+20),'returnedFaces':1})
                uc.mem_write(out,record);returned(1)
            elif address==0x422fd0:
                output,poly,count,plane,two_sided=[word(sp+i*4) for i in range(1,6)]
                assert 0<=count<=22
                t={'function':'00422fd0','stack':sp,'returnAddress':word(sp),'outputAddress':output,'count':count,
                   'polygon':[floats(uc,poly+i*12,3) for i in range(count)],'plane':floats(uc,plane,4),'twoSided':two_sided,
                   'origin':floats(uc,0x523944,3),'perimeterBranch':abs(floats(uc,plane,4)[1])>=struct.unpack('<d',uc.mem_read(0x4c75d8,8))[0]}
                traces.append(t);pending.append(t)
            elif address==0x452370:
                output,a,b=[word(sp+i*4) for i in range(1,4)]
                t={'function':'00452370','stack':sp,'returnAddress':word(sp),'outputAddress':output,'a':floats(uc,a,2),'b':floats(uc,b,2)}
                traces.append(t);pending.append(t)
            elif address==0x423110:perimeter_entries+=1
            elif address==callback:
                record_address,direction,mode=[word(sp+i*4) for i in range(1,4)]
                assert word(record_address+16)==fp
                contacts.append({'direction':floats(uc,direction,3) if direction else None,'mode':mode})
        u.hook_add(UC_HOOK_CODE,observe)
        sp=0x100ff000;finish=0x30000000
        u.mem_write(sp,struct.pack('<II4f4I',finish,result,25,100,40,20,current,previous,9,callback));u.reg_write(UC_X86_REG_ESP,sp)
        u.emu_start(0x423820,finish,timeout=3000000,count=2000000)
        assert u.reg_read(UC_X86_REG_EIP)==finish,'Original narrowphase did not finish within bounded budget'
        assert u.reg_read(UC_X86_REG_FPCW)==0x007f
        assert not pending and all('output' in t for t in traces)
        assert perimeter_entries>0 and len(sphere_calls)==1
        assert bytes(u.mem_read(vp,len(vertices)))==vertices and bytes(u.mem_read(fp,32))==bytes(face)
        cases.append({'name':c['name'],'sourceOffset':c['sourceOffset'],'faceIndex':c['faceIndex'],
            'sourceGeometry':{'vertexFileOffset':voff,'vertexBytes':len(vertices),'faceFileOffset':foff,'originalFaceBytes':raw[foff:foff+32].hex(),
                              'initializedFaceBytes':bytes(face).hex(),'verticesSha256':hashlib.sha256(vertices).hexdigest(),'preparedEquality':True},
            'nativeCurrent':c['nativeCurrent'],'nativePrevious':c['nativePrevious'],'sphereCalls':sphere_calls,'perimeterEntries':perimeter_entries,
            'native':{'success':bool(u.reg_read(UC_X86_REG_EAX)),'offset':floats(u,result,3),'contacts':contacts},'calls':traces})
    paths=[exe,scene_path,map_path,intake_path,design_path,Path(__file__).relative_to(Path.cwd()),Path('tools/native/emulate_particle_scheduler.py'),
           Path('evidence/native/player-collision-emulated.json')]
    report={'schema':1,'scope':__doc__,'fpcw':'007f','originalSha256':EXPECTED,'cases':cases,
        'limits':['Only eight controlled origins on three supplied static owners; not original sphere enumeration, complete world or live gameplay.',
                  'Sphere output is the single already-admitted source face. All narrowphase and CRT sort instructions execute normally.',
                  'Callback only records response; it does not execute player damage/push/vehicle or world side effects.',
                  'Original source polygon order/plane/vertex bytes are used; port uses prepared Z reflection and reversed source polygons.',
                  'Existing20-case artifact remains unchanged; this is a new scoped receipt.'],
        'inputs':{str(p):sha(p) for p in paths}}
    with args.output.open('x') as handle:json.dump(report,handle,indent=2);handle.write('\n')
    print(json.dumps({'output':str(args.output),'sha256':sha(args.output),'cases':len(cases),'perimeterEntries':sum(c['perimeterEntries']for c in cases)}))

if __name__=='__main__':main()
