#!/usr/bin/env python3
"""Execute original rdx6f fog-range, vertex packing and fog-color kernels.
Vertex upload stops before the GPU draw. This measures source quantization,
not driver interpolation or rasterized color output.
"""
import argparse,hashlib,json,math,struct
from pathlib import Path
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32,UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EAX,UC_X86_REG_FPCW,UC_X86_REG_FPSW,UC_X86_REG_FPTAG

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('dll',type=Path);a=p.parse_args();binary=a.dll.read_bytes();pe=struct.unpack_from('<I',binary,60)[0];base=struct.unpack_from('<I',binary,pe+52)[0];size=struct.unpack_from('<I',binary,pe+80)[0];count=struct.unpack_from('<H',binary,pe+6)[0];opt=struct.unpack_from('<H',binary,pe+20)[0]
 u=Uc(UC_ARCH_X86,UC_MODE_32);u.mem_map(base,(size+4095)&~4095);u.mem_write(base,binary[:4096]);u.mem_map(0x20000000,0x10000)
 for i in range(count):
  _,rva,n,off=struct.unpack_from('<4I',binary,pe+24+opt+i*40+8)
  if n:u.mem_write(base+rva,binary[off:off+n])
 def put(address,fmt,*v):u.mem_write(address,struct.pack('<'+fmt,*v))
 def read(address,fmt):return struct.unpack('<'+fmt,u.mem_read(address,struct.calcsize('<'+fmt)))
 def call(address,*args,stop=0x20000000):
  sp=0x20008000;put(sp,'I'*(len(args)+1),0x20000000,*args);u.reg_write(UC_X86_REG_ESP,sp);u.reg_write(UC_X86_REG_FPCW,0x7f);u.reg_write(UC_X86_REG_FPSW,0);u.reg_write(UC_X86_REG_FPTAG,0xffff);u.emu_start(address,stop,count=500000,timeout=3000000);assert u.reg_read(UC_X86_REG_EIP)==stop
 bits=lambda n:struct.unpack('<I',struct.pack('<f',n))[0]
 colors=[]
 def gpu(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP);colors.append(list(read(sp+8,'2I')));end=read(sp,'I')[0];u.reg_write(UC_X86_REG_EAX,0);u.reg_write(UC_X86_REG_ESP,sp+16);u.reg_write(UC_X86_REG_EIP,end)
 put(0x100bed48,'I',0x20000100);put(0x20000100,'I',0x20000200);put(0x20000258,'I',0x20000300);u.hook_add(UC_HOOK_CODE,gpu,begin=0x20000300,end=0x20000300)
 for color in[0xffbebebe,0xff1020f0,0xff1020f0,0xff000000]:call(0x10005cf0,color)
 color_states=colors.copy()
 cases=[]
 for near,far in[(0,255),(1024,2048),(1800,2500),(1024,1024),(2048,1024)]:
  call(0x10005cb0,bits(near),bits(far));coefficient=read(0x100de990,'f')[0]
  depths=[near-1,near,near+.001,near+(far-near)*.1,near+(far-near)*.25,near+(far-near)*.5,near+(far-near)*.75,far-.001,far,far+1]
  if near==0:depths.extend([.5,1.5,2.5,126.5,127.5,128.5,253.5,254.5])
  for enabled in[False,True]:
   for mode in[0,2]:
    put(0x100de168,'I',0);put(0x100de160,'I',int(enabled));put(0x100de158,'I',mode)
    for i,depth in enumerate(depths):put(0x20001000+i*32,'6f2I',10,20,depth,1,.25,.75,0xff89abcd,0)
    for entry,stop,kind in[(0x10004f30,0x100050f5,'line'),(0x100048e0,0x100053ee,'polygon')]:
     call(entry,0x20001000,len(depths),stop=stop)
     for i,depth in enumerate(depths):
      rgba,specular=read(0x100de190+i*32+16,'2I');cases.append({'kind':kind,'near':near,'far':far,'depth':read(0x20001000+i*32+8,'f')[0],'enabled':enabled,'mode':mode,'coefficient':coefficient if math.isfinite(coefficient)else None,'diffuse':rgba,'specular':specular,'fogAmountByte':255-(specular>>24)})
 blend_fog=[]
 for enabled in[False,True]:
  for mode in range(4):
   # Exercise state7 then state5 through their original dispatcher; vtable
   # SetRenderState is the only hooked leaf. Cached state is not inferred.
   for index in range(17):put(0x100de144+index*4,'I',0xffffffff)
   colors.clear();call(0x10005760,7,int(enabled));call(0x10005760,5,mode)
   blend_fog.append({'enabled':enabled,'mode':mode,'states':colors.copy()})
 result={'dllSha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f round nearest ties even','scope':__doc__,'functions':{'range':'10005cb0','lineUpload':'10004f30','polygonUpload':'100048e0 wrapper to100051f0','color':'10005cf0'},'cases':cases,'colorStates':color_states,'blendFogStates':blend_fog}
 Path('evidence/native/fog-emulated.json').write_text(json.dumps(result,separators=(',',':'))+'\n');print('Captured',len(cases),'original fog vertices and',len(color_states),'fog-color state writes and',len(blend_fog),'blend/fog state traces')
if __name__=='__main__':main()
