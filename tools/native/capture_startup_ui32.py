#!/usr/bin/env python3
"""Bounded original front-end observation with ordinary keys, clone-only saves.

Captures only the owned 640x480 desktop. Restores clone files after closing the
owned game. Process memory is read-only; neither runtime nor save is injected.
"""
import hashlib, json, os, signal, struct, sys, time
from pathlib import Path
from PIL import Image
from Xlib import X, XK, display
from Xlib.ext import xtest

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT))
from tools.reference_runtime import PREFIX, GAME_REL, launch, verify
from tools.native.capture_player_controls import OwnedWindow

label=sys.argv[1]
assert label.replace('-','').isalnum()
out=ROOT/'evidence/reference'/label
out.mkdir(exist_ok=False)
game=PREFIX/GAME_REL
paths=[*game.glob('*.sav'),game/'kao.ini',game/'kao.set']
original={p.name:p.read_bytes() for p in paths if p.exists()}
drives={name:os.readlink(PREFIX/'dosdevices'/name) for name in ['e:','f:']}
backup=ROOT/'.local/reference'/f'{label}-backup';backup.mkdir(exist_ok=False)
for name,data in original.items():(backup/name).write_bytes(data)
report={'scope':'Owned 640x480x32 disc clone. Ordinary startup skip/New Game/Normal keys and read-only memory. Timing includes host/renderer latency; not an earned campaign run.','frames':[],'keys':[]}
pid=fd=owned=None
def identity():
    assert Path(f'/proc/{pid}/cmdline').read_bytes().split(b'\0')[0]==str(game/'kao.exe').encode()
def sample():
    identity()
    def i(addr):return struct.unpack('<I',os.pread(fd,4,addr))[0]
    return {'scene':os.pread(fd,64,0x55a888).split(b'\0')[0].decode('ascii',errors='replace'),
        'tick':i(0x557d3c),'bpp':i(0x4d3454),'menu':i(0x55ace8),'playing':i(0x55b07c),
        'fadeMode':i(0x55a924)&255,'fadeAlpha':i(0x55a918),'wall':time.time()}
def frame(name):
    owned.inspect();row=sample();raw=owned.window.get_image(0,0,640,480,X.ZPixmap,0xffffffff)
    Image.frombytes('RGB',(640,480),raw.data,'raw','BGRX').save(out/(name+'.png'))
    report['frames'].append({'file':name+'.png',**row});return row
def press(name):
    identity();owned.inspect();key=owned.d.keysym_to_keycode(XK.string_to_keysym(name));assert key
    try:
        xtest.fake_input(owned.d,X.KeyPress,key);owned.d.sync();time.sleep(.09)
    finally:xtest.fake_input(owned.d,X.KeyRelease,key);owned.d.sync()
    report['keys'].append({'key':name,'wall':time.time()})
try:
    # The original mount may be absent; use the workspace copy of the supplied
    # unpacked disc. Raw e::/f:: remain the readable ISO enforced by launch().
    disc=ROOT/'.local/reference/disc-files'
    if not Path('/run/media/rick/KAO').exists():
        assert (disc/'data').is_dir()
        for name in drives:
            target=PREFIX/'dosdevices'/name;target.unlink();target.symlink_to(disc)
        report['discDirectory']=str(disc)
    os.environ['DXVK_CONFIG']='dxvk.maxFrameRate = 30'
    launch(label,False,desktop='640x480')
    deadline=time.monotonic()+20
    while time.monotonic()<deadline:
        for p in Path('/proc').glob('[0-9]*'):
            try:
                if (p/'cmdline').read_bytes().split(b'\0')[0]==str(game/'kao.exe').encode():pid=int(p.name);break
            except (OSError,IndexError):pass
        if pid:break
        time.sleep(.05)
    assert pid,'Owned game did not start'
    fd=os.open(f'/proc/{pid}/mem',os.O_RDONLY)
    d=display.Display()
    while time.monotonic()<deadline:
        prop=d.screen().root.get_full_property(d.intern_atom('_NET_CLIENT_LIST'),X.AnyPropertyType)
        for wid in prop.value if prop else []:
            w=d.create_resource_object('window',int(wid))
            if str(w.get_wm_name()).startswith('KAOReference'):
                try:owned=OwnedWindow(int(wid));break
                except RuntimeError:pass
        if owned:break
        time.sleep(.05)
    d.close();assert owned,'No active bounded reference window'
    for n in range(85):frame(f'startup-{n:03}');time.sleep(.08)
    assert sample()['bpp']==32
    for n in range(55):
        if sample()['scene']=='menu' and sample()['menu']:break
        press('Escape');time.sleep(.6);frame(f'skip-{n:03}')
    assert sample()['scene']=='menu','Startup did not reach menu'
    time.sleep(1.2);frame('menu')
    # The preserved clone has a valid Current save; Continue is selected.
    assert (game/'current.sav').exists()
    press('Down');press('Return');time.sleep(.7);frame('difficulty')
    press('Return')
    for n in range(100):frame(f'loading-{n:03}');time.sleep(.02)
    report['after']=sample();press('Escape');frame('paused')
finally:
    if fd is not None:os.close(fd)
    # Close this owned disposable game's process even if loading/input fails.
    # No campaign data from this diagnostic is retained in the clone.
    if pid and Path(f'/proc/{pid}').exists():
        identity();os.kill(pid,signal.SIGTERM)
        deadline=time.monotonic()+5
        while Path(f'/proc/{pid}').exists() and time.monotonic()<deadline:time.sleep(.05)
        assert not Path(f'/proc/{pid}').exists(),'Refusing to restore while game is live'
    if owned:owned.d.close()
    for path in game.glob('*.sav'):
        if path.name not in original:path.unlink()
    for name,data in original.items():(game/name).write_bytes(data)
    for name,target in drives.items():
        path=PREFIX/'dosdevices'/name
        if path.is_symlink():path.unlink()
        path.symlink_to(target)
    report['restored']={name:hashlib.sha256((game/name).read_bytes()).hexdigest()==hashlib.sha256(data).hexdigest() for name,data in original.items()}
    (out/'report.json').write_text(json.dumps(report,indent=2)+'\n')
    verify()
print(out)
