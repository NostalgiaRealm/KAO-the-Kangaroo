#!/usr/bin/env python3
"""Original43cb50 camera-depth fade state and43c040 effective alpha."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine
IDENTITY=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1]

def setup(binary):
 u,put,word,ret,call=machine(binary)
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def value(a):return struct.unpack('<f',u.mem_read(a,4))[0]
 put(0x53eb78,1);floats(0x57d728,*IDENTITY);put(0x52b484,0);floats(0x52b480,0);floats(0x55b190,100);floats(0x55b198,200)
 u.hook_add(UC_HOOK_CODE,lambda *args:ret(),begin=0x45ac80,end=0x45ac80)
 return u,put,word,ret,call,floats,value

def run(binary,c):
 u,put,word,ret,call,floats,value=setup(binary);put(0x52b484,c['state']);floats(0x52b480,c['factor']);floats(0x52b33c,*c['position']);floats(0x57d728,*c['view']);put(0x52b2f8,int(c['removed']))
 call(0x43cb50,c['subtick']);return{'state':word(0x52b484),'factor':value(0x52b480)}

def timeline(binary,depths):
 u,put,word,ret,call,floats,value=setup(binary);out=[]
 for i,depth in enumerate(depths):
  floats(0x52b33c,0,0,depth);call(0x43cb50,i%4);out.append({'state':word(0x52b484),'factor':value(0x52b480)})
 return out

def alpha(binary,c):
 u,put,word,ret,call,floats,value=setup(binary);put(0x52b300,0x30001000);u.mem_write(0x52b2f8,bytes([0,c['enabled'],0,0]));u.mem_write(0x52b377,bytes([c['alpha']]));floats(0x52b480,c['factor']);put(0x5ccda8,0x30005000)
 def hook(uc,address,size,data):ret(0)
 for address in [0x30005000,0x444d60,0x4173b0,0x417410,0x4173d0,0x415ad0,0x413a60]:u.hook_add(UC_HOOK_CODE,hook,begin=address,end=address)
 call(0x43c040,0);return{'alpha':u.mem_read(0x52b378,1)[0],'pass':struct.unpack('<b',u.mem_read(0x52b2fa,1))[0]}

if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);a=p.parse_args();b=a.exe.read_bytes();cases=[];alphas=[]
 for state,factor in [(0,0),(1,0),(1,1),(2,0),(2,.995),(2,1),(3,1),(3,.005),(3,0)]:
  for depth in [99,100,150,200,201]:
   for sub in range(4):
    c={'state':state,'factor':factor,'position':[12.5,-4,depth],'view':IDENTITY,'subtick':sub,'removed':False};c['native']=run(b,c);cases.append(c)
 for removed in [False,True]:
  c={'state':0,'factor':.25,'position':[300,25,-901],'view':[.7,0,.7,0,0,1,.2,0,-.7,0,.7,0,20,40,700,1],'subtick':0,'removed':removed};c['native']=run(b,c);cases.append(c)
 sequences=[[201]+[99]*110+[201]*110,[99]+[201]*40+[99]*110+[201]*110];sequences=[{'depths':s,'native':timeline(b,s)} for s in sequences]
 for alpha_value in [0,1,128,254,255]:
  for factor in [0,.005,.01,.25,.5,.995,1]:
   c={'alpha':alpha_value,'factor':factor,'enabled':1};c['native']=alpha(b,c);alphas.append(c)
 out={'binarySha256':hashlib.sha256(b).hexdigest(),'fpcw':'007f','scope':'Full43cb50 with no particle/light/sound attachments and sound-output leaf captured. Original43d090 view transform, phase and factor execute for each subtick. Full43c040 alpha/pass setup with renderer/model/floor leaves captured; model reports no geometry afterward, so final pass field is not used as a draw assertion.','cases':cases,'sequences':sequences,'alphas':alphas}
 Path('evidence/native/character-fade-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print('Captured',len(cases),'steps,',sum(len(s['depths'])for s in sequences),'sequential ticks and',len(alphas),'alpha products')
