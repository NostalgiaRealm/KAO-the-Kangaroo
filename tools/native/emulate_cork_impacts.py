#!/usr/bin/env python3
"""Original490570 impact producers, with controlled collision/damage APIs."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
from emulate_particle_scheduler import machine
def run(binary,c):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x100000)
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def vector(a):return list(struct.unpack('<3f',u.mem_read(a,12)))
 g,p,mesh=0x20000000,0x20000400,0x20000800;put(g+0x14,p);put(p+0x54,mesh);put(g+0x88,c.get('age',0));put(g+0x5c,25)
 floats(p,*c['position'],*c.get('velocity',[0,0,0]),0,0,0);floats(0x578d24,*c.get('hero',[0,0,0]));events=[]
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a in [0x420f10,0x496710]:ret()
  elif a==0x425240:ret(int(c.get('blocked',False)))
  elif a==0x463690:events.append({'type':'damage','power':word(sp+8)});ret(int(c.get('damage',True)))
  elif a==0x49e5c0:
   events.append({'type':'sound','position':vector(word(sp+12))if word(sp+12)else None,'near':struct.unpack('<f',u.mem_read(sp+16,4))[0],'far':struct.unpack('<f',u.mem_read(sp+20,4))[0]});ret(17)
  elif a==0x49e620:ret()
  elif a==0x477a10:
   ptr=word(sp+8);events.append({'type':'effect','classId':word(sp+4),'position':vector(ptr),'min':vector(ptr+12),'max':vector(ptr+24),'param1':word(ptr+52),'param2':word(ptr+56),'param3':word(ptr+60),'param4':word(ptr+64),'flags':word(ptr+72)});ret(1)
  elif a==0x4790a0:events.append({'type':'remove'});ret()
 u.hook_add(UC_HOOK_CODE,hook);call(0x490570,g)
 return {'position':vector(p),'age':word(g+0x88),'events':events}
def flash(binary,event):
 u,put,word,ret,call=machine(binary);p,d=0x30001000,0x30002000
 u.mem_write(d,struct.pack('<9f',*event['position'],*event['min'],*event['max']));call(0x485960,p,d)
 return {'position':list(struct.unpack('<3f',u.mem_read(p,12))),'growth':struct.unpack('<f',u.mem_read(p+0x3c,4))[0]}
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('exe',type=Path);a=ap.parse_args();binary=a.exe.read_bytes()
 cases=[{'name':'wall','position':[100,200,300],'velocity':[1,2,3],'blocked':True},{'name':'hero','position':[5,32,0],'hero':[0,0,0]}, {'name':'immune','position':[5,32,0],'damage':False}, {'name':'distant-expiry','position':[10000,0,0],'age':350}, {'name':'sphere-boundary','position':[96,32,0]}, {'name':'sphere-outside','position':[96.001,32,0]}, {'name':'offset-hero','position':[150,120,250],'hero':[130,100,270]}]
 for c in cases:
  c['native']=run(binary,c);c['flashInitializers']=[flash(binary,e)for e in c['native']['events']if e.get('classId')==30]
 Path('evidence/native/cork-impacts-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'method':'Original490570 arithmetic and branch order, with pose storage, collision, damage, sound, child creation and removal interfaces captured. Child kernels verified separately.','fpcw':'007f','cases':cases},indent=2)+'\n');print('Captured',len(cases),'cork impact decisions')
