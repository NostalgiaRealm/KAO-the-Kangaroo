#!/usr/bin/env python3
"""Unchanged original class11 constructor/initializer/update; controlled renderer/heap/light interfaces."""
import argparse,hashlib,json,struct,math
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine
SHA='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
def run(binary,case):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x100000);cursor=0x20001000;light={};dead=False;allocations=0;bounds=[]
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,address,size,data):
  nonlocal dead,allocations
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:ret(allocate(word(sp+4)))
  elif address==0x496610:
   a=allocate(112);u.mem_write(a+0x6c,b'\x01\x01');put(a+0x18,0xffffffff);put(a+0x20,0x3f800000);ret(a)
  elif address==0x4969b0:ret(1)
  elif address==0x496c30:bounds.append({'min':floats(word(sp+8),3),'max':floats(word(sp+12),3)});ret()
  elif address==0x492d00:ret()
  elif address==0x499e10:allocations+=1;ret(case.get('lightHandle',0))
  elif address==0x499f90:light['position']=floats(word(sp+8),3);ret()
  elif address==0x499f20:light['color']=floats(sp+8,3);ret()
  elif address==0x499f60:light['radius']=floats(sp+8,1)[0];ret()
  elif address==0x4790a0:dead=True;ret()
 u.hook_add(UC_HOOK_CODE,hook)
 r=case['record'];d=bytearray(104);struct.pack_into('<9f',d,0,*r['min'],*r['min'],*r['max'])
 for offset,key in [(0x34,'param1'),(0x38,'param2'),(0x3c,'param3'),(0x40,'param4'),(0x44,'color'),(0x48,'flags')]:struct.pack_into('<I',d,offset,r.get(key,0)&0xffffffff)
 put(0x5ccd24,case.get('seed',1));put(0x5a95b0,11);put(0x5a95b4,4);u.mem_write(0x20000000,bytes(d))
 entry=case.get('entry','direct')
 index=call(0x47ea50,*struct.unpack('<26I',d))if entry=='direct' else call(0x4764e0 if entry=='primary' else 0x477a10,11,0x20000000,0,1)
 group=0x58d5a8+index*0xe0;rows=[]
 def sample(step):
  p=word(group+0x14);b=word(p+0x54)
  return dict(step=step,age=word(group+0x88),randomState=word(0x5ccd24),dead=dead,light=light.copy(),particle=dict(position=floats(p,3),velocity=floats(p+12,3),acceleration=floats(p+24,3),ceiling=floats(p+0x34,1)[0],age=word(p+0x48),color=word(p+0x44),scale=floats(b+0x20,1)[0],drawPosition=floats(b+4,3),rgba=word(b+0x18),rotation=list(struct.unpack('<3H',u.mem_read(b+0x10,6))),drawFlags=u.mem_read(b+0x6d,1)[0]))
 rows.append(sample(0))
 for step in range(1,case.get('batches',40)+1):
  call(0x47e730,group);rows.append(sample(step))
  if dead:break
 return dict(allocations=allocations,lightHandle=word(group+0x98),bounds=bounds,samples=rows)
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);p.add_argument('--out',type=Path,required=True);a=p.parse_args();binary=a.exe.read_bytes();assert hashlib.sha256(binary).hexdigest()==SHA
 r=dict(classId=11,min=[-100,40,-20],max=[160,120,90],param1=0,param2=160,param3=16,param4=128,color=0x12abef,flags=0)
 cases=[dict(name='rising-recycle-light',record=r,batches=45),dict(name='one-shot-top-crossing',record={**r,'flags':1},seed=0xaabbccdd,batches=30),dict(name='no-light',record={**r,'param2':0},seed=1234,batches=24),dict(name='exhausted-light',record=r,lightHandle=0xffffffff,batches=12),dict(name='fractional-wide-height',record={**r,'min':[1.125,-12.34567,9.875],'max':[2.25,211.2233,10.25],'param2':333,'param3':39,'param4':287},seed=0xffffffff,batches=70),dict(name='descending-size-unsigned-wrap',record={**r,'param3':128,'param4':16},batches=12),dict(name='equal-ceiling-recycle',record={**r,'max':[160,40,90]},batches=3),dict(name='reversed-ceiling-remove',record={**r,'max':[160,20,90],'flags':1},batches=3),dict(name='primary-dispatch',record=r,entry='primary',batches=12),dict(name='internal-dispatch',record=r,entry='internal',batches=12)]
 for c in cases:c['native']=run(binary,c)
 result=dict(binary_sha256=SHA,fpcw='007f',scope=__doc__,cases=cases)
 def safe(v):
  if isinstance(v,float)and not math.isfinite(v):return 'NaN' if math.isnan(v)else 'Infinity' if v>0 else '-Infinity'
  if isinstance(v,dict):return {k:safe(x)for k,x in v.items()}
  if isinstance(v,list):return [safe(x)for x in v]
  return v
 with a.out.open('x')as out:json.dump(safe(result),out,indent=2,allow_nan=False);out.write('\n')
 print(json.dumps(dict(output=str(a.out),cases=len(cases),samples=sum(len(c['native']['samples'])for c in cases))))
