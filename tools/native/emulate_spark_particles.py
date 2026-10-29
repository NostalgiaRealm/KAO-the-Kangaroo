#!/usr/bin/env python3
"""Original class16 constructor/update and RNG with controlled renderer/audio output."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary);cursor=0x20000000;u.mem_map(cursor,0x400000);audio=[]
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,4*n)))
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:ret(allocate(word(sp+4)))
  elif address==0x496250:
   a=allocate(64);u.mem_write(a+0x3f,b'\x01');ret(a)
  elif address==0x4969b0:ret(1)
  elif address==0x496c30:ret()
  elif address==0x49e620:audio.append({'position':floats(word(sp+8),3),'near':floats(sp+12,1)[0],'far':floats(sp+16,1)[0]});ret(5)
 u.hook_add(UC_HOOK_CODE,hook);d=allocate(104);r=c['record'];u.mem_write(d,struct.pack('<3f',*r['position']));put(d+0x48,r['flags']);u.mem_write(0x578d24,struct.pack('<3f',*c['player']));put(0x5ccd24,c['seed']);put(0x58cc34,77);slot=call(int(c['constructor'],16),16,d,0,0);g=0x58d5a8+slot*0xe0;samples=[]
 for step in range(101):
  ps=[]
  for i in range(word(g)):
   a=word(g+0x14)+i*0x60;b=word(a+0x54);ps.append({'position':floats(a,3),'velocity':floats(a+12,3),'acceleration':floats(a+24,3),'age':word(a+0x48),'lifetime':word(a+0x4c),'growth':floats(a+0x3c,1)[0],'color':word(a+0x44),'size':floats(b+0x1c,1)[0],'rgba':word(b+0x34),'rotation':list(struct.unpack('<3H',u.mem_read(b+0x38,6))),'drawPosition':floats(b+12,3),'drawFlags':u.mem_read(b+0x3f,1)[0]})
  samples.append({'step':step,'age':word(g+0x88),'counter':word(g+0x94),'capacity':word(g+4),'spawnInterval':word(g+0x90),'position':floats(g+0x1c,3),'randomState':word(0x5ccd24),'particles':ps})
  if step in[20,40]:u.mem_write(g+0x1c,struct.pack('<3f',step,step*.5,-step))
  call(0x4806e0,g)
 return{'audio':audio,'samples':samples}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for creator in['4764e0','477a10']:
  for flags in[0,1]:
   c={'constructor':creator,'seed':197,'player':[100,50,-300],'record':{'classId':16,'position':[12.5,41,-33.75],'flags':flags}};c['native']=run(binary,c);cases.append(c)
 Path('evidence/native/spark-particles-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','scope':'Original constructors and4805b0/4806e0 with original RNG; renderer allocation/audio output hooked. Record position changes aftersteps20/40 controlled externally, flags1 uses fixed nativeplayer.','cases':cases},separators=(',',':'))+'\n');print('Captured',len(cases),'spark16 cases')
