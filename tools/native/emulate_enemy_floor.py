#!/usr/bin/env python3
"""Execute original40b420 floor tail including successful/missed flying probes."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary);actor=0x30001000;queries=[]
 def floats(a,*values):u.mem_write(a,struct.pack('<'+'f'*len(values),*values))
 def values(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,4*n)))
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x43c500:ret(60)
  elif address==0x444d60:
   p=word(sp+4);queries.append({'position':values(p,3),'objectMask':word(sp+12),'above':values(sp+16,1)[0]})
   if c['found']:floats(p+4,c['floor'])
   ret(int(c['found']))
  elif address in[0x43bdb0,0x43be50,0x40b1d0]:ret()
 u.hook_add(UC_HOOK_CODE,hook)
 floats(actor+8,12,c['y'],-34);u.mem_write(actor+0x60,b'\x08');put(actor+0x58,100);put(actor+0x120,c['gravity']);put(actor+0x124,c['type']);put(actor+0x128,c['clock']);floats(actor+0x12c,c['bobScale'])
 try:call(0x40b420,actor,0,c['subtick'])
 except Exception as e:raise RuntimeError(f'{c} at{u.reg_read(UC_X86_REG_EIP):08x}')from e
 return {'position':values(actor+8,3),'queries':queries}

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);args=p.parse_args();binary=args.exe.read_bytes();cases=[]
 for kind,gravity in [(0,0),(0,1),(1,0),(1,1)]:
  for found in [False,True]:
   for sub in [0,1,2,3]:
    c={'type':kind,'gravity':gravity,'found':found,'subtick':sub,'clock':317,'bobScale':.5,'y':230,'floor':123};c['native']=run(binary,c);cases.append(c)
 for clock in [0,1,17,95,128,250,400,511,512,700,999,1023]:
  for scale in [0,.005,.25,1]:
   for found in [False,True]:
    c={'type':1,'gravity':0,'found':found,'subtick':0,'clock':clock,'bobScale':scale,'y':-243,'floor':-350};c['native']=run(binary,c);cases.append(c)
 out={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':'Original40b420 entered with state8 to bypass AI/animation changes; floor-result and model callbacks captured. Entire floor branch and native sin/cos/bob arithmetic execute unchanged.','cases':cases}
 Path('evidence/native/enemy-floor-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print('Captured',len(cases),'original floor/bob results')
if __name__=='__main__':main()
