#!/usr/bin/env python3
"""Class45 original creator/init/update, controlled zeroed fresh particle heap."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary);cursor=0x20000000;u.mem_map(cursor,0x400000);removed=False;audio=[]
 u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,4*n)))
 def hook(uc,address,size,data):
  nonlocal removed
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:ret(allocate(word(sp+4)))
  elif address==0x496250:
   a=allocate(64);u.mem_write(a+0x3f,b'\x01');ret(a)
  elif address==0x4969b0:ret(1)
  elif address==0x496c30:ret()
  elif address==0x4790a0:removed=True;ret()
  elif address==0x49e5c0:ret(77)
  elif address==0x49e620:audio.append({'sample':word(sp+4)});ret(5)
 u.hook_add(UC_HOOK_CODE,hook);d=allocate(104);r=c['record'];u.mem_write(d,struct.pack('<3f',*r['position']));put(d+0x34,r['param1'],r['param2']);put(d+0x48,r['flags']);u.mem_write(0x578d24,struct.pack('<3f',*c['player']));u.mem_write(0x578d1e,struct.pack('<H',c['yaw']));put(0x5ccd24,197);slot=call(int(c['constructor'],16),45,d,0,0);g=0x58d5a8+slot*0xe0;samples=[]
 for step in range(45):
  ps=[]
  if not removed:
   for i in range(word(g)):
    a=word(g+0x14)+i*0x60;b=word(a+0x54);ps.append({'position':floats(a,3),'index':floats(a+12,1)[0],'age':word(a+0x48),'lifetime':word(a+0x4c),'growth':floats(a+0x3c,1)[0],'color':word(a+0x44),'size':floats(b+0x1c,1)[0],'rgba':word(b+0x34),'rotation':list(struct.unpack('<3H',u.mem_read(b+0x38,6))),'drawPosition':floats(b+12,3),'drawFlags':u.mem_read(b+0x3f,1)[0]})
  samples.append({'step':step,'removed':removed,'age':word(g+0x88),'capacity':word(g+4),'lifetime':word(g+0x84),'progress':word(g+0x50),'latch':word(0x5aaf88),'position':floats(g+0x1c,3),'randomState':word(0x5ccd24),'particles':ps})
  if removed:break
  if step==12:u.mem_write(g+0x1c,struct.pack('<3f',-70,88,19))
  call(0x48e960,g)
 return {'audio':audio,'samples':samples}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for creator in['4764e0','477a10']:
  for flags,param2,yaw in[(0,1101,0),(1,1100,16384),(1,1100,33051)]:
   c={'constructor':creator,'player':[100,50,-300],'yaw':yaw,'record':{'classId':45,'position':[12.5,41,-33.75],'param1':0,'param2':param2,'flags':flags}};c['native']=run(binary,c);cases.append(c)
 Path('evidence/native/stun-particles-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','scope':'Original45 both creators,48e7d0/48e960. Fresh heap bytes controlled zero; original constructor forcesparam1=100, renderer/destructor/audio leaves captured, native live sine table. Descriptor changes afterstep12.','cases':cases},separators=(',',':'))+'\n');print('Captured',len(cases),'class45 cases')
