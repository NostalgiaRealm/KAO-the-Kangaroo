#!/usr/bin/env python3
"""Original475bd0/477270 and class10 update with renderer/audio boundaries hooked."""
import argparse, hashlib, json, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,case):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x100000)
 def floats(a,v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def values(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 calls=[];removed=[];frameIndex=-1
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49e620:
   calls.append({'type':'play','sample':word(sp+4),'position':values(word(sp+8),3),'near':values(sp+12,1)[0],'far':values(sp+16,1)[0],'param5':word(sp+20),'param6':word(sp+24)});ret(19)
  elif address==0x49ea50:
   count=word(0x57fde4);contributions=[]
   for i in range(count):
    slot=word(0x58d1a8+i*4);contributions.append({'slot':slot,'origin':values(0x57f1c8+i*12,3),'target':values(0x57e5c4+i*12,3),'length':values(0x5a95bc+i*4,1)[0],'active':bool(word(0x58d5c0+slot*0xe0))})
   calls.append({'type':'move','id':word(sp+4),'position':values(word(sp+8),3),'near':values(sp+12,1)[0],'far':values(sp+16,1)[0],'param5':word(sp+20),'contributions':contributions});ret()
  elif address in [0x47d6f0,0x474830,0x4920f0,0x496c30,0x463570]:ret()
  elif address==0x4790a0:
   base=word(sp+4);put(base+0x18,0);removed.append((base-0x58d5a8)//0xe0);ret()
  elif address==0x30001000:
   for slot in case['frames'][frameIndex].get('removeAfter',[]):put(0x58d5c0+slot*0xe0,0)
   ret()
 u.hook_add(UC_HOOK_CODE,hook)
 floats(0x58cbf0,[case.get('initialRange',0)]);put(0x58d0f8,123);put(0x5a95a8,0);put(0x5ccd24,1)
 call(0x475bd0);initial=calls[:];calls.clear();rows=[]
 for frameIndex,frame in enumerate(case['frames']):
  for slot in range(512):put(0x58d5c0+slot*0xe0,0)
  put(0x5581d8,int(frame.get('suspended',False)));put(0x4daad0,frame.get('health',100));floats(0x578d24,frame.get('player',[0,0,0]))
  for slot,b in enumerate(frame.get('beams',[])):
   base=0x58d5a8+slot*0xe0;particle=0x20000000+slot*0x100;board=particle+0x60
   put(base+0x10,0x47dcc0);put(base+0x14,particle);put(base+0x18,int(b.get('active',True)));floats(base+0x28,b['origin']);floats(base+0x34,b['target']);put(base+0x50,32);put(base+0x5c,0);put(base+0x60,0xffffff);put(base+0x64,b.get('mode',0));put(base+0x68,slot);put(base+0x8c,slot);put(base+0x98,-1)
   put(base+0xc4,int(b.get('always',False)));put(base+0xcc,1);put(0x5b4c20+slot*0x50,int(b.get('visible',True)));put(particle+0x54,board)
  count=len(frame.get('beams',[]))
  if frame.get('removeAfter'):
   base=0x58d5a8+count*0xe0;put(base+0x10,0x30001000);put(base+0x18,1);put(base+0xc4,1);put(base+0xcc,1);count+=1
  put(0x5ab27c,count-1);before=len(calls);call(0x477270,frame.get('elapsed',4))
  rows.append({'input':frame,'calls':calls[before:],'position':values(0x57fdd8,3),'range':values(0x58cbf0,1)[0],'accumulator':word(0x5a95b4),'randomState':word(0x5ccd24),'removed':removed[:]});removed.clear()
 return {'start':initial,'frames':rows}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);p.add_argument('--output',type=Path,default=Path('evidence/native/particle-ambient-audio-emulated.json'));a=p.parse_args();binary=a.exe.read_bytes()
 beam=lambda length,**kw:{'origin':[-length/2,0,0],'target':[length/2,0,0],**kw}
 cases=[{'name':'empty-retains-center','frames':[{},{}]}, {'name':'restart-retains-previous-range','initialRange':371.25,'frames':[{}]}]
 for length in [0,8,8.0001,255.999,256,900]:cases.append({'name':f'length-{length}','frames':[{'beams':[beam(length)]},{}]})
 for distance in [199.999,200,200.001]:cases.append({'name':f'nearby-strict-{distance}','frames':[{'player':[0,distance,0],'beams':[beam(100)]}]})
 cases.extend([
  {'name':'two-near-one-far','frames':[{'beams':[beam(600),{'origin':[50,25,-70],'target':[350,125,80]}, {'origin':[10000,0,0],'target':[10100,0,0]}]}]},
  {'name':'fractional-PC24','frames':[{'player':[1000.125,-12.5,-350.75],'beams':[{'origin':[-211.7,337.14,415.31],'target':[1713.63,-76.48,-1310.83]},{'origin':[800.1,9.2,-410.6],'target':[1199.4,-19.5,-299.1]}]}]},
  {'name':'inactive-visibility-and-suspension','frames':[{'beams':[beam(100,active=False),beam(300,visible=False),beam(700)]},{'suspended':True,'beams':[beam(700)]}]},
  {'name':'removed-after-contribution','frames':[{'beams':[beam(600),{'origin':[0,0,0],'target':[0,400,0]}],'removeAfter':[0]}]},
  {'name':'mode1-post-retarget','frames':[{'player':[100,12,40],'beams':[{'origin':[-100,50,70],'target':[800,600,300],'mode':1}]}]},
  {'name':'mode1-dead-removal','frames':[{'health':0,'beams':[beam(600,mode=1)]}]},
  {'name':'render-accumulator','frames':[{'elapsed':n,'beams':[beam(400)]}for n in [1,2,1,1,1000,3]]},
 ])
 for c in cases:c['native']=run(binary,c)
 a.output.write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'0x007f','method':'Original full475bd0 (zero named records),477270 and47dcc0. Audio, graphics, damage and actor-collision boundary calls intercepted. Original RNG and sound accumulator arithmetic execute unchanged.','cases':cases},indent=2)+'\n');print('Captured',len(cases),'native electrical ambience cases')
