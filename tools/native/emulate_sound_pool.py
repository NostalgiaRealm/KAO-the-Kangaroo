#!/usr/bin/env python3
"""Original300-emitter/32-buffer audio lifecycle with captured DirectSound COM.

All allocator/admission/update/stop logic executes the original binary. Device
completion and elapsed milliseconds are controlled external inputs.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP
from emulate_particle_scheduler import machine
from emulate_sound_spatial import EXE,bits
E,V=0x5e7d38,0x5ccf98
class Kernel:
 def __init__(self,binary):
  self.u,self.put,self.word,self.ret,self.call=machine(binary);u=self.u
  u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes());self.ms=1000;self.trace=[];self.buffers={};self.handles={};self.errors=[]
  self.put(0x5e3564,0);self.put(0x5ccf80,22050);self.put(0x64a808,0x30001000);self.put(0x5e7d2c,self.ms);self.put(0x5e3560,0x30002000);self.put(0x30002000,0x30002100);self.put(0x30002114,0x30002200)
  for off in [8,0x24,0x30,0x34,0x3c,0x40,0x44,0x48]:self.put(0x30003000+off,0x30004000+off)
  for i in range(100):self.put(0x5cd418+i*0x58,0x30030000+i*0x100)
  u.hook_add(UC_HOOK_CODE,self.hook)
 def floats(self,a,v):self.u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def f(self,a):return struct.unpack('<f',self.u.mem_read(a,4))[0]
 def std(self,n,value=0):self.ret(value);self.u.reg_write(UC_X86_REG_ESP,self.u.reg_read(UC_X86_REG_ESP)+n)
 def hook(self,u,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP);arg=lambda i:self.word(sp+4+i*4)
  if a==0x30001000:self.ret(self.ms)
  elif a==0x40b1d0:self.ret()
  elif a==0x42ec60:self.errors.append('native sound capacity/error');self.ret()
  elif a==0x30002200:
   sample=(arg(1)-0x30030000)//0x100;slot=(arg(2)-V)//0x24;ptr=0x30010000+slot*0x100
   self.put(arg(2),ptr);self.put(ptr,0x30003000);self.buffers[slot]={'sample':sample,'playing':False,'offset':0};self.trace.append({'op':'allocate','slot':slot,'sample':sample});self.std(12)
  elif a in [0x30004000+i for i in [8,0x24,0x30,0x34,0x3c,0x40,0x44,0x48]]:
   method=a-0x30004000;slot=(arg(0)-0x30010000)//0x100;buffer=self.buffers[slot]
   if method==0x24:self.put(arg(1),int(buffer['playing']));self.std(8)
   elif method==0x30:buffer['playing']=True;self.trace.append({'op':'play','slot':slot,'loop':bool(arg(3))});self.std(16)
   elif method==0x34:buffer['offset']=arg(1);self.trace.append({'op':'offset','slot':slot,'bytes':arg(1)});self.std(8)
   elif method in [0x3c,0x40,0x44]:self.std(8)
   elif method==0x48:buffer['playing']=False;self.trace.append({'op':'stop','slot':slot});self.std(4)
   elif method==8:self.trace.append({'op':'release','slot':slot});self.std(4)
 def create(self,id,**c):
  sample=c.get('sample',0);self.put(0x5cd41c+sample*0x58,int(c.get('loop',False)));kind=c.get('kind','point');flag=0x30050000+len(self.handles)*4
  if kind=='zone':
   self.floats(0x30060000,c.get('min',[-1,-1,-1]));self.floats(0x30060010,c.get('max',[1,1,1]));slot=self.call(0x49e790,sample,0x30060000,0x30060010,flag,0)
  else:
   self.floats(0x30060000,c.get('position',[0,0,0]));slot=self.call(0x49e620,sample,0 if kind=='nonpositional' else 0x30060000,bits(c.get('near',100)),bits(c.get('far',300)),flag,0)
  self.handles[id]=slot
  if 'volume'in c:self.call(0x49f750,slot,bits(c['volume']),0)
  return slot
 def snapshot(self):
  emitters=[];voices=[]
  for i in range(300):
   p=E+i*0x54
   if self.word(p):emitters.append({'slot':i,'sample':self.word(p+0x3c),'physical':self.word(p+0x38)if self.word(p+0x38)!=0xffffffff else-1,'fade':self.f(p+0x44),'linkedPlaying':self.word(p+0x34),'flags':self.word(p+0x30),'near':self.f(p+0x28),'far':self.f(p+0x2c)})
  for i in range(32):
   p=V+i*0x24
   if self.word(p+8):voices.append({'slot':i,'sample':self.word(p+0x18),'volume':self.f(p+0xc),'playing':bool(self.word(p+4)),'offsetBytes':self.buffers[i]['offset']})
  return {'emitters':emitters,'voices':voices,'offsetCounter':self.word(0x5e3568),'errors':self.errors[:]}
 def action(self,c):
  op=c['op'];start=len(self.trace)
  if op=='create':self.create(c['id'],**{k:v for k,v in c.items()if k not in ['op','id']})
  elif op=='createMany':
   for i in range(c['count']):self.create(f'{c.get("prefix","s")}{i}',sample=i if c.get('unique')else 0,**{k:v for k,v in c.items()if k in ['loop','kind','position','volume']})
  elif op=='update':
   self.ms+=c.get('elapsedMs',8);self.floats(0x30060000,c.get('listener',[0,0,0]));self.call(0x49f880,0x30060000,c.get('yaw',0))
  elif op=='move':
   self.floats(0x30060000,c['position']);self.call(0x49ea50,self.handles[c['id']],0x30060000,bits(c.get('near',100)),bits(c.get('far',300)),0)
  elif op=='stop':self.call(0x49e950,self.handles[c['id']],0)
  elif op=='complete':self.buffers[c['slot']]['playing']=False
  elif op=='clear':self.call(0x49e9d0)
  elif op=='volume':self.call(0x49f750,self.handles[c['id']],bits(c['value']),0)
  else:raise ValueError(op)
  return {'calls':self.trace[start:],'state':self.snapshot()}

def cadence(binary):
 u,put,word,ret,call=machine(binary);rows=[];delta=0
 put(0x55a6b0,0);put(0x6473cc,0);put(0x55ace8,0);put(0x557d40,0);put(0x557d3c,0)
 def hook(uc,a,size,data):
  if a==0x49f880:rows.append({'call':'sound','tick':word(0x557d3c)});ret()
  elif a==0x44aad0:rows.append({'call':'physics/render','tick':word(0x557d3c)});put(0x557d3c,word(0x557d3c)+delta);ret()
 u.hook_add(UC_HOOK_CODE,hook)
 for delta in [0,1,4,17,0]:call(0x44bdd0,0)
 return rows

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',nargs='?',default=EXE,type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[
 {'name':'300-emitter-capacity-and-zone-range-residue','actions':[{'op':'createMany','count':300,'loop':True},{'op':'stop','id':'s14'},{'op':'create','id':'zone','kind':'zone','loop':True},{'op':'update','listener':[900,0,0]}]},
 {'name':'one-shot-sample-limit','actions':[{'op':'createMany','count':10},{'op':'update'},{'op':'update'}]},
 {'name':'loop-sample-limit-and-resume','actions':[{'op':'createMany','count':10,'loop':True},{'op':'update'},{'op':'stop','id':'s2'},{'op':'update'}]},
 {'name':'physical-capacity-and-first-hole','actions':[{'op':'createMany','count':34,'loop':True,'unique':True},{'op':'update'},{'op':'stop','id':'s3'},{'op':'stop','id':'s20'},{'op':'update'},{'op':'create','id':'new','sample':80,'loop':True},{'op':'update'}]},
 {'name':'one-shot-capacity-waits','actions':[{'op':'createMany','count':33,'unique':True},{'op':'update'},{'op':'complete','slot':7},{'op':'update'}]},
 {'name':'point-loop-virtualization','actions':[{'op':'create','id':'a','loop':True},{'op':'update'},{'op':'update','listener':[1000,0,0]},{'op':'update','listener':[0,0,0]},{'op':'clear'}]},
 {'name':'zone-loop-offset-cycle','actions':[{'op':'create','id':'a','loop':True,'kind':'zone'}]+sum(([{'op':'update','listener':[0,0,0]},{'op':'update','listener':[1000,0,0]}]for _ in range(22)),[])},
 {'name':'one-shot-out-of-range-orphan','actions':[{'op':'create','id':'a'},{'op':'update'},{'op':'update','listener':[1000,0,0]},{'op':'create','id':'b','sample':1},{'op':'update'},{'op':'complete','slot':0},{'op':'update'}]},
 {'name':'inaudible-one-shot-is-discarded','actions':[{'op':'create','id':'a','position':[1000,0,0]},{'op':'update'},{'op':'update','listener':[1000,0,0]}]},
 {'name':'silent-copies-do-not-block-admission','actions':[{'op':'createMany','count':12,'loop':True,'volume':0},{'op':'update'},{'op':'volume','id':'s0','value':1},{'op':'update'}]},
 ]
 for c in cases:
  k=Kernel(binary)
  for action in c['actions']:action['native']=k.action(action)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':'Original49e620/49e790,49db40/49dcd0/49dd90,49f540,49f880,49e950/49e9d0; only COM device, timer and logging boundaries are stubbed.44bdd0 callback order captures source calls with physics/render body replaced by controlled tick increments.','cadence':cadence(binary),'cases':cases}
 Path('evidence/native/sound-pool-emulated.json').write_text(json.dumps(result,indent=2)+'\n');print('Captured',len(cases),'pool scenarios,',sum(len(c['actions'])for c in cases),'action snapshots')
