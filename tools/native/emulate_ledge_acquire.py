#!/usr/bin/env python3
"""Execute original4668c0 catch gating/alignment and414ae0 original root blending.
Only edge/floor/sphere query results are injected and their arguments recorded.
"""
import argparse,hashlib,json,random
from pathlib import Path
from emulate_vehicle_motion import Kernel,ROOT,f
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EAX

def main():
    ap=argparse.ArgumentParser();ap.add_argument('exe',type=Path);args=ap.parse_args();binary=args.exe.read_bytes();k=Kernel(binary,0x7f)
    model=json.loads((ROOT/'public/assets/models/charact/denis.win/output.bin.json').read_text());motions={m['name'].lower():m for m in model['motions']};catch=motions['catch'];current={};calls=[]
    def hook(uc,address,size,data):
        if address not in (0x443ee0,0x444d60,0x425240):return
        sp=uc.reg_read(UC_X86_REG_ESP);ret=k.read(sp,'I');result=0;c=current
        if address==0x443ee0:
            out,yaw,yaw_in,point=k.read(sp+4,'4I');q=k.read(point,'3f');calls.append(dict(kind='edge',position=q,yaw=yaw_in,radius=k.read(sp+20,'f'),maxYaw=k.read(sp+24,'I'),mask=k.read(sp+28,'I')))
            edge=[f(q[i]+c['edgeDelta'][i]) for i in range(3)];k.write(out,'3f',*edge);k.write(yaw,'I',c['edgeYaw']);result=k.heap+0x1000 if c.get('edge',True) else 0
        elif address==0x444d60:
            point=k.read(sp+4,'I');calls.append(dict(kind='floor',position=k.read(point,'3f'),mask=k.read(sp+12,'I'),above=k.read(sp+16,'f')))
            if c.get('floor') is not None:k.write(point+4,'f',c['floor']);result=1
        else:
            point=k.read(sp+12,'I');index=sum(x['kind']=='sphere' for x in calls);calls.append(dict(kind='sphere',position=k.read(point,'3f'),radius=k.read(sp+16,'f'),mask=k.read(sp+20,'I')));result=int(c.get('blockedSphere',-1)==index)
        uc.reg_write(UC_X86_REG_EAX,result);uc.reg_write(UC_X86_REG_ESP,sp+4);uc.reg_write(UC_X86_REG_EIP,ret)
    k.u.hook_add(UC_HOOK_CODE,hook)
    cases=[];base=dict(position=[0,0,0],yaw=0,edgeDelta=[0,5,-5],edgeYaw=0,source='jmp4',sourceFrame=0,eligible=True,descending=True)
    for name,override in [('normal',{}),('ineligible',{'eligible':False}),('rising',{'descending':False}),('no-edge',{'edge':False}),('min-height',{'edgeDelta':[0,-2,-5]}),('max-height',{'edgeDelta':[0,18,-5]}),('floor-equality',{'floor':-25}),('floor-too-high',{'floor':-24.999}),('low-sphere',{'blockedSphere':0}),('high-sphere',{'blockedSphere':1})]:cases.append(dict(base,**override,id=name))
    rng=random.Random(4668)
    for i in range(128):
        source=['jmp2','jmp3','jmp4','jmp5','fall'][i%5]
        if source not in motions:source='jmp4'
        cases.append(dict(base,id=f'alignment-{i}',position=[f(rng.uniform(-10000,10000)) for _ in range(3)],yaw=rng.randrange(65536),edgeDelta=[f(rng.uniform(-10,10)),f(rng.uniform(-1.9,17.9)),f(rng.uniform(-10,10))],edgeYaw=rng.randrange(65536),source=source,sourceFrame=rng.randrange(motions[source]['frameCount'])))
    globals_f={0x566c40:0,0x566c44:70,0x566c48:-15,0x565928:30,0x5661d8:-2,0x565ff8:18,0x56620c:95,0x565940:50,0x56623c:90,0x5669a8:25,0x565a8c:25}
    for c in cases:
        current=c;calls=[];source=motions[c['source']];meta=k.heap+0x4000;roots=k.heap+0x6000;offset=0
        k.write(0x5660d0+0x38,'I',meta);k.write(0x5660d0+0x4c,'I',roots)
        for i,motion in enumerate([source,catch]):
            k.write(meta+i*40+0x24,'I',offset);k.write(0x565d5c+i*4,'I',motion['frameCount'])
            for v in motion['rootMotion']:k.write(roots+offset*12,'3f',*v);offset+=1
        for addr,value in globals_f.items():k.write(addr,'f',value)
        for addr,value in {0x565924:int(c['eligible']),0x566230:int(c['descending']),0x56689c:2,0x566240:1,0x5660a4:0,0x5660ac:0,0x578d08:c['sourceFrame'],0x578d0c:0,0x578d18:7,0x566b70:0,0x565a78:0,0x565d48:4,0x566b48:5,0x565fdc:6,0x565c78:7}.items():k.write(addr,'I',value)
        k.write(0x578da4,'3f',0,0,0);k.write(0x578d24,'3f',*c['position']);k.write(0x578d1e,'H',c['yaw']);k.call(0x4668c0)
        c['expected']={'hit':bool(k.u.reg_read(UC_X86_REG_EAX)),'calls':calls,'yaw':k.read(0x578d1e,'H'),'correction':k.read(0x578da4,'3f'),'eligible':bool(k.read(0x565924,'I')),'sourceMotion':k.read(0x5660a4,'I'),'targetMotion':k.read(0x5660ac,'I'),'sourceFrame':k.read(0x578d08,'I'),'targetFrame':k.read(0x578d0c,'I'),'blendFrames':k.read(0x566b70,'I'),'blendProgress':k.read(0x578d18,'I')}
    out={'binarySha256':hashlib.sha256(binary).hexdigest(),'functions':['004668c0','00414ae0'],'fpuControlWord':'007f','trigInitializationControlWord':'027f','scope':'Original catch eligibility, query dispatch, transition state and root alignment; edge/floor/sphere results are explicit injected callbacks. Original root interpolation uses shipped Denis motion tables. This is not a full native gameplay input replay.','cases':cases}
    (ROOT/'evidence/native/ledge-acquire-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print(json.dumps({'cases':len(cases),'caught':sum(c['expected']['hit'] for c in cases)}))
if __name__=='__main__':main()
