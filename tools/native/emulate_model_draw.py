#!/usr/bin/env python3
"""Execute original414840/4142f0 command alpha, pass masks and cull states.
Projected vertices are controlled in-front records; renderer draw/state leaves
are captured. Does not emulate driver culling, clipping or actor owner loops.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_FPSW,UC_X86_REG_FPTAG
from emulate_particle_scheduler import machine

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();u,put,word,ret,call=machine(binary);model,commands,vertices=0x30010000,0x30020000,0x30030000;draws=[];states=[]
 u.reg_write(UC_X86_REG_FPSW,0);u.reg_write(UC_X86_REG_FPTAG,0xffff)
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x30001000:states.append([word(sp+4),word(sp+8)]);ret();return
  ptr,count=word(sp+4),word(sp+8);draws.append({'mode':'fan'if address==0x439550 else'strip','alpha':word(ptr+24)>>24,'count':count,'firstVertex':int(struct.unpack('<f',u.mem_read(ptr,4))[0])});ret()
 put(0x5ccda8,0x30001000)
 for address in[0x30001000,0x439550,0x43a3f0]:u.hook_add(UC_HOOK_CODE,hook,begin=address,end=address)
 alphas=[255,165,0,76];raw=b''
 for i,alpha in enumerate(alphas):
  raw+=struct.pack('<bB',3 if i%2==0 else-3,alpha)+b''.join(struct.pack('<HBB',i*3+k,0,0)for k in range(3))
  for k in range(3):u.mem_write(vertices+(i*3+k)*32,struct.pack('<6f2I',0,0,100,1,float(i*3+k),float(k),0,0xff123456))
 u.mem_write(commands,raw);put(model+0x18,vertices);put(model+0x50,2);put(model+0x54,2);put(model+0x5c,commands);u.mem_write(0x4dfa41,b'\x01')
 cases=[]
 for flags in[0,1,2,3]:
  for reflected in[0,1]:
   for alpha in[0,1,127,254,255]:
    for mask in[1,2,3]:
     draws.clear();states.clear();put(model+0xa0,flags);call(0x414840,model,reflected,alpha,mask);cases.append({'flags':flags,'reflected':reflected,'actorAlpha':alpha,'mask':mask,'draws':draws.copy(),'states':states.copy()})
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'scope':__doc__,'fpcw':'007f','commandAlphas':alphas,'cases':cases};Path('evidence/native/model-draw-emulated.json').write_text(json.dumps(result,separators=(',',':'))+'\n');print('Captured',len(cases),'original model command draws')
if __name__=='__main__':main()
