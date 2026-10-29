#!/usr/bin/env python3
"""Execute original4a8e20 face flight and original sine initialization."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_FPCW

def run(binary,case):
    u=Uc(UC_ARCH_X86,UC_MODE_32);u.reg_write(UC_X86_REG_FPCW,0x007f)
    pe=struct.unpack_from('<I',binary,60)[0];n=struct.unpack_from('<H',binary,pe+6)[0];opt=struct.unpack_from('<H',binary,pe+20)[0]
    base=struct.unpack_from('<I',binary,pe+52)[0];size=struct.unpack_from('<I',binary,pe+80)[0]
    u.mem_map(base,(size+4095)&~4095);u.mem_write(base,binary[:4096])
    for i in range(n):
        _,rva,count,offset=struct.unpack_from('<4I',binary,pe+24+opt+i*40+8)
        if count:u.mem_write(base+rva,binary[offset:offset+count])
    stack,heap,finish=0x10000000,0x20000000,0x30000000
    for address in [stack,heap,finish]:u.mem_map(address,0x100000)
    def ints(address,values):u.mem_write(address,struct.pack('<'+'I'*len(values),*values))
    def floats(address,values):u.mem_write(address,struct.pack('<'+'f'*len(values),*values))
    def call(address,args):
        sp=stack+0xff000;ints(sp,[finish,*args]);u.reg_write(UC_X86_REG_ESP,sp)
        u.emu_start(address,finish,timeout=3000000,count=1000000)
        if u.reg_read(UC_X86_REG_EIP)!=finish:raise RuntimeError('Original face transform did not return')
    # The live table matches PC53 initialization; gameplay runs at PC24.
    u.reg_write(UC_X86_REG_FPCW,0x027f)
    call(0x401299,[])
    u.reg_write(UC_X86_REG_FPCW,0x007f)
    owner=heap;vertices=heap+512;commands=heap+4096;output=heap+8192
    floats(owner+4,case['bounds']);floats(owner+0x70,case['parameters']);ints(owner+0x38,[vertices])
    for i,p in enumerate(case['vertices']):floats(vertices+i*16,[*p,0])
    stream=struct.pack('<2H',0,len(case['strips'])*8)
    for strip in case['strips']:
        stream+=struct.pack('<2B',len(strip),255)+b''.join(struct.pack('<3H',index,0,0) for index in strip)
    u.mem_write(commands,stream);ints(owner+0x1c8,[commands]);ints(owner+0x1d0,[1]);ints(owner+0x1dc,[0])
    call(0x4a8e20,[output,owner,case['elapsed']])
    return [list(struct.unpack('<3f',u.mem_read(output+i*16,12))) for i in range(sum(len(s)-2 for s in case['strips'])*3)]

def fixtures():
    base={'bounds':[-50,-20,-50,50,80,50],'vertices':[[-40,0,-30],[30,0,-30],[30,50,40],[-40,50,40],[0,80,0]],'strips':[[0,1,2,3],[0,2,4]],'parameters':[.3,1,.2,1]}
    return [{**base,'name':f'elapsed-{t}','elapsed':t} for t in [0,1,4,31,64,128,499]]+[{**base,'name':'fractional-rate-and-tuned-flight','elapsed':29,'parameters':[.13,.7,.019,.3]}]

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('exe',type=Path);parser.add_argument('--output',type=Path,default=Path('evidence/native/object-explosion-emulated.json'));args=parser.parse_args()
    binary=args.exe.read_bytes();cases=fixtures()
    for case in cases:case['nativeVertices']=run(binary,case)
    args.output.write_text(json.dumps({'fpcw':'0x007f','sineInitializerFpcw':'0x027f','sineTableEvidence':'evidence/reference/native-sine-table-comparison.json','fpcwEvidence':'evidence/reference/fpu-timer.txt','binarySha256':hashlib.sha256(binary).hexdigest(),'method':'Original4a8e20, original sine initializer and CRT conversions executed by Unicorn with no hooks','cases':cases},indent=2)+'\n')
    print(json.dumps({'cases':len(cases),'output':str(args.output)}))
