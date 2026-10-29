#!/usr/bin/env python3
"""Original smoke/flash particle state; hook only final group destruction."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32,UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EAX,UC_X86_REG_FPCW

def run(binary,type_id):
    u=Uc(UC_ARCH_X86,UC_MODE_32);u.reg_write(UC_X86_REG_FPCW,0x007f);pe=struct.unpack_from('<I',binary,60)[0];n=struct.unpack_from('<H',binary,pe+6)[0];opt=struct.unpack_from('<H',binary,pe+20)[0]
    base=struct.unpack_from('<I',binary,pe+52)[0];size=struct.unpack_from('<I',binary,pe+80)[0];u.mem_map(base,(size+4095)&~4095);u.mem_write(base,binary[:4096])
    for i in range(n):
        _,rva,count,offset=struct.unpack_from('<4I',binary,pe+24+opt+i*40+8)
        if count:u.mem_write(base+rva,binary[offset:offset+count])
    stack,heap,finish=0x10000000,0x20000000,0x30000000
    for address in [stack,heap,finish]:u.mem_map(address,0x100000)
    def ints(address,values):u.mem_write(address,struct.pack('<'+'I'*len(values),*values))
    def floats(address,values):u.mem_write(address,struct.pack('<'+'f'*len(values),*values))
    def read(address,n,fmt):return list(struct.unpack('<'+fmt*n,u.mem_read(address,n*4)))
    dead=False
    def hook(uc,address,size,data):
        nonlocal dead
        if address==0x4790a0:
            dead=True;sp=u.reg_read(UC_X86_REG_ESP);u.reg_write(UC_X86_REG_EIP,read(sp,1,'I')[0]);u.reg_write(UC_X86_REG_ESP,sp+4);u.reg_write(UC_X86_REG_EAX,0)
    u.hook_add(UC_HOOK_CODE,hook)
    def call(address,args):
        sp=stack+0xff000;ints(sp,[finish,*args]);u.reg_write(UC_X86_REG_ESP,sp);u.emu_start(address,finish,timeout=3000000,count=1000000)
        if u.reg_read(UC_X86_REG_EIP)!=finish:raise RuntimeError('Original particle routine did not return')
    group=heap;particles=heap+512;boards=heap+4096
    init,update=(0x481c20,0x481da0) if type_id==19 else (0x485960,0x485ac0)
    ints(group,[1,2 if type_id==19 else 1,1,init,update,particles]);ints(group+0x90,[2,0]);ints(0x5ccd24,[1])
    if type_id==19:
        descriptor={'type':19,'position':[10,20,30],'direction':[2,9,3],'speed':.3,'spread':1,'gravity':.2,'rate':1}
        floats(group+0x1c,[.3,1,.2,0,0,0,10,20,30,2,9,3,1,0])
    else:
        descriptor={'type':30,'position':[0,30,0],'growth':.5}
        floats(group+0x1c,[0,0,0,-30,-10,0,30,70,0])
    for i in range(2):ints(particles+i*0x60+0x54,[boards+i*0x40])
    call(init,[particles,group+0x1c])
    samples=[]
    for step in range(130):
        if step in [0,1,3,4,8,17,30,31,33,127,128,129]:
            records=[]
            for i in range(read(group,1,'I')[0]):
                p=particles+i*0x60;b=boards+i*0x40
                records.append({'position':read(p,3,'f'),'velocity':read(p+12,3,'f'),'age':read(p+0x48,1,'I')[0],'lifetime':read(p+0x4c,1,'I')[0],
                                'growth':read(p+0x3c,1,'f')[0],'size':read(b+0x1c,1,'f')[0],'rgba':read(b+0x34,1,'I')[0]})
            samples.append({'step':step,'dead':dead,'groupAge':read(group+0x88,1,'I')[0],'randomState':read(0x5ccd24,1,'I')[0],'particles':records})
        if dead:break
        call(update,[group])
    return {'descriptor':descriptor,'samples':samples}

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('exe',type=Path);parser.add_argument('--output',type=Path,default=Path('evidence/native/explosion-particles-emulated.json'));args=parser.parse_args()
    binary=args.exe.read_bytes();cases=[run(binary,type_id) for type_id in [19,30]]
    args.output.write_text(json.dumps({'fpcw':'0x007f','fpcwEvidence':'evidence/reference/fpu-timer.txt','binarySha256':hashlib.sha256(binary).hexdigest(),'method':'Original particle initialization/update/RNG code in Unicorn; only final group destruction hooked','seed':1,'cases':cases},indent=2)+'\n')
    print(json.dumps({'cases':len(cases),'output':str(args.output)}))
