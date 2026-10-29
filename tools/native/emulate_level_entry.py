#!/usr/bin/env python3
"""State1 main-level/state12 bonus entry and first-render control-flow evidence.

Executes44aad0,44a7f0,443340,448490,460600,41b9a0,46d2f0,
418140,46d8b0 and4485b0. Heavy451a30 asset loading is replaced by its
real world-reset call; rendering/device/inventory/other world bodies are
captured hooks. A controlled prog_ini marker demonstrates archive ordering.
Player callback executes4695f0 and the unchanged46b664 increment only;
movement/graph/actual authored camera/particle kernels are outside the claim.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EBX
from emulate_particle_scheduler import machine
from emulate_checkpoint_suspension import THUNKS

def capture(binary,c):
 u,put,word,ret,call=machine(binary);rows=[]
 archive,data,name=0x30002000,0x30010000,0x30002100
 put(archive,0,0x10000,data,0,0);u.mem_write(name,b'level.01\0');u.mem_write(0x55a888,b'level.01\0');u.mem_write(0x557d08,b'bonus.01\0')
 for a,v in {
  0x557d38:0 if c.get('outerOnly') else c.get('state',1),0x557d3c:0 if c.get('outerOnly') else 999,
  0x557760:name,0x55819c:0,0x52365c:0xfffe17b8,0x523660:0,0x52366c:archive,
  0x5581b0:0,0x5581ac:0,0x557d44:1,0x563d18:0,0x563d28:0,0x55ace8:0,
  0x4daacc:c.get('playerEnabled',1),0x55b07c:1,0x4cf680:c.get('cameraEnabled',1),0x632cb4:c.get('paused',0),
  0x5581a8:0,0x5581a4:0,0x5581d8:99,0x5581dc:0,0x55a0c8:c.get('mask',1),
  0x4daad0:c.get('health',100),0x4daad4:100,0x63552c:0,0x628bd0:1,0x565c64:0,0x56600c:3,0x578d84:0,
  0x578d44:1,0x566c70:2,0x565d5c:40,0x565d64:40,0x578d04:100,0x569c84:20,
  0x5ccd24:12345,0x566b40:0,0x566028:3,0x54c070:0,0x54c060:0,0x4d2d48:2,
  0x628be0:17,0x55a7cc:0,0x55a7c8:0,0x566b74:2,
 }.items():put(a,v)
 u.mem_write(0x578d24,struct.pack('<3f',12.5,20,-100));u.mem_write(0x55a6b4+17,b'\0')
 put(0x64a808,0x30003200);u.mem_write(0x30003200,b'\xc3')
 def relcall(start,target):return b'\xe8'+struct.pack('<i',target-start-5)
 loader,player,script=0x30003000,0x30003100,0x30003300
 u.mem_write(loader,relcall(loader,0x443340)+b'\xc3')
 code=b'\x6a\x00'+relcall(player+2,0x4a5600)+b'\x83\xc4\x04\xa3'+struct.pack('<I',0x30005000)
 code+=relcall(player+len(code),0x4695f0)+bytes(u.mem_read(0x46b664,6))+b'\xc3';u.mem_write(player,code)
 if c.get('request'):
  u.mem_write(0x30003400,b'bonus.01\0' if c['request']=='bonus' else b'level.02\0')
  code=b'\x68'+struct.pack('<I',0x30003400)
  code+=relcall(script+len(code),0x44cf00 if c['request']=='bonus' else 0x44cd20)+b'\x83\xc4\x04\xc3';u.mem_write(script,code)
 def record(label,**extra):rows.append({'call':label,'tick':word(0x557d3c),'pending':word(0x557d38),'paused':word(0x632cb4),
  'phase':word(0x566b40),'drawPhase':word(0x566028),'cooldown':word(0x566bb0),'checkpointAvailable':word(0x523660),'marker':word(0x30005004),'health':word(0x4daad0),**extra})
 reset_hooks={0x499190,0x475b10,0x49e9d0,0x4a85b0,0x475bd0,0x43d1a0,0x49ffa0,
  0x4a85d0,0x4a8710,0x4a8780,0x4a87c0,0x4a8810,0x41b220,0x40e5f0,0x428c20}
 archive_hooks={0x4922e0,0x4ac1d0,0x40ef50,0x443620,0x429bf0,0x41b0f0,0x43d260,0x4a0a80,0x45c340}
 leaves={0x406fb0:'audio-stop',0x451940:'release-old-world',0x45a1c0:'menu-reset',0x49e3e0:'audio-before-load',0x49fdb0:'audio-clear',
  0x49e3b0:'audio-after-load',0x49bcb0:'finish-load',0x45d2a0:'audio-mode-reset',0x4a4e00:'timer-reset',0x4a4dc0:'timer-resume',
  0x4b0ad0:'level-entry-result',0x4b0b60:'record-level-entry',0x4b06b0:'carry-inventory',0x453db0:'fade-color',0x453f40:'fade-reset',
  0x457ad0:'mask-open',0x457b10:'mask-close',0x46d750:'player-leave',0x494d70:'begin-frame',0x406540:'poll-window',0x449690:'present',
  0x4b0880:'save-parent-progress',0x41b4c0:'capture-parent-archive'}
 def hook(uc,a,size,ctx):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x44b28a:record('after-render-clock-increment');u.reg_write(UC_X86_REG_EIP,0x30000000)
  elif a==0x30003200:ret(100000)
  elif a==0x44a7f0:record('load-level')
  elif a==0x451a30:record('loader-world-reset');u.reg_write(UC_X86_REG_EIP,loader)
  elif a==0x443340:record('world-reset')
  elif a==0x460600:record('player-reset')
  elif a==0x4429a0:record('prog_ini');put(0x30005004,77);ret()
  elif a==0x41b9a0:record('initial-archive',argument=word(sp+4))
  elif a==0x46d8b0:record('set-entry-cooldown')
  elif a in archive_hooks:record(f'archive-{a:08x}');ret()
  elif a in reset_hooks or a in[0x42ebd0,0x45b090,0x45ada0,0x4a09f0,0x4182d0,0x42ec60]:ret()
  elif a==0x4a4c90:ret(0)
  elif a in leaves:
   record(leaves[a],**({'duration':word(sp+4)}if a in[0x457ad0,0x457b10] else{}))
   if a==0x41b4c0:put(0x523664,0x30006000)
   ret()
  elif a==0x4485b0:record('dispatch')
  elif a==0x44890f:
   u.reg_write(UC_X86_REG_EBX,word(sp));u.reg_write(UC_X86_REG_ESP,sp+4);u.reg_write(UC_X86_REG_EIP,0x448a34)
  elif a in THUNKS:
   label=THUNKS[a];record(label,suspended=word(0x5581d8))
   if label=='0046a7b0':u.reg_write(UC_X86_REG_EIP,player)
   elif label=='00443080' and c.get('request'):u.reg_write(UC_X86_REG_EIP,script)
   else:ret()
  elif a==0x44e140:
   record('refresh-input');u.mem_write(0x55a6b4+17,bytes([c.get('forward',0)]))
   if c.get('pauseAtInputRefresh'):put(0x632cb4,1)
   ret()
  elif a==0x448d60:record('render',queriedForward=word(0x30005000));ret()
 u.hook_add(UC_HOOK_CODE,hook)
 try:call(0x44aad0)
 except Exception:print(c,hex(u.reg_read(UC_X86_REG_EIP)),rows[-8:]);raise
 return{**c,'native':{'calls':rows,'tick':word(0x557d3c),'phase':word(0x566b40),'drawPhase':word(0x566028),
  'cooldown':word(0x566bb0),'checkpointAvailable':word(0x523660),'checkpoints':word(0x566b74),
  'archiveTick':word(data+33)if not c.get('outerOnly')else None,'archiveBytes':word(archive+12),'paused':word(0x632cb4),
  'pending':word(0x557d38),'health':word(0x4daad0),'transitionDelay':word(0x5581ac),'bonusDelay':word(0x5581b0),
  'graphicVisible':bool(u.mem_read(0x523641,1)[0]),'parentArchive':bool(word(0x523664))}}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[{'name':name,**settings}for name,settings in[
  ('ordinary',{}),('initially-paused',{'paused':4}),('input-forward',{'forward':1}),('mask-disabled',{'mask':0}),
  ('player-disabled',{'playerEnabled':0}),('camera-disabled',{'cameraEnabled':0}),('pause-during-input-refresh',{'pauseAtInputRefresh':True}),
  ('outer-t0',{'outerOnly':True}),('outer-t0-paused',{'outerOnly':True,'paused':1}),
  ('bootstrap-vBonus',{'request':'bonus'}),('bootstrap-vNext',{'request':'next'}),
  ('bonus-entry',{'state':12,'health':73}),('bonus-entry-vBonus',{'state':12,'health':73,'request':'bonus'}),
  ('bonus-entry-vNext',{'state':12,'health':73,'request':'next'})]]
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,'cases':[capture(binary,c)for c in cases]}
 Path('evidence/native/level-entry-dispatch-emulated.json').write_text(json.dumps(result,indent=2)+'\n');print(f'Captured {len(cases)} original entry/bootstrap traces')
