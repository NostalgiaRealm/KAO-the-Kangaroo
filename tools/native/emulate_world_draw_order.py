#!/usr/bin/env python3
"""Original world-pass dispatch, map block state and strip diffuse evidence.
GPU calls, model bodies and camera projection are captured boundaries. This
does not rasterize the game, and does not alter source executable/asset files.
"""
import argparse,hashlib,json,re,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine
ROOT=Path(__file__).resolve().parents[2]
def setup(binary):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x10000);events=[]
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x30001000:events.append(['state',word(sp+4),word(sp+8)]);ret()
 u.hook_add(UC_HOOK_CODE,hook);put(0x5ccda8,0x30001000)
 return u,put,word,ret,call,events
def top(binary):
 u,put,word,ret,call,events=setup(binary)
 source=(ROOT/'evidence/native/pseudocode/00448d60.c').read_text();targets={int(a,16)for a in re.findall(r'(?:thunk_)?FUN_([0-9a-f]{8})\(',source)}-{0x448d60}
 put(0x6473cc,0);put(0x55acf8,0);put(0x632cb4,0);put(0x55b07c,0);put(0x55a0c8,0);put(0x557d40,0);put(0x6473b8,0);put(0x5ccd90,0x30001020);put(0x5ccd94,0x30001040)
 functions={0x4aa3b0:'world',0x41a680:'pickups',0x418a20:'authored-billboards',0x43c040:'characters',0x46bfc0:'hero',0x4a46c0:'empty-Windows-hook',0x45d030:'cutscene-objects',0x4a0470:'sea',0x496e50:'particles',0x46cf70:'hero-shadow',0x43c400:'character-shadows',0x444630:'empty-flares'}
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a in targets:
   if a in functions:events.append(['draw',functions[a],word(sp+4)if a in[0x4aa3b0,0x41a680,0x418a20,0x43c040,0x46bfc0,0x4a46c0,0x45d030]else None])
   ret(0)
  elif a in[0x30001020,0x30001040]:events.append(['frame','begin'if a==0x30001020 else'end']);ret()
 u.hook_add(UC_HOOK_CODE,hook);call(0x448d60);return events
def map_states(binary):
 rows=[]
 for flags in range(8):
  for owner_alpha in[0,128,255]:
   for strip_alpha in[0,1,64,128,254,255]:
    u,put,word,ret,call,events=setup(binary);stream,colors,projected,textures=0x20000000,0x20001000,0x20002000,0x20003000
    put(0x635728,textures);put(textures+0x10,123);put(textures+0x14,-1)
    u.mem_write(stream,struct.pack('<HHBB9H',0,8|flags,3,strip_alpha,0,0,0,1,255,0,2,255,255))
    put(colors,0xff123456,0xff789abc,0xffdef012)
    for i in range(3):u.mem_write(projected+i*32,struct.pack('<6f2I',0,0,100,.01,i,0,0,0))
    def hook(uc,a,size,data):
     if a==0x43a3f0:
      sp=u.reg_read(UC_X86_REG_ESP);p,n=word(sp+4),word(sp+8);events.append(['vertices',[word(p+i*32+24)for i in range(n)]]);ret()
    u.hook_add(UC_HOOK_CODE,hook);call(0x470a50,stream,1,colors,projected,owner_alpha)
    rows.append({'flags':flags,'ownerAlpha':owner_alpha,'stripAlpha':strip_alpha,'events':events})
 return rows
def map_passes(binary):
 rows=[]
 for alpha in[0,1,128,254,255]:
  for phase in[0,1]:
   u,put,word,ret,call,events=setup(binary);owner=0x20000000;put(owner+0x1c8,0x20001000,100,2);put(owner+0x1dc,3)
   def hook(uc,a,size,data):
    if a==0x470a50:
     sp=u.reg_read(UC_X86_REG_ESP);events.append(['blocks',word(sp+4)-0x20001000,word(sp+8),word(sp+20)]);ret()
   u.hook_add(UC_HOOK_CODE,hook);call(0x46d8f0,owner,0,alpha,phase,0,0);rows.append({'ownerAlpha':alpha,'pass':phase,'events':events})
 return rows
def proxy_passes(binary):
 rows=[]
 source=(ROOT/'evidence/native/pseudocode/004aa480.c').read_text();targets={int(a,16)for a in re.findall(r'(?:thunk_)?FUN_([0-9a-f]{8})\(',source)}-{0x4aa480}
 for alpha in[0,128,255]:
  for phase in[0,1]:
   for has_alpha in[0,1]:
    for variant in['ordinary','deformed','activated']:
     for reflection in[0,1]:
      u,put,word,ret,call,events=setup(binary);owner,model=0x20000000,0x20002000
      put(owner+0x20,0x30001060);put(owner+0x108,alpha);put(owner+0x18c,model);put(model+0xac,has_alpha)
      put(owner+0x6c,100 if variant=='activated' else -1);put(owner+0x34,16 if variant=='deformed' else 0);put(owner+0x90,reflection)
      def hook(uc,a,size,data):
       if a in targets:
        sp=u.reg_read(UC_X86_REG_ESP)
        if a==0x46d8f0:events.append(['map',*[word(sp+4+i*4) for i in range(1,6)]])
        if a==0x413f60:events.append(['reflection',word(sp+8),word(sp+12)&255,word(sp+16)])
        ret()
       elif a==0x30001060:ret()
      u.hook_add(UC_HOOK_CODE,hook);call(0x4aa480,owner,phase)
      rows.append({'ownerAlpha':alpha,'pass':phase,'hasAlpha':bool(has_alpha),'variant':variant,'reflection':bool(reflection),'events':events})
 return rows
def world_arrays(binary):
 u,put,word,ret,call,events=setup(binary);put(0x635750,3);put(0x635754,0x20000000)
 for i in[0,2]:put(0x20000000+i*0x200+0x5c,1)
 names={0x4a9820:'static',0x4a9390:'moving',0x4a9a80:'pushable'}
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a in names:events.append(['family',names[a],word(sp+4)]);ret()
  elif a==0x4aa480:events.append(['proxy',(word(sp+4)-0x20000000)//0x200,word(sp+8)]);ret()
 u.hook_add(UC_HOOK_CODE,hook);call(0x4aa3b0,0);call(0x4aa3b0,1);return events
def characters(binary):
 rows=[];source=(ROOT/'evidence/native/pseudocode/0043c040.c').read_text();targets={int(a,16)for a in re.findall(r'(?:thunk_)?FUN_([0-9a-f]{8})\(',source)}-{0x43c040}
 for alpha in[0,1,128,254,255]:
  for has_alpha in[0,1]:
   for reflection in[0,1]:
    u,put,word,ret,call,events=setup(binary);actor,model,face=0x52b2f8,0x20000000,0x20001000
    put(0x53eb78,1);u.mem_write(actor,b'\x00\x01');u.mem_write(actor+0x7f,bytes([alpha]));put(actor+0x188,0x3f800000);put(actor+8,model);put(model+0xac,has_alpha);put(actor+0x168,face);put(face+0x18,0x2000)
    def hook(uc,a,size,data):
     if a in targets:
      sp=u.reg_read(UC_X86_REG_ESP)
      if a==0x413a60:events.append(['primary',word(sp+32),word(sp+36)]);ret(1)
      elif a==0x413f60:events.append(['cached',word(sp+8),word(sp+12)&255,word(sp+16)]);ret()
      elif a==0x444d60:ret(reflection)
      else:ret()
    u.hook_add(UC_HOOK_CODE,hook)
    for phase in[0,1]:
     start=len(events);call(0x43c040,phase);rows.append({'ownerAlpha':alpha,'hasAlpha':bool(has_alpha),'reflection':bool(reflection),'pass':phase,'events':events[start:]})
 return rows
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();data=a.exe.read_bytes();report={'binarySha256':hashlib.sha256(data).hexdigest(),'fpcw':'007f','scope':__doc__,'top':top(data),'worldArrays':world_arrays(data),'mapStates':map_states(data),'mapPasses':map_passes(data),'proxyPasses':proxy_passes(data),'characters':characters(data)}
 (ROOT/'evidence/native/world-draw-order-emulated.json').write_text(json.dumps(report,indent=2)+'\n');print('Captured native world traversal,',len(report['mapStates']),'map states and',len(report['mapPasses']),'map pass cases')
