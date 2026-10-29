#!/usr/bin/env python3
"""Capture original4a1ea0 depth/coefficient before rdx6f fog vertex upload."""
import argparse,hashlib,json,math,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();u,put,word,ret,call=machine(binary);records=[]
 def hook(uc,address,size,data):
  if address==0x30001000:ret();return
  sp=u.reg_read(UC_X86_REG_ESP);ptr,count=word(sp+4),word(sp+8)
  for i in range(count):
   x,y,z,rhw,uu,vv,color,_=struct.unpack('<6f2I',u.mem_read(ptr+i*32,32));records.append({'depth':z,'rhw':rhw if math.isfinite(rhw)else None,'color':color})
  ret()
 put(0x5ccda8,0x30001000)
 for address in[0x30001000,0x439550]:u.hook_add(UC_HOOK_CODE,hook,begin=address,end=address)
 cases=[]
 for coefficient in[0,.6,1,2]:
  for alpha in[254,255]:
   records.clear();u.mem_write(0x55acf0,struct.pack('<f',coefficient));depths=[100,1000,5000]
   for i,depth in enumerate(depths):u.mem_write(0x30010000+i*32,struct.pack('<5fI2f',20,30,depth,320,240,(alpha<<24)|0x808080,128,128))
   call(0x4a1ea0,0x30010000,1,len(depths));cases.append({'coefficient':struct.unpack('<f',u.mem_read(0x55acf0,4))[0],'alpha':alpha,'depths':depths,'native':records.copy()})
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':'Original4a1ea0 with only renderer-state and439550 draw leaves captured. Inputs represent already projected/clipped sky vertices; this does not execute sky construction, clipping or GPU interpolation. Null RHW records the original infinity when the coefficient is zero.','cases':cases}
 Path('evidence/native/sky-fog-emulated.json').write_text(json.dumps(result,separators=(',',':'))+'\n');print('Captured',sum(len(c['native'])for c in cases),'original sky fog-depth records')
if __name__=='__main__':main()
