#!/usr/bin/env python3
"""Execute45f4b0 through its abyss counter decision; floor query is controlled.
Original object-bound scan and4a09f0 sea query execute unchanged at PC24.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary)
 u.mem_map(0x20000000,0x100000)
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 p=c.get('position',[0,0,0]);floats(0x578d24,*p)
 put(0x566b40,c.get('subframe',0));put(0x578d84,c.get('counter',0));put(0x557d3c,c.get('tick',0))
 put(0x5660ac,0);put(0x5661c0,0);put(0x566230,0);put(0x56609c,0);put(0x5660a0,0);put(0x578d88,0)
 put(0x55ad34,int(c.get('seaEnabled',False)));put(0x5ef38c,int(c.get('seaActive',True)));floats(0x55b1a0,c.get('seaHeight',0))
 put(0x635740,0);put(0x635738,0);put(0x635748,0);put(0x635750,0)
 for group,(count,ptr)in enumerate([(0x635740,0x635744),(0x635738,0x63573c),(0x635750,0x635754)]):
  rows=[b for b in c.get('objects',[])if b.get('group',0)==group];base=0x20010000+group*0x10000
  put(count,len(rows));put(ptr,base)
  for i,b in enumerate(rows):
   a=base+i*512;floats(a+4,*b['min'],*b['max'])
   if b.get('attached'):put(0x578de0,a)
 # The attached pointer is used only to exclude a bound; ride mode stays0.
 def hook(uc,a,size,data):
  if a==0x444d60:
   sp=u.reg_read(UC_X86_REG_ESP);point=word(sp+4);plane=word(sp+8)
   if c.get('floorFound',False):
    floats(point+4,c.get('floorHeight',-10));floats(plane,0,1,0,10);put(0x566098,0x20000000);ret(1)
   else:ret(0)
  elif a==0x45f9e3:u.emu_stop()
 u.hook_add(UC_HOOK_CODE,hook)
 sp=0x100ff000;put(sp,0x30000000);u.reg_write(UC_X86_REG_ESP,sp)
 u.emu_start(0x45f4b0,0x30000000,count=100000)
 if u.reg_read(UC_X86_REG_EIP)!=0x45f9e3:raise RuntimeError(hex(u.reg_read(UC_X86_REG_EIP)))
 return {'counter':word(0x578d84)}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for sub in range(4):
  for floor in [False,True]:
   cases.append({'name':f'empty-{floor}-{sub}','subframe':sub,'floorFound':floor,'counter':48})
 for group in range(3):
  for x,y in [(600,-1),(600.001,-1),(0,0),(0,-.001),(-600,-1),(-600.001,-1)]:
   for attached in [False,True]:cases.append({'name':f'bound-{group}-{x}-{y}-{attached}','counter':48,'objects':[{'group':group,'min':[x,y,0],'max':[x,y+10,0],'attached':attached}]})
 for floor in [False,True]:
  for height in [-20,-32,-32.001,-95.999,-96,-96.001]:
   for active in [False,True]:
    cases.append({'name':f'sea-{floor}-{height}-{active}','counter':48,'floorFound':floor,'position':[0,height,0],'seaEnabled':True,'seaActive':active,'objects':[{'min':[-10,-200,-10],'max':[10,200,10]}]})
 for tick in [1,81,163,328,999]:cases.append({'name':f'wave-{tick}','counter':0,'floorFound':True,'position':[0,-96,0],'seaEnabled':True,'tick':tick})
 for c in cases:c['native']=run(binary,c)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':'Original45f4b0 to45f9e3, including three object-array scans and original4a09f0 sea wave query; only44d60 floor query intercepted. Controlled bounds and native live trig table. Full movement and transition dispatcher excluded.','cases':cases}
 Path('evidence/native/fall-recovery-emulated.json').write_text(json.dumps(result,indent=2)+'\n');print('Captured',len(cases),'native abyss/sea counter cases')
