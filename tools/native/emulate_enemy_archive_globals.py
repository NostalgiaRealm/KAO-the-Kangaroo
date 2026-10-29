#!/usr/bin/env python3
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,reset=False,mode=1):
 u,put,word,ret,call=machine(binary);header=0x20000000;u.mem_map(header,0x1000);put(header,mode);put(0x513c30,0 if reset else 2);put(0x4cd5b8,123456);u.mem_write(0x513bd4,struct.pack('<3f',12.5,40,-33.75));events=[]
 def hook(uc,address,size,data):
  if address==0x418140:
   sp=u.reg_read(UC_X86_REG_ESP);events.append({'address':hex(word(sp+4)),'bytes':word(sp+8)});ret();u.reg_write(UC_X86_REG_ESP,u.reg_read(UC_X86_REG_ESP)+8)
  elif address in[0x41d470,0x408570,0x49e5c0]:ret()
 for a in[0x418140,0x41d470,0x408570,0x49e5c0]:u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
 call(0x40e5f0 if reset else 0x40ef50,header);return{'reset':reset,'mode':mode,'rng':word(0x4cd5b8),'previous':list(struct.unpack('<3f',u.mem_read(0x513bd4,12))),'serialized':events}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();b=a.exe.read_bytes();cases=[run(b,False,0),run(b,False,1),run(b,True)]
 Path('evidence/native/enemy-archive-globals-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(b).hexdigest(),'scope':'Original40ef50 with2actors and serialization leaf captured;40e5f0 withzeroactors and boss/model/audio reset leaves disabled, checks only global RNG/previousXYZ writes.','cases':cases},indent=2)+'\n');print(cases)
