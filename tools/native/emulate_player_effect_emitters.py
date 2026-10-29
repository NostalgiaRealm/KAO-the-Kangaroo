#!/usr/bin/env python3
"""Original player emitter selection with creation/removal/damage boundaries captured."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary);events=[];handle=c.get('handle',-1);put(0x4daae4,handle);put(0x5660b0,handle)
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x4764e0:
   kind,ptr=word(sp+4),word(sp+8);r=struct.unpack('<26I',u.mem_read(ptr,104));events.append({'type':'spawn','classId':kind,'param1':r[13],'param2':r[14],'param3':r[15],'param4':r[16],'color':r[17],'flags':r[18],'position':list(struct.unpack('<3f',u.mem_read(ptr,12))),'journal':word(sp+16)});ret(17)
  elif a==0x479300:events.append({'type':'remove','id':word(sp+4),'immediate':word(sp+8)});ret()
  elif a==0x463690:events.append({'type':'damage','amount':word(sp+8),'shortInterval':word(sp+12)});ret(0)
 u.hook_add(UC_HOOK_CODE,hook);sp=0x100ff000;u.reg_write(UC_X86_REG_ESP,sp)
 if c['kind']=='manual':call(0x46d4b0,c['enable'],c['smoke']);field=0x4daae4
 elif c['kind']=='movement':
  u.reg_write(UC_X86_REG_EDX,c['previous']);u.reg_write(UC_X86_REG_EAX,c['next']);u.reg_write(UC_X86_REG_EBP,0);u.emu_start(0x46b2aa,0x46b356,count=1000);field=0x4daae4
 elif c['kind']=='surface':
  u.reg_write(UC_X86_REG_EBX,0xffffffff);u.reg_write(UC_X86_REG_EDI,0);u.reg_write(UC_X86_REG_ESI,c['material']);u.mem_write(sp+0x2c,struct.pack('<f',c['floorHeight']));u.mem_write(0x578d28,struct.pack('<f',c['height']));put(0x4d2d48,c['difficulty']);put(0x565914,c['material']);put(0x4daad0,c['health']);u.emu_start(0x45f9e3,0x45fb6e,count=1000);field=0x5660b0
 elif c['kind']=='death':
  u.reg_write(UC_X86_REG_ESI,0xffffffff);u.reg_write(UC_X86_REG_EBP,0);u.emu_start(0x46b375,0x46b390,count=1000);field=0x4daae4
 return {'handle':word(field)if word(field)!=0xffffffff else-1,'events':events}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for h in [-1,7]:
  for prev in [0,1,2,3]:
   for next in [0,1,2,3]:cases.append({'kind':'movement','previous':prev,'next':next,'handle':h})
  for enable in [0,1]:
   for smoke in [0,1]:cases.append({'kind':'manual','enable':enable,'smoke':smoke,'handle':h})
  cases.append({'kind':'death','handle':h})
  for d,threshold in [(1,15),(2,20),(4,25)]:
   for health in [threshold-1,threshold,100]:
    for height in [10,10.001]:cases.append({'kind':'surface','handle':h,'difficulty':d,'health':health,'material':9,'floorHeight':0,'height':height})
  for material in [0,5]:cases.append({'kind':'surface','handle':h,'difficulty':2,'health':100,'material':material,'floorHeight':0,'height':0})
 for c in cases:c['native']=run(binary,c)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':'Original46d4b0, mode block46b2aa..46b356, lava block45f9e3..45fb6e, death cleanup46b375..46b390. Source spawn/remove/damage calls intercepted; register/stack inputs reconstructed from surrounding original disassembly.','cases':cases};Path('evidence/native/player-effect-emitters-emulated.json').write_text(json.dumps(result,indent=2)+'\n');print('Captured',len(cases),'original player emitter decisions')
