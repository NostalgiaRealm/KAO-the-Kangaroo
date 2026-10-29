#!/usr/bin/env python3
"""Original34/36 constructors and updates through complete wake geometry."""
import argparse,hashlib,json,math,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x400000);cursor=0x20000000;queries=[];sounds=[];triangles=[];names={77:'engine/engine'};render=1;current=c['inputs'][0]
 u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def fp(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 device=0x30001000;u.mem_write(device,b'\xc3');put(0x5ccdd0,device);polygon=allocate(32);vehicle=allocate(512)
 def hook(uc,a,size,data):
  nonlocal render
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==device:put(word(sp+4),c.get('vendor',0));put(word(sp+8),c.get('device',0));ret()
  elif a==0x49a380:ret(allocate(word(sp+4)))
  elif a==0x496740:
   p=allocate(64);put(p+0x18,allocate(82*16));u.mem_write(p+0x21,b'\x01');ret(p)
  elif a==0x496940:u.mem_write(word(word(sp+4)+0x18),bytes(u.mem_read(word(sp+8),82*16)));ret()
  elif a==0x4968c0:
   args=[word(sp+4+i*4)for i in range(12)];triangles.append({'index':args[1],'vertices':[args[2],args[5],args[8]],'uv':[[args[3]&255,args[4]&255],[args[6]&255,args[7]&255],[args[9]&255,args[10]&255]]});ret()
  elif a==0x4969b0:ret(render);render+=1
  elif a in[0x496c30,0x49a740,0x496b10,0x499eb0]:ret()
  elif a==0x49e5c0:
   name=bytes(u.mem_read(word(sp+4),128)).split(b'\0')[0].decode();index=len(names)+80;names[index]=name;ret(index)
  elif a==0x49e620:
   name=names[word(sp+4)];event={'kind':'play','name':name}
   if name in['engine/crock','engine/engine']:event.update({'position':floats(word(sp+8),3),'near':floats(sp+12,1)[0],'far':floats(sp+16,1)[0]})
   sounds.append(event);ret(1000)
  elif a==0x49ea50:sounds.append({'kind':'position','position':floats(word(sp+8),3),'near':floats(sp+12,1)[0],'far':floats(sp+16,1)[0]});ret()
  elif a in[0x49f750,0x49f7f0,0x49f7a0]:
   kind={0x49f750:'volume',0x49f7f0:'pitch',0x49f7a0:'pan'}[a];sounds.append({'kind':kind,kind:floats(sp+8,1)[0]});ret()
  elif a==0x49e950:sounds.append({'kind':'stop'});ret()
  elif a==0x444d60:
   p=word(sp+4);queries.append({'position':floats(p,3),'mask':word(sp+12),'above':floats(sp+16,1)[0]});hit=current.get('floorY')is not None
   if hit:fp(p+4,current['floorY'])
   put(word(sp+8),0,0x3f800000,0,0,polygon,0,0);put(polygon+24,current.get('water',0));ret(int(hit))
 u.hook_add(UC_HOOK_CODE,hook);put(0x5ccd24,c.get('seed',197));put(0x5a95b0,c['classId']);put(0x4dc850,-1);put(0x4dc854,2000 if c.get('secondLoop')else-1);put(0x58d154,77)
 def player(s):
  nonlocal current
  current=s;fp(0x578d24,*s['player']);put(0x578d1c,s['yaw']<<16);fp(0x5ab284,s['speed']);put(0x578de0,vehicle);fp(vehicle+0x178,*s['player'])
 player(current);d=bytearray(104);struct.pack_into('<9f',d,0,*current['emitter'],1,2,3,4,5,6);slot=call(0x488c30 if c['classId']==34 else 0x489530,*struct.unpack('<26I',d));g=0x58d5a8+slot*0xe0;rows=[]
 def snapshot(step):
  p=word(g+0x14);b=word(p+0x54);ground={k:word(a)for k,a in{'air':0x5ab2a0,'previousAir':0x5ab2a4,'jumpPhase':0x5ab2a8,'jumpCooldown':0x5ab2b0,'landCooldown':0x5ab2b4,'yawDelta':0x5ab2b8,'previousYaw':0x5ab2bc,'olderYaw':0x5ab2c0,'slideCooldown':0x5ab2c4,'water':0x5ab298,'previousWater':0x5ab29c}.items()};ground['yawDelta']=struct.unpack('<i',struct.pack('<I',ground['yawDelta']))[0];ground['lastVehicleY']=floats(0x5ab2ac,1)[0]
  row={'step':step,'age':word(g+0x88),'counter':word(g+0x94),'randomState':word(0x5ccd24),'ground':ground,'pan':floats(0x5ab288,1)[0],'engineAirBoost':floats(0x5aaf8c,1)[0],'sounds':sounds.copy(),'queries':queries.copy()}
  if step>=0:row.update({'vertices':[floats(word(b+0x18)+i*16,3)for i in range(82)],'rgba':[word(word(b+0x18)+i*16+12)for i in range(82)],'triangles':triangles.copy()})
  rows.append(row);sounds.clear();queries.clear();triangles.clear()
 snapshot(-1)
 for i,s in enumerate(c['inputs']):player(s);fp(g+0x1c,*s['emitter']);call(0x488510 if c['classId']==34 else 0x488ef0,g);snapshot(i)
 call(0x4790a0,g,1);return {'samples':rows,'removeSounds':sounds}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for classId in[34,36]:
  for variant in range(3):
   inputs=[]
   for i in range(72):
    pos=[math.sin(i*.07)*40,40 if 20<=i<40 else 4,math.cos(i*.07)*40];inputs.append({'player':pos,'emitter':[pos[0]+4,pos[1]-2,pos[2]+8],'yaw':(33051+i*([0,217,-217][variant]))&65535,'speed':[0,.01,1,4,7.999,8,8.01,16][i%8],'water':int(i<52),'floorY':None if variant==2 and i%7==0 else 4})
   c={'name':f'{classId}-{variant}','classId':classId,'inputs':inputs,'seed':197+variant,'vendor':0x1002 if variant==1 else 0,'device':0x4742 if variant==1 else 0,'secondLoop':variant==2};c['native']=run(binary,c);cases.append(c)
 Path('evidence/native/vehicle-water-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','scope':'Original34/36 constructors, initializers, updates,474910 ground,487d20 complete wake and4790a0 destructor. Original RNG and measured native trig; controlled floor/GPU/allocation/render/audio interfaces. Scrape completion callback remains0 in this fixture, representing immediate completion.','cases':cases},separators=(',',':'))+'\n');print('Captured',len(cases),'water vehicle sequences')
