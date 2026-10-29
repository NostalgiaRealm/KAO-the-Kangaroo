#!/usr/bin/env python3
"""Execute original class24 allocation, transforms, RNG and color/lifetime code."""
import argparse, hashlib, json, struct
from pathlib import Path
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_EAX, UC_X86_REG_FPCW

def run(binary, case):
 u=Uc(UC_ARCH_X86,UC_MODE_32);pe=struct.unpack_from('<I',binary,60)[0];n=struct.unpack_from('<H',binary,pe+6)[0];opt=struct.unpack_from('<H',binary,pe+20)[0]
 base,size=struct.unpack_from('<I',binary,pe+52)[0],struct.unpack_from('<I',binary,pe+80)[0];u.mem_map(base,(size+4095)&~4095);u.mem_write(base,binary[:4096])
 for i in range(n):
  _,rva,count,offset=struct.unpack_from('<4I',binary,pe+24+opt+i*40+8)
  if count:u.mem_write(base+rva,binary[offset:offset+count])
 stack,heap,finish=0x10000000,0x20000000,0x30000000
 for address in [stack,heap,finish]:u.mem_map(address,0x100000)
 def ints(a,v):u.mem_write(a,struct.pack('<'+'I'*len(v),*[x&0xffffffff for x in v]))
 def words(a,n):return list(struct.unpack('<'+'I'*n,u.mem_read(a,n*4)))
 def floats(a,v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def values(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 cursor=heap;sounds=[];angles=[]
 def allocate(count):
  nonlocal cursor
  result=cursor;cursor+=(count+15)&~15;return result
 def returned(value=0):
  sp=u.reg_read(UC_X86_REG_ESP);ret=words(sp,1)[0];u.reg_write(UC_X86_REG_ESP,sp+4);u.reg_write(UC_X86_REG_EIP,ret);u.reg_write(UC_X86_REG_EAX,value)
 def call(address,args):
  sp=stack+0xff000;ints(sp,[finish,*args]);u.reg_write(UC_X86_REG_ESP,sp);u.emu_start(address,finish,timeout=3000000,count=1000000)
  if u.reg_read(UC_X86_REG_EIP)!=finish:raise RuntimeError(f'Native class24 did not return: {u.reg_read(UC_X86_REG_EIP):x}')
  return u.reg_read(UC_X86_REG_EAX)
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:returned(allocate(words(sp+4,1)[0]))
  elif address==0x4969b0:
   # Rendering pool setup is a boundary;496610 and496710 execute unchanged.
   ints(0x5b4bfc,[0,64,allocate(64*112)]);returned(0)
  elif address in [0x496c30,0x474cf0]:returned()
  elif address==0x49e620:sounds.append({'handle':words(sp+4,1)[0],'args':words(sp+8,5)});returned(17)
  elif address==0x4790a0:ints(words(sp+4,1)[0]+0x18,[0]);returned()
  elif address in [0x42d0c0,0x42d230]:angles.append(words(sp+8,1)[0]&65535)
 u.hook_add(UC_HOOK_CODE,hook)
 # Live table matches53-bit initialization; gameplay is measured24-bit.
 u.reg_write(UC_X86_REG_FPCW,0x027f);call(0x401299,[]);u.reg_write(UC_X86_REG_FPCW,0x007f)
 ints(0x5ccd24,[case['seed']]);ints(0x5a95b0,[24]);floats(0x578d24,case['player']);ints(0x578d1c,[(case['yaw']&65535)<<16]);ints(0x58d130,[0x12345678])
 descriptor=bytearray(104);r=case['record'];struct.pack_into('<9f',descriptor,0,*r['min'],*r['min'],*r['max'])
 for off,key in [(0x34,'param1'),(0x38,'param2'),(0x3c,'param3'),(0x40,'param4'),(0x44,'color'),(0x48,'flags')]:struct.pack_into('<I',descriptor,off,r.get(key,0))
 if case.get('dispatch')=='named':index=call(0x484330,[*struct.unpack('<26I',descriptor),0])
 else:
  pointer=allocate(104);u.mem_write(pointer,bytes(descriptor));index=call(0x477a10,[24,pointer,0])
 assert index==0
 samples=[];group=0x58d5a8
 for step in range(47):
  alive=words(group+0x18,1)[0]!=0
  if step in [0,1,2,4,15,30,44,45,46]:
   particles=[]
   if alive:
    for i in range(words(group,1)[0]):
     p=words(group+0x14,1)[0]+i*0x60;b=words(p+0x54,1)[0]
     particles.append({'offset':values(p,3),'rgba':words(b+0x18,1)[0],'blendMode':u.mem_read(b+0x6c,1)[0],'drawFlags':u.mem_read(b+0x6d,1)[0],'transformHeader':words(b+0x24,1)[0],'matrix':values(b+0x28,16),'angles':angles[i*2:i*2+2] if step else []})
   samples.append({'step':step,'alive':alive,'age':words(group+0x88,1)[0],'randomState':words(0x5ccd24,1)[0],'particles':particles,'sounds':sounds.copy(),'phaseFlags':words(group+0xc4,3)})
  sounds.clear();angles.clear()
  if not alive:break
  floats(0x578d24,[p+v*(step+1) for p,v in zip(case['player'],case['velocity'])]);call(0x484040,[group])
 return samples

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);p.add_argument('--output',type=Path,default=Path('evidence/native/electric-hurt-emulated.json'));a=p.parse_args();binary=a.exe.read_bytes()
 record={'classId':24,'min':[10,20,30],'max':[0,0,0],'param1':16,'flags':1}
 cases=[{'name':f'yaw-{yaw:04x}-{dispatch}','seed':seed,'yaw':yaw,'player':[-3024.125,136.5,-6500.75],'velocity':[.75,-.125,1.5],'record':{**record,'flags':flags},'dispatch':dispatch} for yaw,seed,flags,dispatch in [(0,1,1,'dynamic'),(0x1234,12345,0,'dynamic'),(0x4000,0x12345678,1,'named'),(0x8000,0xffffffff,2,'dynamic'),(0xffff,0x80000000,0,'named')]]
 for c in cases:c['native']=run(binary,c)
 a.output.write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'0x007f','trigInitializationFpcw':'0x027f','method':'Original477a10/484330 constructors,4794d0 group allocation,483f00 initialization,484040 updates,496610 mesh-instance initialization,496710 transform copy, matrix helpers, RNG and CRT execute unchanged. Hooks provide heap/render pool storage, capture sound and remove completed groups. No original host process is launched.','cases':cases},indent=2,allow_nan=False)+'\n');print('Captured',len(cases),'original class24 cases')
