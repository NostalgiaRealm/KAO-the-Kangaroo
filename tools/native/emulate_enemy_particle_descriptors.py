#!/usr/bin/env python3
"""Execute409560 midpoint/rotation/producer descriptor with controlled model bounds."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary);actor=0x20000000;u.mem_map(actor,0x10000);u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes());captured={}
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x43c500:ret(c['frameCount'])
  elif address==0x43c540:
   u.mem_write(word(sp+8),struct.pack('<3f',*c['bounds'][:3]));u.mem_write(word(sp+12),struct.pack('<3f',*c['bounds'][3:]));captured['queriedFrame']=word(sp+20);ret()
  elif address==0x4764e0:
   cls=word(sp+4);descriptor=word(sp+8);captured.update({'classId':cls,'center':floats(descriptor+(12 if cls==4 else 0),3),'recordDemo':word(sp+16)});ret(3)
 u.hook_add(UC_HOOK_CODE,hook);u.mem_write(actor+8,struct.pack('<3f',*c['position']));u.mem_write(actor+0x18,struct.pack('<H',c['yawIndex']));put(actor+0x30,c['motion'],c['frame']);call(0x409560,c['classId'],actor);captured['storedCenter']=floats(actor+0x1ec,3);return captured
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for cls in[4,7,8]:
  for yaw in[0,1,1024,2048,3107,4096,6144,8191]:
   for i,(bounds,pos)in enumerate([([-12,3,-41,37,72,15],[100,50,-200]),([-12.125,3.8,-41.01,37.173,72.58,15.799],[-3024.366699,77.513313,-6370.230957])]):
    bounds=list(struct.unpack('<6f',struct.pack('<6f',*bounds)));pos=list(struct.unpack('<3f',struct.pack('<3f',*pos)));c={'classId':cls,'yawIndex':yaw,'bounds':bounds,'position':pos,'frameCount':13,'motion':7,'frame':17};c['native']=run(binary,c);cases.append(c)
 Path('evidence/native/enemy-particle-descriptors-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','scope':'Original409560 and466840, exact live native sine table. Model framecount and source bounds lookup controlled; final4764e0 descriptor captured before dispatch. Only initialized descriptor coordinates compared.','cases':cases},indent=2)+'\n');print('Captured',len(cases),'enemy effect descriptor cases')
