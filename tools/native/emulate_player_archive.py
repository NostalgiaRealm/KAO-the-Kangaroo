#!/usr/bin/env python3
"""Original player archive46d2f0, reset60600 and bonus inventory restore4b06b0."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,restore_gloves):
 u,put,word,ret,call=machine(binary);archive,data=0x30001000,0x30010000;trace=[]
 def hook(uc,a,size,user):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x418140:trace.append({'type':'archive','address':f'{word(sp+4):08x}','size':word(sp+8)})
  elif a in [0x42ebd0,0x45b090]:ret()
  elif a==0x60600:raise RuntimeError('bad address')
  elif a==0x460600:trace.append({'type':'player-reset'})
  elif a==0x4991b0:trace.append({'type':'random-draw','state':word(0x5ccd24)})
 u.hook_add(UC_HOOK_CODE,hook)
 original={'position':[12.5,-3.25,600.0],'angles':[1234,32000,65400],'gloves':7,'cameraInvertY':1,'attackExplodeRange':64}
 u.mem_write(0x578d8c,struct.pack('<f',64))
 u.mem_write(0x578d24,struct.pack('<3f',*original['position']));u.mem_write(0x578d1c,struct.pack('<3H',*original['angles']));put(0x566080,7);put(0x578d64,1);put(archive,2,0x10000,data,0,0)
 call(0x46d2f0,archive,restore_gloves);saved=bytes(u.mem_read(data,word(archive+16)));trace=[]
 for address,value in [(0x55b07c,1),(0x578d44,1),(0x557d44,1),(0x566c70,0),(0x565d5c,10),(0x578d04,100),(0x569c84,20),(0x4daad4,120),(0x4daad0,7),(0x566080,99),(0x4daae4,13),(0x5660b0,19),(0x578d64,0),(0x5ccd24,12345),(0x4daad8,27),(0x56600c,4),(0x566b74,3)]:put(address,value)
 u.mem_write(0x578d8c,struct.pack('<f',128))
 u.mem_write(0x578d24,struct.pack('<3f',999,888,777));u.mem_write(0x578d1c,struct.pack('<3H',1,2,3));put(archive,1,0x10000,data,0,0)
 call(0x46d2f0,archive,restore_gloves)
 def state():
  return {'position':list(struct.unpack('<3f',u.mem_read(0x578d24,12))),'angles':list(struct.unpack('<3H',u.mem_read(0x578d1c,6))),'attackExplodeRange':struct.unpack('<f',u.mem_read(0x578d8c,4))[0],
   **{name:word(address)for name,address in [('health',0x4daad0),('gloves',0x566080),('coins',0x4daad8),('lives',0x56600c),('checkpoints',0x566b74),('cameraInvertY',0x578d64),('movementHandle',0x4daae4),('lavaHandle',0x5660b0),('randomState',0x5ccd24),('idleDelay',0x5668b4)]}}
 after_reset=state();carry={'coins':61,'lives':5,'gloves':11,'checkpoints':2}
 for address,value in [(0x647404,61),(0x6473fc,5),(0x647400,11),(0x647408,2)]:put(address,value)
 call(0x4b06b0,0,0,0,0)
 return {'restoreGloves':restore_gloves,'saved':original,'archiveBytes':len(saved),'archiveHex':saved.hex(),'loadTrace':trace,'afterReset':after_reset,'carry':carry,'afterCarry':state()}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[run(binary,v)for v in [0,1]]
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':'Original46d2f0/418140 save/load, complete460600 reset and4991b0 RNG, followed by4b06b0 inventory restore with item-bitfield branch disabled. Only debug logger42ebd0 and reset helper45b090 intercepted.','cases':cases}
 Path('evidence/native/player-archive-emulated.json').write_text(json.dumps(result,indent=2)+'\n');print('Captured2 original player archive/reset/inventory roundtrips')
