#!/usr/bin/env python3
"""Original laser update/geometry instructions; renderer uploads/damage are captured."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32,UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EAX,UC_X86_REG_FPCW

def run(binary,case):
 u=Uc(UC_ARCH_X86,UC_MODE_32);u.reg_write(UC_X86_REG_FPCW,0x007f);pe=struct.unpack_from('<I',binary,60)[0];n=struct.unpack_from('<H',binary,pe+6)[0];opt=struct.unpack_from('<H',binary,pe+20)[0]
 base,size=struct.unpack_from('<I',binary,pe+52)[0],struct.unpack_from('<I',binary,pe+80)[0];u.mem_map(base,(size+4095)&~4095);u.mem_write(base,binary[:4096])
 for i in range(n):
  _,rva,count,offset=struct.unpack_from('<4I',binary,pe+24+opt+i*40+8)
  if count:u.mem_write(base+rva,binary[offset:offset+count])
 stack,heap,finish=0x10000000,0x20000000,0x30000000
 for address in [stack,heap,finish]:u.mem_map(address,0x100000)
 def ints(a,v):u.mem_write(a,struct.pack('<'+'I'*len(v),*v))
 def words(a,n):return list(struct.unpack('<'+'I'*n,u.mem_read(a,n*4)))
 def floats(a,v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def values(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def returned():
  sp=u.reg_read(UC_X86_REG_ESP);ret=words(sp,1)[0];u.reg_write(UC_X86_REG_ESP,sp+4);u.reg_write(UC_X86_REG_EIP,ret);u.reg_write(UC_X86_REG_EAX,0)
 def call(address,args):
  sp=stack+0xff000;ints(sp,[finish,*args]);u.reg_write(UC_X86_REG_ESP,sp);u.emu_start(address,finish,timeout=3000000,count=1000000)
  if u.reg_read(UC_X86_REG_EIP)!=finish:raise RuntimeError('Native laser did not return')
 capture={}
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x496940:
   src=words(sp+8,1)[0];capture['vertices']=[values(src+i*16,3) for i in range(8)];returned()
  elif address==0x4968c0:capture['faces'].append(words(sp+4,12)[1:]);returned()
  elif address==0x463690:capture['damage'].append(words(sp+4,3));returned()
  elif address==0x484330:returned()
 # The live sine table matches CRT precision; gameplay switches to PC24.
 u.hook_add(UC_HOOK_CODE,hook);u.reg_write(UC_X86_REG_FPCW,0x027f);call(0x401299,[]);u.reg_write(UC_X86_REG_FPCW,0x007f)
 particle,mesh=heap+512,heap+1024;ints(heap+0x14,[particle]);ints(particle+0x54,[mesh]);floats(heap+0x28,case['origin']);floats(heap+0x34,case['target']);ints(heap+0x64,[int(case['rotating'])]);ints(heap+0x88,[case['age']]);floats(0x578d24,case.get('player',[10000,10000,10000]));ints(0x566998,[0]);ints(0x513c30,[0]);result=[]
 for i in range(case.get('batches',16)):
  capture={'vertices':[],'faces':[],'damage':[]};call(0x48b200,[heap]);result.append({**capture,'phase':words(heap+0x50,1)[0],'age':words(heap+0x88,1)[0]})
 return result
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);p.add_argument('--output',type=Path,default=Path('evidence/native/lasers-emulated.json'));args=p.parse_args();binary=args.exe.read_bytes()
 cases=[{'name':name,'origin':a,'target':b,'rotating':rot,'age':age,'batches':130} for name,a,b,rot,age in [('horizontal',[0,0,0],[300,0,0],False,0),('diagonal',[-123,27,85],[491,491,-10],False,64),('vertical',[0,0,0],[0,100,0],False,127),('rotating',[20,64,20],[500,64,200],True,0)]]
 cases.append({'name':'hero-contact','origin':[-100,64,0],'target':[100,64,0],'rotating':False,'age':1,'player':[0,0,0],'batches':4})
 for case in cases:case['native']=run(binary,case)
 args.output.write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'0x007f','trigInitializationFpuControlWord':'0x027f','method':'Original48b200+48abf0+466840+sine initializer; renderer uploads, damage and impact creation captured; no enemies; measured gameplay PC24 round-to-nearest','cases':cases},indent=2)+'\n');print('Captured',sum(len(c['native']) for c in cases),'native laser batches')
