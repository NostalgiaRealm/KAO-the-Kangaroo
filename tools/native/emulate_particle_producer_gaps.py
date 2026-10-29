#!/usr/bin/env python3
"""Execute source producer gates, descriptor writes and native no-op dispatch."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
from emulate_particle_scheduler import machine

def setup(binary):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x10000);u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,4*n)))
 def vector(a,v):u.mem_write(a,struct.pack('<3f',*v))
 return u,put,word,ret,call,floats,vector

def noop(binary,entry,cls):
 u,put,word,ret,call,fl,vec=setup(binary);events=[]
 def hook(uc,a,n,d):
  if a==0x42ec60:events.append('undefined-class');ret()
  elif a==0x4380c0:events.append('demo-record');ret()
 for a in[0x42ec60,0x4380c0]:u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
 result=call(entry,cls,0x20000000,0,1)
 return {'return':result,'events':events,'highWater':word(0x5ab27c),'activeCount':sum(word(0x58d5c0+i*224)!=0 for i in range(512)),'classByte':u.mem_read(0x5a95b0,1)[0]}

def hazard(binary,c):
 u,put,word,ret,call,fl,vec=setup(binary);actor=0x513c40;events=[];put(0x513c30,1);put(actor+0x1e8,c['destroyable']);u.mem_write(actor+0x60,bytes([c['state']]));vec(actor+8,[12.5,24,-37.25])
 def hook(uc,a,n,d):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x4920f0:ret(c['hit'])
  else:events.append({'classId':word(sp+4),'state':u.mem_read(actor+0x60,1)[0],'noRespawn':word(actor+0x2ac)});ret()
 for a in[0x4920f0,0x409560]:u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
 call(0x474830,0x20000000,0x20000010,struct.unpack('<I',struct.pack('<f',c['height']))[0]);return{'events':events,'state':u.mem_read(actor+0x60,1)[0],'noRespawn':word(actor+0x2ac)}

def animation(binary,c):
 u,put,word,ret,call,fl,vec=setup(binary);actor=0x20000000;events=[];vec(actor+8,c['position']);put(actor+0x210,c['type']);put(actor+0x228,c['slot']);put(actor+0x34,c['frame']);put(actor+0x18,c['yawIndex']);put(0x523844,*c['cooldowns'])
 def hook(uc,a,n,d):
  sp=u.reg_read(UC_X86_REG_ESP);descriptor=word(sp+8);events.append({'classId':word(sp+4),'position':fl(descriptor,3),'scale':fl(descriptor+48,1)[0],**{f'param{i+1}':word(descriptor+52+i*4) for i in range(4)}});ret(7)
 u.hook_add(UC_HOOK_CODE,hook,begin=0x4764e0,end=0x4764e0);call(0x421560,actor);return{'events':events,'cooldowns':[word(0x523844+i*4) for i in range(3)]}

def rain_start(binary,c):
 u,put,word,ret,call,fl,vec=setup(binary);actor=0x20000000;events=[];vec(actor+8,c['position']);put(actor+0x60,1);put(0x4cf1c4,0);put(0x5ccd24,197)
 def hook(uc,a,n,d):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a in[0x41efe0,0x407b50,0x41ea20]:ret(0)
  elif a==0x444d60:
   p=word(sp+4);events.append({'type':'floor','position':fl(p,3),'objectMask':word(sp+12)})
   if c['floor'] is not None:vec(p,[fl(p,3)[0],c['floor'],fl(p,3)[2]])
   ret(c['floor'] is not None)
  elif a==0x4764e0:
   p=word(sp+8);events.append({'type':'spawn','classId':word(sp+4),'min':fl(p+12,3),'max':fl(p+24,3),'param1':word(p+52),'color':word(p+68),'flags':word(p+72)});ret(7)
 for a in[0x41efe0,0x407b50,0x41ea20,0x444d60,0x4764e0]:u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
 call(0x41f1f0,actor);return{'events':events,'handle':word(0x4cf1bc)}

def rain_update(binary,c):
 u,put,word,ret,call,fl,vec=setup(binary);actor=0x20000000;events=[];vec(actor+8,c['position']);put(0x4cf1bc,7)
 sp=0x100fe000;put(sp+0xe4,0x30000000);vec(sp+0xb0,c['previous']);u.reg_write(UC_X86_REG_ESP,sp);u.reg_write(UC_X86_REG_EBP,actor+8);u.reg_write(UC_X86_REG_EBX,0);u.reg_write(UC_X86_REG_EDI,0xffffffff)
 def hook(uc,a,n,d):
  s=u.reg_read(UC_X86_REG_ESP)
  if a==0x477220:u.mem_write(word(s+8),bytes(104));ret(c['live'])
  elif a==0x444d60:
   p=word(s+4);events.append({'type':'floor','position':fl(p,3),'objectMask':word(s+12)})
   if c['floor'] is not None:vec(p,[fl(p,3)[0],c['floor'],fl(p,3)[2]])
   ret(c['floor'] is not None)
  elif a==0x477190:p=s+8;events.append({'type':'update','handle':word(s+4),'min':fl(p+12,3),'max':fl(p+24,3),'velocity':fl(p+36,3)});ret()
 for a in[0x477220,0x444d60,0x477190]:u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
 u.emu_start(0x41fd95,0x30000000,count=100000);assert u.reg_read(UC_X86_REG_EIP)==0x30000000
 return{'events':events}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);args=p.parse_args();b=args.exe.read_bytes()
 noops=[{'entry':hex(e),'classId':i,'native':noop(b,e,i)} for e in[0x4764e0,0x477a10] for i in[2,12,20,27]]
 hazards=[]
 for state in[1,5,6,255]:
  for hit in[0,1]:
   for destroyable in[0,1]:
    for height in[32,40,70]:
     c={'state':state,'hit':hit,'destroyable':destroyable,'height':height};c['native']=hazard(b,c);hazards.append(c)
 animations=[]
 for typ,slot,frame in[(1,4,10),(1,6,32),(6,4,5),(3,5,8),(7,4,10),(1,4,9)]:
  for yaw in[0,1234,4096,8191]:
   for cooldowns in[[0,0,0],[1,1,1],[2,2,2],[32,32,32]]:
    c={'type':typ,'slot':slot,'frame':frame,'yawIndex':yaw,'cooldowns':cooldowns,'position':[12.5,24,-37.25]};c['native']=animation(b,c);animations.append(c)
 starts=[];updates=[]
 for floor in[None,-100,275]:
  c={'position':[12.5,292,-33.75],'floor':floor};c['native']=rain_start(b,c);starts.append(c)
  for live in[0,1]:
   c={'position':[12.5,292,-33.75],'previous':[10.25,293.25,-40],'floor':floor,'live':live};c['native']=rain_update(b,c);updates.append(c)
 result={'binarySha256':hashlib.sha256(b).hexdigest(),'fpuControlWord':'007f','scope':'Original dispatchers for undefined/no-op IDs with error/demo leaves captured;474830 gate with collision/helper leaves captured;421560 full original descriptor/trig/cooldowns;41f1f0 rain transition with contact/cloud/crossing disabled and floor/creator captured;41fd95..41feba tail with explicit original local/register inputs and query/setter captured. Undefined unused descriptor bytes excluded.','noops':noops,'hazards':hazards,'animations':animations,'rainStart':starts,'rainUpdate':updates}
 Path('evidence/native/particle-producer-gaps-emulated.json').write_text(json.dumps(result,indent=2)+'\n');print('Captured8dispatch,96hazard,96animation,3rainstart,6rainupdate cases')
