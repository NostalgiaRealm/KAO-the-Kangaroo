#!/usr/bin/env python3
"""Execute original0x499a60/0x499be0 point lighting in Unicorn, no hooks."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_FPCW

def run(binary,case):
    u=Uc(UC_ARCH_X86,UC_MODE_32);u.reg_write(UC_X86_REG_FPCW,0x007f)
    pe=struct.unpack_from('<I',binary,60)[0];count=struct.unpack_from('<H',binary,pe+6)[0];opt=struct.unpack_from('<H',binary,pe+20)[0]
    base=struct.unpack_from('<I',binary,pe+52)[0];size=struct.unpack_from('<I',binary,pe+80)[0]
    u.mem_map(base,(size+4095)&~4095);u.mem_write(base,binary[:4096])
    for i in range(count):
        _,rva,n,raw=struct.unpack_from('<4I',binary,pe+24+opt+i*40+8)
        if n:u.mem_write(base+rva,binary[raw:raw+n])
    stack=0x10000000;heap=0x20000000;finish=0x30000000
    for address in [stack,heap,finish]:u.mem_map(address,0x20000)
    def integer(address,value):u.mem_write(address,struct.pack('<I',value))
    def floats(address,values):u.mem_write(address,struct.pack('<'+'f'*len(values),*values))
    light=heap;owner=heap+256;vertices=heap+1024;colors=heap+4096
    integer(0x635738,1);integer(0x63573c,owner)
    floats(owner+4,case.get('bounds',[-1000,-1000,-1000,1000,1000,1000]))
    integer(owner+0x34,case.get('flags',0));integer(owner+0x5c,1)
    integer(owner+0x38,vertices);integer(owner+0x44,len(case['vertices']));integer(owner+0x11c,colors)
    for i,vertex in enumerate(case['vertices']):
        floats(vertices+i*16,[*vertex['position'],0]);u.mem_write(colors+i*4,bytes([*reversed(vertex['rgb']),255]))
    for descriptor in case['lights']:
        floats(light+4,descriptor['position']);floats(light+0x10,list(reversed(descriptor['color'])));floats(light+0x28,[descriptor['radius']])
        sp=stack+0x1f000;u.mem_write(sp,struct.pack('<3I',finish,light,1));u.reg_write(UC_X86_REG_ESP,sp)
        u.emu_start(0x499a60,finish,timeout=3000000,count=500000)
        if u.reg_read(UC_X86_REG_EIP)!=finish:raise RuntimeError('Point light function did not return')
    return [list(reversed(u.mem_read(colors+i*4,3))) for i in range(len(case['vertices']))]

def fixtures():
    vertices=[{'position':[distance,0,0],'rgb':[20,40,60]} for distance in [0,12.5,25,50,75,99.9,100,100.1]]
    light={'position':[0,0,0],'color':[240,120,60],'radius':100}
    return [{'name':'linear-distance-and-edge','vertices':vertices,'lights':[light]},
            {'name':'per-light-clamp-before-next-light','vertices':vertices,'lights':[light,{**light,'color':[-120,25,50]}]},
            {'name':'fractional-negative-truncation','vertices':[{'position':[13,7,-11],'rgb':[150,120,90]}],'lights':[{**light,'color':[-21.7,68.9,9.3]}]},
            {'name':'excluded-source-flag80','vertices':vertices,'lights':[light],'flags':128},
            {'name':'zero-radius','vertices':vertices,'lights':[{**light,'radius':0}]},
            {'name':'strict-owner-boundary','vertices':[{'position':[100,0,0],'rgb':[20,40,60]}],'lights':[light],'bounds':[100,-1,-1,200,1,1]}]

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('exe',type=Path);parser.add_argument('--output',type=Path,default=Path('evidence/native/dynamic-lights-emulated.json'));args=parser.parse_args()
    binary=args.exe.read_bytes();cases=fixtures()
    for case in cases:case['nativeRGB']=run(binary,case)
    args.output.write_text(json.dumps({'fpcw':'0x007f','fpcwEvidence':'evidence/reference/fpu-timer.txt','binarySha256':hashlib.sha256(binary).hexdigest(),'method':'Unicorn original x86 functions499a60/499be0 and CRT float-to-int; no hooks','cases':cases},indent=2)+'\n')
    print(json.dumps({'cases':len(cases),'output':str(args.output)}))
