#!/usr/bin/env python3
"""Execute original glove49 / run51 particle constructors and kernels."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EDI,UC_X86_REG_FPCW
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x200000);cursor=0x20000000;sounds=[];effects=[];light={};handles={}
 def alloc(n):
  nonlocal cursor
  p=cursor;cursor+=(n+15)&~15;return p
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def values(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x49a380:ret(alloc(word(sp+4)))
  elif a==0x496250:
   board=alloc(64);u.mem_write(board+0x3f,b'\x01');ret(board)
  elif a==0x4969b0:ret(1)
  elif a==0x496c30:ret()
  elif a==0x499e10:ret(1)
  elif a==0x499f90:light['position']=values(word(sp+8),3);ret()
  elif a==0x499f20:light['color']=values(sp+8,3);ret()
  elif a==0x499f60:light['radius']=values(sp+8,1)[0];ret()
  elif a==0x4790a0:put(word(sp+4)+0x18,0);light.clear();ret()
  elif a==0x49e5c0:
   p=word(sp+4);pos=word(sp+12);handles[p]={'sample':bytes(u.mem_read(p,64)).split(b'\0')[0].decode(),'position':values(pos,3)if pos else None,'near':values(sp+16,1)[0],'far':values(sp+20,1)[0]};ret(p)
  elif a==0x49e620:sounds.append(handles[word(sp+4)]);ret(1)
  elif a==0x477a10 and word(sp+4)==30:
   p=word(sp+8);effects.append({'classId':30,'min':values(p+12,3),'max':values(p+24,3),'param1':word(p+52),'param2':word(p+56),'flags':word(p+72)});ret(9)
 u.hook_add(UC_HOOK_CODE,hook)
 put(0x5ccd24,c.get('seed',1));put(0x58cc2c,49);put(0x58cc3c,51)
 floats(0x578d24,*c.get('hero',[20,30,-40]));floats(0x565918,*c.get('glove',[100,200,-300]));p=alloc(104);floats(p,*c['position'])
 slot=call(0x477a10,c['classId'],p,0);g=0x58d5a8+slot*0xe0;rows=[]
 for step in range(c.get('steps',90)+1):
  alive=bool(word(g+0x18));particles=[]
  if alive:
   for i in range(word(g)):
    q=word(g+0x14)+i*96;b=word(q+84)
    particles.append({'position':values(q,3),'velocity':values(q+12,3),'acceleration':values(q+24,3),'age':word(q+72),'lifetime':word(q+76),'growth':values(q+60,1)[0],'color':word(q+68),'size':values(b+28,1)[0],'rgba':word(b+52),'rotation':list(struct.unpack('<3H',u.mem_read(b+56,6))),'drawPosition':values(b+12,3),'drawFlags':u.mem_read(b+63,1)[0]})
  if step in [0,1,2,3,4,8,12,20,30,40,50,60,75,90] or effects or not alive:
   rows.append({'step':step,'alive':alive,'age':word(g+136),'counter':word(g+148),'flags':word(g+100),'recordPosition':values(g+28,3),'randomState':word(0x5ccd24),'particles':particles,'light':light.copy(),'sounds':sounds.copy(),'effects':effects.copy()})
  sounds.clear();effects.clear()
  if not alive:break
  if step==c.get('finishAt'):put(g+100,c.get('finishFlag',1))
  glove=c.get('glove',[100,200,-300]);velocity=c.get('gloveVelocity',[3,2,-1]);floats(0x565918,*[a+v*(step+1)for a,v in zip(glove,velocity)])
  call(word(g+16),g)
 return {'slot':slot,'phaseFlags':[word(g+196),word(g+200),word(g+204)],'samples':rows}

def producer(binary):
 u,put,word,ret,call=machine(binary);rows=[];spawns=[]
 def hook(uc,a,size,data):
  if a==0x477a10:
   sp=u.reg_read(UC_X86_REG_ESP);p=word(sp+8);spawns.append({'classId':word(sp+4),'words':list(struct.unpack('<26I',u.mem_read(p,104)))});ret(1)
 u.hook_add(UC_HOOK_CODE,hook)
 put(0x5ab27c,0);put(0x5660a8,7);put(0x565934,100);put(0x566b58,101);put(0x565aa4,102)
 for enabled,animation,tick,count,suspended in [(1,7,t,0,0)for t in range(16)]+[(1,7,40,n,0)for n in range(8)]+[(0,7,40,0,0),(1,8,40,0,0),(1,2,40,5,0),(1,2,41,5,1),(1,7,40,0,1)]:
  put(0x55b07c,enabled);put(0x566044,animation);put(0x557d3c,tick);put(0x5ab2cc,count);put(0x5581d8,suspended);spawns.clear();call(0x477610)
  rows.append({'enabled':enabled,'animation':animation,'tick':tick,'count':count,'suspended':suspended,'afterCount':word(0x5ab2cc),'spawns':spawns.copy()})
 return rows

def glove_producer(binary,reason):
 u,put,word,ret,call=machine(binary);events=[]
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def values(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x4764e0:
   p=word(sp+8);events.append({'kind':'spawn','classId':word(sp+4),'position':values(p,3),'flags':word(p+72),'journal':word(sp+16)});ret(12)
  elif a==0x477190:events.append({'kind':'finish','handle':word(sp+4),'position':values(sp+8,3),'flags':word(sp+80)});ret()
  elif a==0x40f150:events.append({'kind':'defeat','actor':word(sp+4)});ret()
  elif a==0x40f010:
   floats(word(sp+8),300,200,700);ret(0 if reason=='lost-target'else 1)
  elif a==0x425240:ret(1 if reason=='blocked'else 0)
 u.hook_add(UC_HOOK_CODE,hook)
 u.reg_write(UC_X86_REG_FPCW,0x027f);call(0x401299);u.reg_write(UC_X86_REG_FPCW,0x007f)
 floats(0x565918,100,200,300);put(0x578e18,9);put(0x565938,40);put(0x566b80,41 if reason=='hit'else 0);put(0x566218,1)
 floats(0x566c4c,10,20,30);put(0x578d14,0)
 #465cb0's final straight-line constructor block; surrounding target and
 #arc-length selection are separately covered by emulate_glove_launch.py.
 u.reg_write(UC_X86_REG_ESP,0x100ff000);u.reg_write(UC_X86_REG_EDI,0);u.emu_start(0x466115,0x466150,count=200)
 call(0x466300)
 return {'reason':reason,'events':events,'glovePosition':values(0x565918,3),'active':word(0x566218),'flightTick':word(0x566b80)}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[{'name':'glove-trail','classId':49,'position':[0,0,0],'finishAt':24},{'name':'glove-blocked','classId':49,'position':[-120,5,600],'finishAt':3,'finishFlag':2,'seed':0x12345678},{'name':'glove-full-capacity','classId':49,'position':[10,20,30],'finishAt':60,'steps':120}, {'name':'run-smoke','classId':51,'position':[999,888,777]},{'name':'run-smoke-other-seed','classId':51,'position':[0,0,0],'hero':[-3000,420,6000],'seed':0xffffffff}]
 for c in cases:c['native']=run(binary,c)
 Path('evidence/native/glove-smoke-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':'Original477a10 dispatch,4903a0/490f50 constructors and48fd70/48fe60/490c40/490d50; original RNG/CRT execute. Renderer/heap/light/audio and child30 calls captured. 477610 producer executes with an empty original pool. Glove producer466115..466150 and complete466300 execute with target/collision/dispatch boundaries captured.','cases':cases,'producer':producer(binary),'gloveProducers':[glove_producer(binary,r)for r in ['hit','lost-target','blocked','flying']]},indent=2)+'\n');print('Captured',len(cases),'original glove/run-smoke sequences')
