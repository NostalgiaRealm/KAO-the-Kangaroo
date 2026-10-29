#!/usr/bin/env python3
"""PD097: original camera-relative input adapter 0046ba60 (CameraRelativeControll).

Executes the unchanged function from kao.exe under FPCW 007f with controlled
globals: the sampled direction bits, joystick axes 55a7c8/55a7cc, InvertY
578d64, camera yaw 57d776, hero yaw 578d1e, target animation 5660ac against
PushAni/EdgeHangAni (566244/5661d4), forward/backward/turn scalars
565fdc/566b48/565d48 and the Look action through 004a5600's own table lookup.
Records the returned bits, hero yaw, magnitude 578e0c, strong-sideways flag
578d60 and the FORW/BACK/TRNL/TRNR latches. Also records repeated per-tick
calls (yaw steering) and the camera-relative branch of 00465740.
"""
import argparse,hashlib,json,random,struct
from pathlib import Path
from emulate_particle_scheduler import machine

PUSH,HANG,OTHER=7,9,3
def fixture(binary):
 u,put,word,ret,call=machine(binary)
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def f32(a):return struct.unpack('<f',u.mem_read(a,4))[0]
 def u16(a):return struct.unpack('<H',u.mem_read(a,2))[0]
 def w16(a,v):u.mem_write(a,struct.pack('<H',v&0xffff))
 put(0x628be0+6*4,0x50)  # action 6 (Look) reads key byte 55a6b4+0x50
 put(0x566244,PUSH);put(0x5661d4,HANG)
 def run(c):
  put(0x5669e4,c.get('enabled',1));put(0x55a7c8,c.get('x',0));put(0x55a7cc,c.get('y',0))
  put(0x578d64,c.get('invertY',0));w16(0x57d776,c.get('cameraYaw',0));w16(0x578d1e,c.get('yaw',0))
  put(0x5660ac,c.get('animation',OTHER));u.mem_write(0x55a6b4+0x50,bytes([1 if c.get('look') else 0]))
  floats(0x565fdc,c.get('forwardSpeed',.0023));floats(0x566b48,c.get('backwardSpeed',0));floats(0x565d48,c.get('turnSpeed',0))
  for a in (0x566bb4,0x565c70,0x566b54,0x566b4c):put(a,0x55)  # sentinel: unchanged latches stay 0x55
  floats(0x578e0c,-7.0);put(0x578d60,0x55)
  rows=[]
  for _ in range(c.get('ticks',1)):
   bits=call(0x46ba60,c['bits'])
   rows.append({'bits':bits,'yaw':u16(0x578d1e),'magnitude':f32(0x578e0c),'strongSideways':word(0x578d60),
                'latches':{'FORW':word(0x566bb4),'BACK':word(0x565c70),'TRNL':word(0x566b54),'TRNR':word(0x566b4c)}})
  if c.get('displacement'):
   call(0x465740,rows[-1]['bits']&0xff)
   rows[-1]['displacement']={'turn':word(0x5669f0),'forward':f32(0x5661a4),'strafe':f32(0x5661b4)}
  return rows
 return run

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();run=fixture(binary)
 rng=random.Random(97);cases=[]
 dirs={'none':1,'FORW':2,'BACK':4,'TRNR':0x20,'TRNL':0x40,'FORW+TRNR':0x22,'FORW+TRNL':0x42,'BACK+TRNR':0x24,'BACK+TRNL':0x44,
       'FORW+STRR':0x0a,'JUMP':0x800,'FORW+JUMP':0x802,'STOP+FORW':0x3}
 for name,bits in dirs.items():
  for cam in [0,1,0x2000,0x4000,0x8000,0xc000,0xfffe,0x1234]:
   for yaw in [0,0x8000,0x3fff,0xe001]:
    cases.append({'name':f'keys-{name}-cam{cam}-yaw{yaw}','bits':bits,'cameraYaw':cam,'yaw':yaw,'forwardSpeed':.0023})
 for x,y in [(0,0),(1,0),(-1,0),(0,1),(0,-1),(2,-3),(31,0),(0,31),(0,32),(5,-30),(333,0),(334,0),(-334,0),(1000,0),(0,-1000),(707,-707),(-1000,1000),(12,-999),(500,-866)]:
  for invert in [0,1]:
   cases.append({'name':f'stick-{x}-{y}-inv{invert}','bits':2,'x':x,'y':y,'invertY':invert,'cameraYaw':0x2abc,'yaw':0x1111,'forwardSpeed':.0023})
 for anim in [PUSH,HANG]:
  for cam in range(0,0x10000,0x0800):
   for bits in [2,4,0x20,0x40,0x22]:
    cases.append({'name':f'stand{anim}-cam{cam}-bits{bits}','bits':bits,'animation':anim,'cameraYaw':cam,'yaw':0x4000})
 for speeds in [(0,0,0),(0,0,1),(0,.001,0),(.0023,0,0)]:
  for bits in [2,0x20]:
   cases.append({'name':f'speeds-{speeds}-bits{bits}','bits':bits,'forwardSpeed':speeds[0],'backwardSpeed':speeds[1],'turnSpeed':speeds[2],'cameraYaw':0x700,'yaw':0x9000})
 for bits in [2,0x20]:
  cases.append({'name':f'look-bits{bits}','bits':bits,'look':1,'cameraYaw':0x700,'yaw':0x9000})
  cases.append({'name':f'disabled-bits{bits}','bits':bits,'enabled':0,'cameraYaw':0x700,'yaw':0x9000})
 for i in range(400):
  x=rng.choice([0,0,rng.randint(-1000,1000)]);y=rng.choice([0,0,rng.randint(-1000,1000)])
  cases.append({'name':f'random-{i}','bits':rng.choice([1,2,4,0x20,0x40,0x22,0x44,0x0a,0x10]),'x':x,'y':y,'invertY':rng.randint(0,1),
                'cameraYaw':rng.randint(0,65535),'yaw':rng.randint(0,65535),'animation':rng.choice([OTHER,OTHER,OTHER,PUSH,HANG]),
                'forwardSpeed':rng.choice([.0023,0,.5]),'backwardSpeed':rng.choice([0,.001]),'turnSpeed':rng.choice([0,1,-1])})
 for i in range(24):
  cases.append({'name':f'steer-{i}','bits':rng.choice([2,4,0x20,0x40,0x22]),'x':rng.choice([0,rng.randint(-1000,1000)]),'y':rng.choice([0,rng.randint(-1000,1000)]),
                'cameraYaw':rng.randint(0,65535),'yaw':rng.randint(0,65535),'ticks':40})
 for bits in [2,0x20,4]:
  cases.append({'name':f'displacement-bits{bits}','bits':bits,'cameraYaw':0x700,'yaw':0x9000,'forwardSpeed':.0023,'displacement':True})
 for c in cases:c['native']=run(c)
 out={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,
      'animations':{'push':PUSH,'edgeHang':HANG,'other':OTHER},'cases':cases}
 Path('evidence/native/camera-relative-adapter-emulated.json').write_text(json.dumps(out,separators=(',',':'))+'\n')
 print(f'Captured {len(cases)} cases, {sum(len(c["native"]) for c in cases)} adapter calls')
if __name__=='__main__':main()
