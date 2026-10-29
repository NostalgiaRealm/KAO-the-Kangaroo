#!/usr/bin/env python3
"""Original46c3b0 prop selection/frame/transform at renderer call boundaries."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,c,indices):
 u,put,word,ret,call=machine(binary);input=0x30001000;backend=0x30002000;clock=0x30003000;rope=0x30004000;calls=[];hero_transform=None
 put(0x5ccda8,backend);u.mem_write(backend,b'\xc3');put(0x566a20,5);put(0x55acfc,0)
 for i,(name,model,offset)in enumerate([('random5',0,0),('random4',clock,c.get('startFrame',0)),('random3',rope,0),('random1',0,0),('random2',0,0)]):put(0x5668c8+i*12,indices[name],model,offset)
 put(input,c.get('quarter',0));u.mem_write(input+4,struct.pack('<3f',12.5,30,-45));u.mem_write(input+16,struct.pack('<3H',1024,30000,65400))
 put(input+24,c.get('sourceFrame',0),indices[c.get('source','stop')],c['frame'],indices[c['target']],c.get('progress',0),c.get('blend',0));u.mem_write(input+48,bytes([c.get('alpha',255),0,0,0]))
 def hook(uc,a,size,user):
  nonlocal hero_transform
  sp=u.reg_read(UC_X86_REG_ESP)
  if a in [backend,0x4173b0,0x4112c0]:ret()
  elif a==0x411970:
   hero_transform=bytes(u.mem_read(word(sp+8),72));ret()
  elif a==0x413dd0:ret(80 if word(sp+4)==clock else 150)
  elif a==0x4136d0:
   args=[word(sp+4+i*4)for i in range(9)];transform=bytes(u.mem_read(args[6],72))
   calls.append({'prop':'clock'if args[0]==clock else'skiprope','sourceMotion':args[1],'sourceFrame':args[2],'targetMotion':args[3],'targetFrame':args[4],'weight':struct.unpack('<f',struct.pack('<I',args[5]))[0],'sameHeroTransform':transform==hero_transform,'mirror':args[7],'renderFlags':args[8]});ret()
 u.hook_add(UC_HOOK_CODE,hook);call(0x46c3b0,input,0);return calls

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();model=json.loads(Path('public/assets/models/charact/denis.win/output.bin.json').read_text());indices={m['name']:i for i,m in enumerate(model['motions'])};cases=[]
 for target,count in [('stop',39),('random4',80),('random3',150)]:
  for frame in [0,1,count-1,count]:
   for quarter in [0,1,2,3]:cases.append({'target':target,'frame':frame,'quarter':quarter})
 cases +=[{'target':'random4','source':'stop','frame':1,'quarter':3,'blend':2,'progress':0},{'target':'stop','source':'random4','sourceFrame':70,'frame':1,'quarter':3,'blend':7,'progress':1},{'target':'random4','frame':5,'quarter':2,'startFrame':6},{'target':'random4','frame':6,'quarter':2,'startFrame':6},{'target':'random3','frame':10,'quarter':1,'alpha':0},{'target':'random3','frame':10,'quarter':1,'alpha':128}]
 for c in cases:c['native']=run(binary,c,indices)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':'Original46c3b0 complete prop selection and interpolation. Hero model/renderer call bodies intercepted; prop4136d0 arguments and byte-identical hero world transform captured.','cases':cases}
 Path('evidence/native/idle-props-emulated.json').write_text(json.dumps(result,indent=2)+'\n');print('Captured',len(cases),'original idle prop draw decisions')
