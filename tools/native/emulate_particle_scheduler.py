#!/usr/bin/env python3
"""Original group allocator and traversal; capture group callback dispatch.

The selected callbacks are inert mapped RETs, so this checks manager control
flow independently of the separately emulated effect kernels. Audio output
is captured; the original random generator still fills both jitter tables.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32,UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EAX,UC_X86_REG_FPCW

def machine(binary):
 u=Uc(UC_ARCH_X86,UC_MODE_32);u.reg_write(UC_X86_REG_FPCW,0x007f)
 pe=struct.unpack_from('<I',binary,60)[0];n=struct.unpack_from('<H',binary,pe+6)[0];opt=struct.unpack_from('<H',binary,pe+20)[0]
 base=struct.unpack_from('<I',binary,pe+52)[0];size=struct.unpack_from('<I',binary,pe+80)[0]
 u.mem_map(base,(size+4095)&~4095);u.mem_write(base,binary[:4096])
 for i in range(n):
  _,rva,count,offset=struct.unpack_from('<4I',binary,pe+24+opt+i*40+8)
  if count:u.mem_write(base+rva,binary[offset:offset+count])
 stack,finish=0x10000000,0x30000000
 for address in [stack,finish]:u.mem_map(address,0x100000)
 def ints(a,*v):u.mem_write(a,struct.pack('<'+'I'*len(v),*[x&0xffffffff for x in v]))
 def word(a):return struct.unpack('<I',u.mem_read(a,4))[0]
 def returned(result=0):
  sp=u.reg_read(UC_X86_REG_ESP);target=word(sp);u.reg_write(UC_X86_REG_ESP,sp+4);u.reg_write(UC_X86_REG_EIP,target);u.reg_write(UC_X86_REG_EAX,result)
 def call(address,*args):
  sp=stack+0xff000;ints(sp,finish,*args);u.reg_write(UC_X86_REG_ESP,sp);u.emu_start(address,finish,timeout=3000000,count=1000000)
  if u.reg_read(UC_X86_REG_EIP)!=finish:raise RuntimeError(f'Native function {address:x} did not return')
  return u.reg_read(UC_X86_REG_EAX)
 ints(0x5ab27c,-1);ints(0x55b07c,0);ints(0x578de0,0)
 return u,ints,word,returned,call

def allocator(binary):
 u,put,word,ret,call=machine(binary);errors=[]
 def hook(uc,address,size,data):
  if address==0x42ec60:errors.append('pool capacity');ret()
 u.hook_add(UC_HOOK_CODE,hook)
 allocated=[call(0x475990) for _ in range(6)]
 for slot in [1,4]:put(0x58d5c0+slot*0xe0,0)
 reused=[call(0x475990) for _ in range(3)]
 for slot in range(512):put(0x58d5c0+slot*0xe0,1)
 exhausted=call(0x475990)
 return {'allocated':allocated,'freed':[1,4],'reused':reused,'highWater':word(0x5ab27c),'exhausted':exhausted,'errors':errors}

def traversal(binary,case):
 u,put,word,ret,call=machine(binary);rows=[];callback=0x30001000;u.mem_write(callback,b'\xc3')
 for i,g in enumerate(case['groups']):
  base=0x58d5a8+i*0xe0;put(base+0xc,0x4021b7 if g.get('whileSuspended') else 0)
  put(base+0x10,callback);put(base+0x18,int(g.get('active',True)));put(base+0x68,i)
  put(base+0xc4,int(g.get('always',False)));put(base+0xc8,int(g.get('fast',False)));put(base+0xcc,int(g['phase']=='render'))
  put(base+0xdc,int(g.get('dying',False)))
  put(0x5b4c20+i*0x50,int(g.get('visible',True)))
 put(0x5ab27c,len(case['groups'])-1);put(0x5581d8,int(case.get('suspended',False)))
 def hook(uc,address,size,data):
  if address==callback:
   base=word(u.reg_read(UC_X86_REG_ESP)+4);rows.append((base-0x58d5a8)//0xe0)
  elif address==0x49ea50:ret()
 u.hook_add(UC_HOOK_CODE,hook)
 calls=[]
 for tick in range(8):
  start=len(rows);call(0x477610 if tick%4==0 else 0x478f30);simulation=rows[start:]
  start=len(rows);call(0x477270,1);render=rows[start:];calls.append({'tick':tick,'simulation':simulation,'render':render})
 return calls

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);args=p.parse_args();binary=args.exe.read_bytes()
 groups=[{'phase':'simulation'},{'phase':'render'},{'phase':'simulation','fast':True},{'phase':'simulation','visible':False},
  {'phase':'simulation','visible':False,'always':True},{'phase':'render','visible':False},{'phase':'render','visible':False,'always':True},
  {'phase':'simulation','fast':True,'visible':False},{'phase':'render','fast':True},{'phase':'simulation','active':False},
  {'phase':'simulation','whileSuspended':True},{'phase':'render','whileSuspended':True},
  {'phase':'simulation','visible':False,'dying':True},{'phase':'render','visible':False,'dying':True}]
 cases=[{'name':'mixed-slot-order','groups':groups},{'name':'native-selective-suspension','groups':groups,'suspended':True}]
 for c in cases:c['native']=traversal(binary,c)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'0x007f','method':'Original475990 allocator,477610/478f30/477270 traversals; only group callback bodies and audio output captured','allocation':allocator(binary),'cases':cases}
 Path('evidence/native/particle-scheduler-emulated.json').write_text(json.dumps(result,indent=2)+'\n');print('Captured512-slot allocation and16 native simulation/render traversal pairs')
