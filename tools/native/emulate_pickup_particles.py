#!/usr/bin/env python3
"""Execute original class15 constructor/update/destructor and capture boundaries."""
import argparse, copy, hashlib, json, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def producer(binary, case):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x10000);events=[];item=0x20000000
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x4764e0:
   d=word(sp+8);events.append({'classId':word(sp+4),'position':floats(d,3),'param1':word(d+0x34)});ret(0)
  elif address==0x49e620:events.append({'sound':'engine/zycie'});ret(0)
  elif address==0x499240:ret(case.get('resolvedType',0))
 u.hook_add(UC_HOOK_CODE,hook)
 u.mem_write(0x578d24,struct.pack('<3f',10,20,30));u.mem_write(item,struct.pack('<3f',12,25,32));put(item+12,2,case['type']);u.mem_write(item+0x29,b'\x01')
 put(0x63578c,1);put(0x635790,item);put(0x4d2d48,2);put(0x4daad0,case.get('health',100),100,1)
 put(0x566080,case.get('coins',0));put(0x56600c,3);put(0x566b74,1);put(0x52486c,1)
 call(0x4678f0)
 return {'events':events,'health':word(0x4daad0),'coins':word(0x566080),'lives':word(0x56600c),'active':u.mem_read(item+0x29,1)[0]}

def run(binary, case):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x100000)
 cursor=0x20000000;lights={};bounds={};sounds=[];samples={1:'engine/coin',2:'engine/serce',3:'engine/chckpnt'}
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:ret(allocate(word(sp+4)))
  elif address==0x496250:
   b=allocate(64);u.mem_write(b+0x3f,b'\x01');put(b+0x2c,0x3f800000,0x3f800000);ret(b)
  elif address==0x4969b0:ret(1)
  elif address==0x496c30:bounds.update(min=floats(word(sp+8),3),max=floats(word(sp+12),3));ret()
  elif address==0x499e10:lights[1]={};ret(1)
  elif address==0x499f90:lights[word(sp+4)]['position']=floats(word(sp+8),3);ret()
  elif address==0x499f20:lights[word(sp+4)]['color']=floats(sp+8,3);ret()
  elif address==0x499f60:lights[word(sp+4)]['radius']=floats(sp+8,1)[0];ret()
  elif address==0x49e5c0:
   a=word(sp+4);samples[a]=bytes(u.mem_read(a,80)).split(b'\0')[0].decode();ret(a)
  elif address==0x49e620:sounds.append({'sample':samples[word(sp+4)],'args':[word(sp+8+i*4) for i in range(5)]});ret(7)
  elif address in (0x49a740,0x496b10,0x40b1d0):ret()
  elif address==0x499eb0:lights.pop(word(sp+4),None);ret()
 u.hook_add(UC_HOOK_CODE,hook)
 put(0x5a95b0,15);put(0x5ccd24,case['seed']);put(0x58d10c,1);put(0x4dc870,2);put(0x4dc874,3);put(0x58cc30,77)
 d=bytearray(104);struct.pack_into('<3f',d,0,*case['position']);struct.pack_into('<I',d,0x34,case['type'])
 index=call(0x480110,*struct.unpack('<26I',d));assert index==0;g=0x58d5a8;rows=[]
 for step in range(31):
  alive=bool(word(g+0x18));particles=[]
  if alive:
   for j in range(word(g)):
    p=word(g+0x14)+j*0x60;b=word(p+0x54)
    particles.append({'position':floats(p,3),'velocity':floats(p+12,3),'acceleration':floats(p+24,3),'age':word(p+0x48),'size':floats(b+0x1c,1)[0],'rgba':word(b+0x34),'drawPosition':floats(b+12,3),'drawFlags':u.mem_read(b+0x3f,1)[0]})
  rows.append({'step':step,'alive':alive,'age':word(g+0x88),'counter':word(g+0x94),'phaseFlags':[word(g+0xc4+i*4) for i in range(3)],'randomState':word(0x5ccd24),'light':copy.deepcopy(lights.get(1)),'particles':particles})
  if alive:call(0x47fdc0,g)
 return {'bounds':bounds,'sounds':sounds,'rows':rows}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[{'name':f'type-{i}','type':i,'seed':12345,'position':[-3024.125,136.5,-6500.75]} for i in [*range(11),254,255]]
 cases.append({'name':'fractional-origin','type':0,'seed':4294967295,'position':[.03125,-.001953125,7.8125]})
 for c in cases:c['native']=run(binary,c)
 producers=[{'type':1,'health':h} for h in [0,49,50,51,100]]+[{'type':4,'health':90},{'type':8,'resolvedType':1,'health':100},{'type':8,'resolvedType':1,'health':0},{'type':0,'coins':49},{'type':6,'coins':40},{'type':6,'coins':45}]
 for c in producers:c['native']=producer(binary,c)
 Path('evidence/native/pickup-particles-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':'Original480110,4794d0,47fd20,47fdc0 and4790a0 execute unmodified; heap, renderer, light and audio interfaces captured. Producer4678f0/4a61d0/41aff0/41b080 run unchanged; class dispatch/audio captured, requested random choice supplied at RNG boundary. No host game process.','cases':cases,'producers':producers},indent=2)+'\n');print('Captured',len(cases),'original pickup glow cases and',len(producers),'producers')
