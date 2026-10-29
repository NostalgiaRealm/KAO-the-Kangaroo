#!/usr/bin/env python3
"""Bounded, trusted-input route in the owned native reference; memory is read only."""
from pathlib import Path
import argparse,json,math,os,struct,time
from Xlib import display,X,XK
from Xlib.ext import xtest
from PIL import Image

ROOT=Path(__file__).resolve().parents[1]
ap=argparse.ArgumentParser(description=__doc__)
ap.add_argument('--pid',type=int,required=True)
ap.add_argument('--window',type=lambda s:int(s,0),default=0x1800007)
ap.add_argument('--label',required=True)
ap.add_argument('--seconds',type=float,default=10)
ap.add_argument('--target',type=float,nargs=2,help='Target X,Z in browser/reflected coordinates')
ap.add_argument('--keys',nargs='*',default=[])
ap.add_argument('--jump',action='store_true')
ap.add_argument('--radius',type=float,default=25)
a=ap.parse_args()
assert 0<a.seconds<=30
assert all(c.isalnum() or c in '-_' for c in a.label)
expected=str(ROOT/'.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe').encode()
assert Path(f'/proc/{a.pid}/cmdline').read_bytes().split(b'\0')[0]==expected
D=display.Display();w=D.create_resource_object('window',a.window);g=w.get_geometry()
assert (g.width,g.height)==(640,480)
w.set_input_focus(X.RevertToParent,X.CurrentTime);D.sync()
fd=os.open(f'/proc/{a.pid}/mem',os.O_RDONLY)
def read(address,fmt):
 v=struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),address));return v[0] if len(v)==1 else list(v)
def state():
 return {'tick':read(0x557d3c,'I'),'position':read(0x578d24,'3f'),'yaw':read(0x578d1e,'H'),'health':read(0x4daad0,'i'),'lives':read(0x56600c,'i'),'coins':read(0x566080,'I'),'fallCounter':read(0x578d84,'I'),'grounded':read(0x566198,'I'),'floorPlaneD':read(0x566094,'f'),'floorHit':read(0x566c7c,'I'),'gameplay':read(0x55b07c,'I'),'sourceAnimation':read(0x5660a4,'i'),'sourceFrame':read(0x578d08,'i'),'subTick':read(0x566b40,'I')}
held=set();events=[];samples=[];start=time.monotonic();last=None
def keys(desired):
 global held
 for k in sorted(held^desired):
  down=k in desired;code=D.keysym_to_keycode(XK.string_to_keysym(k));assert code
  xtest.fake_input(D,X.KeyPress if down else X.KeyRelease,code);events.append({'wallSeconds':time.monotonic()-start,'tick':last.get('tick') if last else None,'key':k,'pressed':down})
 held=desired;D.sync()
try:
 while time.monotonic()-start<a.seconds:
  s=state()
  if last and s['tick']==last['tick']:time.sleep(.002);continue
  last=s;desired=set(a.keys)
  if a.target:
   x,z=a.target;dx=x-s['position'][0];dz=z+s['position'][2];distance=math.hypot(dx,dz)
   angle=round(math.atan2(-dx,dz)*32768/math.pi)&65535;error=(angle-s['yaw']+32768)%65536-32768
   s['distance']=distance
   if distance<=a.radius:samples.append(s);break
   if abs(error)>512:desired.add('Right' if error>0 else 'Left')
   if abs(error)<4096:desired.add('Up')
   if a.jump:desired.add('space')
  keys(desired);s['held']=sorted(held);s['wallSeconds']=time.monotonic()-start;samples.append(s);time.sleep(.002)
finally:
 keys(set());os.close(fd)
report={'scope':'Original clone process, read-only memory and trusted XTest keys. Route target uses browser reflected-Z coordinates. No native memory writes.','pid':a.pid,'displayMode':[640,480,32],'requested':vars(a),'events':events,'samples':samples}
p=ROOT/'evidence/reference'/a.label;p.with_suffix('.json').write_text(json.dumps(report,indent=2)+'\n')
im=w.get_image(0,0,640,480,X.ZPixmap,0xffffffff);Image.frombytes('RGB',(640,480),im.data,'raw','BGRX').save(p.with_suffix('.png'))
print(json.dumps({'path':str(p),'samples':len(samples),'first':samples[0] if samples else None,'last':samples[-1] if samples else None}))
