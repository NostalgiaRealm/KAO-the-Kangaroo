#!/usr/bin/env python3
"""Unmodified boss2 initialization, result/recovery, melee and death kernels.
Motion count/bounds queries read the shipped boss2 model. Audio, exit and draw
leaves are captured. Melee executes the original geometry and atan routines.
The bounded40b420 sequence captures movement leaves, isolating animation and
state control; it is not a complete fight or a collision-map simulation.
"""
import argparse,hashlib,json,math,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP
from emulate_particle_scheduler import machine
ROOT=Path(__file__).resolve().parents[2]
ACTOR=0x513c40
SLOTS=[0,0,3,2,4,-1,1,5]
INTERPOLATION=[0,5,0,0,8,8,5,10]
SPEEDS=[1,1,0,0,0,0,0,0]

class BossKernel:
 def __init__(self,binary,model,case):
  self.u,self.put,self.word,self.ret,self.call=machine(binary);u=self.u;self.model=model;self.case=case;self.events=[]
  u.mem_write(0x628c7c,(ROOT/'evidence/reference/native-sine-table.bin').read_bytes())
  u.mem_write(ACTOR,bytes(0x2e0));self.put(0x513c30,1);self.put(ACTOR,0,1)
  for i,m in enumerate(SLOTS):self.put(ACTOR+0x84+i*4,m)
  for i,n in enumerate(INTERPOLATION):self.put(ACTOR+0xa4+i*4,n)
  self.floats(ACTOR+0xc4,*SPEEDS)
  slot=case.get('slot',6);motion=SLOTS[slot];frame=case.get('frame',0)
  self.put(ACTOR+0x30,motion,frame,model['motions'][motion]['frameCount'],motion,frame)
  self.put(ACTOR+0x228,slot,slot);self.put(ACTOR+0x210,case.get('specialType',1));self.put(ACTOR+0x140,3);self.state(case.get('state',4))
  self.put(ACTOR+0x58,case.get('cooldown',0),0);self.put(ACTOR+0x110,case.get('secondaryCooldown',0))
  self.put(ACTOR+0x118,case.get('attackPower',20));self.put(ACTOR+0x2a4,1)
  self.floats(ACTOR+8,*case.get('position',[0,0,0]));self.floats(ACTOR+0x24,case.get('yawDegrees',0))
  self.floats(ACTOR+0x64,0,0,0,1000);self.floats(ACTOR+0x74,SPEEDS[slot]);self.floats(ACTOR+0x2dc,case.get('collisionHeight',80))
  self.floats(ACTOR+0x150,150,0);self.floats(ACTOR+0x218,.2);self.put(ACTOR+0x10c,1)
  self.put(0x4d2d48,case.get('difficulty',2));self.put(0x4cf1a0,case.get('requiredHits',3));self.put(0x523860,case.get('hits',0));self.put(0x5238ac,int(case.get('winLock',False)));self.put(0x52389c,int(case.get('celebrated',False)))
  self.put(0x566998,case.get('contactTicks',0));self.floats(0x578d24,*case.get('playerPosition',[1000,0,1000]));self.put(0x4daad0,100)
  self.floats(0x513bd4,*case.get('playerPosition',[1000,0,1000]))
  if case.get('noDeath'):self.put(ACTOR+0xa0,-1)
  def hook(uc,address,size,data):
   sp=u.reg_read(UC_X86_REG_ESP)
   if address==0x43c500:self.ret(model['motions'][self.word(sp+8)]['frameCount'])
   elif address==0x43c540:
    motion,frame=self.word(sp+16),self.word(sp+20);b=model['motions'][motion]['frameBoundsRaw'][frame][:6]
    self.floats(self.word(sp+8),*b[:3]);self.floats(self.word(sp+12),*b[3:]);self.ret()
   elif address==0x49e5c0:self.events.append(['sound-load',self.string(self.word(sp+4))]);self.ret(17)
   elif address==0x49e620:self.events.append(['sound-play',self.word(sp+4)]);self.ret(19)
   elif address==0x4960c0:self.events.append(['texture',self.string(self.word(sp+4))]);self.ret(23)
   elif address==0x44cd20:self.events.append(['exit',self.string(self.word(sp+4))]);self.ret()
   elif address==0x46d8d0:self.events.append(['celebrate']);self.ret()
   elif address==0x408000:self.ret(0)
   elif address==0x463690:self.events.append(['damage',self.word(sp+4),self.word(sp+8),self.word(sp+12)]);self.ret()
   elif address==0x4764e0:self.events.append(['particle',self.word(sp+4)]);self.ret(7)
   elif address==0x4a3b30:self.events.append(['return-path']);self.ret()
   elif address in[0x43be50,0x43bdb0,0x40b1d0]:self.ret()
   elif address in[0x4099c0,0x409dc0]:self.events.append(['movement','patrol'if address==0x4099c0 else'chase']);self.ret()
  hooks=[0x43c500,0x43c540,0x49e5c0,0x49e620,0x4960c0,0x44cd20,0x46d8d0,0x43be50,0x43bdb0,0x40b1d0,0x4099c0,0x408000,0x463690,0x4764e0,0x4a3b30]
  if not case.get('chase'):hooks.append(0x409dc0)
  for addr in hooks:u.hook_add(UC_HOOK_CODE,hook,begin=addr,end=addr)
 def string(self,p):return bytes(self.u.mem_read(p,128)).split(b'\0')[0].decode('ascii')
 def floats(self,a,*v):self.u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def state(self,n):self.u.mem_write(ACTOR+0x60,bytes([n]))
 def read(self,off,fmt='I'):return struct.unpack('<'+fmt,self.u.mem_read(ACTOR+off,struct.calcsize('<'+fmt)))[0]
 def result(self):
  return{'state':self.read(0x60,'B'),'slot':self.read(0x228),'motion':self.read(0x30),'frame':self.read(0x34),'sourceSlot':self.read(0x22c),'sourceMotion':self.read(0x3c),'sourceFrame':self.read(0x40),
   'blendFrames':self.read(0x4c),'blendProgress':self.read(0x50),'speed':self.read(0x74,'f'),'speedDelta':self.read(0x78,'f'),'cooldown':self.read(0x58),'attackPower':self.read(0x118),'collisionHeight':self.read(0x2dc,'f'),
   'pendingMotion':{'slot':self.read(0x44),'frame':self.read(0x48)}if self.read(0x2c0)else None,
   'hits':self.word(0x523860),'requiredHits':self.word(0x4cf1a0),'winLock':bool(self.word(0x5238ac)),'celebrated':bool(self.word(0x52389c)),'events':self.events.copy(),
   'position':[self.read(8+i*4,'f')for i in range(3)],'yawDegrees':self.read(0x24,'f'),'yawIndex':self.read(0x18),'contactCooldown':self.read(0x5c),'contactTicks':self.word(0x566998)}
 def run(self,address,*args):
  try:self.call(address,*args)
  except Exception as e:raise RuntimeError(f'{self.case} at {self.u.reg_read(UC_X86_REG_EIP):08x}')from e
  return self.result()

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();model=json.loads((ROOT/'public/assets/models/charact/boss2/output.bin.json').read_text());cases=[]
 def append(kind,c,address,args=None):
  k=BossKernel(binary,model,c);c={'kind':kind,**c};c['native']=k.run(address,*(args if args is not None else[ACTOR]));cases.append(c)
 for d in[1,2,4,8]:
  append('initialize',{'difficulty':d,'requiredHits':5,'hits':2,'winLock':True},0x41d470,[])
  for contact in[0,1,260]:append('result',{'difficulty':d,'contactTicks':contact,'cooldown':79,'frame':34},0x41c010)
  for slot in[2,3,4]:
   count=model['motions'][SLOTS[slot]]['frameCount']
   for frame in[count-2,count-1,count]:append('recover',{'difficulty':d,'state':32,'slot':slot,'frame':frame,'secondaryCooldown':75,'winLock':True,'attackPower':0,'collisionHeight':130},0x41c0e0)
  for frame in[0,48,49,87,88,89]:
   for celebrated in[False,True]:append('death',{'difficulty':d,'state':72,'slot':7,'frame':frame,'celebrated':celebrated},0x421900)
  for frame in[0,61,62,99]:
   for position,yaw in[([0,0,0],0),([0,0,100],0),([0,0,100],32768),([0,0,250],32768),([0,256,0],0)]:
    append('melee',{'difficulty':d,'requiredHits':{1:2,2:3,4:4,8:5}[d],'state':32,'slot':2,'frame':frame,'playerPosition':position,'playerYaw':yaw},0x40cca0,[0,yaw])
 for extra in[{'state':4},{'slot':3},{'slot':4},{'winLock':True},{'hits':2},{'hits':2,'noDeath':True},{'hits':3}]:
  c={'state':32,'slot':2,'frame':1,'playerPosition':[0,0,0],**extra};append('melee',c,0x40cca0,[0,0])
 chase=[]
 for slot,state in[(1,2),(6,4)]:
  for cooldown in[0,10]:
   for z in[0,50,100,149.5,150,151,-100]:
    for height in[0,128]:
     c={'chase':True,'slot':slot,'state':state,'cooldown':cooldown,'playerPosition':[0,height,z]};k=BossKernel(binary,model,c)
     c['native']=k.run(0x409dc0,ACTOR,struct.unpack('<I',struct.pack('<f',SPEEDS[slot]))[0],0);chase.append(c)
 for angle in[0,49.99,50,50.01,90,180,309.99,310,310.01,359.99]:
  position=[struct.unpack('<f',struct.pack('<f',140*math.sin(math.radians(angle))))[0],0,struct.unpack('<f',struct.pack('<f',140*math.cos(math.radians(angle))))[0]]
  c={'chase':True,'slot':1,'state':2,'playerPosition':position,'angle':angle};k=BossKernel(binary,model,c);c['native']=k.run(0x409dc0,ACTOR,0x3f800000,0);chase.append(c)
 contacts=[]
 for frozen in[False,True]:
  for power in[0,20]:
   for contact in[0,1]:
    c={'slot':0,'state':1,'attackPower':power,'contactTicks':contact,'playerPosition':[0,0,0],'frozen':frozen};k=BossKernel(binary,model,c);c['native']=k.run(0x40c6a0 if frozen else 0x40b420,*([ACTOR]if frozen else[ACTOR,0,0]));contacts.append(c)
 sounds=[]
 for typ in[0,1,3,4,5,6,7]:
  c={'specialType':typ};k=BossKernel(binary,model,c);sounds.append({'specialType':typ,'native':k.run(0x421b70,ACTOR)['events']})
 sequences=[]
 for contact in[0,1]:
  c={'slot':6,'state':4,'frame':33,'contactTicks':contact,'playerPosition':[1000,0,1000]};k=BossKernel(binary,model,c);rows=[]
  for tick in range(420):
   k.events.clear();k.put(0x557d3c,tick);rows.append({'tick':tick,'native':k.run(0x40b420,ACTOR,0,tick&3)})
  sequences.append({'initial':c,'samples':rows})
 report={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','trig':'verified live startup table','scope':__doc__,'slots':SLOTS,'motionFrames':[m['frameCount']for m in model['motions']],'cases':cases,'chase':chase,'contacts':contacts,'contactSounds':sounds,'sequences':sequences}
 (ROOT/'evidence/native/boss2-emulated.json').write_text(json.dumps(report,indent=2)+'\n');print('Captured',len(cases),'boss2 kernels and',sum(len(s['samples'])for s in sequences),'actor control steps')
if __name__=='__main__':main()
