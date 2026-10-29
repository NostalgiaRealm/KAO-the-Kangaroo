#!/usr/bin/env python3
"""Original procedural activation at world/mesh/sea admission boundaries.

Original4a9ce0/4a5be0 and4a9820/470a50 run with one authored-style
world owner and an entirely clipped triangle. Original496e50/497730 runs with
one model descriptor. Native renderer callbacks and model projection are inert;
sea stops after494c90 has written activation, before its later raster loop.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP
from emulate_particle_scheduler import machine
SHA='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
def run(binary):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x100000)
 resource,owner,vertices,commands,descriptor,model= [0x20000000+i*0x10000 for i in range(6)]
 statecb,updatecb=0x30001000,0x30002000
 for a in [statecb,updatecb]:u.mem_write(a,b'\xc3')
 put(0x5ccda8,statecb);put(0x5b4554,resource);put(0x5b4580,1);put(0x4d2d48,2)
 call(0x42cad0,0x57d728);call(0x472040,0);u.mem_write(0x4de7e8,struct.pack('<f',1000))
 for a in [0x635738,0x635740,0x635748,0x635750]:put(a,0)
 put(0x635738,1);put(0x63573c,owner)
 put(owner+0x20,updatecb);put(owner+0x3c,vertices);put(owner+0x44,0);put(owner+0x6c,0xffffffff);put(owner+0x108,255);put(owner+0x1c8,commands);put(owner+0x1d0,1)
 put(0x635728,0x20060000);put(0x20060000+0x14,0)
 # Header one strip; strip three vertices. All preprojected common clip bits1.
 u.mem_write(commands,struct.pack('<12H',0,8,0xff03,0,0,0,1,0,0,2,0,0))
 for i in range(3):put(vertices+i*32+0x18,1)
 rows=[];stopping_sea=False;activated=False;calls=[]
 def hook(uc,a,size,data):
  nonlocal activated
  if a==statecb:ret()
  elif a in (updatecb,0x415d70,0x415c80):ret()
  elif a==0x439550:raise RuntimeError('Entirely clipped fixture unexpectedly submitted polygon')
  elif a==0x494ca5:
   activated=True
   if stopping_sea:uc.emu_stop()
 for a in [statecb,updatecb,0x415d70,0x415c80,0x439550,0x494ca5]:u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
 worldcases=[('admitted-clipped-triangle',[-20,-20,50],[20,20,100],2,1,0),('wrong-difficulty',[-20,-20,50],[20,20,100],1,1,0),('hidden',[-20,-20,50],[20,20,100],2,0,0),('zone-hidden',[-20,-20,50],[20,20,100],2,1,1),('behind',[-20,-20,-100],[20,20,-50],2,1,0),('outside-side',[200,-20,50],[250,20,100],2,1,0),('near-equality',[-1,-1,16],[1,1,16],2,1,0)]
 for name,mi,ma,flags,visible,zone in worldcases:
  u.mem_write(owner+4,struct.pack('<6f',*mi,*ma));put(owner+0x34,flags);put(owner+0x60,visible);put(owner+0x64,zone);put(resource+0x8158,0)
  call(0x4a9ce0);admitted=bool(word(owner+0x5c));call(0x4a9820,0)
  rows.append({'kind':'world','name':name,'bounds':{'min':mi,'max':ma},'flags':flags,'visible':bool(visible),'zoneHidden':bool(zone),'admitted':admitted,'active':bool(word(resource+0x8158)),'commonTriangleClipBits':1})
 put(0x5c8bd8,1);group=0x5b4c08
 put(group-0x30,0);put(group-0x24,0);put(group-0x18,0);put(group-0xc,1);put(group-4,descriptor);put(group+0x1c,0)
 put(descriptor,model);put(model+0x2c,0);put(descriptor+0x18,0xffffffff);u.mem_write(descriptor+0x6c,b'\x02')
 for name,mi,ma,drawn in [('drawn',[-65553]*3,[65553]*3,True),('not-drawn',[-65553]*3,[65553]*3,False),('outside-group',[-20,-20,-100],[20,20,-50],True)]:
  u.mem_write(group,struct.pack('<6f',*mi,*ma));u.mem_write(descriptor+0x6d,bytes([1 if drawn else 0]));put(resource+0x8158,0);call(0x496e50)
  rows.append({'kind':'shield','name':name,'bounds':{'min':mi,'max':ma},'drawn':drawn,'active':bool(word(resource+0x8158))})
 put(0x5ef37c,0);put(0x4df614,0)
 for enabled,active in [(False,False),(False,True),(True,False),(True,True)]:
  put(0x5ef388,int(enabled));put(0x5ef38c,int(active));put(resource+0x8158,0);stopping_sea=True;activated=False
  try:call(0x4a0470)
  except RuntimeError:
   if not activated or u.reg_read(UC_X86_REG_EIP)!=0x494ca5:raise
  rows.append({'kind':'sea','enabled':enabled,'seaActive':active,'active':bool(word(resource+0x8158))});stopping_sea=False
 return {'cases':rows,'nativeView':list(struct.unpack('<16f',u.mem_read(0x57d728,64))),'nativePlanes':[list(struct.unpack('<4f',u.mem_read(0x57d6a8+i*16,16)))for i in range(4)],'farClip':1000}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--out',type=Path,required=True);a=p.parse_args();binary=Path('recovered-source/inputs/installed-kao.exe/kao.exe').read_bytes();assert hashlib.sha256(binary).hexdigest()==SHA
 r={'schema':1,'scope':__doc__,'inputSha256':SHA,'toolSha256':hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),'machineSha256':hashlib.sha256(Path(__file__).with_name('emulate_particle_scheduler.py').read_bytes()).hexdigest(),'native':run(binary)}
 with a.out.open('x')as f:json.dump(r,f,indent=2);f.write('\n')
 print(json.dumps({'out':str(a.out),'cases':len(r['native']['cases'])}))
