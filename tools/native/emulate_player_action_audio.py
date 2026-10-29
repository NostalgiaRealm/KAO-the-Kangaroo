#!/usr/bin/env python3
"""Original46a7b0 push/impact producer order and native emitter metadata.

Whole player dispatch and real466de0 test/commit execute. World movement,
collision, input/control/graph and presentation leaves are controlled. The
push owner matrix callback translates known local bounds;424840 overlap is
controlled. Real49e620/49ea50/49e950/49f750 metadata functions execute, with
only journal observers captured (no DirectSound/device allocation). Real
460600 and46d2f0/418140 establish reset/archive endpoints. No Wine/GPU.
"""
import argparse, hashlib, json, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_EDI, UC_X86_REG_FPCW
from emulate_particle_scheduler import machine

ROOT=Path(__file__).resolve().parents[2]
EMITTER=0x5e7d38
PUSH_SAMPLE,IMPACT_SAMPLE=11,12

class ActionAudioKernel:
 def __init__(self,binary):
  self.u,self.put,self.word,self.ret,self.call=machine(binary)
  self.u.reg_write(UC_X86_REG_FPCW,0x027f);self.call(0x4a56a0);self.u.reg_write(UC_X86_REG_FPCW,0x007f)
  self.baseline=bytes(self.u.mem_read(0x4da000,0x166000))
  model=json.loads((ROOT/'public/assets/models/charact/denis.win/output.bin.json').read_text())
  self.motions=model['motions'];self.ids={m['name']:i for i,m in enumerate(self.motions)}
  self.owner=0x30010000;self.new_owner=0x30011000;self.owner_callback=0x30012000
  self.u.mem_write(self.owner_callback,b'\xc3');self.trace=[];self.case={}
  self.u.hook_add(UC_HOOK_CODE,self.hook)
 def read(self,a,fmt='I'):
  values=struct.unpack('<'+fmt,self.u.mem_read(a,struct.calcsize('<'+fmt)))
  return values[0] if len(values)==1 else list(values)
 def write(self,a,fmt,*values):self.u.mem_write(a,struct.pack('<'+fmt,*values))
 def target(self):return self.motions[self.word(0x5660ac)]['name']
 def observe(self,name,**extra):
  self.trace.append({'call':name,'phase':self.word(0x566b40),'target':self.target(),
    'pushOwner':self.word(0x565aac),'pushLive':self.word(0x578db0),
    'noGndFrames':self.read(0x566898,'i'),**extra})
 def bounds(self,owner):return self.read(owner+4,'6f')
 def hook(self,u,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP);arg=lambda i:self.word(sp+4+i*4)
  if a==0x466de0:
   self.observe('push-test' if arg(1) else 'push-commit',ownerBounds=self.bounds(self.word(0x565aac))if self.word(0x565aac)else None)
  elif a==self.owner_callback:
   owner=arg(0);x,y,z=self.read(owner+0x120,'3f')
   self.write(owner+4,'6f',x-10,y,z-20,x+10,y+20,z+20)
   self.observe('push-transform',owner=owner,ownerBounds=self.bounds(owner));self.ret()
  elif a==0x424840:self.observe('push-overlap',ownerBounds=self.bounds(arg(0)));self.ret(int(self.case.get('blocked',False)))
  elif a==0x423820:
   self.observe('body-query');self.write(arg(0),'3f',0,0,0)
   if self.case.get('acquireInBody'):
    self.put(0x565aac,self.new_owner)
    # The geometric admission predicate remains outside this fixture. Preserve
    # its accepted-owner reference fields from469ed0 for the real466de0 tail.
    self.write(0x5658f0,'3f',*self.read(self.new_owner+0x120,'3f'))
    self.write(0x56601c,'3f',*self.read(0x578d24,'3f'));self.write(0x578db8,'f',0)
    self.observe('controlled-body-acquisition')
   self.ret(int(self.case.get('bodySuccess',True)))
  elif a==0x45d6f0:
   self.put(0x566bb4,int(self.case.get('forward',True)));self.observe('input');self.ret(2 if self.case.get('forward',True)else 0)
  elif a==0x4681e0:
   self.observe('controls-before')
   if self.case.get('controlTarget'):self.put(0x5660ac,self.ids[self.case['controlTarget']])
   self.observe('controls-after');self.ret()
  elif a==0x464b90:
   self.observe('graph-before')
   if self.case.get('graphTarget'):self.put(0x5660ac,self.ids[self.case['graphTarget']])
   self.observe('graph-after');self.ret()
  elif a==0x4668c0:
   self.observe('ledge-before')
   if self.case.get('ledgeTarget'):self.put(0x5660ac,self.ids[self.case['ledgeTarget']])
   self.observe('ledge-after');self.ret(int(self.case.get('ledge',False)))
  elif a==0x46b431:self.observe('impact-predicate',oldTargetAttribute4=u.reg_read(UC_X86_REG_EDI),newTargetAttribute4=self.read(0x578c98+self.word(0x5660ac),'B')&4)
  elif a==0x49e620:
   self.observe('sound-create',sample=arg(0),position=self.read(arg(1),'3f')if arg(1)else None,
     near=self.read(sp+12,'f'),far=self.read(sp+16,'f'),counterPointer=arg(4),journal=arg(5))
  elif a==0x49ea50:self.observe('sound-position',handle=arg(0),position=self.read(arg(1),'3f'),near=self.read(sp+12,'f'),far=self.read(sp+16,'f'),journal=arg(4))
  elif a==0x49e950:self.observe('sound-stop',handle=arg(0),journal=arg(1))
  elif a==0x49f750:self.observe('sound-volume',handle=arg(0),volume=self.read(sp+8,'f'),volumeBits=f'{arg(1):08x}',journal=arg(2))
  elif a in [0x438810,0x438e60,0x438590,0x439200,0x40b1d0]:self.ret()
  elif a==0x42ec60:raise RuntimeError('Original error path reached')
  elif a==0x460600:self.observe('player-reset')
  elif a==0x49e9d0:self.observe('sound-clear')
  elif a in self.leaves:
   self.observe(self.leaves[a]);self.ret(2 if a in [0x45d6f0,0x46ba60] else 0)
 leaves={0x4671c0:'platform',0x4644c0:'root',0x45f4b0:'floor',0x4689f0:'water',0x468e00:'vehicle-movement',
   0x4603e0:'regions',0x469380:'vehicle-obstacle',0x46a490:'before-body',0x429810:'death-camera',
   0x465cb0:'glove',0x4678f0:'pickups',0x45d6f0:'input',0x46ba60:'apply-input',0x465740:'cache-controls',
   0x466300:'blink',0x467550:'after-move',0x469c50:'banking',0x4695f0:'draw-snapshot',
   0x479300:'remove-particle',0x4764e0:'create-particle',0x42ebd0:'debug',0x45b090:'reset-presentation'}
 def configure(self,c):
  self.u.mem_write(0x4da000,self.baseline);self.case=c;self.trace=[]
  for owner,position in [(self.owner,c.get('boundsOrigin',[100,200,300])),(self.new_owner,[700,800,900])]:
   self.u.mem_write(owner,b'\0'*0x300);self.put(owner+0x20,self.owner_callback);self.write(owner+0x120,'3f',*position)
   x,y,z=position;self.write(owner+4,'6f',x-10,y,z-20,x+10,y+20,z+20)
  if c.get('ownerDisabled'):self.put(self.owner,1)
  for i,m in enumerate(self.motions):
   self.put(0x565d5c+i*4,m['frameCount']);self.u.mem_write(0x578c98+i,bytes([4 if m['name']=='jmp4'else 0]))
  mode=c.get('mode',0);position=[12.25,34.5,56.75]
  values={0x55b07c:c.get('enabled',1),0x578d44:c.get('modelLoaded',1),0x557d44:1,0x557d3c:100,
   0x4daad0:c.get('health',100),0x4daad4:100,0x578d10:100,0x566b40:c.get('phase',4),
   0x5660a4:self.ids[c.get('source','stop')],0x5660ac:self.ids[c.get('target','stop')],0x578d08:2,0x578d0c:3,
   0x566b70:c.get('blend',0),0x578d18:0,0x5661c0:mode,0x578de0:self.new_owner if c.get('attached')else 0,
   0x565aac:self.owner if c.get('push',False)else 0,0x578db4:PUSH_SAMPLE,0x565d40:IMPACT_SAMPLE,
   0x4daae0:77,0x578db0:0,0x578dbc:0,0x578d7c:c.get('deathMode',0),0x578d78:0,
   0x566b68:0xffffffff,0x566240:0xffffffff,0x5660b0:0xffffffff,0x4daae4:0xffffffff,
   0x565ffc:self.ids['falldie'],0x578d74:100,0x566c70:0,0x578d04:100,0x569c84:20,
   0x5ccd24:12345,0x566bb4:1,0x565fec:1000000,0x565d54:3,0x565c74:5,
   0x565914:5 if mode==1 else 0,0x566198:int(mode in[1,3]),0x578dd8:17 if mode==3 else 0,
   0x566c74:0,0x566c7c:1,0x566898:c.get('noGndFrames',0),0x5669ec:1,0x566b44:2,
   0x578e14:0,0x578d7c:c.get('deathMode',0)}
  for a,v in values.items():self.put(a,v)
  self.write(0x578d24,'3f',*position);self.write(0x56688c,'3f',position[0]-10,position[1],position[2])
  self.write(0x56601c,'3f',position[0]-4,position[1],position[2]);self.write(0x5661c4,'3f',1,0,0)
  self.write(0x5658f0,'3f',*c.get('boundsOrigin',[100,200,300]));self.write(0x578db8,'f',c.get('minimumPush',0))
  self.write(0x566088,'4f',0,.2 if mode==3 else 1,0,0)
  self.write(0x578d1c,'3H',0,0,0);self.write(0x57e5a8,'3f',0,0,0)
  self.u.mem_write(0x55a888,b'level.01\0')
  if c.get('live'):
   if c.get('reserveFirstSlot'):self.call(0x49e620,99,0,0,0,0,0)
   self.write(0x30013000,'3f',-100,-200,-300)
   handle=self.call(0x49e620,PUSH_SAMPLE,0x30013000,0x43800000,0x44800000,0x578db0,1);self.put(0x4daae0,handle)
  self.put(0x5e3564,int(c.get('soundDisabled',False)));self.trace=[]
 def state(self):
  emitters=[]
  for slot in range(300):
   p=EMITTER+slot*0x54
   if self.word(p):emitters.append({'slot':slot,'sample':self.word(p+0x3c),'position':self.read(p+4,'3f'),'near':self.read(p+0x28,'f'),
    'far':self.read(p+0x2c,'f'),'flags':self.word(p+0x30),'counterPointer':self.word(p+0x40),'volume':self.read(p+0x4c,'f'),
    'volumeBits':f'{self.word(p+0x4c):08x}','physicalSlot':self.read(p+0x38,'i')})
  return {'pushOwner':self.word(0x565aac),'pushLive':self.word(0x578db0),'pushHandle':self.word(0x4daae0),
   'ownerBounds':self.bounds(self.owner),'newOwnerBounds':self.bounds(self.new_owner),'phase':self.word(0x566b40),
   'mode':self.word(0x5661c0),'health':self.read(0x4daad0,'i'),'target':self.target(),'noGndFrames':self.read(0x566898,'i'),'emitters':emitters}
 def run(self,c):
  self.configure(c);before=self.state();rows=[]
  for step in range(c.get('steps',1)):
   self.trace=[];self.put(0x557d3c,100+step);self.call(0x46a7b0)
   rows.append({'tick':100+step,'trace':self.trace.copy(),'state':self.state()})
  return {'before':before,'steps':rows}
 def reset(self,c):
  self.configure({**c,'push':True,'live':True,'reserveFirstSlot':True});before=self.state();archive,data=0x30014000,0x30015000
  self.put(archive,1 if c['operation']=='archive-load' else 2,0x10000,data,0,0,0)
  self.write(data,'3fI3HI',10,20,30,7,0,12345,0,1)
  if c['operation']=='reset':self.call(0x460600)
  elif c['operation']=='clear-then-reset':self.call(0x49e9d0);self.call(0x460600)
  else:self.call(0x46d2f0,archive,1)
  return {'before':before,'trace':self.trace.copy(),'state':self.state(),'archiveBytes':bytes(self.u.mem_read(data,26)).hex(),'archiveCursor':self.word(archive+16)}

def main():
 parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('exe',type=Path)
 parser.add_argument('--output',type=Path,default=ROOT/'evidence/native/player-action-audio-emulated.json');a=parser.parse_args()
 binary=a.exe.read_bytes();k=ActionAudioKernel(binary);cases=[]
 for push in[False,True]:
  for blocked in[False,True]:
   for blend in[0,3]:
    for live in[False,True]:
     cases.append({'name':f'push-{int(push)}-blocked{int(blocked)}-blend{blend}-live{int(live)}','push':push,'blocked':blocked,'blend':blend,'live':live,'phase':1})
 for name,extra in [('disabled',{'enabled':0}),('dead',{'health':0}),('fatal-vehicle',{'health':0,'deathMode':2,'attached':True,'mode':2}),
  ('attached',{'attached':True,'mode':2}),('model-unloaded',{'modelLoaded':0}),('owner-disabled',{'ownerDisabled':True}),
  ('negative-projection',{'minimumPush':5}),('sound-disabled',{'soundDisabled':True}),('precommit-rounding',{'boundsOrigin':[16777216,1.2345678,-234567.875]}),
  ('body-acquisition-next-tick',{'push':False,'acquireInBody':True,'steps':2}),
  ('input-release-next-tick',{'phase':4,'forward':False,'steps':2}),('disabled-live',{'enabled':0,'live':True}),
  ('owner-disabled-live',{'ownerDisabled':True,'live':True})]:
  cases.append({'name':'push-'+name,'push':True,'phase':1,**extra})
 for phase in[0,2,3,4]:cases.append({'name':f'push-phase{phase}','push':True,'phase':phase})
 for count in[0,1,8,9,10,15,16]:
  for target in['stop','fly']:
   cases.append({'name':f'impact-natural-{count}-to-{target}','target':'jmp4','source':'jmp4','graphTarget':target,'noGndFrames':count})
 for name,extra in [
  ('zero-after-controls',{'target':'stop','controlTarget':'jmp4','graphTarget':'stop'}),
  ('entry-bit-cleared-in-controls',{'target':'jmp4','controlTarget':'stop','graphTarget':'stop'}),
  ('source-only-bit',{'source':'jmp4','target':'stop','graphTarget':'stop'}),
  ('target-only-bit',{'source':'stop','target':'jmp4','graphTarget':'fly'}),
  ('retained-bit',{'target':'jmp4','graphTarget':'jmp4'}),
  ('new-bit',{'target':'stop','graphTarget':'jmp4'}),
  ('dead-graph',{'health':0,'target':'jmp4','graphTarget':'falldie'}),
  ('fatal-mode2-graph',{'health':0,'deathMode':2,'attached':True,'mode':2,'target':'jmp4','graphTarget':'falldie'}),
  ('ledge-change',{'target':'jmp4','ledge':True,'ledgeTarget':'stop'}),
  ('ledge-retain',{'target':'jmp4','ledge':True}),
  ('sliding1',{'target':'jmp4','mode':1,'graphTarget':'stop'}),
  ('sliding3',{'target':'jmp4','mode':3,'graphTarget':'stop'}),
  ('vehicle2',{'target':'jmp4','mode':2,'attached':True,'graphTarget':'stop'}),
  ('vehicle-control-clears',{'target':'jmp4','mode':2,'attached':True,'controlTarget':'stop'}),
  ('disabled',{'target':'jmp4','enabled':0,'graphTarget':'stop'}),
  ('between-wrap',{'target':'jmp4','phase':3,'graphTarget':'stop'}),
  ('body-failure-counter-clear',{'target':'jmp4','graphTarget':'stop','bodySuccess':False})]:
  cases.append({'name':'impact-'+name,'noGndFrames':8,**extra})
 for c in cases:c['native']=k.run(c)
 boundaries=[{'name':f'{op}-enabled{enabled}-loaded{loaded}','operation':op,'enabled':enabled,'modelLoaded':loaded}
  for op in['reset','archive-save','archive-load','clear-then-reset']for enabled,loaded in[(1,1),(0,1),(1,0)]]
 for c in boundaries:c['native']=k.reset(c)
 # Assertions target native observations, not a port implementation or a second
 # formula copied from it. Full raw trace remains available for interpretation.
 lookup={c['name']:c['native']for c in cases}
 def calls(name,call):return [r for s in lookup[name]['steps']for r in s['trace']if r['call']==call]
 assert len(calls('push-1-blocked0-blend0-live0','sound-create'))==1
 assert calls('push-1-blocked0-blend0-live0','sound-create')[0]['position']==[100,210,300]
 assert lookup['push-1-blocked0-blend0-live0']['steps'][0]['state']['ownerBounds']==[94,200,280,114,220,320]
 assert not calls('push-1-blocked0-blend3-live1','sound-position')
 assert calls('push-0-blocked0-blend3-live1','sound-stop')
 assert not [r for r in lookup['push-body-acquisition-next-tick']['steps'][0]['trace']if r['call']=='sound-create']
 assert [r for r in lookup['push-body-acquisition-next-tick']['steps'][1]['trace']if r['call']=='sound-create']
 assert calls('push-body-acquisition-next-tick','sound-create')[0]['position']==[700,810,900]
 assert calls('push-input-release-next-tick','sound-create') and calls('push-input-release-next-tick','sound-stop')
 order=[e['call']for e in lookup['push-1-blocked0-blend0-live0']['steps'][0]['trace']]
 assert order.index('push-test')<order.index('sound-create')<order.index('body-query')<order.index('push-commit')
 assert calls('impact-zero-after-controls','sound-volume')[0]['volume']==0
 for name in ['entry-bit-cleared-in-controls','source-only-bit','retained-bit','new-bit','sliding1','sliding3','vehicle2','vehicle-control-clears','disabled','between-wrap']:
  assert not calls('impact-'+name,'sound-volume'),name
 for name in ['target-only-bit','dead-graph','fatal-mode2-graph','ledge-change']:
  assert calls('impact-'+name,'sound-volume'),name
 for c in boundaries:
  n=c['native'];assert n['state']['pushHandle']==1
  if c['operation']=='archive-save':
   assert n['archiveCursor']==26 and n['state']['pushLive']==1
  if c['operation']=='archive-load':assert n['archiveCursor']==26
  if c['enabled']and c['modelLoaded']and c['operation']!='archive-save':assert n['state']['pushLive']==0
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','trigInitializationFpcw':'027f',
  'scope':__doc__,'sampleIds':'Controlled11=engine/push,12=engine/impact; real loader registration and device playback are not run.',
  'sourceHashes':{str(p.relative_to(ROOT)):hashlib.sha256(p.read_bytes()).hexdigest()for p in[
   ROOT/'tools/native/emulate_player_action_audio.py',ROOT/'tools/native/emulate_particle_scheduler.py',ROOT/'decoded/charact/denis.win/anim3.def',ROOT/'public/assets/models/charact/denis.win/output.bin.json']},
  'constants':{'impactVolumeCoefficient':k.read(0x4c7824,'f'),'boundsMidpointCoefficient':k.read(0x4c714c,'f')},
  'cases':cases,'resetArchiveBoundaries':boundaries}
 a.output.write_text(json.dumps(result,indent=2,allow_nan=False)+'\n')
 print(json.dumps({'output':str(a.output),'dispatcherCases':len(cases),'dispatcherCalls':sum(len(c['native']['steps'])for c in cases),'resetArchiveCases':len(boundaries),'nativeObservationAssertions':'passed'}))
if __name__=='__main__':main()
