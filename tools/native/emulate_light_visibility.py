#!/usr/bin/env python3
"""Execute unchanged 004a5800 sphere admission against retained native camera state."""
import argparse,hashlib,json,random,struct
from pathlib import Path
from emulate_particle_scheduler import machine
EXPECTED='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
def f(x):return struct.unpack('<f',struct.pack('<f',x))[0]
def run(binary,views):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,4096);rows=[]
 def floats(at,values):u.mem_write(at,struct.pack('<'+'f'*len(values),*values))
 def one(name,c,position,radius):
  position=list(map(f,position));radius=f(radius)
  floats(0x57d728,c['nativeView']);floats(0x57d6a8,sum(c['nativePlanes'],[]));floats(0x4de7e8,[c['farClip']]);floats(0x20000000,position)
  visible=bool(call(0x4a5800,0x20000000,struct.unpack('<I',struct.pack('<f',radius))[0]))
  rows.append(dict(name=name,position=position,radius=radius,view=c['nativeView'],planes=c['nativePlanes'],farClip=c['farClip'],visible=visible))
 c=views[0]
 for radius in [0,1,32,128,512]:
  for z in [f(16-radius),f(16-radius-0.0001220703125),f(16-radius+0.0001220703125),f(1000+radius),f(1000+radius-0.0001220703125),f(1000+radius+0.0001220703125)]:one('near/far strict edge',c,[0,0,z],radius)
  for plane in c['nativePlanes']:
   axis=0 if plane[0] else 1;z=200;edge=(radius-plane[2]*z)/plane[axis]
   for delta in [-.000244140625,0,.000244140625]:
    pos=[0,0,z];pos[axis]=edge+delta;one('side sphere edge',c,pos,radius)
 rng=random.Random(499720);seen=set()
 for c in views:
  key=tuple(c['nativeView'])+tuple(sum(c['nativePlanes'],[]))
  if key in seen:continue
  seen.add(key)
  for _ in range(16):
   origin=c['pose']['position'];one('native transformed camera',c,[v+rng.uniform(-2000,2000) for v in origin],rng.choice([1,32,128,386,512]))
 return rows
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);p.add_argument('--out',type=Path,required=True);a=p.parse_args();binary=a.exe.read_bytes();assert hashlib.sha256(binary).hexdigest()==EXPECTED
 source=Path('evidence/native/particle-visibility-emulated.json');rows=run(binary,json.loads(source.read_text())['cases'])
 result=dict(binary_sha256=EXPECTED,fpcw='007f',scope='Original004a5800 unchanged with exact retained native view/plane values; no camera return stub or browser runtime claim.',camera_fixture_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),cases=rows)
 with a.out.open('x') as out:json.dump(result,out,indent=2);out.write('\n')
 print(json.dumps(dict(cases=len(rows),visible=sum(r['visible'] for r in rows),output=str(a.out))))
