#!/usr/bin/env python3
"""Original vehicle emitter selector and glider sound-only particle group."""
import argparse,hashlib,json,random,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def selector(binary,case):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x10000);controller=0x20000000;object=0x20001000;model=0x20002000;faces=0x20003000;events=[];samples=[];nextId=10
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def fp(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def descriptor(a):
  v=floats(a,12);return {'classId':case['classId'],'position':v[:3],'min':v[3:6],'max':v[6:9],'normal':v[9:12],**{key:word(a+off)for key,off in[('param1',0x34),('param2',0x38),('param3',0x3c),('param4',0x40),('color',0x44)]},'flags':word(a+0x48)}
 def hook(uc,address,size,data):
  nonlocal nextId
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x416440:
   i=word(word(sp+12))&65535;samples.append({'sourceMotion':word(sp+20),'sourceFrame':word(sp+24),'count':word(sp+16),'emitter':i});fp(word(sp+8),*[v for p in case['vertices'][i]for v in p]);ret()
  elif address==0x4764e0:events.append({'kind':'spawn','id':nextId,'descriptor':descriptor(word(sp+8)),'arg2':word(sp+12),'arg3':word(sp+16)});ret(nextId);nextId+=1
  elif address==0x477190:events.append({'kind':'update','id':word(sp+4),'descriptor':descriptor(sp+8)});ret()
  elif address==0x479300:events.append({'kind':'remove','id':word(sp+4),'immediate':word(sp+8),'archive':word(sp+12)});ret()
 u.hook_add(UC_HOOK_CODE,hook);put(controller,object);put(controller+0x2e8,model);put(model+8,0,len(case['vertices']));put(model+0x1c,faces)
 for i in range(len(case['vertices'])):put(faces+i*16,i,i,i)
 for i in range(8):put(controller+0x49c+i*4,-1)
 put(controller+0x46c,case['classId'],1,2,3,4,0x90ccff);fp(controller+0x484,1.25,-4.5,8.75,-3.5,5.25,-10.75);put(controller+0x2ec,2);put(controller+0x2f0,17);put(controller+3*24,42)
 result=[]
 for step in[{'enabled':1,'visible':1,'activation':-1},{'enabled':1,'visible':1,'activation':-1},{'enabled':0,'visible':1,'activation':-1},{'enabled':1,'visible':1,'activation':-1},{'enabled':1,'visible':1,'activation':0},{'enabled':1,'visible':0,'activation':-1}]:
  put(controller+0x4bc,step['enabled']);put(object+0x60,step['visible']);put(object+0x6c,step['activation']);events.clear();samples.clear();call(0x42a550,controller);result.append({'input':step,'events':events.copy(),'samples':samples.copy(),'handles':[word(controller+0x49c+i*4)for i in range(8)]})
 return result

def glider(binary,case):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x100000);cursor=0x20000000;sounds=[];queries=[];names={};vehicle=0x200f0000;polygon=vehicle+0x200
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def fp(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 current={}
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x49a380:ret(allocate(word(sp+4)))
  elif a==0x4969b0:ret(0)
  elif a in[0x496c30,0x49a740,0x496b10,0x499eb0]:ret()
  elif a==0x49e5c0:
   name=bytes(u.mem_read(word(sp+4),100)).split(b'\0')[0].decode();names[77]=name;ret(77)
  elif a==0x49e620:sounds.append({'kind':'play','name':names[word(sp+4)],'position':floats(word(sp+8),3),'near':floats(sp+12,1)[0],'far':floats(sp+16,1)[0]});ret(1000)
  elif a==0x49ea50:sounds.append({'kind':'position','position':floats(word(sp+8),3),'near':floats(sp+12,1)[0],'far':floats(sp+16,1)[0]});ret()
  elif a==0x49f750:sounds.append({'kind':'volume','volume':floats(sp+8,1)[0]});ret()
  elif a==0x49f7f0:sounds.append({'kind':'pitch','pitch':floats(sp+8,1)[0]});ret()
  elif a==0x49e950:sounds.append({'kind':'stop'});ret()
  elif a==0x444d60:
   p=word(sp+4);queries.append({'position':floats(p,3),'mask':word(sp+12),'above':floats(sp+16,1)[0]});hit=current.get('floorY')is not None
   if hit:fp(p+4,current['floorY'])
   put(word(sp+8),0,0x3f800000,0,0,polygon,0,0);put(polygon+24,current.get('surfaceFlags',0));ret(int(hit))
 u.hook_add(UC_HOOK_CODE,hook);put(0x5ccd24,case.get('seed',197));put(0x4dc850,1000 if case.get('existingLoop')else-1);put(0x4dc854,-1);put(0x5a95b0,48)
 def player(s):
  nonlocal current
  current=s;fp(0x578d24,*s['position']);put(0x578d1c,s.get('yaw',0)<<16);fp(0x5ab284,s['speed']);put(0x578de0,vehicle if s.get('vehicle') else 0);fp(vehicle+0x178,*(s.get('vehicle') or s['position']))
 player(case['inputs'][0]);d=bytearray(104);struct.pack_into('<9f',d,0,1,2,3,4,5,6,7,8,9);slot=call(0x48fba0,*struct.unpack('<26I',d));g=0x58d5a8+slot*0xe0;rows=[]
 def snapshot(step):
  ground={k:word(a)for k,a in{'air':0x5ab2a0,'previousAir':0x5ab2a4,'jumpPhase':0x5ab2a8,'jumpCooldown':0x5ab2b0,'landCooldown':0x5ab2b4,'yawDelta':0x5ab2b8,'previousYaw':0x5ab2bc,'olderYaw':0x5ab2c0,'slideCooldown':0x5ab2c4,'water':0x5ab298,'previousWater':0x5ab29c}.items()};ground['yawDelta']=struct.unpack('<i',struct.pack('<I',ground['yawDelta']))[0];ground['lastVehicleY']=floats(0x5ab2ac,1)[0]
  rows.append({'step':step,'particleCount':word(g),'capacity':word(g+4),'age':word(g+0x88),'randomState':word(0x5ccd24),'loopPresent':word(0x4dc850)!=0xffffffff,'ground':ground,'sounds':sounds.copy(),'queries':queries.copy()});sounds.clear();queries.clear()
 snapshot(-1)
 for i,s in enumerate(case['inputs']):player(s);call(0x48fa70,g);snapshot(i)
 call(0x4790a0,g,1);snapshot('removed');return rows

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();rng=random.Random(42)
 selectors=[]
 for count in[0,1,2,8,10]:
  c={'count':count,'classId':48,'vertices':[[[rng.uniform(-1000,1000)for _ in range(3)]for _ in range(3)]for _ in range(count)]};c['native']=selector(binary,c);selectors.append(c)
 base=[{'position':[100+i,40-i*2,-37.25],'vehicle':[100+i,40-i*2,-37.25],'yaw':(65500+i*31)&65535,'speed':s,'floorY':0,'surfaceFlags':i&1}for i,s in enumerate([0,.01,1,4,7.999,8,8.01,16,-1])]
 cases=[{'name':'attached-speed-and-floor','inputs':base},{'name':'unattached-missing-floor','inputs':[{**s,'vehicle':None,'floorY':None}for s in base]},{'name':'existing-shared-loop','inputs':base,'existingLoop':True}]
 for c in cases:c['native']=glider(binary,c)
 Path('evidence/native/vehicle-effects-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','scope':'Selector42a550 with416440 posed triangle output supplied; captures original descriptor arithmetic, source-frame selection,8-emitter cap and spawn/update/remove. Class48 original48fba0 constructor,48fa70 update,474910 shared ground,4790a0 removal; controlled floor and allocation/audio interfaces only. Original RNG state preserved.','selectors':selectors,'glider':cases},indent=2)+'\n');print('Captured',len(selectors),'selector and',len(cases),'glider cases')
if __name__=='__main__':main()
