#!/usr/bin/env python3
"""Original teleport38 constructor and six39 child kernels at gameplay PC24."""
import argparse,hashlib,json,struct,copy
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,case):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x100000);cursor=0x20000000;lights={};bounds={};samples={};sounds=[];next_light=1;next_render=1
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,address,size,data):
  nonlocal next_light,next_render
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:ret(allocate(word(sp+4)))
  elif address==0x496250:
   b=allocate(64);u.mem_write(b+0x3f,b'\x01');put(b+0x2c,0x3f800000,0x3f800000);ret(b)
  elif address==0x4969b0:ret(next_render);next_render+=1
  elif address==0x496c30:bounds[word(sp+4)]={'min':floats(word(sp+8),3),'max':floats(word(sp+12),3)};ret()
  elif address==0x499e10:lights[next_light]={};ret(next_light);next_light+=1
  elif address==0x499f90:lights[word(sp+4)]['position']=floats(word(sp+8),3);ret()
  elif address==0x499f20:lights[word(sp+4)]['color']=floats(sp+8,3);ret()
  elif address==0x499f60:lights[word(sp+4)]['radius']=floats(sp+8,1)[0];ret()
  elif address==0x49e5c0:
   a=word(sp+4);samples[a]=bytes(u.mem_read(a,80)).split(b'\0')[0].decode();ret(a)
  elif address==0x49e620:sounds.append({'sample':samples[word(sp+4)],'position':floats(word(sp+8),3),'near':floats(sp+12,1)[0],'far':floats(sp+16,1)[0]});ret(7)
  elif address in (0x49a740,0x496b10):ret()
  elif address==0x499eb0:lights.pop(word(sp+4),None);ret()
  elif address==0x49e950:sounds.append({'stop':word(sp+4)});ret()
 u.hook_add(UC_HOOK_CODE,hook)
 r=case['record'];d=bytearray(104);struct.pack_into('<9f',d,0,*r['min'],*r['min'],*r['max'])
 for offset,key in [(0x34,'param1'),(0x38,'param2'),(0x3c,'param3'),(0x40,'param4'),(0x44,'color'),(0x48,'flags')]:struct.pack_into('<I',d,offset,r.get(key,0))
 put(0x5ccd24,case.get('seed',1));put(0x5a95b0,r['classId']);put(0x58cc90,77)
 index=call(0x48be00 if r['classId']==38 else 0x48bb40,*struct.unpack('<26I',d));rows=[]
 for step in range(case.get('batches',130)+1):
  if step in [0,1,2,3,4,5,8,30,58,59,60,61,62,64,90,120,130] or case.get('removeAt')==step-1:
   groups=[]
   for i in range(word(0x5ab27c)+1):
    g=0x58d5a8+i*0xe0
    if not word(g+0x18):continue
    particles=[]
    for j in range(word(g)):
     p=word(g+0x14)+j*0x60;b=word(p+0x54)
     particles.append({'id':j,'position':floats(p,3),'velocity':floats(p+12,3),'acceleration':floats(p+24,3),'age':word(p+0x48),'lifetime':word(p+0x4c),'growth':floats(p+0x3c,1)[0],'size':floats(b+0x1c,1)[0],'rgba':word(b+0x34),'rotation':list(struct.unpack('<3H',u.mem_read(b+0x38,6))),'drawPosition':floats(b+12,3),'drawFlags':u.mem_read(b+0x3f,1)[0]})
    lid=word(g+0x98)
    groups.append({'id':i,'age':word(g+0x88),'counter':word(g+0x94),'capacity':word(g+4),'period':word(g+0x50),'position':floats(g+0x1c,3),'previousPosition':floats(g+0x40,3),'children':[word(g+0xa4+j*4) for j in range(6)] if r['classId']==38 and i==index else [],'light':copy.deepcopy(lights.get(lid)),'bounds':bounds.get(word(g+0x68)),'particles':particles})
   rows.append({'step':step,'groups':groups,'randomState':word(0x5ccd24),'sounds':sounds.copy()})
  if case.get('removeAt')==step:call(0x4790a0,0x58d5a8+index*0xe0,0)
  for i in range(word(0x5ab27c)+1):
   g=0x58d5a8+i*0xe0
   if word(g+0x18):call(word(g+0x10),g)
 return rows

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 record={'classId':38,'name':'bonus','min':[-1420,32,-3008],'max':[-1419.9,114.2,-3008],'param1':128,'flags':0,'color':16777215}
 cases=[{'name':'level01-teleportB','record':record},{'name':'parent-removal','record':record,'removeAt':64,'batches':90},{'name':'direct-child39','record':{**record,'classId':39,'min':[1623.25,-8.75,42.625],'param1':19,'param2':117,'flags':1},'seed':81234}]
 for c in cases:c['native']=run(binary,c)
 Path('evidence/native/teleport-b-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','method':'Original48be00,48bb40,48b710,48b830,common4794d0,dispatch477a10 and recursive removal4790a0. Allocation/render/light/audio interfaces captured; all particle state and arithmetic execute unchanged. No RNG substitution.','cases':cases},indent=2)+'\n');print('Captured',len(cases),'native teleportB cases')
