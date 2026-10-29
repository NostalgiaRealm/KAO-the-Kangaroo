#!/usr/bin/env python3
"""Original angel activation, root motion, presentation, audio and draw calls."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
from emulate_particle_scheduler import machine

def context(binary,angel,hero):
 u,put,word,ret,call=machine(binary);sounds=[];draws=[];sound_calls=[];backend=0x30001000;matrixout=0x30002000
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def values(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def model(address,metadata,roots,data):
  put(address+0x38,metadata);put(address+0x4c,roots);index=0
  for i,m in enumerate(data['motions']):
   put(metadata+i*40,m['frameCount']);put(metadata+i*40+36,index);index+=m['frameCount']
  floats(roots,*[v for m in data['motions']for row in m['rootMotion']for v in row])
 model(0x565968,0x30003000,0x30004000,angel);model(0x5660d0,0x30005000,0x30008000,hero)
 # Original observer definitions and event rows; only actual sound I/O is hooked.
 for observer,definition,modelptr,events in [(0x566a50,0x30040000,0x565968,angel['soundEvents']),(0x565a40,0x30041000,0x5660d0,[])]:
  records=definition+0x100;handles=definition+0x80;put(observer,definition,0xffffffff,0xffffffff,0,0x47c35000,0xffffffff,0,handles,0);put(definition+4,modelptr,len(events));put(definition+0x10,records)
  for i,e in enumerate(events):put(records+i*28+12,0x12340000+i,0,e['motionIndex'],e['frame']);put(handles+i*4,0xffffffff)
 def hook(uc,a,size,user):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x4a09f0:ret(0)
  elif a==0x49e620:
   callback=word(sp+20);voice=0x100+len(sounds)
   if callback:put(callback,1)
   sounds.append({'type':'play','sample':'charact/aniolek','cue':word(sp+4)-0x12340000,'position':values(word(sp+8),3),'near':values(sp+12,1)[0],'far':values(sp+16,1)[0]});ret(voice)
  elif a==0x49ea50:sounds.append({'type':'move','position':values(word(sp+8),3),'near':values(sp+12,1)[0],'far':values(sp+16,1)[0]});ret()
  elif a==0x49f840:sounds.append({'type':'stop'});ret()
  elif a==0x45ada0:
   sound_calls.append({'observer':'angel'if word(sp+4)==0x566a50 else'hero','sourceFrame':values(sp+16,1)[0],'targetFrame':values(sp+24,1)[0],'progress':word(sp+28),'blend':word(sp+32)})
  elif a in [backend,0x46c3b0]:ret()
  elif a==0x426280:ret(1)
  elif a==0x4112c0:
   draws.append({'type':'pose','sourceMotion':word(sp+8),'sourceFrame':values(sp+12,1)[0],'targetMotion':word(sp+16),'targetFrame':values(sp+20,1)[0],'weight':values(sp+24,1)[0]});ret()
  elif a==0x411970:
   ptr=word(sp+8);draws.append({'type':'draw','alpha':u.mem_read(0x565968+0xa7,1)[0],'typeWord':word(ptr),'angles':list(struct.unpack('<3H',u.mem_read(ptr+4,6))),'position':values(ptr+52,3),'scale':values(ptr+68,1)[0],'mirror':word(sp+12),'flags':word(sp+16)});ret()
 u.hook_add(UC_HOOK_CODE,hook);u.mem_write(backend,b'\xc3');put(0x5ccda8,backend)
 u.reg_write(UC_X86_REG_FPCW,0x027f);call(0x401299);u.reg_write(UC_X86_REG_FPCW,0x007f)
 death=next(i for i,m in enumerate(hero['motions'])if m['name']=='falldie')
 put(0x565ffc,death)
 for i,m in enumerate(hero['motions']):put(0x565d5c+i*4,m['frameCount'])
 for a,v in [(0x55b07c,1),(0x578d6c,89),(0x578d70,30),(0x578d74,180),(0x56621c,62),(0x565a84,-248),(0x565fb8,0),(0x635730,0),(0x5660a4,death),(0x5660ac,death)]:put(a,v)
 def activate():
  u.reg_write(UC_X86_REG_ESP,0x100ff000);u.reg_write(UC_X86_REG_EBX,0);u.reg_write(UC_X86_REG_ESI,1);u.reg_write(UC_X86_REG_EAX,word(0x578d78));u.emu_start(0x46af7c,0x46b006,count=1000)
 def death_clock():
  u.reg_write(UC_X86_REG_ESP,0x100ff000);u.reg_write(UC_X86_REG_EBX,0);u.reg_write(UC_X86_REG_ESI,1);u.emu_start(0x46ae6f,0x46aea8,count=1000)
 def present(pass_id=0):
  sounds.clear();draws.clear();sound_calls.clear();call(0x4695f0);call(0x46bfc0,pass_id)
  return {'heroAlpha':u.mem_read(0x566058,1)[0],'angelAlpha':u.mem_read(0x56607e,1)[0],'frame':word(0x566068),'sounds':sounds.copy(),'soundCalls':sound_calls.copy(),'draws':draws.copy()}
 return u,put,word,call,floats,values,activate,death_clock,present

def sequence(binary,angel,hero,c):
 u,put,word,call,floats,values,activate,death_clock,present=context(binary,angel,hero)
 floats(0x578d24,*c['position']);u.mem_write(0x578d1c,struct.pack('<3H',*c['angles']));put(0x578d7c,c['mode']);rows=[]
 for tick in range(c.get('steps',540)):
  put(0x557d3c,tick);put(0x566b40,tick&3)
  if word(0x578d78):call(0x4644c0)
  death_clock()
  if not tick&3:activate()
  presentation=present()
  rows.append({'tick':tick,'deathTicks':word(0x565c64),'active':bool(word(0x578d78)),'frame':word(0x578d68),'position':values(0x578d38,3),'angles':list(struct.unpack('<3H',u.mem_read(0x578d30,6))),'cameraAngle':word(0x5248e0)&65535,'presentation':presentation})
 return rows

def presentation(binary,angel,hero,c):
 u,put,word,call,floats,values,activate,death_clock,present=context(binary,angel,hero)
 for a,v in [(0x578d7c,c['mode']),(0x578d78,c['active']),(0x578d68,c['frame']),(0x565c64,c['deathTicks']),(0x557d3c,c['tick']),(0x565a84,c['lastDamageTick']),(0x566b40,c['quarter'])]:put(a,v)
 floats(0x578d38,123.25,456.5,-789.75);u.mem_write(0x578d30,struct.pack('<3H',512,40000,1024));return present(c.get('pass',0))

def body_root(binary,angel,hero,c):
 u,put,word,call,floats,values,activate,death_clock,present=context(binary,angel,hero);indices={m['name']:i for i,m in enumerate(hero['motions'])}
 for a,v in [(0x5660a4,indices[c['source']]),(0x5660ac,indices[c['target']]),(0x578d08,c['sourceFrame']),(0x578d0c,c['targetFrame']),(0x578d18,c['progress']),(0x566b70,c['blend']),(0x566b40,c['quarter'])]:put(a,v)
 floats(0x578d24,*c['position']);floats(0x565950,c['rootScale']);floats(0x56608c,1);u.mem_write(0x578d1e,struct.pack('<H',c['yaw']));call(0x4644c0)
 return values(0x578d24,3)

def angel_root(binary,angel,hero,c):
 u,put,word,call,floats,values,activate,death_clock,present=context(binary,angel,hero)
 put(0x578d78,1);put(0x578d68,c['frame']);put(0x578d18,c['progress']);put(0x566b70,c['blend']);put(0x566b40,c['quarter'])
 floats(0x578d38,*c['position']);u.mem_write(0x578d1e,struct.pack('<H',c['yaw']));call(0x4644c0)
 return values(0x578d38,3)

def camera_origin(binary,angel,hero,c):
 u,put,word,call,floats,values,activate,death_clock,present=context(binary,angel,hero)
 floats(0x578d24,*c['hero']);floats(0x578d38,*c['angel']);floats(0x524834,c['targetHeight']);floats(0x5248f8,c['originHeight'])
 put(0x578d78,c['active']);put(0x578e10,c['fallTicks']);put(0x566c7c,1)
 # Loaded-hero return and 46d050 target output are original instructions.
 result=call(0x46d050,0x30050000,0x30050010)
 return {'allowFollow':bool(result),'target':values(0x30050000,3),'height':values(0x30050010,1)[0]}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();angel=json.loads(Path('public/assets/models/charact/angel/output.bin.json').read_text());hero=json.loads(Path('public/assets/models/charact/denis.win/output.bin.json').read_text())
 sequences=[{'name':'ordinary-death','mode':0,'position':[-3024.125,136.5,-6500.75],'angles':[512,0x1234,1024]},{'name':'vehicle-death','mode':2,'position':[100,200,-300],'angles':[0,32768,0]}]
 for c in sequences:c['native']=sequence(binary,angel,hero,c)
 cases=[]
 for mode in [0,1,2]:
  for death_ticks in [0,1,127,128,164,248,479,480,501]:
   cases.append({'mode':mode,'active':1,'frame':88 if death_ticks&1 else 5,'deathTicks':death_ticks,'tick':death_ticks+100,'lastDamageTick':100,'quarter':death_ticks&3})
 cases.extend([{'mode':0,'active':active,'frame':frame,'deathTicks':165,'tick':tick,'lastDamageTick':100,'quarter':quarter,'pass':pass_id}for active,frame,tick,quarter,pass_id in [(0,0,300,2,0),(1,15,162,3,0),(1,89,286,0,0),(1,147,287,1,0),(1,500,349,2,0),(1,5,100,3,1)]])
 for c in cases:c['native']=presentation(binary,angel,hero,c)
 roots=[]
 for yaw in [0,0x1234,0x8000,0xffff]:
  for quarter in range(4):
   for blend in [0,5]:roots.append({'source':'run'if blend else'falldie','target':'falldie','sourceFrame':12,'targetFrame':13,'progress':2 if blend else 0,'blend':blend,'quarter':quarter,'position':[-3000.25,123.5,-6000.75],'yaw':yaw,'rootScale':0 if blend else 1})
 for c in roots:c['native']=body_root(binary,angel,hero,c)
 angelroots=[{'frame':frame,'blend':5,'progress':progress,'quarter':quarter,'position':[100,200,-300],'yaw':0x1234}for frame in [30,88]for progress in range(5)for quarter in range(4)]
 for c in angelroots:c['native']=angel_root(binary,angel,hero,c)
 cameras=[{'hero':[123,456,-789],'angel':[-50,1000,80],'active':active,'fallTicks':fall,'targetHeight':60,'originHeight':200}for active in [0,1]for fall in [0,100]]
 for c in cameras:c['native']=camera_origin(binary,angel,hero,c)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'0x007f','trigInitializationFpcw':'0x027f','method':'Original46a7b0 death clock block46ae6f..46aea8 and activation block46af7c..46b006 with caller registers reconstructed; complete4644c0/414910 root motion,4695f0 presentation,45ada0 event schedule and46bfc0 renderer selection. Model metadata/root tables and cue rows are the extracted original assets. Hooks capture GPU/audio boundary calls; unrelated hero rendering is intercepted.','sequences':sequences,'presentationCases':cases,'bodyRootCases':roots,'cameraOrigins':cameras,'angelRootCases':angelroots}
 Path('evidence/native/death-angel-emulated.json').write_text(json.dumps(result,indent=2)+'\n');print('Captured',sum(len(c['native'])for c in sequences),'angel ticks,',len(cases),'presentation cases,',len(roots),'body root cases,',len(angelroots),'transition-root cases and',len(cameras),'camera origins')
