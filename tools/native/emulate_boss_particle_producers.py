#!/usr/bin/env python3
"""Original41f1f0 debris descriptor/RNG and421900 shield death descriptor."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def debris(binary,c):
 u,put,word,ret,call=machine(binary);actor=0x20000000;u.mem_map(actor,0x1000);u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes());events=[]
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,4*n)))
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address in[0x41efe0,0x407b50,0x41ea20]:ret(0)
  elif address==0x4764e0:
   d=word(sp+8);events.append({'classId':word(sp+4),'min':floats(d+12,3),'max':floats(d+24,3),'param1':word(d+0x34)});ret(7)
 for a in[0x41efe0,0x407b50,0x41ea20,0x4764e0]:u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
 put(0x5ccd24,c['seed']);put(0x4d2d48,c['difficulty']);put(0x4cf1c4,100000);u.mem_write(actor+8,struct.pack('<3f',12.5,292,-33.75));u.mem_write(actor+0x60,bytes([c['state']]));call(0x41f1f0,actor);return{'events':events,'randomState':word(0x5ccd24)}
def plume(binary,c):
 u,put,word,ret,call=machine(binary);actor=0x20000000;u.mem_map(actor,0x1000);events=[]
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,4*n)))
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x408660:u.mem_write(word(sp+4)+0x178,struct.pack('<3f',13,400,-30));ret()
  elif address==0x4764e0:
   d=word(sp+8);events.append({'type':'spawn','classId':word(sp+4),'position':floats(d,3),'color':word(d+0x44)});ret(7)
  elif address==0x477220:u.mem_write(word(sp+8),bytes(104));ret(1)
  elif address==0x477190:events.append({'type':'update','handle':word(sp+4),'position':floats(sp+8,3),'color':word(sp+8+0x44)});ret()
  elif address in[0x46d8d0,0x49e5c0,0x49e620,0x44cd20]:ret()
 for a in[0x408660,0x4764e0,0x477220,0x477190,0x46d8d0,0x49e5c0,0x49e620,0x44cd20]:u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
 put(actor+0x210,c['type']);put(actor+0x34,c['frame'],300);put(actor+0x25c,c['handle']);u.mem_write(actor+8,struct.pack('<3f',12.5,292,-33.75));call(0x421900,actor);return {'events':events,'handle':word(actor+0x25c)}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();b=a.exe.read_bytes();cases=[]
 # Choose seeds solely to cover original chance thresholds, not fit outputs.
 def next_rng(seed):return(seed*1664525+1013904223)&0xffffffff
 # Actual4991b0 is used for every execution; scan a bounded seed range.
 candidates=[]
 for seed in range(1000):
  c={'seed':seed,'difficulty':4,'state':1};r=debris(b,c)
  if r['events']:candidates.append(seed)
  if len(candidates)>=3:break
 for seed in candidates+[197]:
  for difficulty in[1,2,4]:
   for state in[1,0x26,0x27,0x28,0x29,0x30,0x48,8]:
    c={'seed':seed,'difficulty':difficulty,'state':state};c['native']=debris(b,c);cases.append(c)
 plumes=[]
 for typ in[4,7]:
  for frame in[9,10,11,49,70,170]:
   for handle in[-1,7]:
    c={'type':typ,'frame':frame,'handle':handle};c['native']=plume(b,c);plumes.append(c)
 Path('evidence/native/boss-particle-producers-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(b).hexdigest(),'scope':'Original41f1f0 with cloud/contact/crossing leaves disabled and actualRNG/trig, captured47 descriptor. Original421900 with fixed emitteranchor and output leaves captured.','cases':cases,'plumes':plumes},indent=2)+'\n');print('Captured',len(cases),'debris and',len(plumes),'plume producer cases, emission seeds',candidates)
