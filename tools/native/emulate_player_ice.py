#!/usr/bin/env python3
"""Original material1 inertia: complete4644c0/414910 with shipped root tables.

45f4b0 floor/clear cases execute the whole method with controlled444d60 and
4a09f0 query leaves.460600 reset and46d2f0 archive load execute original code;
unrelated debug/sound observer leaves are captured. No Wine/GPU is launched.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EAX
from emulate_vehicle_motion import Kernel,ROOT,f

class IceKernel(Kernel):
 def __init__(self,binary):
  super().__init__(binary,0x7f);self.u.mem_map(self.heap+0x20000,0x100000)
  self.hero=json.loads((ROOT/'public/assets/models/charact/denis.win/output.bin.json').read_text())
  self.angel=json.loads((ROOT/'public/assets/models/charact/angel/output.bin.json').read_text())
  self.indices={m['name']:i for i,m in enumerate(self.hero['motions'])};self.root=None;self.query={};self.events=[]
  self.model(0x5660d0,self.heap+0x1000,self.heap+0x10000,self.hero)
  self.model(0x565968,self.heap+0x4000,self.heap+0x80000,self.angel)
  def hook(u,a,size,data):
   sp=u.reg_read(UC_X86_REG_ESP)
   if a==0x414910:self.root_pointer=self.read(sp+8,'I')
   elif a in[0x464791,0x4646db]:self.root=self.read(self.root_pointer,'3f')
   elif a==0x444d60:
    if self.query.get('found',True):
     point,normal=self.read(sp+4,'2I');height=self.query.get('floorHeight',0)
     self.write(point+4,'f',height);self.write(normal,'4f',0,1,0,-height);self.write(normal+16,'3I',self.heap+0x90000,0,0)
     self.returned(1)
    else:self.returned(0)
   elif a in[0x4a09f0,0x42ebd0,0x45b090,0x49e950]:self.events.append(f'{a:08x}');self.returned(0)
  self.u.hook_add(UC_HOOK_CODE,hook)
 def returned(self,result):
  sp=self.u.reg_read(UC_X86_REG_ESP);target=self.read(sp,'I')
  self.u.reg_write(UC_X86_REG_ESP,sp+4);self.u.reg_write(UC_X86_REG_EAX,result);self.u.reg_write(UC_X86_REG_EIP,target)
 def call_args(self,address,*args):
  sp=self.stack+0x1f000;self.write(sp,'I'*(len(args)+1),self.finish,*args);self.u.reg_write(UC_X86_REG_ESP,sp)
  self.u.emu_start(address,self.finish,timeout=3000000,count=500000)
  assert self.u.reg_read(UC_X86_REG_EIP)==self.finish
 def model(self,address,metadata,roots,data):
  self.write(address+0x38,'I',metadata);self.write(address+0x4c,'I',roots);offset=0
  for i,m in enumerate(data['motions']):
   self.write(metadata+i*40,'I',m['frameCount']);self.write(metadata+i*40+36,'I',offset)
   for row in m['rootMotion']:self.write(roots+offset*12,'3f',*row);offset+=1
 def configure(self,c):
  source=self.indices[c.get('source','ice')];target=self.indices[c.get('target',c.get('source','ice'))]
  for a,v in {0x565a6c:int(c.get('active',True)),0x566198:int(c.get('grounded',False)),0x566b40:c.get('phase',0),
    0x566b70:c.get('blend',0),0x578d18:c.get('progress',0),0x5660a4:source,0x5660ac:target,
    0x578d08:c.get('sourceFrame',0),0x578d0c:c.get('targetFrame',1),0x578d78:int(c.get('angelActive',False)),
    0x578d68:c.get('angelFrame',30),0x578d6c:self.angel['motions'][0]['frameCount'],0x578d70:30,0x566230:0,
    0x55b07c:1,0x578d44:1,0x557d44:1,0x566c70:0,0x578d04:100,0x569c84:20,0x4daad4:100,0x4daad0:100,0x5ccd24:12345,
    0x5661c0:0,0x578de0:0,0x565a2c:0,0x5660b0:0xffffffff,0x566c5c:0}.items():self.write(a,'I',v)
  for i,m in enumerate(self.hero['motions']):self.write(0x565d5c+i*4,'I',m['frameCount'])
  self.write(0x565950,'f',c.get('rootScale',1));self.write(0x5661b4,'f',0);self.write(0x5661a4,'f',0)
  self.write(0x566088,'4f',0,1,0,0);self.write(0x566a30,'f',.2);self.write(0x569c90,'f',10)
  self.write(0x578d24,'3f',*c.get('position',[123.25,456.5,-789.75]));self.write(0x578d38,'3f',*c.get('angelPosition',[11,22,33]))
  self.write(0x566c64,'3f',*c.get('inertia',[3,4,0]));self.write(0x578d1e,'H',c.get('yaw',0)&65535)
  self.root=None;self.events=[]
 def state(self):return {'position':self.read(0x578d24,'3f'),'angelPosition':self.read(0x578d38,'3f'),'inertia':self.read(0x566c64,'3f'),
  'rawRoot':self.root,'active':bool(self.read(0x565a6c,'I')),'grounded':bool(self.read(0x566198,'I'))}
 def floor(self,c):
  self.query=c;self.write(0x5660ac,'I',0);self.write(0x5661d0,'I',1);self.write(0x566230,'I',1);self.write(0x565ac4,'f',0)
  self.u.mem_write(0x578c98,bytes([int(c.get('noGravity',False))]));self.write(0x5668bc,'I',int(c.get('previousMaterial1',False)))
  self.write(self.heap+0x90000+0x18,'H',c.get('material',0)<<2);self.call(0x45f4b0)

def fixtures(k):
 cases=[]
 vectors=[[0,0,0],[3,4,0],[0,0,100],[-4,0,3],[.00000001,-.00000002,.00000003],[1.25,-.5,-3.75]]
 profiles=[dict(source='ice',sourceFrame=2,targetFrame=3,rootScale=1),dict(source='run',sourceFrame=12,targetFrame=13,rootScale=1),
  dict(source='run',target='ice',sourceFrame=12,targetFrame=5,rootScale=.625,blend=7,progress=2),dict(source='ice',sourceFrame=20,targetFrame=21,rootScale=0)]
 for active in[False,True]:
  for vi,inertia in enumerate(vectors):
   for pi,profile in enumerate(profiles):
    c={**profile,'name':f'body-{int(active)}-{vi}-{pi}','active':active,'inertia':list(map(f,inertia)),
      'grounded':bool(vi&1),'yaw':[0,16384,33051,65535][pi],'phase':vi%4,'position':[-3024.366699,77.513313,-6370.230957]}
    k.configure(c);k.call(0x4644c0);c['native']=k.state();cases.append(c)
 for active in[False,True]:
  for phase in range(4):
   c={'name':f'angel-{int(active)}-{phase}','active':active,'angelActive':True,'angelFrame':30+phase,'phase':phase,'yaw':33051,'inertia':[3,4,0]}
   k.configure(c);k.call(0x4644c0);c['native']=k.state();cases.append(c)
 return cases

def boundaries(k):
 rows=[]
 for enabled,loaded in[(0,1),(1,0),(1,1)]:
  for mode in['reset','archive']:
   c={'name':f'{mode}-enabled{enabled}-model{loaded}','enabled':enabled,'modelLoaded':loaded,'mode':mode}
   k.configure({'inertia':[3,4,-5]});k.write(0x55b07c,'I',enabled);k.write(0x578d44,'I',loaded)
   if mode=='reset':k.call(0x460600)
   else:
    archive,data=k.heap+0xa0000,k.heap+0xa0100;k.write(archive,'6I',1,0x10000,data,0,0,0)
    k.write(data,'3fI3HI',10,20,30,7,0,12345,0,1);k.call_args(0x46d2f0,archive,1)
   c['native']=k.state();rows.append(c)
 for found in[False,True]:
  for previous in[False,True]:
   for no_gravity in[False,True]:
    for height in[0,1900]:
     c={'name':f'floor-{int(found)}-{int(previous)}-{int(no_gravity)}-{height}','mode':'floor','found':found,'previousMaterial1':previous,'noGravity':no_gravity,'height':height,'material':5}
     k.configure({'inertia':[3,4,-5],'position':[0,height,0]});k.floor(c);c['native']=k.state();rows.append(c)
 return rows

def sequences(k):
 result=[]
 for name,motion in[('ice-loop','ice'),('run-loop','run')]:
  initial={'source':motion,'active':True,'inertia':[1,0,-2],'yaw':33051,'position':[-3024.366699,77.513313,-6370.230957]}
  k.configure(initial);rows=[];count=k.hero['motions'][k.indices[motion]]['frameCount']
  for tick in range(256):
   source=(tick//4)%count;target=(source+1)%count
   k.write(0x578d08,'I',source);k.write(0x578d0c,'I',target);k.write(0x566b40,'I',tick&3)
   # Controlled root sampling; no graph/collision/physical input claim.
   k.call(0x4644c0);rows.append({'tick':tick,'sourceFrame':source,'targetFrame':target,'phase':tick&3,'native':k.state()})
  result.append({'name':name,'initial':initial,'samples':rows})
 return result

def surface_sequence(k):
 initial={'source':'run','sourceFrame':12,'targetFrame':13,'position':[0,0,0],'inertia':[0,0,0],'active':False,'yaw':33051}
 k.configure(initial);k.write(0x5668bc,'I',0);rows=[]
 for tick,material in enumerate([0,1,1,1,1,0,0,0]):
  k.write(0x5660ac,'I',k.indices['run']);before=k.state();k.call(0x4644c0);after_root=k.state()
  k.floor({'material':material,'previousMaterial1':bool(k.read(0x5668bc,'I'))})
  rows.append({'tick':tick,'material':material,'before':before,'afterRoot':after_root,'afterFloor':k.state()})
 return {'initial':initial,'samples':rows}

if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();k=IceKernel(binary)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','trigInitializationFpcw':'027f','scope':__doc__,
  'constants':{hex(a):k.read(a,fmt)for a,fmt in[(0x4c7084,'f'),(0x4c707c,'f'),(0x4c756c,'f'),(0x4c7140,'d')]},
  'cases':fixtures(k),'boundaries':boundaries(k),'sequences':sequences(k),'surfaceSequence':surface_sequence(k)}
 (ROOT/'evidence/native/player-ice-emulated.json').write_text(json.dumps(result,indent=2,allow_nan=False)+'\n')
 print(json.dumps({'cases':len(result['cases']),'boundaries':len(result['boundaries']),'sequenceSamples':sum(len(s['samples'])for s in result['sequences'])}))
