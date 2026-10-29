#!/usr/bin/env python3
"""Original45ada0 scheduler plus49f840 completion-link detachment and sound pool.

No scheduler/allocator/spatial calls are replaced. Synthetic model cue tables
exercise overlap, movement, completion, simultaneous cues and loop switching;
the final case uses the shipped Level28 TASCIAG cue table. Only DirectSound,
timer and logging boundaries use the existing sound-pool harness.
"""
import hashlib,json
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_sound_pool import Kernel,EXE,E,V,bits

ROOT=Path(__file__).resolve().parents[2]
binary=Path(EXE).read_bytes()
model_path=ROOT/'public/assets/models/objects/tasciag/output.bin.json'
shipped=json.loads(model_path.read_text())
models={
 'ordinary':{'motions':[{'name':'a','frameCount':4},{'name':'b','frameCount':4}],
  'soundEvents':[{'motion':'a','frame':0,'sample':'first'},{'motion':'a','frame':1,'sample':'second'},{'motion':'b','frame':0,'sample':'first'}]},
 'simultaneous':{'motions':[{'name':'a','frameCount':4}],
  'soundEvents':[{'motion':'a','frame':0,'sample':'first'},{'motion':'a','frame':0,'sample':'first'},{'motion':'a','frame':0,'sample':'second'}]},
 'loops':{'motions':[{'name':'a','frameCount':4}],
  'soundEvents':[{'motion':'a','frame':0,'sample':'loop'},{'motion':'a','frame':1,'sample':'loop'},{'motion':'a','frame':2,'sample':'first'}]},
 'tasciag':{'motions':[{'name':m['name'],'frameCount':m['frameCount']}for m in shipped['motions']], 'soundEvents':shipped['soundEvents']},
}
sample_names=['first','second','loop','objects/tasmocia']
def animate(actor,frame,position=None,**extra):
 return {'op':'animation','actor':actor,'source':'a','sourceFrame':frame,'position':position or[0,0,-600],**extra}
cases=[
 {'name':'prior-tail-freezes-current-keeps-moving-and-old-completion-does-not-unlink-new', 'model':'ordinary','actors':['a'], 'steps':[
  animate('a',0,[0,0,-500]),animate('a',1,[0,0,-600]),animate('a',1.75,[0,0,-700]),
  {'op':'complete','slot':0},animate('a',2,[0,0,-800]),{'op':'complete','slot':1},
  animate('a',0,[0,0,-900])]},
 {'name':'simultaneous-cues-retain-all-tails-only-last-follows', 'model':'simultaneous','actors':['a'],'steps':[
  animate('a',0),animate('a',0.5,[0,0,-700]),animate('a',1,[0,0,-800])]},
 {'name':'transition-target-and-disabled-preserve-tail-contract','model':'ordinary','actors':['a'],'steps':[
  animate('a',0),animate('a',1,[0,0,-700],target='b',targetFrame=0,blendFrames=3),
  animate('a',1,[0,0,-800],disabled=True),animate('a',1,[0,0,-900],target='b',targetFrame=0,blendFrames=3)]},
 {'name':'loop-switch-stops-loop-and-nonloop-tail-stays-independent','model':'loops','actors':['a'],'steps':[
  animate('a',0),animate('a',2),animate('a',1),animate('a',2),animate('a',0)]},
 {'name':'level28-two-near-conveyors-keep-two-generations','model':'tasciag','actors':['tasma1','tasma2'],'steps':[
  animate('tasma1',1,[0,0,-850],source='#0'),animate('tasma2',1,[0,0,-900],source='#0'),
  animate('tasma1',0,[0,0,-850],source='#0'),animate('tasma2',0,[0,0,-900],source='#0'),
  animate('tasma1',1,[0,0,-850],source='#0'),animate('tasma2',1,[0,0,-900],source='#0'),
  {'op':'update'}]},
]

for case in cases:
 k=Kernel(binary);model=models[case['model']];next_address=0x30070000;actors={};calls=[]
 def alloc(size):
  global next_address
  p=next_address;next_address+=(size+15)&~15;return p
 def record(uc,a,size,data):
  if a in [0x49e620,0x49ea50,0x49f840,0x49e950]:
   sp=uc.reg_read(UC_X86_REG_ESP);calls.append({'address':hex(a),'first':k.word(sp+4),'second':k.word(sp+8)})
 k.u.hook_add(UC_HOOK_CODE,record)
 for name in case['actors']:
  state,header,model_record,motions,cues,handles,position=[alloc(s)for s in[36,20,64,len(model['motions'])*40,len(model['soundEvents'])*28,len(model['soundEvents'])*4,12]]
  for i,m in enumerate(model['motions']):k.put(motions+i*40,m['frameCount'])
  k.put(model_record+0x38,motions);k.put(header+4,model_record);k.put(header+8,len(model['soundEvents']));k.put(header+0x10,cues)
  for i,c in enumerate(model['soundEvents']):
   sample=sample_names.index(c['sample']);loop=c['sample']=='loop';mi=next(j for j,m in enumerate(model['motions'])if m['name']==c['motion'])
   k.put(cues+i*28+12,sample);k.put(cues+i*28+16,int(loop));k.put(cues+i*28+20,mi);k.put(cues+i*28+24,c['frame']);k.put(handles+i*4,-1);k.put(0x5cd41c+sample*0x58,int(loop))
  for offset,value in [(0,header),(4,-1),(8,-1),(12,bits(360)),(16,bits(1200)),(20,-1),(28,handles)]:k.put(state+offset,value)
  actors[name]=(state,position,handles)
 for step in case['steps']:
  calls.clear();trace_start=len(k.trace)
  if step['op']=='animation':
   state,pos,_=actors[step['actor']];k.floats(pos,[v if i!=2 else-v for i,v in enumerate(step['position'])]);k.put(state+32,int(step.get('disabled',False)))
   motion=lambda key:next(i for i,m in enumerate(model['motions'])if m['name']==step.get(key,step['source']))
   k.call(0x45ada0,state,pos,motion('source'),bits(step['sourceFrame']),motion('target'),bits(step.get('targetFrame',0)),0,step.get('blendFrames',0))
  elif step['op']=='complete':k.buffers[step['slot']]['playing']=False
  k.ms+=8;k.floats(0x30060000,[0,0,0]);k.call(0x49f880,0x30060000,0)
  native=k.snapshot()
  for e in native['emitters']:
   p=E+e['slot']*0x54;e['sample']=sample_names[e['sample']];e['position']=[k.f(p+4),k.f(p+8),-k.f(p+12)];e['completionLink']=hex(k.word(p+0x40))
  for v in native['voices']:v['sample']=sample_names[v['sample']]
  native['actors']={name:{'latestEmitter':k.word(state+20),'linked':k.word(state+24),'loopHandles':[k.word(handles+i*4)for i in range(len(model['soundEvents']))]}for name,(state,_,handles)in actors.items()}
  native['schedulerCalls']=calls[:];native['deviceCalls']=k.trace[trace_start:];step['native']=native

result={'binarySha256':hashlib.sha256(binary).hexdigest(),'method':__doc__,'fpcw':'007f','shippedModel':{'path':str(model_path.relative_to(ROOT)),'sha256':hashlib.sha256(model_path.read_bytes()).hexdigest()},'models':models,'cases':cases}
out=ROOT/'evidence/native/animation-sound-overlap-emulated.json';out.write_text(json.dumps(result,indent=2)+'\n')
print('Captured',len(cases),'original scheduler/pool scenarios and',sum(len(c['steps'])for c in cases),'steps')
