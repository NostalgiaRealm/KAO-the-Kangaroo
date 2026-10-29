#!/usr/bin/env python3
"""Original producer order at frozen contact, respawn and five melee boss handlers."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary);actor=0x20000000;u.mem_map(actor,0x10000);events=[]
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x407b50:ret(1)
  elif address==0x409560:events.append({'type':'actor-particle','classId':word(sp+4),'motion':word(actor+0x30),'frame':word(actor+0x34),'state':u.mem_read(actor+0x60,1)[0]});ret()
  elif address==0x4764e0:events.append({'type':'player-particle','classId':word(sp+4),'position':floats(word(sp+8),3)});ret(3)
  elif address==0x463690:events.append({'type':'damage','power':word(sp+8),'result':c.get('damageResult',1)});ret(c.get('damageResult',1))
  elif address==0x49e5c0:events.append({'type':'sound'});ret(42)
  elif address in[0x49e620,0x40b1d0,0x43cac0,0x43d170,0x4083b0]:ret()
  elif address==0x43c500:ret(100)
 u.hook_add(UC_HOOK_CODE,hook);u.mem_write(0x578d24,struct.pack('<3f',10,20,-30));put(0x4cf1a0,3);put(actor+0x30,13,9);put(actor+0x58,0,0);u.mem_write(actor+0x60,bytes([c['state']]));put(actor+0x118,20);put(actor+0x124,0);put(actor+0x140,3);put(actor+0x174,-1);put(actor+0x228,c['slot']);put(actor+0x258,50);put(actor+0x94,14);put(actor+0x98,15);put(actor+0xa0,17)
 call(int(c['function'],16),actor,struct.unpack('<I',struct.pack('<f',-180))[0]);return events
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for damage in[0,1]:cases.append({'name':'frozen-contact-'+str(damage),'function':'40c6a0','state':1,'slot':0,'damageResult':damage})
 cases+=[{'name':'respawn','function':'40b1f0','state':255,'slot':7},{'name':'boss-type1','function':'41c1b0','state':32,'slot':2},{'name':'boss-type6','function':'41e690','state':65,'slot':3},{'name':'boss-type4','function':'41d240','state':2,'slot':0},{'name':'boss-type3','function':'4203c0','state':40,'slot':2},{'name':'boss-type7','function':'420500','state':69,'slot':2}]
 for c in cases:c['native']=run(binary,c)
 Path('evidence/native/enemy-particle-producers-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','scope':'Original frozen-contact,respawn and five boss melee handlers. Bounds eligibility controlled true; effect/audio/damage leaves captured. Damage0/1 demonstrates unconditional particle producer. Source motion/frame recorded before actor effect leaf.','cases':cases},indent=2)+'\n');print(json.dumps(cases,indent=2))
