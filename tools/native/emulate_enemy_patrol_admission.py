#!/usr/bin/env python3
"""Original patrol query cadence/reset fields with controlled collision results.
No Wine, GPU, native process, product edits or full-fight claim.
"""
import hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EAX
from emulate_vehicle_motion import Kernel,f
from emulate_particle_scheduler import machine

ROOT=Path(__file__).resolve().parents[2]
EXE=Path('/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe')
OUTPUT=ROOT/'evidence/native/enemy-patrol-admission-emulated.json'
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()

def reset_fields(binary,count):
 u,put,word,ret,call=machine(binary);rows=[]
 put(0x513c30,count);put(0x4d2d48,2)
 for i in range(count):
  a=0x513c40+i*0x2e0;put(a,i);put(a+0x174,-1);put(a+0x214,15)
  put(a+0x21c,-1);put(a+0x220,77);put(a+0x224,99);put(a+0x210,6)
 def hook(uc,address,size,data):
  sp=uc.reg_read(UC_X86_REG_ESP)
  if address==0x4a34b0:
   i=word(sp+20);u.mem_write(word(sp+4),struct.pack('<3f',-72.7192-i*10,-269,426.8784));ret()
  elif address==0x40b420:
   a=word(sp+4);rows.append({'index':word(sp+8),'argumentSubtick':word(sp+12),'pathDirection':word(a+0x21c),'pathBlockedTicks':word(a+0x220),'storedSubtick':word(a+0x224)});ret()
  elif address in [0x41d470,0x408570,0x43bdf0,0x43bdb0,0x43cac0,0x43d170,0x4a3ca0,0x49e5c0]:ret()
 u.hook_add(UC_HOOK_CODE,hook);call(0x40e5f0)
 assert len(rows)==count and all(x['pathBlockedTicks']==2 and x['pathDirection']==1 for x in rows)
 return {'count':count,'before':{'pathDirection':-1,'pathBlockedTicks':77,'storedSubtick':99},'initialDispatchBoundaries':rows}

def prefix(k,sub):
 a=k.heap;k.u.mem_write(a,bytes(0x300));k.write(a+0x60,'B',1);k.write(a+0x34,'I',3);k.write(a+0x40,'I',6);k.write(a+0x224,'I',99)
 def hook(uc,address,size,data):
  if address==0x43c500:uc.reg_write(UC_X86_REG_EIP,k.finish)
 h=k.u.hook_add(UC_HOOK_CODE,hook)
 k.write(k.stack+0x1f004,'3I',a,0,sub);k.call(0x40b420);k.u.hook_del(h)
 row={'argumentSubtick':sub,'storedSubtick':k.read(a+0x224,'I'),'frame':k.read(a+0x34,'I'),'sourceFrame':k.read(a+0x40,'I')}
 assert row['storedSubtick']==sub
 return row

def state(k):
 a=k.heap
 return {'position':k.read(a+8,'3f'),'yawDegrees':k.read(a+0x24,'f'),'yawIndex':k.read(a+0x18,'I'),'pathIndex':k.read(0x61a510,'I'),'pathFraction':k.read(0x61a514,'f'),'pathDirection':k.read(a+0x21c,'i'),'pathBlockedTicks':k.read(a+0x220,'i'),'subtick':k.read(a+0x224,'i')}

def configure(k,path,blocked,sub,collisions=1,actor_state=1):
 a=k.heap;k.u.mem_write(a,bytes(0x300));k.write(a+8,'3f',*path[0]);k.write(a+0x24,'f',-112);k.write(a+0x18,'I',0);k.write(a+0x60,'B',actor_state)
 k.write(a+0x120,'I',1);k.write(a+0x21c,'i',1);k.write(a+0x220,'i',blocked);k.write(a+0x224,'i',sub);k.write(a+0x230,'I',collisions);k.write(a+0x2c4,'I',1)
 k.write(0x61a410,'I',len(path));k.write(0x61a510,'If',0,0)
 for i,p in enumerate(path):k.write(0x5f6410+i*0x900,'9f',*p,0,0,0,0,0,0)
 k.write(k.stack+0x1f004,'3I',0x5f6410,len(path),0);k.call(0x4a3260)

def main():
 if OUTPUT.exists():raise SystemExit(f'Refusing to overwrite {OUTPUT}')
 binary=EXE.read_bytes();scene=json.loads((ROOT/'public/assets/scenes/boss.01.json').read_text());actor=next(x for x in scene['enemies']if x['id']=='boss1')
 path=[[f(v*(-1 if i==2 else 1))for i,v in enumerate(p)]for p in actor['path']]
 reset=[reset_fields(binary,n)for n in [1,2,5]]
 k=Kernel(binary,0x7f);prefixes=[prefix(k,i)for i in range(4)];queries=[];query_result=0
 def hook(uc,address,size,data):
  if address==0x409840:
   sp=uc.reg_read(UC_X86_REG_ESP);queries.append({'position':k.read(sp+4,'3f'),'extent':k.read(sp+16,'3f'),'gravity':k.read(sp+28,'I'),'return':query_result})
   uc.reg_write(UC_X86_REG_EIP,k.read(sp,'I'));uc.reg_write(UC_X86_REG_ESP,sp+4);uc.reg_write(UC_X86_REG_EAX,query_result)
 k.u.hook_add(UC_HOOK_CODE,hook)
 cases=[]
 inputs=[(b,s,q,1,1)for b in [0,1,2]for s in range(4)for q in [0,1,2]]
 inputs += [(0,s,2,0,1)for s in range(4)]+[(0,s,2,1,3)for s in range(4)]
 for blocked,sub,result,collisions,actor_state in inputs:
  configure(k,path,blocked,sub,collisions,actor_state);queries.clear();query_result=result;before=state(k)
  k.write(k.stack+0x1f004,'IfI',k.heap,f(1.8),0);k.call(0x4099c0);after=state(k)
  expected_queries=int(blocked==0 and sub==0 and collisions!=0)
  assert len(queries)==expected_queries
  if expected_queries and result:
   assert after['pathBlockedTicks']==300 and after['pathDirection']==-1
   assert after['position']==before['position'] and after['yawDegrees']==before['yawDegrees'] and after['yawIndex']==before['yawIndex']
  else:assert after['pathBlockedTicks']==max(0,blocked-1) and after['pathDirection']==1
  cases.append({'id':f'blocked{blocked}-sub{sub}-query{result}-collision{collisions}-state{actor_state}','input':{'blocked':blocked,'subtick':sub,'queryResult':result,'collisions':collisions,'state':actor_state,'speed':f(1.8),'gravity':1,'slowTurning':1},'before':before,'queries':list(queries),'native':after})
 sequences=[]
 for initial_blocked in [2,0]:
  configure(k,path,initial_blocked,0);steps=[];query_result=2
  for label,sub in [('initial-dispatch',0),('tick0',0),('tick1',1),('tick2',2),('tick3',3),('tick4',0)]:
   queries.clear();k.write(k.heap+0x224,'i',sub);before=state(k);k.write(k.stack+0x1f004,'IfI',k.heap,f(1.8),0);k.call(0x4099c0)
   steps.append({'label':label,'before':before,'queries':list(queries),'native':state(k)})
  sequences.append({'initialBlockedTicks':initial_blocked,'queryResult':2,'steps':steps})
 report={'binary':str(EXE),'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'0x007f','trigInitialization':'0x027f','scope':'Original40e5f0 reset captures +220 before controlled initial40b420 leaves; original40b420 prefix executes through +224 assignment then stops at motion-count leaf43c500; original4099c0 patrol and spline run unchanged, only409840 query result controlled. No geometry, floor tail, full actor/AI update, actual startup replay, Wine/GPU or product writes. Sequences explicitly use declared subticks and constant query result; not native startup observations.','sources':{p:sha(ROOT/p)for p in ['tools/native/emulate_enemy_patrol_admission.py','tools/native/emulate_vehicle_motion.py','tools/native/emulate_particle_scheduler.py','public/assets/scenes/boss.01.json','decoded/charact/boss1/enemy.def']},'actorInput':{'id':'boss1','pathNative':path,'yawDegrees':-112,'speed':f(1.8)},'reset':reset,'callerPrefix':prefixes,'cases':cases,'sequences':sequences}
 OUTPUT.write_text(json.dumps(report,indent=2)+'\n');print(json.dumps({'output':str(OUTPUT.relative_to(ROOT)),'resetDispatches':sum(len(x['initialDispatchBoundaries'])for x in reset),'prefixCases':len(prefixes),'patrolCases':len(cases),'sequenceCalls':sum(len(x['steps'])for x in sequences),'allAssertionsPassed':True}))
if __name__=='__main__':main()
