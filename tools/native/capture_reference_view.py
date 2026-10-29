#!/usr/bin/env python3
"""Capture the owned 640x480 reference window at a native simulation tick.

Reads process memory only. SIGSTOP/SIGCONT brackets the read and screenshot;
the visible frame can precede the sampled tick by one presentation interval.
An optional trusted XTest Return starts the already-visible difficulty choice.
"""
import argparse, json, os, signal, struct, time
from pathlib import Path
from Xlib import X, XK, display
from Xlib.ext import xtest
from PIL import Image

ap=argparse.ArgumentParser(description=__doc__)
ap.add_argument('--pid',type=int,required=True)
ap.add_argument('--window',type=lambda s:int(s,0),required=True)
ap.add_argument('--tick',type=int,default=500)
ap.add_argument('--output',type=Path,required=True)
ap.add_argument('--start-normal','--press-enter',dest='start_normal',action='store_true',help='Trusted Return starts the already-visible difficulty choice or selected world-map entry')
ap.add_argument('--proxies',action='store_true',help='Record the complete animated-object table and decoded transforms/frames')
ap.add_argument('--now',action='store_true',help='Capture the current live scene immediately, without waiting for a clock reset')
ap.add_argument('--scene',help='Wait for the exact native scene name before observing the tick reset')
ap.add_argument('--timeout',type=float,default=20)
a=ap.parse_args()
a.output.parent.mkdir(parents=True,exist_ok=True)
root=Path(__file__).resolve().parents[2]
expected=str(root/'.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe').encode()
assert Path(f'/proc/{a.pid}/cmdline').read_bytes().split(b'\0')[0]==expected,'Not the owned clone game'
D=display.Display();desktop=D.screen().root;w=D.create_resource_object('window',a.window)
g=w.get_geometry();assert(g.width,g.height)==(640,480),'Reference window is not contained640x480'
mem=open(f'/proc/{a.pid}/mem','rb',buffering=0)
def read(address,fmt):
    mem.seek(address);values=struct.unpack('<'+fmt,mem.read(struct.calcsize('<'+fmt)))
    return values[0] if len(values)==1 else values
if a.start_normal:
    assert desktop.get_full_property(D.intern_atom('_NET_ACTIVE_WINDOW'),X.AnyPropertyType).value[0]==a.window,'Reference lost focus'
    k=D.keysym_to_keycode(XK.string_to_keysym('Return'));xtest.fake_input(D,X.KeyPress,k);D.sync();time.sleep(.13);xtest.fake_input(D,X.KeyRelease,k);D.sync()
deadline=time.monotonic()+a.timeout;seen_start=False
while time.monotonic()<deadline:
    tick=read(0x557d3c,'I')
    mem.seek(0x55a888);scene=mem.read(64).split(b'\0')[0].decode('ascii',errors='replace')
    if a.scene and scene!=a.scene:
        time.sleep(.001);continue
    if a.now:break
    if tick<a.tick:seen_start=True
    if seen_start and tick>=a.tick:break
    time.sleep(.001)
else:raise SystemExit('Target tick was not reached after a reset')
os.kill(a.pid,signal.SIGSTOP)
try:
    time.sleep(.01)
    state={'unix':time.time(),'pid':a.pid,'window':hex(a.window),'requestedTick':None if a.now else a.tick,
      'scope':'Original process stopped for read-only capture; last visible frame may precede simulation by one30fps presentation interval.',
      'scene':scene,'gameplay':read(0x55b07c,'I'),'health':read(0x4daad0,'i'),'coins':read(0x566080,'I'),'lives':read(0x56600c,'i'),'tick':read(0x557d3c,'I'),'position':read(0x578d24,'3f'),'yaw':read(0x578d1e,'H'),
      'displayMode':{'width':read(0x4d344c,'I'),'height':read(0x4d3450,'I'),'bitsPerPixel':read(0x4d3454,'I')},
      'sourceAnimation':read(0x5660a4,'i'),'targetAnimation':read(0x5660ac,'i'),
      'sourceFrame':read(0x578d08,'i'),'targetFrame':read(0x578d0c,'i'),'subTick':read(0x566b40,'I'),
      'camera':{'position':read(0x57d768,'3f'),'angles':read(0x57d774,'3H'),'smoothed':read(0x524920,'3f'),
        'target':read(0x5248c0,'3f'),'originHeight':read(0x5248f8,'f'),'distance':read(0x5248fc,'f'),
        'endpoint':read(0x524910,'3f'),'endpointYaw':read(0x52491c,'H'),'smoothYaw':read(0x52492c,'H'),
        'currentYaw':read(0x5248f4,'H'),'desiredYaw':read(0x52485c,'H'),'currentDistance':read(0x524898,'f'),
        'currentHeight':read(0x5248cc,'f'),'failTicks':read(0x524808,'I'),'forcedFollowTicks':read(0x52493c,'I')},
      'projection':{'angle':read(0x4de830,'H'),'focal':read(0x5b45a0,'2f'),'center':read(0x5b45a8,'2f'),'configuredFov':read(0x55ae64,'f')},
      'environment':{'skyType':read(0x55b1c4,'i'),'skyFogCoefficient':read(0x55acf0,'f'),'skyHeight':read(0x55ad24,'f'),'skyColorBGRA':read(0x55ad28,'I'),'fogEnabledByte':read(0x55ad08,'B'),'fogMin':read(0x55ad30,'i'),'fogMax':read(0x55ad48,'i'),'fogColorBGRA':read(0x55ae60,'I'),'farClip':read(0x55b1c8,'i'),'backgroundColorsBGRA':read(0x55b06c,'2I'),'seaEnabledByte':read(0x55ad34,'B'),'seaAlpha':read(0x55b194,'i'),'seaColorBGRA':read(0x55b088,'I'),'seaPoint1':read(0x55b19c,'3f'),'seaPoint2':read(0x55b1a8,'3f')},
      'reflection':{'mapHasReflectiveFaces':read(0x635730,'I'),'floorReflectiveFlag':read(0x56622c,'I'),'heroDrawReflectiveByte':read(0x566059,'B'),'heroMirrorHeight':read(0x56605c,'f'),'floorPlane':read(0x566088,'4f')},
      'mixerRates':{'0x5ccf80':read(0x5ccf80,'I'),'0x4d345c':read(0x4d345c,'I')}}
    if a.proxies:
        count=read(0x635750,'I');base=read(0x635754,'I');assert 0<count<4096
        mem.seek(base);raw=mem.read(count*0x200);a.output.with_suffix('.proxies.bin').write_bytes(raw)
        objects=[]
        for i in range(count):
            owner=base+i*0x200;name=raw[i*0x200+0x98:i*0x200+0xb8].split(b'\0')[0].decode('ascii',errors='replace')
            model=read(owner+0x18c,'I');mem.seek(model+0xc4);modelName=mem.read(64).split(b'\0')[0].decode('ascii',errors='replace')
            vertices=read(owner+0x38,'I');vertexCount=read(owner+0x44,'I');assert vertexCount<100000
            mem.seek(vertices);vertexRaw=mem.read(vertexCount*16)
            objects.append({'index':i,'address':hex(owner),'name':name,'model':modelName,'modelAddress':hex(model),
              'flags':read(owner+0x34,'I'),'visible':read(owner+0x60,'I'),'frame':read(owner+0x100,'I'),
              'motion':read(owner+0x104,'I'),'frozen':read(owner+0x10c,'I'),'ended':read(owner+0x110,'I'),
              'reverse':read(owner+0x8c,'I'),'hasAnimation':read(owner+0xf8,'I'),'position':read(owner+0x178,'3f'),
              'rotation':read(owner+0x148,'3H'),'scale':read(owner+0x188,'f'),'matrix3x4':read(owner+0xb8,'12f'),
              'matrix4x4':read(owner+0xb8,'16f'),
              'vertexCount':vertexCount,'vertexBufferXYZ':[struct.unpack_from('<3f',vertexRaw,j*16) for j in range(vertexCount)]})
        state['proxies']={'base':hex(base),'count':count,'stride':512,'objects':objects}
    pixels=w.get_image(0,0,g.width,g.height,X.ZPixmap,0xffffffff)
    a.output.parent.mkdir(parents=True,exist_ok=True)
    Image.frombytes('RGB',(g.width,g.height),pixels.data,'raw','BGRX').save(a.output.with_suffix('.png'))
    a.output.with_suffix('.json').write_text(json.dumps(state,indent=2)+'\n')
    print(json.dumps(state,indent=2))
finally:
    os.kill(a.pid,signal.SIGCONT)
