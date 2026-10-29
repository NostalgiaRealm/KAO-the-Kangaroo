#!/usr/bin/env python3
"""Original41c930 live-beam gate/anchor update and40ef50 load handle reset."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,missing=None,existing=False):
 u,put,word,ret,call=machine(binary);actor=0x20000000;u.mem_map(actor,0x10000);events=[];records={i:bytes(104)for i in range(4)};records[200]=bytes(104)
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,4*n)))
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x408660:ret()
  elif address in[0x492000,0x491f80]:
   name=u.mem_read(word(sp+4),11).decode();index=int(name[-1])-1;ret(0xffffffff if address==0x491f80 and index==missing else index)
  elif address==0x477220:u.mem_write(word(sp+8),records[word(sp+4)]);ret(1)
  elif address==0x477190:
   ident=word(sp+4);records[ident]=bytes(u.mem_read(sp+8,104));events.append({'type':'update','handle':ident,'position':floats(sp+8,3),'max':floats(sp+32,3),'flags':word(sp+8+0x48)});ret()
  elif address==0x4764e0:
   d=word(sp+8);records[200]=bytes(u.mem_read(d,104));events.append({'type':'spawn','classId':word(sp+4),'position':floats(d,3),'flags':word(d+0x48)});ret(200)
 u.hook_add(UC_HOOK_CODE,hook);put(actor+0x250,200 if existing else -1);u.mem_write(actor+0x178,struct.pack('<3f',12.5,40,-30));call(0x41c930,actor);return {'events':events,'handle':word(actor+0x250)}
def archive(binary,mode,boss):
 u,put,word,ret,call=machine(binary);header=0x20000000;u.mem_map(header,0x1000);put(header,mode);put(0x513c30,1);a=0x513c40;put(a+0x210,boss);put(a+0x24c,111,222,333)
 def hook(uc,address,size,data):
  if address==0x418140:
   ret();u.reg_write(UC_X86_REG_ESP,u.reg_read(UC_X86_REG_ESP)+8)
 u.hook_add(UC_HOOK_CODE,hook);call(0x40ef50,header);return [word(a+off)for off in[0x24c,0x250,0x254]]
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for missing in[None,0,1,2,3]:
  for existing in[False,True]:cases.append({'missing':missing,'existing':existing,'native':run(binary,missing,existing)})
 archives=[{'mode':mode,'boss':boss,'native':archive(binary,mode,boss)}for mode in[0,1]for boss in[1,4,6]]
 Path('evidence/native/spark-producer-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'scope':'Original41c930 control flow with lookup/record/particle leaves captured and fixed source actor anchor. Original40ef50 with serialization no-op checks only handle-reset side effects.','cases':cases,'archives':archives},indent=2)+'\n');print('Captured',len(cases),'spark producer and',len(archives),'archive cases')
