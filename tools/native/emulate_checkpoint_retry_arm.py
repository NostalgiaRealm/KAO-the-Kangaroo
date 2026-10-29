#!/usr/bin/env python3
"""Original4485b0 death/fall arming order, with subsystem bodies captured.

This executes the original dispatcher gate, including the real suspension
accessors. Camera/player/AI bodies do not execute gameplay. The mask accessor
is a controlled return. Memory writes capture the actual transition7 store.
Stops before unrelated profiling arithmetic44890f.
"""
import argparse,hashlib,json
from pathlib import Path
from unicorn import UC_HOOK_CODE,UC_HOOK_MEM_WRITE
from unicorn.x86_const import UC_X86_REG_EIP
from emulate_particle_scheduler import machine
from emulate_checkpoint_suspension import THUNKS

def capture(binary,c):
 u,put,word,ret,call=machine(binary);rows=[]
 for address,value in {
  0x557d3c:c.get('tick',1000),0x52365c:c.get('lastLoadTick',0),0x557d44:1,
  0x563d18:0,0x563d28:0,0x55ace8:0,0x5581d8:99,0x5581dc:0,0x5581a4:0,
  0x4daacc:1,0x4cf680:1,0x558194:0,0x55b07c:c.get('enabled',1),
  0x557d38:c.get('pending',0),0x565c64:c.get('deathTicks',600),0x578d84:c.get('fallTicks',0),
  0x56600c:c.get('lives',2),0x55a924:c.get('fadeActive',0),
 }.items():put(address,value)
 def record(name,**extra):rows.append({'call':name,'tick':word(0x557d3c),'pending':word(0x557d38),'suspended':word(0x5581d8),**extra})
 def hook(uc,address,size,data):
  if address==0x44890f:u.reg_write(UC_X86_REG_EIP,0x30000000)
  elif address in THUNKS:record(THUNKS[address]);ret()
  elif address==0x457b50:record('mask-state');ret(c.get('maskActive',0))
  elif address in[0x457b10,0x453db0,0x453fb0]:record(f'{address:08x}');ret()
 def write(uc,access,address,size,value,data):
  if address==0x557d38:record('write-pending',value=value)
 u.hook_add(UC_HOOK_CODE,hook);u.hook_add(UC_HOOK_MEM_WRITE,write);call(0x4485b0)
 return{**c,'native':{'calls':rows,'pending':word(0x557d38),'tick':word(0x557d3c)}}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[{'name':f'{kind}-{tick}','tick':tick,**({'deathTicks':0,'fallTicks':600}if kind=='fall'else{})}for kind in['death','fall']for tick in[1000,1001,1002,1003]]
 cases +=[{'name':name,**settings}for name,settings in[
  ('already-pending',{'pending':13}),('fade-active',{'fadeActive':1}),('last-life-mask-idle',{'lives':0}),
  ('last-life-mask-active',{'lives':0,'maskActive':1}),('checkpoint-suspended',{'lastLoadTick':996}),
  ('hero-disabled',{'enabled':0}),('death500',{'deathTicks':500}),('fall500',{'deathTicks':0,'fallTicks':500})]]
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,'cases':[capture(binary,c)for c in cases]}
 Path('evidence/native/checkpoint-retry-arm-emulated.json').write_text(json.dumps(result,indent=2)+'\n');print(f'Captured {len(cases)} original retry-arm dispatch traces')
