#!/usr/bin/env python3
"""Execute original life/random-result popup state and419de0 animation call.
GPU draws/audio are captured; original integer/floating arithmetic runs007f.
This does not rasterize or patch the source executable.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine
ROOT=Path(__file__).resolve().parents[2]
def setup(binary):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x10000);events=[]
 def floats(address):return list(struct.unpack('<3f',u.mem_read(address,12)))
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x30001000:events.append(['state',word(sp+4),word(sp+8)]);ret()
  elif a==0x419de0:events.append(['model',word(sp+8),word(sp+12)&255,floats(word(sp+4))]);ret()
  elif a==0x4441e0:events.append(['billboard',word(sp+28),floats(word(sp+4))]);ret()
  elif a==0x454550:ret(7)
  elif a==0x49e620:events.append(['sound',word(sp+4)]);ret()
 u.hook_add(UC_HOOK_CODE,hook);put(0x5ccda8,0x30001000)
 return u,put,word,ret,call,events
def popup_cases(binary):
 rows=[]
 for kind,types,limit in [('life',[2],125),('random',[0,2,12],250)]:
  for type in types:
   u,put,word,ret,call,events=setup(binary);position=[123.25,-17.125,-245.75]
   put(0x522e38+type*24,int(type in[0,1,4,6]));put(0x523658,1);put(0x523040,1);put(0x5235f4,1000);put(0x5231c8,1000);put(0x523370,type)
   u.mem_write(0x522f70,struct.pack('<3f',*position));u.mem_write(0x523648,struct.pack('<3f',*position))
   for age in range(limit+2):
    events.clear();put(0x557d3c,1000+age);call(0x41a250 if kind=='life' else 0x41a410)
    rows.append({'kind':kind,'type':type,'age':age,'position':position,'active':bool(word(0x523658 if kind=='life' else 0x523040)),'events':events.copy()})
 return rows
def producers(binary):
 rows=[]
 for coins in[0,49,50,51,99,100,150,0xffffffff]:
  u,put,word,ret,call,events=setup(binary);put(0x557d3c,1234);position=[8.,16.,32.];u.mem_write(0x20000000,struct.pack('<3f',*position));result=call(0x41aff0,coins,0x20000000)
  rows.append({'coins':coins,'result':result,'active':bool(word(0x523658)),'startTick':word(0x5235f4),'position':list(struct.unpack('<3f',u.mem_read(0x522f70,12))),'events':events})
 random=[]
 for type in range(11):
  u,put,word,ret,call,events=setup(binary);put(0x557d3c,4567);u.mem_write(0x20000000,struct.pack('<3f',-1.,2.,-3.));call(0x41b080,type,0x20000000)
  random.append({'type':type,'displayType':word(0x523370),'active':word(0x523040),'startTick':word(0x5231c8),'position':list(struct.unpack('<3f',u.mem_read(0x523648,12)))})
 return{'life':rows,'random':random}
def animation(binary):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x10000);events=[];position=[1.,2.,3.];u.mem_write(0x20000000,struct.pack('<3f',*position));put(0x522e44+48,0x20002000);put(0x522e48+48,0x3f000000)
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x413e00:ret(1)
  elif a==0x413dd0:ret(41)
  elif a==0x4173b0:ret()
  elif a==0x4136d0:
   events.append({'tick':word(0x557d3c),'sourceFrame':word(sp+12),'targetFrame':word(sp+20),'weight':struct.unpack('<f',u.mem_read(sp+24,4))[0],'passMask':word(sp+36)});ret(1)
 u.hook_add(UC_HOOK_CODE,hook)
 for tick in range(64):put(0x557d3c,tick);call(0x419de0,0x20000000,2,128,0,0)
 return events
def billboards(binary):
 rows=[]
 for view in[[1.,0.,0.,0.,0.,1.,0.,0.,0.,0.,1.,0.,0.,0.,100.,1.],[.8,.1,.6,0.,-.2,.95,.05,0.,-.6,-.2,.8,0.,2.,3.,150.,1.]]:
  for position in[[0.,0.,0.],[123.25,-17.125,-24.75],[0.,0.,-200.]]:
   for width,height in[(32.,32.),(64.,64.)]:
    u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x10000);events=[];u.mem_write(0x20000000,struct.pack('<3f',*position));u.mem_write(0x57d728,struct.pack('<16f',*view));put(0x5ccda8,0x30001000)
    def hook(uc,a,size,data):
     sp=u.reg_read(UC_X86_REG_ESP)
     if a==0x494f00:
      p=word(sp+8);events.append([list(struct.unpack('<3f',u.mem_read(p+i*16,12)))for i in range(4)]);u.mem_write(word(sp+4),bytes(128));ret()
     elif a in[0x439550,0x30001000]:ret()
    u.hook_add(UC_HOOK_CODE,hook);bits=lambda x:struct.unpack('<I',struct.pack('<f',x))[0]
    call(0x4441e0,0x20000000,0,0,bits(width),bits(height),7,0xffffffff)
    rows.append({'view':view,'position':position,'width':width,'height':height,'vertices':events[0]if events else None})
 return rows
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();report={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,'cases':popup_cases(binary),'producers':producers(binary),'animation':animation(binary),'billboards':billboards(binary)}
 (ROOT/'evidence/native/pickup-popups-emulated.json').write_text(json.dumps(report,indent=2)+'\n');print('Captured',len(report['cases']),'popup samples and64 original animation calls')
