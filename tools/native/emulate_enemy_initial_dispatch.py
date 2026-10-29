#!/usr/bin/env python3
"""Capture original40e5f0 reset/initial actor dispatch ordering.
Model/path leaves and40b420 itself are captured boundaries; this fixture proves
reset-time dispatch and clock/RNG state, not the separately tested AI kernel.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,count):
 u,put,word,ret,call=machine(binary);events=[]
 put(0x513c30,count);put(0x4cd5b8,123456)
 u.mem_write(0x513bd4,struct.pack('<3f',12.5,40,-33.75))
 for index in range(count):
  a=0x513c40+index*0x2e0;put(a,index);put(a+0x174,-1);put(a+0x140,index&1)
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x4a34b0:
   index=word(sp+20);u.mem_write(word(sp+4),struct.pack('<3f',index*10,5,index*20));ret()
  elif address in[0x41d470,0x408570]:events.append({'call':hex(address)});ret()
  elif address==0x40b420:
   a=word(sp+4);events.append({'call':hex(address),'index':word(sp+8),'subtick':word(sp+12),'frame':word(a+0x34),'clock':word(a+0x128),'rngState':word(0x4cd5b8),'flags':word(a+0x140)});ret()
  elif address in[0x43bdf0,0x43bdb0,0x43cac0,0x43d170,0x4a3ca0,0x49e5c0]:ret()
 u.hook_add(UC_HOOK_CODE,hook)
 call(0x40e5f0)
 return{'count':count,'events':events,'rngState':word(0x4cd5b8),'previous':list(struct.unpack('<3f',u.mem_read(0x513bd4,12)))}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();b=a.exe.read_bytes();cases=[run(b,n) for n in[0,1,2,4,16]]
 Path('evidence/native/enemy-initial-dispatch-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(b).hexdigest(),'fpcw':'007f','scope':__doc__,'cases':cases},indent=2)+'\n');print('Captured',sum(c['count'] for c in cases),'original initial dispatches')
