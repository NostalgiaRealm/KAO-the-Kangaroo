#!/usr/bin/env python3
"""Capture original rdx6f mode1 RGB-black key classification before packing.
No display/pixel-format/color-depth restriction is applied to converted PNGs.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EAX,UC_X86_REG_EIP

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('dll',type=Path);args=p.parse_args();b=args.dll.read_bytes();pe=struct.unpack_from('<I',b,60)[0];base=struct.unpack_from('<I',b,pe+52)[0];size=struct.unpack_from('<I',b,pe+80)[0];n=struct.unpack_from('<H',b,pe+6)[0];opt=struct.unpack_from('<H',b,pe+20)[0]
 u=Uc(UC_ARCH_X86,UC_MODE_32);u.mem_map(base,(size+4095)&~4095);u.mem_write(base,b[:4096]);u.mem_map(0x20000000,0x10000)
 for i in range(n):
  _,rva,count,offset=struct.unpack_from('<4I',b,pe+24+opt+i*40+8)
  if count:u.mem_write(base+rva,b[offset:offset+count])
 cases=[]
 for mode in [0,1,2]:
  for rgb in [[0,0,0],[1,0,0],[0,1,0],[0,0,1],[0,0,255],[127,0,0],[255,255,255]]:
   sp=0x20008000;u.mem_write(sp,struct.pack('<7I',0,*rgb,123,mode,0));u.reg_write(UC_X86_REG_ESP,sp);u.emu_start(0x10007070,0x100070a7,count=1000);assert u.reg_read(UC_X86_REG_EIP)==0x100070a7
   cases.append({'rgb':rgb,'mode':mode,'alphaInput':123,'nativePackingAlphaOrKeyMarker':u.reg_read(UC_X86_REG_EAX)})
 out={'binarySha256':hashlib.sha256(b).hexdigest(),'scope':__doc__,'entry':'10007070','stopBeforePacking':'100070a7','cases':cases}
 Path('evidence/native/texture-key-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print('Captured',len(cases),'native texture key classifications')
if __name__=='__main__':main()
