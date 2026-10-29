#!/usr/bin/env python3
"""Bounded original state7 retry, archive/reset, and first render boundary.

Executes44aad0,443340,448490,41bc60,46d2f0,418140,460600 and4485b0.
The archive contains its real name/clock/player layout; unrelated subsystem
bodies and inventory/disk/device operations are captured hooks. The controlled
player body executes original4695f0 snapshot and the unchanged46b664 counter
increment, but does not execute movement/graph/physics. This isolates the
outer bootstrap decision and snapshot ownership, not a gameplay replay.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EBX
from emulate_particle_scheduler import machine
from emulate_checkpoint_suspension import THUNKS

def capture(binary,c):
 u,put,word,ret,call=machine(binary);rows=[]
 tick=c['restoredTick'];archive,data=0x30002000,0x30010000
 put(archive,1,0x10000,data,0,0)
 payload=b'level.01\0'.ljust(33,b'\0')+struct.pack('<I3fI3HI',tick,12.5,20,-100,7,0,12345,0,1)
 u.mem_write(data,payload);u.mem_write(0x55a888,b'level.01\0')
 for a,v in {
  0x557d38:7,0x557d3c:999,0x52365c:800,0x523660:c.get('checkpoint',1),0x52366c:archive,
  0x5581b0:0,0x5581ac:0,0x557d44:1,0x563d18:0,0x563d28:0,0x55ace8:c.get('menuEnabled',0),
  0x4daacc:c.get('playerEnabled',1),0x55b07c:1,0x4cf680:1,0x632cb4:c.get('paused',0),
  0x5581a8:0,0x5581a4:0,0x5581d8:99,0x5581dc:0,0x55a0c8:c.get('mask',1),
  0x4daad0:0,0x4daad4:100,0x63552c:0,0x628bd0:1,0x565c64:600,0x56600c:3,0x578d84:600,
  0x578d44:1,0x566c70:2,0x565d5c:40,0x565d64:40,0x578d04:100,0x569c84:20,
  0x5ccd24:12345,0x566b40:3,0x54c070:0,0x54c060:0,0x4d2d48:2,
  0x578d54:c.get('infiniteLives',0),0x628be0:17,0x55a7cc:0,0x55a7c8:0,
 }.items():put(a,v)
 #Every byte in4695f0's dedicated draw region is deliberately distinct from
 #reset live state. Include normally invisible late-death bodies and angels.
 u.mem_write(0x566028,bytes(range(0x58)))
 put(0x566028,3);u.mem_write(0x56602c,struct.pack('<3f',101,202,303))
 put(0x566040,21,11,22,12,5,8)
 u.mem_write(0x566058,bytes([c.get('bodyAlpha',0),1,1,1]))
 u.mem_write(0x55a6b4+17,bytes([1]))
 initial=bytes(u.mem_read(0x566028,0x58)).hex()

 def snapshot():
  return {'phase':word(0x566b40),'drawPhase':word(0x566028),'drawBytes':bytes(u.mem_read(0x566028,0x58)).hex(),
   'position':list(struct.unpack('<3f',u.mem_read(0x578d24,12))),
   'sourceMotion':word(0x5660a4),'sourceFrame':word(0x578d08),'targetMotion':word(0x5660ac),'targetFrame':word(0x578d0c),
   'drawPosition':list(struct.unpack('<3f',u.mem_read(0x56602c,12))),
   'drawSourceMotion':word(0x566044),'drawSourceFrame':word(0x566040),'drawTargetMotion':word(0x56604c),'drawTargetFrame':word(0x566048),
   'bodyAlpha':bytes(u.mem_read(0x566058,1))[0],'angelAlpha':bytes(u.mem_read(0x56607e,1))[0]}
 def record(name,**extra):rows.append({'call':name,'tick':word(0x557d3c),'pending':word(0x557d38),'health':word(0x4daad0),'lives':word(0x56600c),**extra})
 def relcall(start,target):return b'\xe8'+struct.pack('<i',target-start-5)
 player=0x30003000
 #Copy only the exact INC DWORD [566b40] instruction, preserving original
 #bytes. Its order after snapshot is independently executed in phase fixtures.
 increment=bytes(u.mem_read(0x46b664,6));assert increment==b'\xff\x05\x40\x6b\x56\x00'
 code=b'\x6a\x00'+relcall(player+2,0x4a5600)+b'\x83\xc4\x04\xa3'+struct.pack('<I',0x30005000)
 code+=relcall(player+len(code),0x4695f0)+increment+b'\xc3';u.mem_write(player,code)
 reset_hooks={0x499190,0x475b10,0x49e9d0,0x4a85b0,0x475bd0,0x43d1a0,0x49ffa0,
  0x4a85d0,0x4a8710,0x4a8780,0x4a87c0,0x4a8810,0x41b220,0x40e5f0,0x428c20}
 archive_hooks={0x4922e0,0x4ac1d0,0x40ef50,0x443620,0x429bf0,0x41b0f0,0x43d260,0x4a0a80,0x45c340}
 names={0x4b0880:'save-result',0x4b06b0:'carry-inventory',0x453f40:'fade-reset',0x457ad0:'mask-open',
  0x494d70:'begin-frame',0x406540:'poll-window',0x449690:'present',0x45d2a0:'audio-mode-reset',
  0x4429a0:'prog_ini',0x4a4e00:'timer-reset'}
 def hook(uc,a,size,ctx):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x44b28a:record('after-render-clock-increment',snapshot=snapshot());u.reg_write(UC_X86_REG_EIP,0x30000000)
  elif a==0x443340:record('world-reset')
  elif a==0x460600:record('player-reset',snapshot=snapshot())
  elif a==0x41bc60:record('load-checkpoint')
  elif a==0x41b7a0:ret(0)
  elif a in reset_hooks or a in archive_hooks or a in [0x42ebd0,0x45b090,0x45ada0,0x4a09f0]:ret()
  elif a in names:
   record(names[a],**({'duration':word(sp+4),'snapshot':snapshot()}if a==0x457ad0 else {}));ret()
  elif a==0x4485b0:record('dispatch',snapshot=snapshot())
  elif a==0x44890f:
   u.reg_write(UC_X86_REG_EBX,word(sp));u.reg_write(UC_X86_REG_ESP,sp+4);u.reg_write(UC_X86_REG_EIP,0x448a34)
  elif a in THUNKS:
   name=THUNKS[a];record(name,suspended=word(0x5581d8))
   if name=='0046a7b0':u.reg_write(UC_X86_REG_EIP,player)
   else:ret()
  elif a==0x44e140:record('refresh-input');u.mem_write(0x55a6b4+17,bytes([c.get('refreshedForward',0)]));ret()
  elif a==0x448d60:record('render',snapshot=snapshot(),queriedForward=word(0x30005000));ret()
 u.hook_add(UC_HOOK_CODE,hook)
 try:call(0x44aad0)
 except Exception:
  print(c,hex(u.reg_read(UC_X86_REG_EIP)),rows[-10:]);raise
 return {**c,'initialDrawBytes':initial,'native':{'calls':rows,'tick':word(0x557d3c),'pending':word(0x557d38),
  'lastLoadTick':word(0x52365c),'health':word(0x4daad0),'lives':word(0x56600c),'snapshot':snapshot()}}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[{'name':f'checkpoint-{tick}','restoredTick':tick}for tick in[0,1,2,3,4,124,125,126,127,128,9999]]
 cases += [{'name':name,'restoredTick':126,**fields}for name,fields in[
  ('body-visible',{'bodyAlpha':213}),('mask-off',{'mask':0}),('infinite-lives',{'infiniteLives':1}),
  ('application-paused',{'paused':1}),('player-disabled',{'playerEnabled':0}),('menu-enabled',{'menuEnabled':1}),
  ('no-checkpoint',{'checkpoint':0}),('zero-checkpoint-new-input',{'restoredTick':0,'refreshedForward':1}),
  ('zero-player-disabled',{'restoredTick':0,'playerEnabled':0})]]
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,'cases':[capture(binary,c)for c in cases]}
 Path('evidence/native/checkpoint-retry-dispatch-emulated.json').write_text(json.dumps(result,indent=2)+'\n')
 print(f'Captured {len(cases)} original retry/reset/render cases')
