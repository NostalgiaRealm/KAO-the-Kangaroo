#!/usr/bin/env python3
"""Original hurt-triggered life icon timing, reset and texture selection."""
import hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine
ROOT=Path(__file__).resolve().parents[2]
EXE=Path('/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe')
binary=EXE.read_bytes();u,put,word,ret,call=machine(binary)
animation=ROOT/'public/assets/text/bonus/pictgrms/zycie.at'
frames=[[int(v.strip()) for v in line.split(':')] for line in animation.read_text().splitlines() if line.strip()]
put(0x5235f8,0x30002000,len(frames),sum(delay for _,delay in frames))
for i,(frame,delay) in enumerate(frames):put(0x30002000+i*8,frame+100,delay)
put(0x523608,0x30002100,1,1);put(0x30002100,200,1)
put(0x5ccda8,0x30001000);u.mem_write(0x55a888,b'boss.01\0');draws=[]
def hook(uc,address,size,data):
 if address in [0x30001000,0x4b364e,0x40215d,0x42ebd0]:ret()
 elif address==0x401447:
  sp=uc.reg_read(UC_X86_REG_ESP);draws.append([word(sp+4+i*4) for i in range(10)]);ret()
u.hook_add(UC_HOOK_CODE,hook)
def sample(tick):
 put(0x557d3c,tick);draws.clear();call(0x41ab90)
 return {'tick':tick,'start':word(0x523654),'frame':draws[0][5]-100}
timelines=[]
for name,start,ticks in [
 ('ordinary-hurt',100,list(range(95,201))),
 ('unsigned-wrap',0xfffffff0,[0xfffffff0,0xffffffff,0,23,24,35,36,47,48,67,68]),
 ('clock-rewind',1000,[50,1000,1040,1052,1064,1083,1084]),
]:
 call(0x41be00);put(0x557d3c,start);call(0x41aea0)
 timelines.append({'name':name,'start':start,'samples':[sample(t) for t in ticks]})
call(0x41be00);reset=[sample(t) for t in [0,40,84,1000,0x7fffffff,0x80000000]]
damage=[]
for name,amount,tick,last,release,invincible,health in [
 ('ordinary',20,1000,0,0,0,100),('cooldown-rejected',20,247,0,0,0,100),
 ('cooldown-boundary',20,248,0,0,0,100),('zero-rejected',0,1000,0,0,0,100),
 ('release-rejected',20,249,0,1,0,100),('release-boundary',20,250,0,1,0,100),
 ('release-lethal-rejected',100,249,0,1,0,80),('release-lethal-boundary',100,250,0,1,0,80),
 ('invincible-accepted',20,1000,0,0,1,100),('lethal-accepted',100,1,0,0,0,80),
]:
 call(0x41be00);put(0x557d3c,tick);put(0x557d44,release);put(0x565a84,last);put(0x56621c,62)
 put(0x578d4c,invincible);put(0x4daad0,health);put(0x578de0,0)
 accepted=call(0x463690,0,amount,0)
 damage.append({'name':name,'amount':amount,'tick':tick,'lastDamageTick':last,'releaseVersion':release,'invincible':bool(invincible),'health':health,'accepted':bool(accepted),'nativeHealth':word(0x4daad0),'start':word(0x523654),'frameAfter40':sample((tick+40)&0xffffffff)['frame']})
report={'binarySha256':hashlib.sha256(binary).hexdigest(),'animationSha256':hashlib.sha256(animation.read_bytes()).hexdigest(),'frames':frames,'scope':'Original463690 damage gates/health and41aea0 timestamp; original41be00 reset;41ab90 HUD age gate and454550 texture selector. Sprite/font/device output and death debug log are intercepted. Texture handles are controlled integer frame identifiers. No native GPU comparison.','timelines':timelines,'reset':reset,'damage':damage}
(ROOT/'evidence/native/hud-life-emulated.json').write_text(json.dumps(report,indent=2)+'\n')
print('Captured',sum(len(t['samples'])for t in timelines)+len(reset),'native icon selections and',len(damage),'hurt cases')
