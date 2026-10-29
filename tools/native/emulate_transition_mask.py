#!/usr/bin/env python3
"""Original 457ad0/457b10 mask state and full4578e0 geometry transform.

The original power routine and matrix/vertex operations execute at PC24.
Only final model/sprite submission and device-state output are intercepted.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_FPSW,UC_X86_REG_FPTAG
from emulate_particle_scheduler import machine
from emulate_checkpoint_suspension import THUNKS
ROOT=Path(__file__).resolve().parents[2]

class Kernel:
 def __init__(self,binary):
  self.u,self.put,self.word,self.ret,self.call=machine(binary);self.models=[];self.draws=[];self.states=[];self.matrix=None
  self.put(0x5ccda8,0x30001000)
  for index,name in enumerate(['denis','gameover']):
   path=ROOT/f'public/assets/models/misc/mask-{name}/output.bin.json';data=json.loads(path.read_text());vertices=[p for o in data['objects']for g in o['groups']for p in g]
   base=0x55a940+index*0xc0;source=0x30010000+index*0x10000;dest=0x30040000+index*0x10000
   self.put(base,len(vertices));self.put(base+0x10,source);self.put(base+0x18,dest)
   self.u.mem_write(source,b''.join(struct.pack('<4f',*v,0)for v in vertices))
   self.models.append({'path':path.relative_to(ROOT).as_posix(),'sha256':hashlib.sha256(path.read_bytes()).hexdigest(),'count':len(vertices),'dest':dest})
  self.floats(0x4de82c,[16.]);self.floats(0x4de7e8,[32767.]);self.projection(320.,300.)
  def hook(uc,address,size,data):
   sp=uc.reg_read(UC_X86_REG_ESP)
   if address==0x30001000:self.states.append([self.word(sp+4),self.word(sp+8)]);self.ret()
   elif address==0x494f00:self.matrix=self.read(self.word(sp+12),16)
   elif address==0x413f60:
    self.draws.append({'model':(self.word(sp+4)-0x55a940)//0xc0,'reflected':self.word(sp+8),'alpha':self.word(sp+12),'passMask':self.word(sp+16)});self.ret()
   elif address==0x4938b0:
    self.draws.append({'rect':[self.word(sp+4+i*4)for i in range(4)],'color':self.word(sp+20)});self.ret()
  for address in [0x30001000,0x494f00,0x413f60,0x4938b0]:self.u.hook_add(UC_HOOK_CODE,hook,begin=address,end=address)
 def floats(self,address,v):self.u.mem_write(address,struct.pack('<'+'f'*len(v),*v))
 def read(self,address,n):return list(struct.unpack('<'+'f'*n,self.u.mem_read(address,n*4)))
 def projection(self,x,y):self.floats(0x5b45a0,[x,y,320.,240.,0.,0.,640.,480.])
 def mask(self,mode,model,duration,start,ticks,geometry=False):
  self.put(0x557d3c,start);self.call(0x457ad0 if mode==1 else 0x457b10,duration,model);rows=[]
  for tick in ticks:
   self.u.reg_write(UC_X86_REG_FPSW,0);self.u.reg_write(UC_X86_REG_FPTAG,0xffff);self.put(0x557d3c,tick);self.draws=[];self.states=[];self.matrix=None;self.call(0x4578e0)
   row={'tick':tick,'mode':self.word(0x55aac0),'matrix':self.matrix,'draws':self.draws,'states':self.states}
   if geometry and self.draws:
    m=self.models[model];row['vertices']=[self.read(m['dest']+i*32,6)+[self.word(m['dest']+i*32+28)]for i in range(m['count'])]
   rows.append(row)
  return rows
 def fade(self,mode,color,duration,start,ticks):
  self.put(0x557d3c,start);self.call(0x453db0,color);self.call(0x453f70 if mode==1 else 0x453fb0,duration);rows=[]
  for tick in ticks:
   self.put(0x557d3c,tick);self.draws=[];self.states=[];self.call(0x453dd0)
   rows.append({'tick':tick,'mode':self.u.mem_read(0x55a924,1)[0],'alpha':self.word(0x55a918),'draws':self.draws,'states':self.states})
  return rows

def lifecycle(binary,fall,lives,cadence):
 k=Kernel(binary);u,put,word,ret,call=k.u,k.put,k.word,k.ret,k.call
 for a,v in [(0x557d44,0),(0x5581d8,0),(0x5581dc,0),(0x5581a4,0),(0x4daacc,1),(0x4cf680,1),(0x558194,0),(0x55b07c,1),(0x557d38,0),(0x56600c,lives),(0x55aac0,0),(0x55a918,0),(0x55a924,0)]:put(a,v)
 calls=[]
 def hook(uc,address,size,data):
  if address==0x44890f:u.reg_write(UC_X86_REG_EIP,0x30000000)
  elif address in THUNKS:ret()
  elif address in [0x457b10,0x453fb0]:
   sp=uc.reg_read(UC_X86_REG_ESP);calls.append({'function':f'{address:08x}','tick':word(0x557d3c),'duration':word(sp+4),**({'model':word(sp+8)}if address==0x457b10 else{})})
 u.hook_add(UC_HOOK_CODE,hook);rows=[]
 for tick in range(1001):
  put(0x557d3c,tick);put(0x565c64,0 if fall else tick+1);put(0x578d84,tick+1 if fall else 0);call(0x4485b0)
  if word(0x557d38):return{'fall':fall,'lives':lives,'renderEveryTicks':cadence,'calls':calls,'dispatchTick':tick,'counter':tick+1,'request':word(0x557d38)}
  if tick%cadence==0:call(0x453dd0);call(0x4578e0)
 raise RuntimeError('No transition request')

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);args=p.parse_args();binary=args.exe.read_bytes();k=Kernel(binary);cases=[]
 for mode in [1,2]:
  for model in [0,1]:
   for duration in [124,125,500]:
    c={'mode':mode,'model':model,'duration':duration,'start':1000};c['native']=k.mask(**c,ticks=range(1000,1000+duration+3));cases.append(c)
 for mode in[1,2]:
  c={'mode':mode,'model':0,'duration':125,'start':0xfffffff0};c['native']=k.mask(**c,ticks=[0xfffffff0,0x20,0x6d,0x6e,0x6f]);cases.append(c)
 geometry=[]
 for projection in[[320.,300.],[400.,400.]]:
  k.projection(*projection)
  for model in[0,1]:
   c={'mode':2,'model':model,'duration':125,'start':0,'projection':projection};c['native']=k.mask(2,model,125,0,[0,32,64,96,125,126],True);geometry.append(c)
 fades=[]
 for mode in[1,2]:
  for duration in[125,500]:
   c={'mode':mode,'color':0xffffffff if duration==500 else 0xff000000,'duration':duration,'start':1000};c['native']=k.fade(**c,ticks=range(1000,1000+duration+2));fades.append(c)
 report={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,'models':[{key:v for key,v in m.items()if key!='dest'}for m in k.models],'cases':cases,'geometry':geometry,'fades':fades,
  'lifecycle':[lifecycle(binary,fall,lives,cadence)for fall in[False,True]for lives in[0,2]for cadence in[1,4,8]]}
 out=ROOT/'evidence/native/transition-mask-emulated.json';out.write_text(json.dumps(report,separators=(',',':'))+'\n');print('Captured',sum(len(c['native'])for c in cases),'mask frames,',sum(len(c['native'])for c in fades),'fade frames and',len(report['lifecycle']),'dispatcher sequences')
if __name__=='__main__':main()
