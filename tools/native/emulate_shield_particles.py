#!/usr/bin/env python3
"""Original class26 constructors, mesh initializer, charge updater and light."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine
def run(binary,entry):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x20000);cursor=0x20001000
 def alloc(n):
  nonlocal cursor
  a=cursor;cursor+=(n+15)&~15;return a
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,a,n,d):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x49a380:ret(alloc(word(sp+4)))
  elif a==0x4969b0:put(0x5b4bfc+0x50,0,1,alloc(0x70));ret(1)
 for a in[0x49a380,0x4969b0]:u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
 descriptor=0x20000000;u.mem_write(descriptor+12,struct.pack('<3f',1,2,3));put(0x5ccd24,197);slot=call(entry,26,descriptor,0,0);g=0x58d5a8+slot*224;mesh=word(word(g+20)+84);light=0x63d4b0+word(g+152)*160
 rows=[]
 def sample(charge):return{'charge':charge,'age':word(g+136),'capacity':word(g+4),'count':word(g),'interval':word(g+144),'position':floats(mesh+4,3),'angles':list(struct.unpack('<3H',u.mem_read(mesh+16,6))),'rgba':word(mesh+24),'scale':floats(mesh+32,1)[0],'meshFlags':list(u.mem_read(mesh+108,2)),'light':{'position':floats(light+4,3),'color':list(reversed(floats(light+16,3))),'radius':floats(light+40,1)[0]},'randomState':word(0x5ccd24),'phase':[word(g+196),word(g+200),word(g+204)]}
 initial=sample(None)
 for charge in list(range(0,1501,17))+[0,1,160,161,319,320,719,720,1079,1080,1439,1440,2700,4294967295]:
  put(g+80,charge);u.mem_write(g+28,struct.pack('<3f',12.5,-100.125,33.75));call(0x484c10,g);rows.append(sample(charge))
 return{'entry':hex(entry),'initial':initial,'samples':rows}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();b=a.exe.read_bytes();cases=[run(b,x) for x in[0x4764e0,0x477a10]]
 Path('evidence/native/shield-particles-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(b).hexdigest(),'fpuControlWord':'007f','scope':'Original4764e0/477a10 class26 constructors,484b80 initializer,496610 mesh initialization,484c10 updater and dynamic light functions. Only heap and renderer-pool allocation captured. Charge/descriptor position supplied explicitly; initial renderer pool/light storage controlled zero.','cases':cases},indent=2)+'\n');print('Captured',sum(len(c['samples']) for c in cases),'native shield samples')
