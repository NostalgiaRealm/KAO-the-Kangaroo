#!/usr/bin/env python3
"""Original authored player emitter41/44 and child40/43, controlled floor only."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,case):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x400000);cursor=0x20000000;render=1;errors=[];queries=[]
 u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def fp(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 owner=allocate(256);put(owner+0x60,case.get('ownerVisible',1))
 def hook(uc,address,size,data):
  nonlocal render
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:ret(allocate(word(sp+4)))
  elif address==0x496250:
   a=allocate(64);u.mem_write(a+0x3f,b'\x01');ret(a)
  elif address==0x496740:
   a=allocate(64);put(a+0x18,allocate(48));u.mem_write(a+0x21,b'\x01');ret(a)
  elif address==0x496940:u.mem_write(word(word(sp+4)+0x18),bytes(u.mem_read(word(sp+8),48)));ret()
  elif address==0x4969b0:ret(render);render+=1
  elif address in (0x496c30,0x4968c0,0x49a740,0x496b10):ret()
  elif address==0x42ebd0:errors.append({'kind':'invalid-footprint-handle','slot':word(sp+8)});ret()
  elif address==0x444d60:
   pos,out=word(sp+4),word(sp+8);p=floats(pos,3);queries.append({'position':p,'mask':word(sp+12),'above':floats(sp+16,1)[0]})
   fail=case.get('floorMiss',False);y=case.get('floorY',4)+case.get('slopeX',0)*p[0]+case.get('slopeZ',0)*p[2]
   if not fail:fp(pos+4,y)
   put(out,0,0x3f800000,0,0,1,case.get('floorType',0),owner);ret(0 if fail else 1)
 u.hook_add(UC_HOOK_CODE,hook)
 r=case['record'];d=bytearray(104);struct.pack_into('<9f',d,0,*r['min'],*r['min'],*r['max']);struct.pack_into('<3f',d,36,*r.get('velocity',[0,0,0]))
 for offset,key in [(0x34,'param1'),(0x38,'param2'),(0x3c,'param3'),(0x40,'param4'),(0x44,'color'),(0x48,'flags')]:struct.pack_into('<I',d,offset,r.get(key,0))
 put(0x5ccd24,case.get('seed',1));put(0x5a95b0,r['classId']);put(0x58cc00,77);put(0x58cc94,78)
 put(0x5660a8,3);put(0x569c94,11);put(0x566220,12);put(0x565930,10);put(0x566c70,2)
 def player(step):
  a=case.get('inputs',[{'source':2,'sourceFrame':0,'target':2,'targetFrame':1}]);p=a[min(step,len(a)-1)]
  put(0x566040,p['sourceFrame'],p['source'],p['targetFrame'],p['target']);put(0x578d1c,case.get('yaw',0)<<16);fp(0x578d24,*case.get('position',[250,4,-750]))
 player(0);index=call({40:0x48d500,41:0x48ddc0,43:0x48e2d0,44:0x48e650}[r['classId']],*struct.unpack('<26I',d));rows=[]
 for step in range(case.get('batches',90)+1):
  groups=[]
  for i in range(word(0x5ab27c)+1):
   g=0x58d5a8+i*0xe0
   if not word(g+0x18):continue
   kind=struct.unpack('<H',u.mem_read(0x58ccd0+i*2,2))[0];ps=[]
   for j in range(word(g)):
    p=word(g+0x14)+j*0x60;b=word(p+0x54)
    if kind==40:
     data=word(b+0x18);ps.append({'vertices':[floats(data+k*16,3)for k in range(3)],'rgba':[word(data+k*16+12)for k in range(3)]})
    else:ps.append({'position':floats(p,3),'velocity':floats(p+12,3),'age':word(p+0x48),'lifetime':word(p+0x4c),'opacityRamp':floats(p+0x40,1)[0],'size':floats(b+0x1c,1)[0],'rgba':word(b+0x34),'rotation':list(struct.unpack('<3H',u.mem_read(b+0x38,6))),'drawPosition':floats(b+12,3),'drawFlags':u.mem_read(b+0x3f,1)[0]})
   groups.append({'slot':i,'classId':kind,'age':word(g+0x88),'counter':word(g+0x94),'capacity':word(g+4),'position':floats(g+0x1c,3),'velocity':floats(g+0x40,3),'life':word(g+0x50),'fadeIn':word(g+0x58),'yaw':word(g+0x5c),'handles':[word(word(g+0xd0)+j*4)for j in range(word(g+0x90))]if kind==41 else [],'particles':ps})
  rows.append({'step':step,'groups':groups,'randomState':word(0x5ccd24),'previousAnimation':word(0x57fdcc),'previousFootFrame':word(0x5a95ac),'queries':queries.copy(),'errors':errors.copy()});queries.clear();errors.clear()
  player(step)
  i=0
  while i<=word(0x5ab27c):
   g=0x58d5a8+i*0xe0
   if word(g+0x18):call(word(g+0x10),g)
   i+=1
 return rows

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();base={'min':[12.5,24,-37.25],'max':[12.5,24,-37.25]}
 sequence=[{'source':s,'sourceFrame':f,'target':t,'targetFrame':tf}for s,f,t,tf in [(2,0,2,1),(3,0,3,1),(3,1,3,2),(3,7,3,8),(3,7,3,8),(11,0,11,1),(12,9,12,10),(10,9,10,10),(5,4,6,0),(2,0,2,1)]]
 cases=[{'name':'footprint-flat','record':{**base,'classId':40,'param1':28},'batches':32},{'name':'footprint-slope','record':{**base,'classId':40,'param1':28},'slopeX':.1,'slopeZ':-.2,'yaw':11987,'batches':32},{'name':'footprint-floor-miss','record':{**base,'classId':40,'param1':28},'floorMiss':True,'batches':6},{'name':'footstep-and-landing','record':{**base,'classId':41},'inputs':sequence,'yaw':33051,'batches':70},{'name':'breath-direct','record':{**base,'classId':43,'velocity':[.25,.5,-1.25]},'batches':50},{'name':'breath-controller','record':{**base,'classId':44},'yaw':33051,'batches':350}]
 cases.extend([{'name':'footprint-moving-owner','record':{**base,'classId':40,'param1':28},'floorType':1,'batches':6},
 {'name':'footprint-hidden-owner','record':{**base,'classId':40,'param1':28},'ownerVisible':0,'batches':6},
 {'name':'footstep-ring-overflow','record':{**base,'classId':41},'inputs':[{'source':3,'sourceFrame':7 if i%2 else 0,'target':3,'targetFrame':8 if i%2 else 1}for i in range(140)]+[{'source':2,'sourceFrame':0,'target':2,'targetFrame':1}]*40,'batches':180},
 {'name':'breath-moving-then-idle','record':{**base,'classId':44},'inputs':[{'source':3,'sourceFrame':0,'target':3,'targetFrame':1}]*60+[{'source':2,'sourceFrame':0,'target':2,'targetFrame':1}]*120,'yaw':49151,'batches':180}])
 for c in cases:c['native']=run(binary,c)
 Path('evidence/native/player-particles-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','trigTable':'Measured native startup table (027f generation)','scope':'Original41/44 controllers,40/43 constructors, initializers, updates, decal geometry48cde0, common pool and recursive remover. Allocation/render APIs captured; floor444d60 returns controlled surfaces. Original particle RNG unchanged.','cases':cases},indent=2)+'\n');print('Captured',len(cases),'player particle cases')
