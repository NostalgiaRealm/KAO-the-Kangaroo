#!/usr/bin/env python3
"""Original45f4b0 floor history and45dcdf..45dd7f named surface flags.

The whole original floor/gravity method runs; only444d60 geometry and4a09f0
sea leaves are controlled. The original input-mask instruction block then
runs with STOP already selected. Full460600 resets execute with unrelated
42ebd0/45b090 observers captured. This is not a full native level traversal.
"""
import argparse, hashlib, json, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_ESI, UC_X86_REG_EAX
from emulate_particle_scheduler import machine

MATERIAL_FLAGS=[0x566994,0x5668bc,0x5668c0,0x5668b0,0x5668b8,0x5668a8,0x5668ac,0x5669a0]

def capture(binary, steps):
    u,put,word,ret,call=machine(binary)
    floats=lambda a,*v:u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
    current={};trace=[];triangle=0x30001000
    for a,v in [(0x55b07c,1),(0x578d44,1),(0x557d44,1),(0x566c70,0),(0x565d5c,40),(0x578d04,100),(0x569c84,20),(0x4daad4,100),(0x4daad0,100),(0x5ccd24,12345)]:put(a,v)
    put(0x5660b0,-1);floats(0x566a30,.2);floats(0x569c90,10)
    def hook(uc,a,size,user):
        if a==0x444d60:
            if not current.get('found',True):ret();return
            sp=uc.reg_read(UC_X86_REG_ESP);p,n=word(sp+4),word(sp+8);height=current.get('floorHeight',0)
            floats(p+4,height);floats(n,0,1,0,-height);put(n+16,triangle,0,0);ret(1)
        elif a in[0x4a09f0,0x42ebd0,0x45b090]:ret()
    u.hook_add(UC_HOOK_CODE,hook)
    for step in steps:
        current=step
        if step.get('reset'):call(0x460600)
        else:
            u.mem_write(0x578c98,bytes([int(step.get('noGravity',False))]))
            put(0x5660ac,0);put(0x5661d0,1 if not step.get('snowboard',False) else 0)
            put(0x566230,1);floats(0x565ac4,0);floats(0x578d24,0,step.get('height',0),0)
            u.mem_write(triangle+0x18,struct.pack('<H',step.get('material',0)<<2))
            try: call(0x45f4b0)
            except Exception as error: raise RuntimeError(f'{step}: original EIP={u.reg_read(UC_X86_REG_EIP):08x}') from error
        u.reg_write(UC_X86_REG_ESI,0);u.reg_write(UC_X86_REG_EAX,1)
        u.emu_start(0x45dcdf,0x45dd7f,count=200)
        assert u.reg_read(UC_X86_REG_EIP)==0x45dd7f
        mask=u.reg_read(UC_X86_REG_EAX)
        trace.append({**step,'native':{'surfaceMaterial':word(0x565914),'iceInertiaActive':bool(word(0x565a6c)),'grounded':bool(word(0x566198)),'materialBooleans':[bool(word(a))for a in MATERIAL_FLAGS],'mask':mask,'ice':bool(mask&0x10000),'animationFlags':[i for i in range(7)if mask&(0x20000<<i)]}})
    return trace

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
    u,*_=machine(binary);table=[]
    for address in range(0x4dab18,0x4dac10,8):
        pointer,mask=struct.unpack('<II',u.mem_read(address,8));name=bytes(u.mem_read(pointer,32)).split(b'\0')[0].decode();table.append({'address':f'{address:08x}','name':name,'mask':mask})
    sequences=[{'name':'all-materials-grounded-and-far','steps':[{'name':f'material{m}-height{h}','material':m,'height':h}for m in range(8)for h in[0,10,10.000001,1900]]},
      {'name':'material-history-and-reset','steps':[
        {'name':'fresh-reset','reset':True}, {'name':'fresh-five-far','material':5,'height':1900},
        {'name':'five-grounded','material':5}, {'name':'first-one-far','material':1,'height':1900},
        {'name':'second-one-grounded','material':1}, {'name':'one-to-five-grounded','material':5},
        {'name':'five-second-grounded','material':5}, {'name':'first-one-grounded','material':1},
        {'name':'second-one-grounded','material':1}, {'name':'no-gravity-retains-flags','material':5,'noGravity':True},
        {'name':'reset-retains-material-booleans','reset':True}, {'name':'post-reset-five-grounded','material':5},
        {'name':'missing-floor','found':False}, {'name':'first-one-again','material':1},
        {'name':'missing-floor-clears-inertia','found':False}, {'name':'missing-floor-snowboard','found':False,'snowboard':True},
      ]}]
    for s in sequences:s['steps']=capture(binary,s['steps'])
    result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,'flagTable':table,'sequences':sequences}
    Path('evidence/native/player-surface-flags-emulated.json').write_text(json.dumps(result,indent=2)+'\n')
    print(f'Captured{sum(len(s["steps"])for s in sequences)} original floor/history/input-mask cases and{len(table)} named flags')
