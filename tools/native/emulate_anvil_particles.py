#!/usr/bin/env python3
"""Original28 with controlled valid/zeroed otherwise-uninitialized descriptor fields."""
import argparse,hashlib,json,struct,math
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary);cursor=0x20000000;u.mem_map(cursor,0x400000);removed=False
 def allocate(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,4*n)))
 def hook(uc,address,size,data):
  nonlocal removed
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a380:ret(allocate(word(sp+4)))
  elif address==0x496250:
   a=allocate(64);u.mem_write(a+0x3f,b'\x01');ret(a)
  elif address==0x4969b0:ret(1)
  elif address==0x496c30:ret()
  elif address==0x4790a0:removed=True;ret()
 u.hook_add(UC_HOOK_CODE,hook);d=allocate(104);r=c['record'];u.mem_write(d,struct.pack('<3f',*r['position']));put(d+0x34,0,r['param2'],r['param3'],r['param4']);put(0x5ccd24,197);slot=call(int(c['constructor'],16),28,d,0,0);g=0x58d5a8+slot*0xe0;samples=[]
 for step in range(20):
  ps=[]
  if not removed:
   for i in range(word(g)):
    a=word(g+0x14)+i*0x60;b=word(a+0x54);ps.append({'position':floats(a,3),'age':word(a+0x48),'lifetime':word(a+0x4c),'growth':floats(a+0x3c,1)[0],'color':word(a+0x44),'size':floats(b+0x1c,1)[0],'rgba':word(b+0x34),'rotation':list(struct.unpack('<3H',u.mem_read(b+0x38,6))),'drawPosition':floats(b+12,3),'drawFlags':u.mem_read(b+0x3f,1)[0]})
  samples.append({'step':step,'removed':removed,'age':word(g+0x88),'capacity':word(g+4),'lifetime':word(g+0x84),'parameters':[word(g+0x50+i*4)for i in range(4)],'randomState':word(0x5ccd24),'particles':ps})
  if removed:break
  call(0x485540,g)
 return samples

def sanitize(x):
 if isinstance(x,float)and not math.isfinite(x):return 'NaN'if math.isnan(x)else'Infinity'if x>0 else'-Infinity'
 if isinstance(x,list):return[sanitize(v)for v in x]
 if isinstance(x,dict):return{k:sanitize(v)for k,v in x.items()}
 return x
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for creator in['4764e0','477a10']:
  for params in[[0,0,0],[3,16,90]]:
   c={'constructor':creator,'record':{'classId':28,'position':[12.5,41,-33.75],'param2':params[0],'param3':params[1],'param4':params[2]}};c['native']=run(binary,c);cases.append(c)
 Path('evidence/native/anvil-particles-emulated.json').write_text(json.dumps(sanitize({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','scope':'Both original28 constructors,485400/485540 and unchanged RNG. Renderer allocation/destructor hooked. Undefined caller descriptor fields controlled as zero or specified valid integers; nonfinite values encoded as strings. These controls do not establish original stack garbage contents.','cases':cases}),separators=(',',':'))+'\n');print('Captured',len(cases),'anvil28 cases')
