#!/usr/bin/env python3
"""Original class13 mesh particles, including shared color and particle RNGs."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,case):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x100000);cursor=0x20000000;light={};sounds=[];volume=[];dead=False
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,address,size,data):
  nonlocal dead
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:ret(allocate(word(sp+4)))
  elif address==0x496610:
   a=allocate(112);u.mem_write(a+0x6c,b'\x01\x01');put(a+0x18,0xffffffff);put(a+0x20,0x3f800000);ret(a)
  elif address==0x4969b0:ret(1)
  elif address in [0x496c30,0x492d00]:ret()
  elif address==0x499e10:ret(1)
  elif address==0x499f90:light['position']=floats(word(sp+8),3);ret()
  elif address==0x499f20:light['color']=floats(sp+8,3);ret()
  elif address==0x499f60:light['radius']=floats(sp+8,1)[0];ret()
  elif address==0x49e620:sounds.append({'position':floats(word(sp+8),3),'near':floats(sp+12,1)[0],'far':floats(sp+16,1)[0]});ret(7)
  elif address==0x49f750:volume.append(floats(sp+8,1)[0]);ret()
  elif address==0x4790a0:dead=True;ret()
 u.hook_add(UC_HOOK_CODE,hook)
 r=case['record'];d=bytearray(104);struct.pack_into('<9f',d,0,*r['min'],*r['min'],*r['max'])
 for offset,key in [(0x34,'param1'),(0x38,'param2'),(0x3c,'param3'),(0x40,'param4'),(0x44,'color'),(0x48,'flags')]:struct.pack_into('<I',d,offset,r.get(key,0))
 put(0x5ccd24,case.get('seed',1));put(0x4cd5b8,case.get('colorSeed',0x8c016377));put(0x5a95b0,13);put(0x5a95b4,4)
 index=call(0x47f400,*struct.unpack('<26I',d));group=0x58d5a8+index*0xe0;rows=[]
 for step in range(case.get('batches',170)+1):
  if step in [0,1,2,6,7,8,12,20,64,80,128,160,170] or dead:
   particles=[]
   for i in range(word(group)):
    p=word(group+0x14)+i*0x60;b=word(p+0x54)
    particles.append({'position':floats(p,3),'growth':floats(p+0x3c,1)[0],'age':word(p+0x48),'color':word(p+0x44),'scale':floats(b+0x20,1)[0],'drawPosition':floats(b+4,3),'rgba':word(b+0x18),'rotation':list(struct.unpack('<3H',u.mem_read(b+0x10,6))),'drawFlags':u.mem_read(b+0x6d,1)[0]})
   rows.append({'step':step,'age':word(group+0x88),'counter':word(group+0x94),'elapsed':word(group+0x54),'randomState':word(0x5ccd24),'colorState':word(0x4cd5b8),'particles':particles,'light':light.copy(),'sounds':sounds.copy(),'volume':volume[-1] if volume else None,'dead':dead})
  if dead:break
  call(0x47f040,group)
 return rows
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 r={'classId':13,'name':'teleport','min':[-100,40,-20],'max':[160,40,90],'param1':160,'param2':15,'flags':0}
 cases=[{'name':'persistent','record':r},{'name':'finite-life','record':{**r,'param1':20,'flags':1},'seed':9473,'colorSeed':42192},{'name':'long-pulse','record':{**r,'param1':320},'seed':81234}]
 for c in cases:c['native']=run(binary,c)
 Path('evidence/native/teleport-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'0x007f','method':'Original47f400/47ef60/47f040 and409730, RNGs and CRT; only allocation/render/light/audio/removal boundaries captured.','cases':cases},indent=2)+'\n');print('Captured',len(cases),'native teleport cases')
