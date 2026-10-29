#!/usr/bin/env python3
"""Original33 constructor, initializer, updater and crossed exhaust geometry."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,case):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x400000);cursor=0x20000000;sounds=[];triangles=[];names={};render=1
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def fp(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def cstr(a):return bytes(u.mem_read(a,128)).split(b'\0')[0].decode()
 def hook(uc,address,size,data):
  nonlocal render
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:ret(allocate(word(sp+4)))
  elif address==0x496250:
   a=allocate(64);u.mem_write(a+0x3f,b'\x01');ret(a)
  elif address==0x496740:
   a=allocate(64);put(a+0x18,allocate(24*16));u.mem_write(a+0x21,b'\x01');ret(a)
  elif address==0x496940:u.mem_write(word(word(sp+4)+0x18),bytes(u.mem_read(word(sp+8),24*16)));ret()
  elif address==0x4968c0:
   args=[word(sp+4+i*4)for i in range(12)];triangles.append({'index':args[1],'vertices':[args[2],args[5],args[8]],'uv':[[args[3]&255,args[4]&255],[args[6]&255,args[7]&255],[args[9]&255,args[10]&255]]});ret()
  elif address==0x4969b0:ret(render);render+=1
  elif address in(0x496c30,0x49a740,0x496b10,0x496480):ret()
  elif address==0x49e5c0:
   name=cstr(word(sp+4));index=len(names)+80;names[index]=name;ret(index)
  elif address==0x49e620:sounds.append({'kind':'play','name':names.get(word(sp+4),'unknown')});ret(1000)
  elif address==0x49ea50:sounds.append({'kind':'position','position':floats(word(sp+8),3)});ret()
  elif address in(0x49f750,0x49f7a0,0x49f7f0):
   name={0x49f750:'volume',0x49f7a0:'pan',0x49f7f0:'pitch'}[address];sounds.append({'kind':name,name:floats(sp+8,1)[0]});ret()
  elif address==0x49e950:sounds.append({'kind':'stop'});ret()
 u.hook_add(UC_HOOK_CODE,hook)
 r=case['record'];d=bytearray(104);struct.pack_into('<9f',d,0,*r['position'],*r['position'],*r['position']);struct.pack_into('<3f',d,36,*r['normal']);put(0x5ccd24,case['seed']);put(0x5a95b0,33);put(0x4dc850,-1);put(0x4dc854,-1);put(0x58cc78,77);put(0x4dc858,78)
 def input(step):
  q=case['inputs'][min(step,len(case['inputs'])-1)];fp(0x578d24,*q['player']);fp(0x5ab284,q['speed']);return q
 current=input(0);slot=call(0x487870,*struct.unpack('<26I',d));g=0x58d5a8+slot*0xe0;rows=[]
 for step in range(case['ticks']+1):
  ps=[]
  for j in range(word(g)):
   p=word(g+0x14)+j*0x60;b=word(p+0x54);data={'position':floats(p,3),'age':word(p+0x48),'growth':floats(p+0x3c,1)[0],'color':word(p+0x44)}
   if j:data.update({'drawFlags':u.mem_read(b+0x21,1)[0],'vertices':[floats(word(b+0x18)+k*16,3)for k in range(24)],'rgba':[word(word(b+0x18)+k*16+12)for k in range(24)]})
   else:data.update({'size':floats(b+0x1c,1)[0],'rgba':word(b+0x34),'rotation':list(struct.unpack('<3H',u.mem_read(b+0x38,6))),'drawPosition':floats(b+12,3),'drawFlags':u.mem_read(b+0x3f,1)[0]})
   ps.append(data)
  rows.append({'step':step,'age':word(g+0x88),'capacity':word(g+4),'particles':ps,'randomState':word(0x5ccd24),'hasSecondLoop':word(0x4dc854)!=0xffffffff,'sounds':sounds.copy()});sounds.clear();current=input(step);fp(g+0x1c,*current['emitter']);call(0x487490,g)
 return{'samples':rows,'triangles':triangles}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for variant,normal in enumerate([[.3,.6,-.2],[0,1,0],[-.6,-.8,.1],[0,0,0]]):
  inputs=[{'player':[i*1.25,35,-750+i*.5],'emitter':[i*1.25+5,20,-750+i*.5+7],'speed':((i//30)%4)*4.1}for i in range(290)]
  c={'name':f'hovercraft33-{variant}','record':{'classId':33,'position':[12.5,24,-37.25],'normal':normal},'inputs':inputs,'seed':197+variant,'ticks':290};c['native']=run(binary,c);cases.append(c)
 Path('evidence/native/vehicle-hovercraft-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','scope':'Original33 constructor487870, initializer486c60, update487490, exhaust486f50 and RNG. Controlled audio/render allocation interfaces only. Includes275-tick warmup boundary and zero/vertical normals.','cases':cases},separators=(',',':'))+'\n');print('Captured',len(cases),'hovercraft cases')
