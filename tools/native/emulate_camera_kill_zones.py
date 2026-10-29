#!/usr/bin/env python3
"""Bounded original kill-zone camera, floor-result, reset and fall-voice endpoints.

46d050/4a61d0/4a6260 and460600 execute whole.45f4b0 executes with only
floor/sea query leaves supplied. The46a7b0 prefix runs until4671c0; actual
49e620/49ea50/49e950 emitter metadata executes, with journal writes captured.
4485b0 dispatch traces execute that same prefix then426eb0/46d050; unrelated
subsystems, candidate generation and final camera composition are captured.
No real audio output, movement tail, floor mesh, Wine or complete level run.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP
from emulate_particle_scheduler import machine
from emulate_checkpoint_suspension import THUNKS
ROOT=Path(__file__).resolve().parents[2]
BINARY_HASH='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'

class Capture:
 def __init__(self,binary):
  self.u,self.put,self.word,self.ret,self.call=machine(binary);self.events=[];self.floorQuery={};self.sea=False;self.mode='endpoint';self.entrySP=None
  self.f=lambda a,*v:self.u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
  self.vec=lambda a:list(struct.unpack('<3f',self.u.mem_read(a,12)))
  self.u.hook_add(UC_HOOK_CODE,self.hook)
 def text(self,address):return bytes(self.u.mem_read(address,128)).split(b'\0')[0].decode('ascii')
 def hook(self,u,address,size,user):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x46a7b0:self.entrySP=sp;self.events.append({'event':'player-prefix','kill2':self.word(0x578e14),'target':self.word(0x5660ac)})
  elif address==0x4671c0 and self.mode in ['voice','dispatch']:
   # Return from46a7b0 at the explicitly bounded end of its sound prefix.
   u.reg_write(UC_X86_REG_ESP,self.entrySP);self.ret()
  elif address==0x46d050:self.events.append({'event':'camera-policy','kill':self.word(0x578e10),'kill2':self.word(0x578e14),'floorFound':self.word(0x566c7c)})
  elif address==0x42ebd0:self.events.append({'event':'log','text':self.text(self.word(sp+4))});self.ret()
  elif address in [0x45b090,0x438810,0x438e60,0x438590]:self.ret()
  elif address==0x42ec60:raise RuntimeError('Unexpected native error')
  elif address==0x444d60:
   q=self.floorQuery;point,normal=self.word(sp+4),self.word(sp+8)
   self.events.append({'event':'floor-query','point':self.vec(point),'mask':self.word(sp+12),'above':struct.unpack('<f',u.mem_read(sp+16,4))[0],'return':q.get('found',1)})
   if q.get('found',1):
    height=q.get('height',0);self.f(point+4,height);self.f(normal,0,1,0,-height);self.put(normal+16,0x30004000,0,0)
   self.ret(q.get('found',1))
  elif address==0x4a09f0:self.events.append({'event':'sea-query','return':int(self.sea)});self.ret(int(self.sea))
  elif address==0x49e620:
   self.events.append({'event':'voice-play','sample':self.word(sp+4),'position':self.vec(self.word(sp+8)),'near':struct.unpack('<f',u.mem_read(sp+12,4))[0],'far':struct.unpack('<f',u.mem_read(sp+16,4))[0],'counter':f'{self.word(sp+20):08x}','record':self.word(sp+24)})
  elif address==0x49ea50:self.events.append({'event':'voice-update','handle':self.word(sp+4),'position':self.vec(self.word(sp+8))})
  elif address==0x49e950:self.events.append({'event':'voice-stop','handle':self.word(sp+4),'record':self.word(sp+8)})
  elif self.mode=='dispatch':
   if address==0x44890f:u.reg_write(UC_X86_REG_EIP,0x30000000)
   elif address in THUNKS and address not in [0x402c4d,0x40113b]:self.ret()
   elif address in [0x4264b0,0x4262b0,0x4b364e,0x426e90]:self.ret()
   elif address==0x4273e0:self.events.append({'event':'candidate-search'});self.f(0x524910,400,500,600);self.ret()
   elif address==0x426aa0:self.events.append({'event':'tracking-update'});self.ret()
 def configure(self,c):
  self.events=[];self.floorQuery={}
  values={0x55b07c:c.get('enabled',1),0x578d44:c.get('modelLoaded',1),0x557d44:0,0x557d3c:1000,
   0x566c70:0,0x565d5c:40,0x578d04:100,0x569c84:20,0x4daad4:100,0x4daad0:c.get('health',100),0x5ccd24:12345,
   0x578d78:c.get('angel',0),0x565fb8:c.get('underwater',0),0x578e10:c.get('kill',0),0x578e14:c.get('kill2',0),
   0x566c7c:c.get('floorFound',1),0x566198:c.get('grounded',0),0x566b68:7,0x5660a4:c.get('source',2),0x5660ac:c.get('target',2),
   0x578d84:c.get('fallTicks',0),0x5661c0:0,0x578de0:0,0x565a2c:0,0x5660b0:0xffffffff,0x566230:1,0x566b40:1,
   0x5661d0:9,0x578d88:0,0x578dbc:c.get('voiceActive',0),0x578dc0:c.get('voiceStarted',0),0x566238:0,
   0x5669a4:123,0x5e3564:c.get('soundDisabled',0),0x578d10:100,0x55b1b4:0,0x524838:0,0x4cf684:0,
   0x52365c:0,0x563d18:0,0x563d28:0,0x55ace8:0,0x5581d8:0,0x5581dc:0,0x5581a4:0,0x4daacc:1,0x4cf680:1}
  for address,value in values.items():self.put(address,value)
  for address,value in [(0x524834,c.get('targetHeight',60)),(0x5248f8,c.get('originHeight',200)),(0x566a7c,c.get('waterHeight',100)),(0x4daadc,c.get('headY',80)),(0x566a30,.2),(0x569c90,10),(0x565ac4,0)]:self.f(address,value)
  self.f(0x578d24,*c.get('position',[0,0,0]));self.f(0x578d38,100,200,300);self.f(0x524910,400,500,600)
  self.u.mem_write(0x578c98,b'\0'*100)
  self.u.mem_write(0x5e7d38,b'\0'*0x6270)
  if c.get('voiceActive'):
   self.put(0x5e7d38,1);self.put(0x5e7d70,-1);self.put(0x5e7d78,0x578dbc)
  self.zones(c.get('zones',[]));self.sea=bool(c.get('sea',False))
 def zones(self,zones):
  base=0x30010000;self.put(0x635758,len(zones));self.put(0x63575c,base)
  for i,z in enumerate(zones):
   address=base+i*0x4c;self.u.mem_write(address,b'\0'*0x4c);self.f(address+0x20,*z['min']);self.f(address+0x2c,*z['max']);self.put(address+0x40,z['type']);self.u.mem_write(address+0x48,bytes([int(z.get('enabled',True))]))
 def state(self):return {'kill':self.word(0x578e10),'kill2':self.word(0x578e14),'health':self.word(0x4daad0),'floorFound':self.word(0x566c7c),'grounded':self.word(0x566198),'fallTicks':self.word(0x578d84),'voiceActive':self.word(0x578dbc),'voiceStarted':self.word(0x578dc0),'voiceHandle':self.word(0x566238)}
 def endpoint(self):
  self.mode='endpoint';start=len(self.events);result=self.call(0x46d050,0x30008000,0x30008020)
  return {**self.state(),'allowEndpointSearch':bool(result),'target':self.vec(0x30008000),'originHeight':struct.unpack('<f',self.u.mem_read(0x30008020,4))[0],'events':self.events[start:]}
 def voice(self):
  self.mode='voice';start=len(self.events);self.call(0x46a7b0);return {**self.state(),'events':self.events[start:]}
 def dispatch(self):
  self.mode='dispatch';start=len(self.events);self.call(0x4485b0);return {**self.state(),'endpoint':self.vec(0x524910),'events':self.events[start:]}

def main():
 parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('exe',type=Path);a=parser.parse_args();binary=a.exe.read_bytes();assert hashlib.sha256(binary).hexdigest()==BINARY_HASH
 k=Capture(binary);base={'min':[-10,-20,-30],'max':[10,20,30],'type':0x40};cases=[]
 def add(name,**c):
  c={'name':name,**c};k.configure(c);c['native']=k.endpoint();cases.append(c)
 for kind in [0x40,0x200,0x240]:
  for floor in [0,1]:
   for p in [[0,0,0],[-10,-20,-30],[10,20,30],[0,21,0],[11,0,0]]:add(f'type{kind:x}-floor{floor}-{p}',floorFound=floor,position=p,zones=[{**base,'type':kind}])
 for enabled in [False,True]:add(f'zone-enabled-{enabled}',floorFound=0,zones=[{**base,'enabled':enabled}])
 for floor in [0,1]:
  for source,target in [(2,2),(7,2),(2,7),(7,7)]:
   for fall in [0,4]:add(f'fall-gate-{floor}-{source}-{target}-{fall}',floorFound=floor,source=source,target=target,fallTicks=fall)
 for name,c in [('disabled',{'enabled':0}),('angel',{'angel':1}),('angel-latched',{'angel':1,'kill':1,'kill2':1}),('disabled-latched',{'enabled':0,'kill':1,'kill2':1}),('underwater',{'underwater':1}),('above-water-target',{'underwater':1,'position':[1,50,3]}),('kill-latched',{'kill':1}),('kill2-latched',{'kill2':1})]:add(name,zones=[{**base,'type':0x240}],floorFound=0,**c)
 sequences=[]
 for kind in [0x40,0x200,0x240]:
  k.configure({'zones':[{**base,'type':kind}],'floorFound':0});rows=[k.endpoint()]
  k.f(0x578d24,100,100,100);k.put(0x566c7c,1);rows.append(k.endpoint());rows.append(k.endpoint())
  sequences.append({'name':f'latch-type{kind:x}','rows':rows})
 # Same XZ and kill2, outside its Y: one-shot first, persistent XYZ later.
 k.configure({'zones':[{**base,'type':0x240}],'floorFound':0,'position':[0,100,0]});rows=[k.endpoint()];k.f(0x578d28,0);rows.append(k.endpoint());sequences.append({'name':'kill2-then-kill','rows':rows})
 floors=[]
 for found,height,previous,no_gravity in [(1,0,0,False),(1,-1900,0,False),(0,0,1,False),(1,0,0,True),(0,0,1,True)]:
  c={'found':found,'height':height,'previousFloorFound':previous,'noGravity':no_gravity};k.configure({'floorFound':previous,'target':0,'zones':[]});k.floorQuery=c;k.u.mem_write(0x578c98,bytes([int(no_gravity)]));k.mode='floor';k.call(0x45f4b0);c['native']={**k.state(),'position':k.vec(0x578d24),'events':k.events};floors.append(c)
 resets=[]
 for mode in ['direct','archive']:
  for enabled,loaded in [(0,1),(1,0),(1,1)]:
   c={'mode':mode,'enabled':enabled,'modelLoaded':loaded};k.configure({**c,'kill':1,'kill2':1,'voiceActive':1,'voiceStarted':1,'fallTicks':9});k.mode='reset'
   if mode=='direct':k.call(0x460600)
   else:
    archive,data=0x30009000,0x30009100;k.put(archive,1,0x10000,data,0,0);k.u.mem_write(data,struct.pack('<3fI3HI',12,20,30,7,0,12345,0,1));k.call(0x46d2f0,archive,1)
   c['native']={**k.state(),'events':k.events};resets.append(c)
 voices=[]
 for name,c in [('start',{'target':7}),('update',{'target':7,'voiceActive':1,'voiceStarted':1}),('completed-no-replay',{'target':7,'voiceStarted':1}),('stop-leave-target',{'target':2,'voiceActive':1,'voiceStarted':1}),('source-only-no-play',{'source':7}),('sea-no-play',{'target':7,'sea':True}),('sea-active-still-updates',{'target':7,'sea':True,'voiceActive':1,'voiceStarted':1}),('kill2-no-play',{'target':7,'kill2':1}),('kill2-no-update',{'target':7,'kill2':1,'voiceActive':1,'voiceStarted':1}),('kill2-no-stop',{'target':2,'kill2':1,'voiceActive':1,'voiceStarted':1}),('dead-no-stop',{'health':0,'target':2,'voiceActive':1,'voiceStarted':1}),('disabled-no-stop',{'enabled':0,'target':2,'voiceActive':1,'voiceStarted':1}),('sound-disabled-attempt',{'target':7,'soundDisabled':1})]:
  k.configure(c);voices.append({'name':name,**c,'native':k.voice()})
 dispatches=[]
 for name,c in [('kill2-entry-before-voice-skip',{'target':7,'zones':[{**base,'type':0x200}]}),('kill-entry-voice-continues',{'target':7,'floorFound':0,'zones':[base]}),('fall-source-without-target-voice',{'source':7,'target':2,'floorFound':0})]:
  k.configure(c);rows=[]
  for tick in [1000,1001,1002]:k.put(0x557d3c,tick);rows.append({'tick':tick,'native':k.dispatch()})
  dispatches.append({'name':name,'initial':c,'rows':rows})
 sources=[Path(__file__),ROOT/'tools/native/emulate_particle_scheduler.py',ROOT/'tools/native/emulate_checkpoint_suspension.py',*[ROOT/f'evidence/native/pseudocode/{address}.c' for address in ['0046d050','00460600','0045f4b0','0046a7b0','004485b0','00461220','0049e620','0049e950','0049ea50']]]
 manifest=json.loads((ROOT/'public/assets/manifest.json').read_text());fall_asset=next(a for a in manifest['audio'] if a['source']=='waves.win/engine/fall.wav')
 report={'binarySha256':BINARY_HASH,'fpcw':'0x007f','scope':__doc__,'fallAnimationFixtureId':7,'fallSoundAsset':fall_asset,'cases':cases,'latchSequences':sequences,'floorProducer':floors,'resets':resets,'voices':voices,'dispatches':dispatches,'sourceHashes':{str(p.relative_to(ROOT)):hashlib.sha256(p.read_bytes()).hexdigest() for p in sources}}
 # These assertions describe the bounded evidence, not a JavaScript runtime
 # implementation. They also catch fixture leakage between independent rows.
 assert all(c['native']['health']==c.get('health',100) for c in cases)
 assert floors[1]['native']['floorFound']==1 and not floors[1]['native']['grounded']
 assert floors[3]['native']['floorFound']==0 and floors[4]['native']['floorFound']==1
 assert all(not c['native']['events'] for c in floors[3:])
 for row in resets:
  full=row['enabled'] and row['modelLoaded'];assert row['native']['kill']==(0 if full else 1);assert row['native']['kill2']==(0 if full else 1)
  assert row['native']['voiceActive']==1 and row['native']['voiceStarted']==(0 if full else 1)
 def names(row):return [e['event'] for e in row['native']['events']]
 assert names(dispatches[0]['rows'][0]).index('voice-play')<names(dispatches[0]['rows'][0]).index('camera-policy')
 assert 'candidate-search' not in names(dispatches[0]['rows'][0])
 assert all('candidate-search' in names(r) and not any(n.startswith('voice-') for n in names(r)) for r in dispatches[0]['rows'][1:])
 assert all('voice-update' in names(r) and 'candidate-search' not in names(r) for r in dispatches[1]['rows'][1:])
 report['boundedAssertionsPassed']=True
 output=ROOT/'evidence/native/camera-kill-zones-emulated.json';output.write_text(json.dumps(report,indent=2)+'\n');print(json.dumps({'output':str(output),'endpointCases':len(cases),'latchSequences':len(sequences),'floorProducerCases':len(floors),'resets':len(resets),'voiceCases':len(voices),'dispatchSteps':sum(len(d['rows'])for d in dispatches)}))
if __name__=='__main__':main()
