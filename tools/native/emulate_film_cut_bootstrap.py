#!/usr/bin/env python3
"""Bounded original state15 shot switch, timer adjustment and tick0 bootstrap.

45c630 and timer routines execute; renderer leaves are inert.443340 is replaced
by its original448490 clock-reset call only.4485b0/render bodies are recorded.
This proves control-flow/clock order, not full reset or presentation parity.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EIP,UC_X86_REG_ESP,UC_X86_REG_EBX,UC_X86_REG_EBP
from emulate_particle_scheduler import machine
ROOT=Path(__file__).resolve().parents[2]
SHA='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'

def capture(binary,extra):
 u,put,word,ret,call=machine(binary);rows=[]
 origin=10000;duration=1120;milliseconds=(origin+duration+extra)*8
 ticksource=0x30002000;projection=0x30002100
 u.mem_write(ticksource,b'\xc3');u.mem_write(projection,b'\xc3')
 for a,v in {0x64b088:ticksource,0x557d38:15,0x557d3c:duration,0x557cf8:origin,
  0x632cb4:0,0x63552c:0,0x5581a8:0,0x55b1b4:1,0x55b2d0:2,0x563d24:0,
  0x563d20:0x55b2d8,0x628bd0:0,0x628bd4:0,0x628bcc:origin,
  0x55b2d8+0x894:duration//8+1,0x55b2d8+0x8a4+0x894:201,
  0x5ccd64:projection,0x5ccd5c:projection,0x5ccd58:projection}.items():put(a,v)
 u.mem_write(0x55b2d8+0x8a4+0x8a0,struct.pack('<f',45))
 def record(label,**values):rows.append({'call':label,'tick':word(0x557d3c),'shot':word(0x563d24),'timerOrigin':word(0x628bcc),**values})
 def hook(uc,a,size,data):
  if a==ticksource:record('read-wall-clock',milliseconds=milliseconds);ret(milliseconds)
  elif a==projection:ret()
  elif a==0x495230:ret()
  elif a==0x443340:record('reset-clock-subsequence');u.reg_write(UC_X86_REG_EIP,0x448490)
  elif a==0x45c630:record('select-cached-shot')
  elif a==0x4a4cf0:record('set-relative-timer',relative=word(u.reg_read(UC_X86_REG_ESP)+4))
  elif a==0x494d70:record('begin-render');ret()
  elif a==0x4485b0:record('logical-dispatch');ret()
  elif a==0x448d60:record('render');ret()
  elif a==0x44b28a:record('after-render-increment');u.reg_write(UC_X86_REG_EIP,0x30000000)
  elif a==0x4a4cb0:record('wait-for-next-tick')
 u.hook_add(UC_HOOK_CODE,hook);u.reg_write(UC_X86_REG_EBX,0);u.reg_write(UC_X86_REG_EBP,1)
 call(0x44b0ab)
 assert word(0x563d24)==1 and word(0x557d3c)==1
 assert word(0x628bcc)==origin+duration
 assert [r['tick'] for r in rows if r['call']=='logical-dispatch']==[0]
 assert not any(r['call']=='wait-for-next-tick' for r in rows)
 return {'oldDuration':duration,'timerOvershoot':extra,'rows':rows}

if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();assert hashlib.sha256(binary).hexdigest()==SHA
 result={'scope':__doc__,'binarySha256':SHA,'cases':[capture(binary,extra)for extra in [0,1,5,20]]}
 path=ROOT/'evidence/native/film-cut-bootstrap.json';path.write_text(json.dumps(result,indent=2)+'\n');print(path)
