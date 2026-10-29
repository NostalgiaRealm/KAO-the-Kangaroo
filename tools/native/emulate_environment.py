#!/usr/bin/env python3
"""Execute light32 and wind29 source kernels with light-manager outputs captured."""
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
 def ret():
  sp=u.reg_read(UC_X86_REG_ESP);target=words(sp,1)[0];u.reg_write(UC_X86_REG_ESP,sp+4);u.reg_write(UC_X86_REG_EIP,target);u.reg_write(UC_X86_REG_EAX,0)
 def call(address,args):
  sp=stack+0xff000;ints(sp,[finish,*args]);u.reg_write(UC_X86_REG_ESP,sp);u.emu_start(address,finish,timeout=3000000,count=1000000)
  if u.reg_read(UC_X86_REG_EIP)!=finish:raise RuntimeError('Native environment function did not return')
 output={'radius':0,'color':[0,0,0],'removed':False}
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x499f90:ret()
  elif address==0x499f60:output['radius']=values(sp+8,1)[0];ret()
  elif address==0x499f20:output['color']=values(sp+8,3);ret()
  elif address==0x4790a0:output['removed']=True;ret()
 u.hook_add(UC_HOOK_CODE,hook)
 if case['classId']==29:
  desc=bytearray(104);struct.pack_into('<3f',desc,12,*case['min']);struct.pack_into('<3f',desc,24,*case['max']);struct.pack_into('<I',desc,64,case['param4']);call(0x485850,list(struct.unpack('<26I',desc)));return values(0x57e5b4,3)
 ints(heap+0x50,[case[k] for k in ['param1','param2','param3','param4','color','flags']]);floats(heap+0x1c,case['min']);ints(heap+0x98,[0]);rows=[]
 for i in range(case['batches']):
  call(0x486950,[heap]);rows.append({**output,'age':words(heap+0x88,1)[0]})
  if output['removed']:break
 return rows
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);args=p.parse_args();binary=args.exe.read_bytes()
 base={'classId':32,'min':[1,2,3],'max':[4,5,6],'param1':1024,'param2':0,'param3':100,'param4':120,'color':16584206,'batches':260}
 cases=[{**base,'flags':i,'name':['one-shot','retain','pulsing'][i]} for i in range(3)]
 cases+=[{**base,'flags':1,'param2':100,'param3':99,'param4':1,'name':'hold-99-percent'}]
 cases+=[{'classId':29,'name':name,'min':a,'max':b,'param4':amount} for name,a,b,amount in [('wind-up',[0,0,0],[0,1000,0],2000),('wind-diagonal',[10,20,30],[-50,80,100],1000),('wind-stop',[0,0,0],[100,100,100],0),('wind-degenerate',[1,2,3],[1,2,3],2000)]]
 for c in cases:c['native']=run(binary,c)
 Path('evidence/native/environment-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'0x007f','method':'Unicorn original light486950 and wind485850, light-manager setters/removal captured; measured gameplay PC24 round-to-nearest','cases':cases},indent=2)+'\n');print('Captured',len(cases),'environment cases')
