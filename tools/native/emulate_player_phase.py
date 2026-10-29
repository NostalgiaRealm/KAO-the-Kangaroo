#!/usr/bin/env python3
"""Original hero reset branches and independent phase/snapshot arithmetic.

460600 executes whole; archive cases execute46d2f0 with real418140. Full-reset
443340 executes with other subsystem bodies captured. Initial-load cases enter
the original451bc8..451c11 tail after asset loading, including both real reset
calls and443340. Per-player timing uses original46a929..46a93e,46aeef branch,
4695f0..469603 snapshot,46b664 increment. Movement/graph bodies are not run.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EBP,UC_X86_REG_EBX,UC_X86_REG_ESI
from emulate_particle_scheduler import machine
from emulate_player_idle import run as run_graph


def capture(binary,c):
 u,put,word,ret,call=machine(binary);trace=[]
 for a,v in [(0x55b07c,c.get('enabled',1)),(0x578d44,c.get('modelLoaded',1)),(0x557d44,c.get('releaseVersion',1)),(0x566c70,2),(0x565d5c,40),(0x565d5c+8,40),(0x578d04,100),(0x569c84,20),(0x4daad4,120),(0x4daad0,7),(0x5ccd24,12345),(0x566b40,c.get('phase',3)),(0x566028,9),(0x566b44,0x42),(0x54c070,0),(0x54c060,0),(0x4d2d48,2),(0x578d84,77)]:put(a,v)
 # Archive store/load is the actual fixed26-byte method, including reset.
 archive,data=0x30001000,0x30010000;put(archive,1,0x10000,data,0,0)
 u.mem_write(data,struct.pack('<3fI3HI',12.5,20,-100,7,0,12345,0,1))
 # Other world-reset subsystems are outside the phase claim. Original60600
 # remains executable rather than being replaced by a phase assignment.
 reset_hooks={0x499190,0x448490,0x475b10,0x49e9d0,0x4a85b0,0x475bd0,0x41be00,0x43d1a0,
              0x49ffa0,0x4a85d0,0x4a8710,0x4a8780,0x4a87c0,0x4a8810,0x41b220,0x40e5f0,
              0x428c20,0x4429a0,0x453f40,0x41bd90}
 def hook(uc,a,size,user):
  if a==0x460600:trace.append({'call':'reset','phaseBefore':word(0x566b40)})
  elif a==0x443340:trace.append({'call':'world-reset'})
  elif a in reset_hooks or a in [0x42ebd0,0x45b090]:ret()
 u.hook_add(UC_HOOK_CODE,hook)
 mode=c.get('reset','direct')
 if mode=='archive':call(0x46d2f0,archive,1)
 elif mode=='world':call(0x443340)
 elif mode=='initial-tail':
  u.mem_write(0x30002000,b'level.01\0');u.reg_write(UC_X86_REG_ESP,0x100ff000);u.reg_write(UC_X86_REG_ESI,0x30002000)
  u.emu_start(0x451bc8,0x451c11,count=1000000,timeout=3000000)
  assert u.reg_read(UC_X86_REG_EIP)==0x451c11
 elif mode!='none':call(0x460600)
 reset={'phase':word(0x566b40),'renderPhase':word(0x566028),'cachedFlags':word(0x566b44),'source':word(0x5660a4),'target':word(0x5660ac),'sourceFrame':word(0x578d08),'targetFrame':word(0x578d0c),'fallTicks':word(0x578d84),'trace':trace}
 rows=[]
 for step in range(12):
  global_tick=c.get('globalTick',126)+step;put(0x557d3c,global_tick)
  before=word(0x566b40);u.reg_write(UC_X86_REG_ESP,0x100ff000);u.reg_write(UC_X86_REG_EBX,0);u.reg_write(UC_X86_REG_ESI,1)
  u.emu_start(0x46a929,0x46a93e,count=20);assert u.reg_read(UC_X86_REG_EIP)==0x46a93e
  sample=bool(u.reg_read(UC_X86_REG_EBP));phase=word(0x566b40)
  u.emu_start(0x46aeef,0x46aef7 if sample else 0x46b527,count=5)
  assert u.reg_read(UC_X86_REG_EIP)==(0x46aef7 if sample else 0x46b527)
  u.emu_start(0x4695f0,0x469603,count=10);assert u.reg_read(UC_X86_REG_EIP)==0x469603
  snapshot=word(0x566028)
  u.emu_start(0x46b664,0x46b66a,count=2);assert u.reg_read(UC_X86_REG_EIP)==0x46b66a
  rows.append({'globalTick':global_tick,'counterBefore':before,'sampleInputAndGraph':sample,'movementPhase':phase,'renderPhase':snapshot,'counterAfter':word(0x566b40)})
 return {**c,'native':{'reset':reset,'steps':rows}}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[{'name':f'{reset}-tick{tick}','reset':reset,'globalTick':tick}for reset in ['direct','archive','world','initial-tail']for tick in [0,125,126,127]]
 cases += [{'name':name,**c}for name,c in [('player-disabled',{'enabled':0}),('model-unloaded',{'modelLoaded':0}),('release-disabled',{'releaseVersion':0}),*[ (f'ordinary-phase{phase}',{'reset':'none','phase':phase})for phase in [0,1,2,3,4,5,0xffffffff]]]]
 model=json.loads(Path('public/assets/models/charact/denis.win/output.bin.json').read_text());definition=Path('decoded/charact/denis.win/anim3.def').read_text()
 graphs=[{'tick':tick,'native':run_graph(binary,{'tick':tick,'seed':1,'frame':0,'targetFrame':1,'idleCount':-1,'steps':1},model,definition)[0]}for tick in[0,125,126,127]]
 result={'graphFrames':graphs,'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,'cases':[capture(binary,c)for c in cases]}
 Path('evidence/native/player-phase-emulated.json').write_text(json.dumps(result,indent=2)+'\n');print(f'Captured {len(cases)} reset/phase cases and{len(cases)*12} phase steps')
