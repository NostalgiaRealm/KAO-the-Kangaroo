#!/usr/bin/env python3
"""Original render allocator/traversal/model depth state, with boundary captures.

No host rendering: visibility and projection are controlled inputs, allocation
uses a mapped heap, and the renderer/model sink calls are captured. Original
496e50/4969b0/496b10/497730 control flow executes unchanged at gameplay PC24.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine
from audit_particle_helper_refs import run as references

ROOT=Path(__file__).resolve().parents[2]

def harness(binary):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x100000);cursor=0x20000000;events=[]
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=max(16,(n+15)&~15);return a
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x49a380:ret(allocate(word(sp+4)))
  elif a==0x49a740:ret()
  elif a==0x30001000:events.append(['state',word(sp+4),word(sp+8)]);ret()
  elif a==0x42ec60:raise RuntimeError('Original renderer error path')
 u.hook_add(UC_HOOK_CODE,hook);put(0x5ccda8,0x30001000)
 return u,put,word,ret,call,allocate,events

def allocation(binary):
 u,put,word,ret,call,alloc,events=harness(binary)
 slots=[call(0x4969b0,0,0,0,0)for _ in range(6)]
 for slot in [1,4]:call(0x496b10,slot)
 reused=[call(0x4969b0,0,0,0,0)for _ in range(3)]
 # An independent held-cork group changes the simulation/render mapping.
 call(0x496d80);extra=call(0x4969b0,0,0,5,0)
 mappings=[]
 for _ in range(3):
  simulation=call(0x475990);g=0x58d5a8+simulation*0xe0
  call(0x4794d0,g,0,0,*([0]*26),0,0,0,0,0,0)
  mappings.append({'simulationSlot':simulation,'renderSlot':word(g+0x68),'zeroCapacity':True})
 return {'first':slots,'released':[1,4],'reused':reused,'rendererOnlySlot':extra,'zeroCapacityMappings':mappings,'countAfterResetAndAllocations':word(0x5c8bd8)}

def traversal(binary):
 u,put,word,ret,call,alloc,events=harness(binary);rows=[];slot=-1
 visibility=[True,False,True,True];free=[False,False,True,False]
 for i in range(4):call(0x4969b0,2,2,2,2)
 for i in range(4):
  g=0x5b4bd8+i*0x50
  for offset in [0,12,24,36]:put(g+offset,2)
  for j in range(2):
   p=word(g+8)+j*36;put(p+24,i*100+j,i*100+j);u.mem_write(p+32,bytes([2,1,0,0]))
  put(g+76,int(free[i]))
 def hook(uc,a,size,data):
  nonlocal slot
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x4a5be0:
   slot=(word(sp+4)-0x5b4c08)//0x50;rows.append({'slot':slot,'visibilityQuery':True});ret(int(visibility[slot]))
  elif a==0x494f00:
   output=word(sp+4);u.mem_write(output,bytes(word(sp+16)*32));ret()
  elif a==0x43b1e0:rows.append({'slot':slot,'phase':'line','color':word(word(sp+4)+24)});ret()
  elif a in[0x4973e0,0x497900,0x497730]:
   rows.append({'slot':slot,'phase':{0x4973e0:'billboard',0x497900:'indexed',0x497730:'model'}[a],'count':word(sp+8)});ret()
 u.hook_add(UC_HOOK_CODE,hook);call(0x496e50)
 return {'visibility':visibility,'freed':free,'events':rows,'rendererStates':events,'cachedVisible':[word(0x5b4c20+i*80)for i in range(4)]}

def descriptor_order(binary):
 rows=[]
 for primitive in['billboard','indexed']:
  u,put,word,ret,call,alloc,events=harness(binary);stride=64 if primitive=='billboard' else 36;array=alloc(stride*4)
  for i,(blend,texture,active)in enumerate([(1,30,True),(2,10,True),(0,40,False),(0,20,True)]):
   p=array+stride*i
   if primitive=='billboard':
    put(p+24,texture);u.mem_write(p+28,struct.pack('<2f',16,16));put(p+52,0xff000000|i);u.mem_write(p+62,bytes([blend,int(active)]))
   else:
    vertices=alloc(64);projected=alloc(128);triangles=alloc(32)
    for n,pos in enumerate([(0,0,100),(1,0,100),(1,1,100),(0,1,100)]):u.mem_write(vertices+n*16,struct.pack('<3fI',*pos,0xff000000|i))
    for n,ids in enumerate([(0,1,2),(0,2,3)]):u.mem_write(triangles+n*16,struct.pack('<8H',ids[0],0,ids[1],0,ids[2],0,1,0))
    put(p+8,texture,4,2,triangles,vertices,projected);u.mem_write(p+32,bytes([blend,int(active)|4]))
  def hook(uc,a,size,data):
   sp=u.reg_read(UC_X86_REG_ESP)
   if a==0x4a5be0:ret(1)
   elif a==0x494f00:
    output=word(sp+4)
    for i in range(word(sp+16)):u.mem_write(output+i*32,struct.pack('<6f2I',i%2,i//2,100,.01,i%2,i//2,0,0))
    ret()
   elif a==0x439550:events.append(['draw',word(sp+8)]);ret()
  u.hook_add(UC_HOOK_CODE,hook);call(0x4973e0 if primitive=='billboard' else 0x497900,array,4)
  rows.append({'primitive':primitive,'events':events.copy()})
 return rows

def constructors(binary):
 rows=[]
 for class_id in[25,38,41,44,48]:
  u,put,word,ret,call,alloc,events=harness(binary);trace=[]
  def hook(uc,a,size,data):
   sp=u.reg_read(UC_X86_REG_ESP)
   if a==0x4794d0:
    trace.append({'simulationSlot':(word(sp+4)-0x58d5a8)//0xe0,'initializer':hex(word(sp+0x7c)),
      'capacities':{'billboard':word(sp+0x80),'line':word(sp+0x84),'model':word(sp+0x88),'indexed':word(sp+0x8c)}})
   elif a in[0x499e10,0x49e5c0,0x49e620]:ret(1)
   elif a in[0x499f90,0x499f20,0x499f60,0x49e950]:ret()
  u.hook_add(UC_HOOK_CODE,hook);record=alloc(104);put(record+0x34,8)
  result=call(0x477a10,class_id,record,0)
  for row in trace:row['renderSlot']=word(0x58d5a8+row['simulationSlot']*0xe0+0x68)
  rows.append({'classId':class_id,'resultSimulationSlot':result,'trace':trace})
 return rows

def model_states(binary):
 rows=[]
 for blend in range(4):
  for alpha in[0,127,254,255]:
   u,put,word,ret,call,alloc,events=harness(binary);array=alloc(112);model=alloc(192)
   put(model+44,0xffffffff);put(array,model);put(array+24,(alpha<<24)|0x123456);u.mem_write(array+108,bytes([blend,0x41,0,0]))
   def hook(uc,a,size,data):
    sp=u.reg_read(UC_X86_REG_ESP)
    if a==0x415c80:events.append(['backface',word(sp+8)]);ret()
    elif a==0x415d70:events.append(['draw',word(sp+16)]);ret()
   u.hook_add(UC_HOOK_CODE,hook);call(0x497730,array,1)
   rows.append({'blend':blend,'alpha':alpha,'events':events.copy()})
 return rows

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 report={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'0x007f','method':__doc__,
  'allocation':allocation(binary),'traversal':traversal(binary),'modelStates':model_states(binary),'constructors':constructors(binary),'descriptorOrder':descriptor_order(binary),
  'references':[references(binary,a)for a in[0x4969b0,0x496b10,0x496d80,0x496d10]]}
 (ROOT/'evidence/native/particle-render-order-emulated.json').write_text(json.dumps(report,indent=2)+'\n')
 print(json.dumps({k:report[k]for k in['allocation','traversal','references']},indent=2))
