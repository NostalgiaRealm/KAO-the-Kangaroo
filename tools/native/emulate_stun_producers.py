#!/usr/bin/env python3
"""Execute original477610 tail and41e800 handle maintenance; leaf effects captured."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary);events=[];put(0x5ab27c,0);u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 put(0x55b07c,c['gameplay']);put(0x5aaf88,c['latch']);put(0x566044,c['source']);put(0x566040,c['frame']);put(0x565934,10);put(0x566b58,11);put(0x565aa4,12);put(0x5660a8,13);put(0x557d3c,4);u.mem_write(0x578d24,struct.pack('<3f',12.5,40,-33.75));u.mem_write(0x578d1e,struct.pack('<H',33051))
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x477a10:
   k=word(sp+4);d=word(sp+8);r={'classId':k,'param2':word(d+0x38)}
   if k==45:r['flags']=word(d+0x48);put(0x5aaf88,1)
   else:r.update(position=list(struct.unpack('<3f',u.mem_read(d,12))),param1=word(d+0x34),param3=word(d+0x3c),param4=word(d+0x40))
   events.append(r);ret(7)
 u.hook_add(UC_HOOK_CODE,hook);call(0x477610);return {'events':events,'latch':word(0x5aaf88)}
def follow(binary,handle,live):
 u,put,word,ret,call=machine(binary);actor=0x20000000;u.mem_map(actor,0x1000);put(0x4cf1b0,handle);u.mem_write(actor+0x178,struct.pack('<3f',12.5,40,-30));put(actor+0x30,1);put(actor+0x94,1);events=[]
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x477220:u.mem_write(word(sp+8),bytes(104));ret(live)
  elif address==0x408660:ret()
  elif address==0x477190:events.append({'handle':word(sp+4),'position':list(struct.unpack('<3f',u.mem_read(sp+8,12)))});ret()
 u.hook_add(UC_HOOK_CODE,hook);call(0x41e800,actor);return {'handle':word(0x4cf1b0),'events':events}
def impact(binary,locked,handle,state):
 u,put,word,ret,call=machine(binary);anvil=0x20000000;u.mem_map(anvil,0x1000);boss=0x513c40;put(0x523868,0);put(0x5238b8,locked);put(0x4cf1b0,handle);u.mem_write(boss+0x60,bytes([state]));u.mem_write(boss+0x178,struct.pack('<3f',12.5,40,-30));events=[]
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x43c500:ret(100)
  elif address==0x43c540:
   for offset in[8,12]:u.mem_write(word(sp+offset),bytes(12))
   ret()
  elif address==0x407a60:ret(1)
  elif address==0x408660:ret()
  elif address==0x4764e0:
   d=word(sp+8);events.append({'classId':word(sp+4),'position':list(struct.unpack('<3f',u.mem_read(d,12))),'param2':word(d+0x38),'flags':word(d+0x48)});ret(7)
  elif address in[0x49e5c0,0x49e620]:ret(1)
 u.hook_add(UC_HOOK_CODE,hook);call(0x41da80,anvil);return {'events':events,'handle':word(0x4cf1b0),'locked':word(0x5238b8),'state':u.mem_read(boss+0x60,1)[0]}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();b=a.exe.read_bytes();cases=[]
 for source in[10,11,12,14]:
  for frame in[0,6,7,8]:
   for latch in[0,1]:
    c={'source':source,'frame':frame,'latch':latch,'gameplay':1};c['native']=run(b,c);cases.append(c)
 for source in[10,11]:
  c={'source':source,'frame':6,'latch':0,'gameplay':0};c['native']=run(b,c);cases.append(c)
 follows=[{'handle':h,'live':l,'native':follow(b,h,l)}for h in[-1,7]for l in[0,1]]
 impacts=[{'locked':l,'handle':h,'state':st,'native':impact(b,l,h,st)}for l in[0,1]for h in[-1,7]for st in[1,65]]
 Path('evidence/native/stun-producers-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(b).hexdigest(),'scope':'Original477610 tail no active groups and controlled player globals;477a10 leaf capture sets class45 latch. Original41e800 with fixed emitteranchor and descriptor leaves.','cases':cases,'follow':follows,'impacts':impacts},indent=2)+'\n');print('Captured',len(cases),'player producer cases and',len(follows),'boss follow cases')
