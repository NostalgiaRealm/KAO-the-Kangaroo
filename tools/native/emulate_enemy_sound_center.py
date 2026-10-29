#!/usr/bin/env python3
"""Bounded original43cb50 sound-origin path. No Wine/browser/audio output.
Uses original4161c0 bounds lookup and466840 yaw rotation; captures45ada0.
Unrelated camera culling is stubbed; particle/light branches disabled.
"""
import hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP
from emulate_particle_scheduler import machine
EXE=Path('/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe')
binary=EXE.read_bytes()
def run(case):
 u,put,word,ret,call=machine(binary)
 u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 floats=lambda a,v:u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 chr=0x52b2f8;model=0x528cd8;motions=0x30010000;bounds=0x30011000
 put(0x53eb78,1);u.mem_write(chr,bytes(400));u.mem_write(chr+1,b'\x01');put(chr+0x184,1)
 floats(chr+0x44,case['position']);u.mem_write(chr+0x16,struct.pack('<H',case['yawUnits']))
 put(chr+0x60,case['sourceMotion']);floats(chr+0x58,[case['sourceFrame']]);put(chr+0x64,1);floats(chr+0x5c,[1.0])
 put(model+0x38,motions);put(model+0x88,bounds)
 for i in range(2):put(motions+i*0x28+0x24,i*2)
 for i,row in enumerate(case['frameBounds']):floats(bounds+i*0x28,row+[0]*4)
 results=[]
 def hook(uc,address,size,data):
  if address==0x43d090:ret()
  if address==0x45ada0:
   sp=u.reg_read(UC_X86_REG_ESP);pointer=word(sp+8)
   results.append(list(struct.unpack('<3f',u.mem_read(pointer,12))))
   u.reg_write(UC_X86_REG_EIP,0x30000000)
 u.hook_add(UC_HOOK_CODE,hook);call(0x43cb50,0)
 assert len(results)==1,results
 return results[0]
cases=[]
for yaw in [0,8,8192,16384,32768,49152,65528]:
 for source in [0,1]:
  c={'yawUnits':yaw,'sourceMotion':source,'sourceFrame':1.75,'position':[3417.5146484375,-243,-2090.2763671875],
   'frameBounds':[[-5,-7,-9,25,27,29],[-17,-28,-39,67,128,239],[900,901,902,1000,1001,1002],[-51,-62,-73,151,262,373]]}
  c['nativePosition']=run(c);cases.append(c)
out=Path('evidence/native/enemy-sound-center-emulated.json')
out.write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':__doc__,'cases':cases},indent=2)+'\n')
print('Captured',len(cases),'original character sound centers')
