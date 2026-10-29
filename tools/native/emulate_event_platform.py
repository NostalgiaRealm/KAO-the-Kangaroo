#!/usr/bin/env python3
"""Execute original411100 platform suffix selection; capture only name lookup."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine
p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
for platform in [0,1]:
 for name in ['a_owl','a_owl$win','a_owl$WIN','a_owl$dc','a_owl$ps2','a_owl$win$dc']:
  u,put,word,ret,call=machine(binary);string=0x30002000;out=string+256;lookups=[];u.mem_write(string,name.encode()+b'\0');put(0x559c9c,platform)
  def hook(uc,address,size,data):
   if address==0x4406d0:
    ptr=word(u.reg_read(UC_X86_REG_ESP)+4);lookups.append(bytes(u.mem_read(ptr,64)).split(b'\0')[0].decode());ret(7)
  u.hook_add(UC_HOOK_CODE,hook);result=call(0x441100,out,out+4,string,0)
  cases.append({'platformFlag':platform,'object':name,'result':result,'type':word(out),'index':word(out+4),'lookups':lookups})
Path('evidence/native/event-platform-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'method':'Original411100 with4406d0 object lookup captured; original CRT string functions','cases':cases},indent=2)+'\n');print('Captured',len(cases),'native platform object selections')
