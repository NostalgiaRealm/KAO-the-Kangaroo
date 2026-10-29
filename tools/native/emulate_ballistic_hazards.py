#!/usr/bin/env python3
"""Original bomb/lava constructors, trails and updates at measured gameplay precision."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32,UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EAX,UC_X86_REG_FPCW

def run(binary,case):
 u=Uc(UC_ARCH_X86,UC_MODE_32);u.reg_write(UC_X86_REG_FPCW,0x007f);pe=struct.unpack_from('<I',binary,60)[0];n=struct.unpack_from('<H',binary,pe+6)[0];opt=struct.unpack_from('<H',binary,pe+20)[0]
 base,size=struct.unpack_from('<I',binary,pe+52)[0],struct.unpack_from('<I',binary,pe+80)[0];u.mem_map(base,(size+4095)&~4095);u.mem_write(base,binary[:4096])
 for i in range(n):
  _,rva,count,offset=struct.unpack_from('<4I',binary,pe+24+opt+i*40+8)
  if count:u.mem_write(base+rva,binary[offset:offset+count])
 stack,heap,finish=0x10000000,0x20000000,0x30000000
 for address in [stack,heap,finish]:u.mem_map(address,0x100000)
 def ints(a,v):u.mem_write(a,struct.pack('<'+'I'*len(v),*[x&0xffffffff for x in v]))
 def words(a,n):return list(struct.unpack('<'+'I'*n,u.mem_read(a,n*4)))
 def floats(a,v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def values(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 cursor=heap;effects=[];sounds=[];damage=[];light={};samples={};textures={};voice=0
 def allocate(count):
  nonlocal cursor
  result=cursor;cursor+=(count+15)&~15;return result
 def returned(value=0):
  sp=u.reg_read(UC_X86_REG_ESP);ret=words(sp,1)[0];u.reg_write(UC_X86_REG_ESP,sp+4);u.reg_write(UC_X86_REG_EIP,ret);u.reg_write(UC_X86_REG_EAX,value)
 def call(address,args):
  sp=stack+0xff000;ints(sp,[finish,*args]);u.reg_write(UC_X86_REG_ESP,sp);u.emu_start(address,finish,timeout=3000000,count=1000000)
  if u.reg_read(UC_X86_REG_EIP)!=finish:raise RuntimeError(f'Native hazard did not return: {u.reg_read(UC_X86_REG_EIP):x}')
  return u.reg_read(UC_X86_REG_EAX)
 def destroy(group):
  child=words(group+0xa0,1)[0]
  if child!=0xffffffff:destroy(0x58d5a8+child*0xe0)
  ints(group+0x18,[0])
 def hook(uc,address,size,data):
  nonlocal voice
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:returned(allocate(words(sp+4,1)[0]))
  elif address==0x496250:
   board=allocate(64);textures[board]=words(sp+8,1)[0];u.mem_write(board+0x3f,b'\x01');floats(board+0x2c,[1,1]);returned(board)
  elif address==0x4969b0:returned(1)
  elif address==0x496c30:returned()
  elif address==0x474cf0:returned()
  elif address==0x499e10:returned(1)
  elif address==0x499f90:light['position']=values(words(sp+8,1)[0],3);returned()
  elif address==0x499f20:light['color']=values(sp+8,3);returned()
  elif address==0x499f60:light['radius']=values(sp+8,1)[0];returned()
  elif address==0x49e5c0:
   a=words(sp+4,1)[0];name=bytes(u.mem_read(a,80)).split(b'\0')[0].decode();samples[a]=name;returned(a)
  elif address==0x49e620:
   a=words(sp+4,1)[0];pos=words(sp+8,1)[0];sounds.append({'type':'play','sample':samples[a],'position':values(pos,3) if pos else None,'near':values(sp+12,1)[0],'far':values(sp+16,1)[0]});voice+=1;returned(voice)
  elif address in [0x49f750,0x49f7f0]:sounds.append({'type':'volume' if address==0x49f750 else 'pitch','value':values(sp+8,1)[0]});returned()
  elif address==0x49ea50:sounds.append({'type':'position','position':values(words(sp+8,1)[0],3),'near':values(sp+12,1)[0],'far':values(sp+16,1)[0]});returned()
  elif address==0x4790a0:
   group,immediate=words(sp+4,2)
   if words(group+0xd8,1)[0] and not immediate:ints(group+0xdc,[1])
   else:destroy(group)
   returned()
  elif address==0x463690:damage.append(words(sp+4,3));returned(case.get('acceptDamage',1))
  elif address==0x477a10 and words(sp+4,1)[0] in [6,7,30] and case['record']['classId']!=words(sp+4,1)[0]:
   kind,pointer=words(sp+4,2);effects.append({'classId':kind,'descriptorFloats':values(pointer,26),'descriptorWords':words(pointer,26)});returned(10)
 u.hook_add(UC_HOOK_CODE,hook)
 descriptor=bytearray(104);r=case['record'];struct.pack_into('<9f',descriptor,0,*r['min'],*r['min'],*r['max'])
 for off,key in [(0x34,'param1'),(0x38,'param2'),(0x3c,'param3'),(0x40,'param4'),(0x44,'color'),(0x48,'flags')]:struct.pack_into('<I',descriptor,off,r.get(key,0))
 if r['classId']==18:
  u.reg_write(UC_X86_REG_FPCW,0x027f);call(0x401299,[]);u.reg_write(UC_X86_REG_FPCW,0x007f)
  for a,n in [(0x58cc3c,0),(0x4dc868,1),(0x4dc86c,2)]:ints(a,[n])
 ints(0x5ccd24,[case.get('seed',1)]);ints(0x5a95b0,[r['classId']]);floats(0x578d24,case.get('player',[10000,10000,10000]));ints(0x578d1c,[(case.get('yaw',0x1234)&65535)<<16]);ints(0x58d0ec,[0x4cf258]);samples[0x4cf258]='engine/punch'
 for a,n in [(0x57fdc8,2),(0x57fdd0,3),(0x57fde8,4),(0x57fdf0,5)]:ints(a,[n])
 if r['classId'] in [6,7,18]:
  pointer=allocate(104);u.mem_write(pointer,bytes(descriptor));index=call(0x477a10,[r['classId'],pointer,0])
 else:index=call({31:0x486720,22:0x4832b0,17:0x4811c0,3:0x47ae20,5:0x47bb70}[r['classId']],[*struct.unpack('<26I',descriptor),0])
 samples_out=[]
 for step in range(case.get('batches',200)+1):
  alive=words(0x58d5c0,1)[0]!=0
  if step in [0,1,2,3,4,5,8,12,16,30,59,60,100,120,180,200] or not alive or damage or effects:
   groups=[]
   for index in range(2):
    group=0x58d5a8+index*0xe0
    if not words(group+0x18,1)[0]:continue
    particles=[]
    for i in range(words(group,1)[0]):
     p=words(group+0x14,1)[0]+i*0x60;b=words(p+0x54,1)[0]
     particle={'position':values(p,3),'velocity':values(p+12,3),'acceleration':values(p+24,3),'age':words(p+0x48,1)[0],'lifetime':words(p+0x4c,1)[0],'growth':values(p+0x3c,1)[0],'fade':values(p+0x40,1)[0],'height':values(p+0x34,1)[0],'color':words(p+0x44,1)[0],'dead':b==0xffffffff}
     if b!=0xffffffff:particle.update({'size':values(b+0x1c,1)[0],'rgba':words(b+0x34,1)[0],'rotation':list(struct.unpack('<3H',u.mem_read(b+0x38,6))),'drawPosition':values(b+12,3),'texture':textures[b],'drawFlags':u.mem_read(b+0x3f,1)[0]})
     particles.append(particle)
    groups.append({'id':index,'age':words(group+0x88,1)[0],'counter':words(group+0x94,1)[0],'capacity':words(group+4,1)[0],'spawnInterval':words(group+0x90,1)[0],'lifetime':words(group+0x84,1)[0],'recordPosition':values(group+0x1c,3),'recordCounter':words(group+0x5c,1)[0],'damageEnabled':words(group+0x58,1)[0],'particles':particles})
   samples_out.append({'step':step,'groups':groups,'randomState':words(0x5ccd24,1)[0],'sounds':sounds.copy(),'damage':damage.copy(),'effects':effects.copy(),'light':light.copy()})
  sounds.clear();damage.clear();effects.clear()
  if not alive:break
  if 'playerVelocity' in case:floats(0x578d24,[p+v*min(step+1,case.get('stopAfter',100000)) for p,v in zip(case['player'],case['playerVelocity'])])
  if case.get('removeAt')==step:call(0x4790a0,[0x58d5a8,0])
  for index in range(2):
   group=0x58d5a8+index*0xe0
   if words(group+0x18,1)[0]:call(words(group+0x10,1)[0],[group])
 return samples_out
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);p.add_argument('--output',type=Path,default=Path('evidence/native/ballistic-hazards-emulated.json'));a=p.parse_args();binary=a.exe.read_bytes()
 bomb={'classId':31,'name':'bomb','min':[10,200,20],'max':[600,0,-300],'param1':16};lava={'classId':22,'name':'lava','min':[-120,-20,-130],'max':[180,250,140],'param4':512,'color':16715792}
 cases=[{'name':'bomb-flight','record':bomb},{'name':'bomb-contact','record':{**bomb,'min':[0,32,0]},'player':[0,0,0]},{'name':'bomb-rejected-contact','record':{**bomb,'min':[0,32,0]},'player':[0,0,0],'acceptDamage':0},{'name':'lava-loop','record':lava},{'name':'lava-single','record':{**lava,'flags':1}},{'name':'lava-contact','record':{**lava,'min':[0,32,0]},'player':[0,0,0]},{'name':'lava-rejected-contact','record':{**lava,'min':[0,32,0]},'player':[0,0,0],'acceptDamage':0}]
 trail={'classId':17,'name':'trail','min':[10,200,20],'max':[600,0,-300],'param1':99,'param2':0,'param3':1,'param4':1,'color':0x7a91e3}
 cases += [{'name':'trail-quake-light','record':trail},{'name':'trail-lava-removal','record':{**trail,'param2':1,'param4':4},'removeAt':20},{'name':'trail-smoke-removal','record':{**trail,'param2':2,'param4':3},'removeAt':20}]
 cases += [{'name':'impact-lava-flags99','record':{'classId':7,'min':[10,20,-30],'max':[0,0,0],'flags':99}},{'name':'impact-punch','record':{'classId':7,'min':[10,20,-30],'max':[0,0,0]}}]
 for c in cases:c['native']=run(binary,c)
 a.output.write_text(json.dumps({'fpcw':'0x007f','binarySha256':hashlib.sha256(binary).hexdigest(),'method':'Original bomb/lava/trail/impact constructors, initializers, updates, RNG and CRT. Original groups updated in native slot order. Rendering/audio/light/damage boundaries captured; bomb/lava derived effects7/30 captured without execution; class7 dispatch is executed independently in impact cases. Destruction releases parent/child slots; non-immediate trail removal sets the original dying flag.','cases':cases},indent=2,allow_nan=False)+'\n');print('Captured',len(cases),'native ballistic hazard cases')
