#!/usr/bin/env python3
"""Execute original enemy reset random clock/color draws and palette upload."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,enabled):
 u,put,word,ret,call=machine(binary);uploads=[];put(0x513c30,len(enabled));put(0x4d2d48,2)
 for i,value in enumerate(enabled):
  a=0x513c40+i*0x2e0;put(a,i,i);put(a+0x160,value);put(a+0x174,-1);put(a+0x214,15)
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x4a34b0:u.mem_write(word(sp+4),bytes(12));ret()
  elif address==0x43bdf0:uploads.append({'index':word(sp+4),'color':word(sp+8),'rngState':word(0x4cd5b8)});ret()
  elif address in[0x41d470,0x408570,0x40b420,0x43bdb0,0x43cac0,0x43d170,0x4a3ca0,0x49e5c0]:ret()
 u.hook_add(UC_HOOK_CODE,hook);call(0x40e5f0)
 return{'uploads':uploads,'actors':[{'clock':word(0x513c40+i*0x2e0+0x128),'color':word(0x513c40+i*0x2e0+0x164)} for i in range(len(enabled))],'rngState':word(0x4cd5b8)}
if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);a=p.parse_args();b=a.exe.read_bytes();cases=[]
 for enabled in[[0]*16,[1]*64,[i%3 for i in range(64)]]:
  cases.append({'enabled':enabled,'native':run(b,enabled)})
 Path('evidence/native/enemy-color-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(b).hexdigest(),'fpcw':'007f','scope':'Entire40e5f0 reset with path/model/audio/boss-init/initial-AI leaves captured. All original clock/color RNG arithmetic, palette branches and stored/uploaded colors execute unchanged.','cases':cases},indent=2)+'\n');print('Captured',sum(len(c['enabled']) for c in cases),'original actor clock/color pairs')
