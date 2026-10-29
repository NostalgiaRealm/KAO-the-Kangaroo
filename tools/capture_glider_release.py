#!/usr/bin/env python3
"""Original glider boarding/release comparison; trusted keys and read-only memory."""
import argparse,json,os,struct,time
from pathlib import Path
from Xlib import display,X,XK
from Xlib.ext import xtest
from PIL import Image
root=Path(__file__).resolve().parents[1];ap=argparse.ArgumentParser();ap.add_argument('--pid',type=int,required=True);a=ap.parse_args()
assert Path(f'/proc/{a.pid}/cmdline').read_bytes().split(b'\0')[0]==str(root/'.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe').encode()
D=display.Display();w=D.create_resource_object('window',0x1e00004);g=w.get_geometry();assert (g.width,g.height)==(640,480);w.set_input_focus(X.RevertToParent,X.CurrentTime);D.sync();fd=os.open(f'/proc/{a.pid}/mem',os.O_RDONLY)
def get(addr,fmt):
 v=struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),addr));return v[0] if len(v)==1 else list(v)
def sample():return dict(tick=get(0x557d3c,'I'),position=get(0x578d24,'3f'),yaw=get(0x578d1e,'H'),health=get(0x4daad0,'i'),lives=get(0x56600c,'i'),coins=get(0x566080,'I'),attachment=get(0x578de0,'I'),movementMode=get(0x5661c0,'I'),deathMode=get(0x578d7c,'I'),deathTicks=get(0x565c64,'I'),fallTicks=get(0x578d84,'I'),sourceAnimation=get(0x5660a4,'I'),sourceFrame=get(0x578d08,'I'),subTick=get(0x566b40,'I'),velocity=get(0x578dc4,'3f'))
events=[];held=set();samples=[];boarded=None;death=None;start=time.monotonic();last=None

def keys(wanted):
 global held
 for k in sorted(held^wanted):
  code=D.keysym_to_keycode(XK.string_to_keysym(k));on=k in wanted;xtest.fake_input(D,X.KeyPress if on else X.KeyRelease,code);events.append(dict(tick=last['tick'] if last else None,key=k,pressed=on))
 held=wanted;D.sync()
try:
 while time.monotonic()-start<30:
  s=sample()
  if last and s['tick']==last['tick']:time.sleep(.001);continue
  last=s;samples.append(s)
  if s['attachment'] and boarded is None:boarded=s['tick']
  if s['health']<=0 and death is None:death=s['tick']
  keys({'Up','space'} if boarded is None else set())
  if death is not None and s['tick']-death>=100:break
  if boarded is not None and s['tick']-boarded>=1000:break
  time.sleep(.001)
finally:
 keys(set());os.close(fd)
report=dict(scope='Genuine earned Level2 current.sav copied into isolated original clone. Held jump+forward until attachment; released every control afterward. Read-only memory, trusted XTest keys; no memory writes.',pid=a.pid,bpp=32,logical=[640,480],boardTick=boarded,deathTick=death,events=events,samples=samples)
p=root/'evidence/reference/level03-glider-release-32bit';p.with_suffix('.json').write_text(json.dumps(report,indent=2)+'\n');im=w.get_image(0,0,640,480,X.ZPixmap,0xffffffff);Image.frombytes('RGB',(640,480),im.data,'raw','BGRX').save(p.with_suffix('.png'))
print(json.dumps(dict(boardTick=boarded,deathTick=death,count=len(samples),last=samples[-1] if samples else None)))
