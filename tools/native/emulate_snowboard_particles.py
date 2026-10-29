#!/usr/bin/env python3
"""Original class42 constructor/init/update, ground helper and ribbon geometry."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,case):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x400000);cursor=0x20000000;queries=[];sounds=[];triangles=[];names={};render=1
 u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def fp(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def cstr(a):return bytes(u.mem_read(a,128)).split(b'\0')[0].decode()
 device=0x30001000;u.mem_write(device,b'\xc3');put(0x5ccdd0,device)
 polygon=allocate(32);put(polygon+24,1);vehicle=allocate(512)
 def hook(uc,address,size,data):
  nonlocal render
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==device:put(word(sp+4),case.get('vendor',0));put(word(sp+8),case.get('device',0));ret()
  elif address==0x49a380:ret(allocate(word(sp+4)))
  elif address==0x496250:
   a=allocate(64);u.mem_write(a+0x3f,b'\x01');ret(a)
  elif address==0x496740:
   a=allocate(64);put(a+0x18,allocate(102*16));u.mem_write(a+0x21,b'\x01');ret(a)
  elif address==0x496940:u.mem_write(word(word(sp+4)+0x18),bytes(u.mem_read(word(sp+8),102*16)));ret()
  elif address==0x4968c0:
   args=[word(sp+4+i*4)for i in range(12)];triangles.append({'index':args[1],'vertices':[args[2],args[5],args[8]],'uv':[[args[3]&255,args[4]&255],[args[6]&255,args[7]&255],[args[9]&255,args[10]&255]]});ret()
  elif address==0x4969b0:ret(render);render+=1
  elif address in (0x496c30,0x49a740,0x496b10):ret()
  elif address==0x49e5c0:
   name=cstr(word(sp+4));index=len(names)+80;names[index]=name;ret(index)
  elif address==0x49e620:sounds.append({'kind':'play','name':names.get(word(sp+4),'engine/snowbord')});ret(1000)
  elif address==0x49ea50:sounds.append({'kind':'position','position':floats(word(sp+8),3)});ret()
  elif address==0x49f750:sounds.append({'kind':'volume','volume':floats(sp+8,1)[0]});ret()
  elif address==0x49e950:sounds.append({'kind':'stop'});ret()
  elif address==0x444d60:
   pos,out=word(sp+4),word(sp+8);p=floats(pos,3);queries.append({'position':p,'mask':word(sp+12),'above':floats(sp+16,1)[0]})
   fail=case.get('floorMiss',False);y=case.get('floorY',4)+case.get('slopeX',0)*p[0]+case.get('slopeZ',0)*p[2]
   if not fail:fp(pos+4,y)
   put(out,0,0x3f800000,0,0,polygon,0,0);ret(0 if fail else 1)
 u.hook_add(UC_HOOK_CODE,hook)
 r=case['record'];d=bytearray(104);struct.pack_into('<9f',d,0,*r['min'],*r['min'],*r['max']);put(0x5ccd24,case.get('seed',1));put(0x5a95b0,42);put(0x4dc850,-1);put(0x4dc854,-1);put(0x55ae4c,case.get('orange',0))
 put(0x4dc868,77);put(0x58cc80,78);put(0x58d15c,79)
 def player(step):
  s=case['inputs'][min(step,len(case['inputs'])-1)];put(0x578d1c,s.get('yaw',0)<<16);fp(0x578d24,*s['position']);fp(0x5ab284,s.get('speed',0));put(0x578de0,vehicle if s.get('vehicle') else 0);fp(vehicle+0x178,*s.get('vehicle',s['position']))
 player(0);slot=call(0x48caa0,*struct.unpack('<26I',d));g=0x58d5a8+slot*0xe0;rows=[]
 for step in range(case.get('ticks',90)+1):
  ps=[]
  for j in range(word(g)):
   p=word(g+0x14)+j*0x60;b=word(p+0x54)
   data={'position':floats(p,3),'velocity':floats(p+12,3),'age':word(p+0x48),'lifetime':word(p+0x4c),'growth':floats(p+0x3c,1)[0],'color':word(p+0x44)}
   if j==0:
    data.update({'drawFlags':u.mem_read(b+0x21,1)[0]})
    # Constructor only initializes50/102 vertices of a hidden mesh. Do not
    # compare the remaining uninitialized stack data until first update.
    if step: data.update({'vertices':[floats(word(b+0x18)+k*16,3)for k in range(102)],'rgba':[word(word(b+0x18)+k*16+12)for k in range(102)]})
   else:data.update({'size':floats(b+0x1c,1)[0],'rgba':word(b+0x34),'rotation':list(struct.unpack('<3H',u.mem_read(b+0x38,6))),'drawPosition':floats(b+12,3),'drawFlags':u.mem_read(b+0x3f,1)[0]})
   ps.append(data)
  globals={k:word(a)for k,a in {'air':0x5ab2a0,'previousAir':0x5ab2a4,'jumpPhase':0x5ab2a8,'jumpCooldown':0x5ab2b0,'landCooldown':0x5ab2b4,'yawDelta':0x5ab2b8,'previousYaw':0x5ab2bc,'olderYaw':0x5ab2c0,'slideCooldown':0x5ab2c4,'historyPhase':0x5ab2c8,'water':0x5ab298,'previousWater':0x5ab29c}.items()}
  if globals['yawDelta']&0x80000000:globals['yawDelta']-=0x100000000
  globals['lastVehicleY']=floats(0x5ab2ac,1)[0]
  rows.append({'step':step,'age':word(g+0x88),'counter':word(g+0x94),'capacity':word(g+4),'velocity':floats(g+0x40,3),'particles':ps,'randomState':word(0x5ccd24),'globals':globals,'queries':queries.copy(),'sounds':sounds.copy()});queries.clear();sounds.clear();player(step);call(0x48c4d0,g)
 return {'samples':rows,'triangles':triangles}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();base={'classId':42,'min':[12.5,24,-37.25],'max':[12.5,24,-37.25]}
 cases=[{'name':'stationary-ground','record':base,'inputs':[{'position':[250,4,-750],'yaw':33051,'speed':0}],'ticks':90},
 {'name':'curved-moving-ground','record':base,'seed':197,'inputs':[{'position':[250+i*1.75,4,-750+i*.25],'yaw':(33051+i*217)&65535,'speed':1.76776695}for i in range(100)],'ticks':100},
 {'name':'ground-air-ground','record':base,'inputs':[{'position':[i*2,4 if i<20 or i>65 else 80,-750],'yaw':49151,'speed':2}for i in range(120)],'ticks':120},
 {'name':'floor-miss','record':base,'inputs':[{'position':[250,4,-750],'yaw':16383,'speed':9}],'floorMiss':True,'ticks':60},
 {'name':'slope-and-orange','record':base,'inputs':[{'position':[i*2,i*.2+4,i*.5],'yaw':(i*113)&65535,'speed':2.06}for i in range(100)],'slopeX':.1,'orange':1,'ticks':100},
 {'name':'legacy-ati','record':base,'inputs':[{'position':[i*2,4,-750],'yaw':4096,'speed':2}for i in range(60)],'vendor':0x1002,'device':0x4742,'ticks':60},
 {'name':'attached-vehicle','record':base,'inputs':[{'position':[i*2,4,-750],'vehicle':[i*2,4 if i<20 or i>50 else 40,-750],'yaw':8192,'speed':2}for i in range(90)],'ticks':90}]
 for c in cases:c['native']=run(binary,c)
 Path('evidence/native/snowboard-particles-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','scope':'Original class42 constructor48caa0, initializer48c070, update48c4d0, ground/audio helper474910 and ribbon geometry489c40 including matrix/trig helpers. Controlled floor, GPU IDs, render allocation and sound output; actual RNG and measured native trig table.','cases':cases},separators=(',',':'))+'\n');print('Captured',len(cases),'snowboard cases')
