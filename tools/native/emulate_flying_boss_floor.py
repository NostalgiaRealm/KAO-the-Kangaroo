#!/usr/bin/env python3
"""Original flying-boss knockdown and electrical endpoint floor-result use."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
from emulate_particle_scheduler import machine

def setup(binary):
 u,put,word,ret,call=machine(binary);actor=0x30001000
 u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 def fl(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,4*n)))
 def vec(a,v):u.mem_write(a,struct.pack('<3f',*v))
 return u,put,word,ret,call,actor,fl,vec

def crossing(binary,c):
 u,put,word,ret,call,a,fl,vec=setup(binary);queries=[];events=[]
 vec(a+8,c['position']);put(a+0x254,70);put(a+0x8c,2);put(0x5238a8,3)
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x407a60:ret(1)
  elif address==0x444d60:
   p=word(sp+4);queries.append({'position':fl(p,3),'objectMask':word(sp+12),'above':fl(sp+16,1)[0]})
   if c['floor'] is not None:vec(p,[fl(p,3)[0],c['floor'],fl(p,3)[2]])
   ret(c['floor'] is not None)
  elif address==0x4764e0:events.append(word(sp+4));ret(7)
 for addr in [0x407a60,0x444d60,0x4764e0]:u.hook_add(UC_HOOK_CODE,hook,begin=addr,end=addr)
 result=call(0x41ea20,a)
 return {'result':result,'queries':queries,'events':events,'state':u.mem_read(a+0x60,1)[0],'motion':word(a+0x30),'frame':word(a+0x34),'animationSlot':word(a+0x228),'flyTimer':word(a+0x24c),'flyFloor':fl(a+0x260,1)[0],'attackPower':word(a+0x118),'crossStage':word(0x5238a8)}

def beam(binary,c):
 u,put,word,ret,call,a,fl,vec=setup(binary);queries=[];events=[];descriptor=bytearray(104)
 vec(a+8,c['position']);vec(0x578d24,c['player']);put(a+0x250,1);put(0x5ccd24,c['seed']);put(0x52383c,0);put(0x523840,7 if c['previousTarget'] else -1);put(0x4cf1bc,-1)
 if c['previousTarget']:struct.pack_into('<3f',descriptor,24,*c['previousTarget'])
 sp=0x100fe000;put(sp+0xe4,0x30000000);u.reg_write(UC_X86_REG_ESP,sp);u.reg_write(UC_X86_REG_ESI,a);u.reg_write(UC_X86_REG_EBP,a+8);u.reg_write(UC_X86_REG_EBX,0);u.reg_write(UC_X86_REG_EDI,0xffffffff)
 def hook(uc,address,size,data):
  nonlocal descriptor
  s=u.reg_read(UC_X86_REG_ESP)
  if address==0x4764e0:descriptor=bytearray(u.mem_read(word(s+8),104));events.append({'type':'spawn','target':list(struct.unpack_from('<3f',descriptor,24))});ret(7)
  elif address==0x477220:u.mem_write(word(s+8),bytes(descriptor));ret(1)
  elif address==0x444d60:
   p=word(s+4);queries.append({'position':fl(p,3),'objectMask':word(s+12),'above':fl(s+16,1)[0]})
   if c['floor'] is not None:vec(p,[fl(p,3)[0],c['floor'],fl(p,3)[2]])
   ret(c['floor'] is not None)
  elif address==0x477190:descriptor=bytearray(u.mem_read(s+8,104));events.append({'type':'update','origin':fl(s+20,3),'target':fl(s+32,3)});ret()
 for addr in [0x4764e0,0x477220,0x444d60,0x477190]:u.hook_add(UC_HOOK_CODE,hook,begin=addr,end=addr)
 u.emu_start(0x41fb9f,0x30000000,count=100000);assert u.reg_read(UC_X86_REG_EIP)==0x30000000
 return {'queries':queries,'events':events,'target':list(struct.unpack_from('<3f',descriptor,24)),'randomState':word(0x5ccd24)}

if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);args=p.parse_args();b=args.exe.read_bytes();crossings=[];beams=[]
 for y in [292,-200,123.125]:
  for floor in [None,-400,75.25]:
   c={'position':[12.5,y,-33.75],'floor':floor};c['native']=crossing(b,c);crossings.append(c)
 for previous in [None,[123,-999,456]]:
  for seed in [0,197,0xffffffff,0x99999999]:
   for distance in [0,64,64.125,1000]:
    for floor in [None,-100,75.25]:
     c={'position':[12.5,292,-33.75],'player':[12.5+distance,12,-33.75],'previousTarget':previous,'seed':seed,'floor':floor};c['native']=beam(b,c);beams.append(c)
 out={'binarySha256':hashlib.sha256(b).hexdigest(),'fpcw':'007f','scope':'Full41ea20 with crossing-volume predicate fixed true, original transform/query-result handling/transition writes. Beam endpoint tail41fb9f..41feba with explicit post-movement register/stack inputs, actual4991f0 random floats, and captured floor/descriptor/creator leaves. Movement itself is outside these fixtures.','crossings':crossings,'beams':beams}
 Path('evidence/native/flying-boss-floor-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print('Captured',len(crossings),'knockdown and',len(beams),'beam cases')
