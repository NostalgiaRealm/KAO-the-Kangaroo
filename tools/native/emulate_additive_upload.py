#!/usr/bin/env python3
"""Execute original rdx6f line/polygon diffuse upload before the GPU boundary.
Inputs exercise every channel/alpha pair plus fog-threshold and mixed colors.
This is vertex conversion evidence, not a rasterized pixel comparison.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_FPCW,UC_X86_REG_FPSW,UC_X86_REG_FPTAG

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('dll',type=Path);a=p.parse_args();binary=a.dll.read_bytes();pe=struct.unpack_from('<I',binary,60)[0];base=struct.unpack_from('<I',binary,pe+52)[0];size=struct.unpack_from('<I',binary,pe+80)[0];count=struct.unpack_from('<H',binary,pe+6)[0];opt=struct.unpack_from('<H',binary,pe+20)[0]
 u=Uc(UC_ARCH_X86,UC_MODE_32);u.mem_map(base,(size+4095)&~4095);u.mem_write(base,binary[:4096]);u.mem_map(0x20000000,0x10000)
 for i in range(count):
  _,rva,n,off=struct.unpack_from('<4I',binary,pe+24+opt+i*40+8)
  if n:u.mem_write(base+rva,binary[off:off+n])
 def put(address,fmt,*v):u.mem_write(address,struct.pack('<'+fmt,*v))
 def read(address,fmt):return struct.unpack('<'+fmt,u.mem_read(address,struct.calcsize('<'+fmt)))
 def call(address,*args,stop):
  sp=0x20008000;put(sp,'I'*(len(args)+1),0x20000000,*args);u.reg_write(UC_X86_REG_ESP,sp);u.reg_write(UC_X86_REG_FPCW,0x7f);u.reg_write(UC_X86_REG_FPSW,0);u.reg_write(UC_X86_REG_FPTAG,0xffff);u.emu_start(address,stop,count=1000000,timeout=3000000);assert u.reg_read(UC_X86_REG_EIP)==stop
 def upload(colors,kind='polygon',visibility=255,enabled=False,mode=1):
  put(0x100de168,'I',0);put(0x100de160,'I',int(enabled));put(0x100de158,'I',mode)
  put(0x100de994,'f',0);put(0x1001e468,'f',255);put(0x100de990,'f',1)
  for i,rgba in enumerate(colors):put(0x20001000+i*32,'6f2I',10,20,255-visibility,1,.25,.75,rgba,0)
  entry,stop=(0x10004f30,0x100050f5)if kind=='line'else(0x100048e0,0x100053ee)
  call(entry,0x20001000,len(colors),stop=stop)
  return [read(0x100de190+i*32+16,'I')[0]for i in range(len(colors))]
 grid=[]
 for alpha in range(256):
  row=[]
  for start in range(0,256,64):
   colors=[(alpha<<24)|(channel*0x10101)for channel in range(start,start+64)]
   result=upload(colors);assert result==upload(colors,'line');row.extend(result)
  grid.append(row)
 cases=[]
 for kind in['line','polygon']:
  for enabled in[False,True]:
   for visibility in[0,1,2,31,32,63,64,65,127,254,255]:
    for mode in[0,1,2,3]:
     inputs=[0,0x01010101,0x01808080,0x7f89abcd,0x80646eff,0xfeffffff,0xff010305,0xff020406,0xffffffff,0x55f08001]
     outputs=upload(inputs,kind,visibility,enabled,mode)
     cases.extend({'kind':kind,'fogEnabled':enabled,'visibility':visibility,'mode':mode,'input':c,'output':d}for c,d in zip(inputs,outputs))
 result={'dllSha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f round nearest ties even','scope':__doc__,'functions':{'lineUpload':'10004f30','polygonUpload':'100048e0 wrapper to100051f0'},'constants':{'alphaScale':read(0x10018050,'d')[0],'fogScale':read(0x10018070,'d')[0],'channelBias':read(0x1001e530,'f')[0]},'grid':grid,'cases':cases}
 Path('evidence/native/additive-upload-emulated.json').write_text(json.dumps(result,separators=(',',':'))+'\n');print('Captured65536 channel/alpha pairs in both sinks and',len(cases),'fog/mode/color vertices')
if __name__=='__main__':main()
