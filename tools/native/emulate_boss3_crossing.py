#!/usr/bin/env python3
"""Execute original Boss3 ordered-crossing geometry, not a substituted predicate.

Full41ea20 calls original407a60/466840 and integer conversion. Only the floor
query and particle constructor are controlled leaves. PC24 and the captured
startup sine table match the independently measured original runtime.
"""
import argparse,hashlib,json,math,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_FPSW,UC_X86_REG_FPTAG
from emulate_particle_scheduler import machine
ROOT=Path(__file__).resolve().parents[2]
ACTOR=0x30001000
f=lambda n:struct.unpack('<f',struct.pack('<f',n))[0]

class CrossingKernel:
 def __init__(self,binary):
  self.u,self.put,self.word,self.ret,self.call=machine(binary)
  self.u.mem_write(0x628c7c,(ROOT/'evidence/reference/native-sine-table.bin').read_bytes())
  def hook(uc,address,size,data):
   sp=uc.reg_read(UC_X86_REG_ESP)
   if address==0x407a60:
    self.predicates.append({'min':self.vec(self.word(sp+4)),'max':self.vec(self.word(sp+8)),
     'origin':self.vec(self.word(sp+12)),'point':self.vec(self.word(sp+16)),
     'yawDegrees':self.floats(sp+20,1)[0]})
   elif address==0x407ab3:self.predicates[-1]['local']=self.vec(sp)
   elif address==0x444d60:
    p=self.word(sp+4);self.queries.append({'position':self.vec(p),'objectMask':self.word(sp+12),'above':self.floats(sp+16,1)[0]})
    if self.case['floor'] is not None:self.write(p+4,[self.case['floor']])
    self.ret(int(self.case['floor'] is not None))
   elif address==0x4764e0:self.particles.append(self.word(sp+4));self.ret(7)
  for addr in[0x407a60,0x407ab3,0x444d60,0x4764e0]:self.u.hook_add(UC_HOOK_CODE,hook,begin=addr,end=addr)
 def floats(self,address,count):return list(struct.unpack('<'+'f'*count,self.u.mem_read(address,count*4)))
 def vec(self,address):return self.floats(address,3)
 def write(self,address,values):self.u.mem_write(address,struct.pack('<'+'f'*len(values),*values))
 def execute(self,case):
  self.case=case;self.predicates=[];self.queries=[];self.particles=[]
  self.u.reg_write(UC_X86_REG_FPSW,0);self.u.reg_write(UC_X86_REG_FPTAG,0xffff)
  self.u.mem_write(ACTOR,bytes(0x2e0));self.write(ACTOR+8,case['position']);self.write(0x578d24,case['player'])
  self.put(ACTOR+0x18,case['yawIndex']);self.put(ACTOR+0x254,case['crossTicks']);self.put(0x5238a8,case['stage'])
  self.put(ACTOR+0x30,0,7);self.put(ACTOR+0x8c,2);self.put(ACTOR+0x118,20);self.put(ACTOR+0x24c,123)
  self.u.mem_write(ACTOR+0x60,b'\x01')
  returned=self.call(0x41ea20,ACTOR)
  return {'result':bool(returned),'stage':self.word(0x5238a8),'crossTicks':self.word(ACTOR+0x254),
   'state':self.u.mem_read(ACTOR+0x60,1)[0],'motion':self.word(ACTOR+0x30),'frame':self.word(ACTOR+0x34),
   'animationSlot':self.word(ACTOR+0x228),'flyTimer':self.word(ACTOR+0x24c),'flyFloor':self.floats(ACTOR+0x260,1)[0],
   'attackPower':self.word(ACTOR+0x118),'predicates':self.predicates,'queries':self.queries,'particles':self.particles}

def world_point(position,yaw,offset,local):
 # This only chooses inputs around nominal bounds. Native code, rather than
 # this inverse transform, decides whether each final stored float is inside.
 angle=(yaw+4096)*2*math.pi/8192;c,s=math.cos(angle),math.sin(angle)
 return [f(position[0]+offset*s+local[0]*c-local[2]*s),f(position[1]+local[1]),f(position[2]+offset*c+local[0]*s+local[2]*c)]

def main():
 parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('exe',type=Path);args=parser.parse_args();binary=args.exe.read_bytes();kernel=CrossingKernel(binary)
 scene_path=ROOT/'public/assets/scenes/boss.03.json';scene=json.loads(scene_path.read_text());placement=scene['enemies'][0]
 positions=[[0,292,0],[f(placement['path'][0][0]),f(placement['path'][0][1]),f(-placement['path'][0][2])]]
 points=[[0,0,0]]+[[x,0,0]for x in[-48.001,-48,-47.999,47.999,48,48.001]]+[[0,y,0]for y in[-1024.001,-1024,1024,1024.001]]+[[0,0,z]for z in[-48,48]]
 cases=[]
 for pi,position in enumerate(positions):
  for yaw in[0,1,1024,2048,5734,8191]:
   for stage,offset in enumerate([-96,0,72,96]):
    for point in points:
     case={'name':f'origin{pi}/yaw{yaw}/stage{stage}/local{point}','position':position,'yawIndex':yaw,'stage':stage,'crossTicks':0 if stage==0 else 70,
      'nominalLocal':point,'player':world_point(position,yaw,offset,point),'floor':0}
     case['native']=kernel.execute(case);cases.append(case)
 for stage in[0,3]:
  for timer in[-1,0,1,70]:
   case={'name':f'timer/stage{stage}/{timer}','position':[0,292,0],'yawIndex':0,'stage':stage,'crossTicks':timer,
    'player':world_point([0,292,0],0,[-96,0,72,96][stage],[0,0,0]),'floor':None}
   case['native']=kernel.execute(case);cases.append(case)
 report={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','trig':'evidence/reference/native-sine-table.bin',
  'scope':__doc__,'scene':{'id':'boss.03','sha256':hashlib.sha256(scene_path.read_bytes()).hexdigest(),'enemy':placement['id'],'authoredAngle':placement['angle'],'initialNativePathPosition':positions[1]},'cases':cases}
 out=ROOT/'evidence/native/boss3-crossing-emulated.json';out.write_text(json.dumps(report,indent=2)+'\n');print('Captured',len(cases),'original Boss3 crossing cases')
if __name__=='__main__':main()
