#!/usr/bin/env python3
"""Execute original snow/waterfall kernels. Hook only allocator/render/floor boundaries."""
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
 cursor=heap;floor_calls=[];splash_calls=[];sound_calls=[];dead=False
 def allocate(count):
  nonlocal cursor
  result=cursor;cursor+=(count+15)&~15;return result
 def returned(value=0):
  sp=u.reg_read(UC_X86_REG_ESP);ret=words(sp,1)[0];u.reg_write(UC_X86_REG_ESP,sp+4);u.reg_write(UC_X86_REG_EIP,ret);u.reg_write(UC_X86_REG_EAX,value)
 def call(address,args):
  sp=stack+0xff000;ints(sp,[finish,*args]);u.reg_write(UC_X86_REG_ESP,sp);u.emu_start(address,finish,timeout=3000000,count=1000000)
  if u.reg_read(UC_X86_REG_EIP)!=finish:raise RuntimeError(f'Native weather did not return: {u.reg_read(UC_X86_REG_EIP):x}')
  return u.reg_read(UC_X86_REG_EAX)
 def hook(uc,address,size,data):
  nonlocal dead
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:returned(allocate(words(sp+4,1)[0]))
  elif address==0x496020:returned(allocate(48))
  elif address==0x49e790:sound_calls.append({'min':values(words(sp+8,1)[0],3),'max':values(words(sp+12,1)[0],3)});returned(1)
  elif address==0x4790a0:dead=True;returned()
  elif address==0x47a180:splash_calls.append({'position':values(sp+4,3),'scale':values(words(sp+108,1)[0],1)[0]})
  elif address==0x496250:
   board=allocate(64);u.mem_write(board+0x3f,b'\x01');floats(board+0x28,[1,1]);returned(board)
  elif address==0x4969b0:returned(1)
  elif address in [0x496c30,0x492d00]:returned()
  elif address==0x444d60:
   pointer=words(sp+4,1)[0];floor_calls.append({'position':values(pointer,3),'mask':words(sp+12,1)[0]})
   floor=case.get('floor')
   if floor is not None and floor<=values(pointer+4,1)[0]:floats(pointer+4,[floor]);returned(1)
   else:returned(0)
 u.hook_add(UC_HOOK_CODE,hook)
 # Particle cosine007f initialization matches all2048 live entries; independent main sine init uses027f.
 u.reg_write(UC_X86_REG_FPCW,case.get('cosineFpcw',0x007f));call(0x475a20,[]);u.reg_write(UC_X86_REG_FPCW,0x007f)
 descriptor=bytearray(104);r=case['record'];struct.pack_into('<9f',descriptor,0,*r['min'],*r['min'],*r['max'])
 for off,key in [(0x34,'param1'),(0x38,'param2'),(0x3c,'param3'),(0x40,'param4'),(0x44,'color'),(0x48,'flags')]:struct.pack_into('<I',descriptor,off,r.get(key,0))
 ints(0x5ccd24,[case.get('seed',1)]);ints(0x5a95b0,[r['classId']]);ints(0x5a95b4,[4]);floats(0x578d24,case.get('player',[10000,10000,10000]))
 pointer=allocate(4);floats(pointer,[.6])
 index=call({0:0x479c10,1:0x47a8c0,9:0x47d260,100:0x47a180}[r['classId']],[*struct.unpack('<26I',descriptor),pointer]);group=0x58d5a8+index*0xe0;update=words(group+0x10,1)[0];samples=[]
 for step in range(case.get('batches',170)+1):
  if step in [0,1,2,3,4,8,12,14,15,17,20,30,31,40,64,80,100,128,160,170] or dead:
   particles=[]
   for i in range(words(group,1)[0]):
    p=words(group+0x14,1)[0]+i*0x60;b=words(p+0x54,1)[0]
    particles.append({'position':values(p,3),'velocity':values(p+12,3),'acceleration':values(p+24,3),'floor':values(p+0x34,1)[0],'age':words(p+0x48,1)[0],'lifetime':words(p+0x4c,1)[0],'growth':values(p+0x3c,1)[0],'fade':values(p+0x40,1)[0],'drawPosition':values(b+12,3),'size':values(b+0x1c,1)[0],'rgba':words(b+0x34,1)[0],'rotation':list(struct.unpack('<3H',u.mem_read(b+0x38,6))),'drawFlags':u.mem_read(b+0x3f,1)[0],'line':values(b,6) if words(p+0x58,1)[0]==0 else None,'lineColors':words(b+0x18,2) if words(p+0x58,1)[0]==0 else None,'kind':words(p+0x58,1)[0]})
   for particle in particles:
    if particle['kind']==0:
     for field in ['drawPosition','size','rgba','rotation','drawFlags']:particle[field]=[0,0,0] if field in ['drawPosition','rotation'] else 0
   samples.append({'step':step,'age':words(group+0x88,1)[0],'counter':words(group+0x94,1)[0],'capacity':words(group+4,1)[0],'randomState':words(0x5ccd24,1)[0],'bounds':{'min':values(group+0x6c,3),'max':values(group+0x78,3)},'particles':particles,'floorCalls':floor_calls.copy(),'splashCalls':splash_calls.copy(),'soundCalls':sound_calls.copy(),'dead':dead})
  floor_calls.clear();splash_calls.clear();sound_calls.clear()
  if dead:break
  call(update,[group])
 return samples
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);p.add_argument('--output',type=Path,default=Path('evidence/native/weather-emulated.json'));a=p.parse_args();binary=a.exe.read_bytes()
 water={'classId':9,'name':'waterfall','min':[-100,0,-40],'max':[150,100,80],'param2':30,'param4':100,'color':14540253}
 snow={'classId':1,'name':'snow','min':[-120,-20,-130],'max':[180,250,140],'param1':4,'color':16777215}
 cases=[{'name':'waterfall-volume','record':water},{'name':'waterfall-line','record':{**water,'flags':1}},{'name':'waterfall-flags3','record':{**water,'flags':3,'param4':150}}, {'name':'snow-floor','record':snow,'floor':0},{'name':'snow-no-floor','record':snow},{'name':'snow-reversed-y','record':{**snow,'min':[-120,250,-130],'max':[180,-20,140]},'floor':-10,'seed':98456}]
 cases.extend([{'name':'rain-no-floor','record':{**snow,'classId':0}}, {'name':'rain-floor-splash','record':{**snow,'classId':0},'floor':0,'player':[0,0,0]}, {'name':'rain-global-flags1','record':{**snow,'classId':0,'flags':1}}, {'name':'rain-splash','record':{'classId':100,'min':[10,20,30],'max':[0,0,0]},'batches':17}])
 for c in cases:c['native']=run(binary,c)
 a.output.write_text(json.dumps({'fpcw':'0x007f','cosineInitializerFpcw':'0x007f','cosineInitializationScope':'475a20 initialized at PC24 matches all2048 floats in evidence/reference/native-particle-cosine-table.bin.','binarySha256':hashlib.sha256(binary).hexdigest(),'method':'Original constructors, initialization, update, cosine initialization, RNG and CRT. Allocator/render/floor calls captured at boundaries; persistent group bounds read directly from native memory.','cases':cases},indent=2)+'\n');print('Captured',len(cases),'native weather cases')
