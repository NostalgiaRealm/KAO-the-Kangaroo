#!/usr/bin/env python3
"""Original46a7b0 Turn180 ordering with real4644c0/414910 root evaluation.

Non-wrap controller calls execute original displacement and turnaround code.
Floor/collision/platform/ledge/audio/presentation leaves are controlled. The
collision leaf returns a specified offset/result/yaw, allowing order to be
observed rather than inferred from the final position. No live game or GPU.
"""
import argparse,hashlib,json
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_player_ice import IceKernel,ROOT

class TurnKernel(IceKernel):
 def __init__(self,binary):
  super().__init__(binary);self.trace=[];self.case={}
  leaves={0x4671c0:'platform',0x45f4b0:'floor',0x4689f0:'water',0x4603e0:'regions',
   0x466de0:'ledge',0x469380:'vehicle-obstacle',0x46a490:'before-body',0x46ba60:'apply-input',
   0x466300:'blink',0x467550:'after-move',0x4695f0:'draw-snapshot'}
  def hook(u,a,size,data):
   if a==0x4644c0:self.observe('root')
   elif a==0x423820:
    self.observe('body');sp=u.reg_read(UC_X86_REG_ESP)
    self.write(self.read(sp+4,'I'),'3f',*self.case.get('collisionOffset',[0,0,0]))
    if 'collisionYaw' in self.case:self.write(0x578d1e,'H',self.case['collisionYaw'])
    self.returned(int(self.case.get('collisionSuccess',True)))
   elif a in leaves:
    self.observe(leaves[a]);self.returned(1 if a==0x466de0 else 0)
  self.u.hook_add(UC_HOOK_CODE,hook)
 def observe(self,name):self.trace.append({'call':name,'yaw':self.read(0x578d1e,'H'),'position':self.read(0x578d24,'3f')})
 def run(self,c):
  self.case=c;self.trace=[];self.configure({**c,'active':False,'inertia':[0,0,0],'position':c.get('position',[0,100,0])})
  target=self.indices[c['target']]
  for a,v in {0x557d3c:100,0x578d10:100,0x565a2c:0,0x565aac:0,0x578db0:0,0x578dbc:0,
   0x566c38:0,0x5660c0:0,0x578d7c:0,0x55a0d8:0,0x578e14:0,0x565914:0,0x566198:0,
   0x566b68:0xffffffff,0x566240:0xffffffff,0x566b44:0,0x5669f0:c.get('cachedTurn',0)}.items():self.write(a,'I',v)
  for i in range(len(self.hero['motions'])):self.u.mem_write(0x578c98+i,bytes([0x40 if self.hero['motions'][i]['name']in['run180','stp180']else 0]))
  if c.get('noCollision'):self.u.mem_write(0x578c98+target,bytes([self.read(0x578c98+target,'B')|2]))
  if 'targetCount' in c:self.write(0x565d5c+target*4,'I',c['targetCount'])
  self.write(0x5661a4,'f',c.get('forward',0));self.write(0x5661b4,'f',c.get('strafe',0));self.write(0x57e5a8,'3f',0,0,0)
  self.call(0x46a7b0)
  return {'trace':self.trace.copy(),'position':self.read(0x578d24,'3f'),'yaw':self.read(0x578d1e,'H'),'phase':self.read(0x566b40,'I')}

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();k=TurnKernel(binary);cases=[]
 for motion in ['run180','stp180']:
  for phase in [0,1,2,3]:
   for yaw,forward,strafe in [(0,.92,0),(16384,0,.8),(33051,.92,-.8)]:
    cases.append({'name':f'{motion}-phase{phase}-yaw{yaw}','source':motion,'target':motion,'phase':phase,'yaw':yaw,'forward':forward,'strafe':strafe})
  for name,extra in [('body-yaw',{'collisionYaw':12345}),('body-failure',{'collisionSuccess':False}),('body-offset',{'collisionOffset':[2,3,-4]}),('no-body',{'noCollision':True}),('one-frame',{'targetCount':1}),('cached-turn',{'cachedTurn':196})]:
   cases.append({'name':f'{motion}-{name}','source':motion,'target':motion,'phase':1,'yaw':0,'forward':.92,**extra})
 for source,target in [('run','run180'),('run180','run'),('stop','stp180'),('stp180','stop')]:
  cases.append({'name':f'blend-{source}-to-{target}','source':source,'target':target,'phase':2,'yaw':0,'sourceFrame':2,'targetFrame':1,'blend':3,'progress':1,'forward':.92})
 for c in cases:c['native']=k.run(c)
 report={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','trigInitializationFpcw':'027f','scope':__doc__,'cases':cases}
 (ROOT/'evidence/native/player-turnaround-emulated.json').write_text(json.dumps(report,indent=2)+'\n');print(f'Captured {len(cases)} original dispatcher calls with root/floor/collision/draw order')
if __name__=='__main__':main()
