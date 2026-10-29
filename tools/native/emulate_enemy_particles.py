#!/usr/bin/env python3
"""Original creators and simulation for enemy particle classes4/8."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,case):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x400000);cursor=0x20000000;light=None;removed=False
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,address,size,data):
  nonlocal light,removed
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:ret(allocate(word(sp+4)))
  elif address==0x496250:
   a=allocate(64);u.mem_write(a+0x3f,b'\x01');ret(a)
  elif address==0x4969b0:ret(1)
  elif address==0x496c30:ret()
  elif address==0x4790a0:removed=True;ret()
 u.hook_add(UC_HOOK_CODE,hook);r=case['record'];descriptor=allocate(104);d=bytearray(104);struct.pack_into('<9f',d,0,*r['position'],*r['min'],*r['max']);u.mem_write(descriptor,bytes(d));put(0x5ccd24,case['seed']);put(0x58cc04,77);put(0x58cc10,78)
 slot=call(int(case.get('constructor','4764e0'),16),r['classId'],descriptor,0,0);g=0x58d5a8+slot*0xe0;rows=[]
 if case.get('correctedLifetime'):put(g+0x84,100)
 for step in range(102):
  ps=[]
  if not removed:
   for j in range(word(g)):
    p=word(g+0x14)+j*0x60;b=word(p+0x54)
    ps.append({'position':floats(p,3),'velocity':floats(p+12,3),'acceleration':floats(p+24,3),'age':word(p+0x48),'lifetime':word(p+0x4c),'growth':floats(p+0x3c,1)[0],'color':word(p+0x44),'size':floats(b+0x1c,1)[0],'rgba':word(b+0x34),'rotation':list(struct.unpack('<3H',u.mem_read(b+0x38,6))),'drawPosition':floats(b+12,3),'drawFlags':u.mem_read(b+0x3f,1)[0]})
  if r['classId']==4:
   base=0x63d4b0+word(g+0x98)*0xa0;light={'position':floats(base+4,3),'color':list(reversed(floats(base+0x10,3))),'radius':floats(base+0x28,1)[0]}
  rows.append({'step':step,'removed':removed,'age':word(g+0x88),'counter':word(g+0x94),'capacity':word(g+4),'lifetime':word(g+0x84),'spawnInterval':word(g+0x90),'particles':ps,'randomState':word(0x5ccd24),'light':json.loads(json.dumps(light))})
  if removed:break
  call(0x47b1c0 if r['classId']==4 else 0x47c9c0,g)
 return rows
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 #The final seed yields uniform==1 at the color branch; that rare rounding
 #path selects the source three-channel random-color fallback.
 inv=pow(0x343fd,-1,1<<32)
 for cls in[4,8]:
  seed=0xffffffff
  for _ in range(2 if cls==4 else 5):seed=((seed-0x269ec3)*inv)&0xffffffff
  for i,s in enumerate([1,197,0xfedcba98,seed]):
   r={'classId':cls,'position':[12.5,24,-37.25],'min':[-300,100.125,400.25],'max':[100,200,300]};c={'name':f'enemy{cls}-{i}','seed':s,'record':r};c['native']=run(binary,c);cases.append(c)
   if cls==4:
    corrected={**c,'name':c['name']+'-corrected','correctedLifetime':True};corrected['native']=run(binary,corrected);cases.append(corrected)
 for corrected in[False,True]:
  c={'name':'enemy4-477a10'+('-corrected' if corrected else ''),'seed':197,'record':{'classId':4,'position':[12.5,24,-37.25],'min':[-300,100.125,400.25],'max':[100,200,300]},'constructor':'477a10','correctedLifetime':corrected};c['native']=run(binary,c);cases.append(c)
 Path('evidence/native/enemy-particles-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','scope':'Original4764e0 and477a10 creators and4/8 initializers/update/RNG. Only renderer allocation and final destructor hook controlled; original dynamic light setters run. CorrectedLifetime cases inject100 atgroup+84 after allocation to evaluate documented constructor-order correction; unmodified cases retain0. Demo recording disabled. Rare roundeduniform1 color fallback included.','cases':cases},separators=(',',':'))+'\n');print('Captured',len(cases),'enemy particle cases')
