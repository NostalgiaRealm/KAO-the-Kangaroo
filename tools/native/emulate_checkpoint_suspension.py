#!/usr/bin/env python3
"""Run original checkpoint suspension gate and capture dispatcher call order.
Callees of4485b0 are inert hooks except original41bef0/45c520 accessors;
therefore traces verify dispatch gating, not entire subsystem execution.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP
from emulate_particle_scheduler import machine

def setup(binary,c):
 u,put,word,ret,call=machine(binary)
 for a,v in [(0x557d3c,c['tick']),(0x52365c,c['lastLoadTick']),(0x557d44,c.get('releaseVersion',1)),(0x563d18,c.get('movieLoaded',0)),(0x563d28,c.get('movieStopped',0)),(0x55ace8,c.get('menuEnabled',0)),(0x5581d8,99),(0x5581dc,0),(0x5581a4,0),(0x4daacc,1),(0x4cf680,1)]:put(a,v)
 return u,put,word,ret,call

def gate(binary,c):
 u,put,word,ret,call=setup(binary,c);put(0x100ff000,0x30000000);u.reg_write(UC_X86_REG_ESP,0x100ff000);u.emu_start(0x4485b0,0x4485fe,count=1000)
 if u.reg_read(UC_X86_REG_EIP)!=0x4485fe:raise RuntimeError('Gate did not finish')
 return word(0x5581d8)

THUNKS={0x402afe:'0045a440',0x402dd3:'00494c00',0x40256d:'00477610',0x4014a6:'00478f30',0x402806:'004aac30',0x4022b1:'004ab200',0x4011a9:'00443080',0x4025c2:'004aab00',0x401fe1:'004ab130',0x402c4d:'0046a7b0',0x40113b:'00426eb0',0x4021a3:'004a46a0',0x402e6e:'00429330',0x4030fd:'0040c800',0x401758:'0043cb50',0x40253b:'00419840'}
def trace(binary,c):
 u,put,word,ret,call=setup(binary,c);calls=[]
 def hook(uc,a,size,data):
  if a==0x44890f:u.reg_write(UC_X86_REG_EIP,0x30000000)
  elif a in THUNKS:calls.append(THUNKS[a]);ret()
 u.hook_add(UC_HOOK_CODE,hook);call(0x4485b0);return {'suspended':word(0x5581d8),'calls':calls}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[]
 for name,settings in [('ordinary',{}),('releaseOff',{'releaseVersion':0}),('movie',{'movieLoaded':1}),('stoppedMovie',{'movieLoaded':1,'movieStopped':1}),('menu',{'menuEnabled':1})]:
  for delta in [-1,0,3,4,5,185,186,187,188]:
   c={'name':f'{name}/{delta}','lastLoadTick':1000,'tick':1000+delta,**settings};c['nativeSuspended']=gate(binary,c);cases.append(c)
 for last,tick in [(-125000,0),(0xfffffffc,0),(0xfffffffc,182),(0xfffffffc,183),(0,0x80000004)]:
  c={'name':f'wrap/{last}/{tick}','lastLoadTick':last,'tick':tick};c['nativeSuspended']=gate(binary,c);cases.append(c)
 traces=[]
 for tick in [1000,1001,1002,1003,1004,1005,1006,1007,1184,1185,1186,1187,1188]:
  c={'lastLoadTick':1000,'tick':tick};traces.append({**c,**trace(binary,c)})
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':'Original4485b0 branch/control flow; original41bef0 checkpoint-time and45c520 movie accessors. Dispatcher call bodies captured at thunks; stops before profiling arithmetic44890f.','cases':cases,'traces':traces}
 Path('evidence/native/checkpoint-suspension-emulated.json').write_text(json.dumps(result,indent=2)+'\n');print(f'Captured {len(cases)} suspension gates and {len(traces)} ordered native dispatcher traces')
