#!/usr/bin/env python3
"""Run original quake constructors/updates, capture rendering, light and sound boundaries."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,case):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x100000);cursor=0x20000000;light={};sounds=[];dead=False
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,address,size,data):
  nonlocal dead
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x4790a0:dead=True;ret()
  elif address==0x49a380:ret(allocate(word(sp+4)))
  elif address==0x496250:
   a=allocate(64);u.mem_write(a+0x3f,b'\x01');ret(a)
  elif address==0x4969b0:ret(1)
  elif address in [0x496c30,0x492d00]:ret()
  elif address==0x499e10:ret(1)
  elif address==0x499f90:light['position']=floats(word(sp+8),3);ret()
  elif address==0x499f20:light['color']=floats(sp+8,3);ret()
  elif address==0x499f60:light['radius']=floats(sp+8,1)[0];ret()
  elif address==0x49e620:sounds.append({'position':floats(word(sp+8),3),'near':floats(sp+12,1)[0],'far':floats(sp+16,1)[0]});ret(7)
 u.hook_add(UC_HOOK_CODE,hook)
 r=case['record'];d=bytearray(104);struct.pack_into('<9f',d,0,*r['min'],*r['min'],*r['max'])
 struct.pack_into('<f',d,0x30,r.get('scale',0))
 for offset,key in [(0x34,'param1'),(0x38,'param2'),(0x3c,'param3'),(0x40,'param4'),(0x44,'color'),(0x48,'flags')]:struct.pack_into('<I',d,offset,r.get(key,0))
 put(0x5ccd24,case.get('seed',1));put(0x5a95b0,46);put(0x5a95b4,4)
 index=call(0x48f060,*struct.unpack('<26I',d));group=0x58d5a8+index*0xe0;rows=[]
 for step in range(case.get('batches',170)+1):
  if step in [0,1,2,3,6,7,8,12,20,64,80,128,160,170] or dead:
   particles=[]
   for i in range(word(group)):
    p=word(group+0x14)+i*0x60;b=word(p+0x54)
    particles.append({'position':floats(p,3),'velocity':floats(p+12,3),'acceleration':floats(p+24,3),'growth':floats(p+0x3c,1)[0],'age':word(p+0x48),'lifetime':word(p+0x4c),'size':floats(b+0x1c,1)[0],'drawPosition':floats(b+12,3),'rgba':word(b+0x34),'rotation':list(struct.unpack('<3H',u.mem_read(b+0x38,6))),'drawFlags':u.mem_read(b+0x3f,1)[0]})
   rows.append({'step':step,'age':word(group+0x88),'counter':word(group+0x94),'capacity':word(group+4),'randomState':word(0x5ccd24),'particles':particles,'light':light.copy(),'sounds':sounds.copy(),'dead':dead,'progress':word(group+0x50)})
  if dead:break
  call(0x48ee60,group)
 return rows
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 r={'classId':46,'name':'impact-smoke','min':[-100,40,-20],'max':[160,40,90],'param1':20,'param2':200,'param3':400,'param4':64,'color':0xff8a43}
 cases=[{'name':'shipped-parameters','record':r},{'name':'small-radius','record':{**r,'param1':3,'param2':10,'param3':180,'param4':4},'seed':9473},{'name':'zero-radius-change','record':{**r,'param1':6,'param2':20,'param3':600,'param4':20},'seed':81234}]
 cases += [{'name':'boss-fall-start','record':{**r,'scale':1.5,'param1':20,'param2':200,'param3':400,'param4':64}}, {'name':'boss-fall-impact','record':{**r,'scale':.5,'param1':25,'param2':128,'param3':512,'param4':8}}]
 for c in cases:c['native']=run(binary,c)
 Path('evidence/native/impact-smoke-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'0x007f','method':'Original48f060/48ecf0/48ee60, RNG and CRT; only memory allocation and rendering/removal boundaries captured.','cases':cases},indent=2)+'\n');print('Captured',len(cases),'native impact-smoke cases')
