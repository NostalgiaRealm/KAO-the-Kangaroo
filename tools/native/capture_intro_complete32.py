#!/usr/bin/env python3
"""Unskipped owned-window startup capture; isolated output audio, read-only memory.

Never sends input or changes runtime state. Restores exact cloned saves,
configuration and drive links. The user's original prefix is read only.
"""
import hashlib, json, os, signal, struct, subprocess, sys, time
from pathlib import Path
from PIL import Image
from Xlib import X, display

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT))
from tools.reference_runtime import PREFIX, GAME_REL, launch, LOGS
from tools.native.capture_player_controls import OwnedWindow, process_identity, verify_sources, color_log_proof

label=sys.argv[1]
assert label.startswith('intro-complete32-') and label.replace('-','').isalnum()
out=ROOT/'evidence/reference'/label
out.mkdir(exist_ok=False)
game=PREFIX/GAME_REL
backup=ROOT/'.local/reference'/f'{label}-backup';backup.mkdir(exist_ok=False)
original={p.name:p.read_bytes() for p in [*game.glob('*.sav'),game/'kao.ini',game/'kao.set'] if p.exists()}
for name,data in original.items():(backup/name).write_bytes(data)
drives={name:os.readlink(PREFIX/'dosdevices'/name) for name in ['e:','f:','e::','f::']}
report={'scope':__doc__,'label':label,'keys':[],'samples':[],'frames':[],'routingSamples':[],'protectedBefore':verify_sources()}
assert report['protectedBefore']['allUnchanged']
pid=fd=owned=recorder=log=None;module=None
def pulse(kind):return json.loads(subprocess.check_output(['pactl','-f','json','list',kind],text=True))
def identity():return process_identity(pid)
def sample():
    def u(addr):return struct.unpack('<I',os.pread(fd,4,addr))[0]
    return {'wall':time.time(),'monotonic':time.monotonic(),'scene':os.pread(fd,64,0x55a888).split(b'\0')[0].decode('ascii',errors='replace'),
        'tick':u(0x557d3c),'filmIndex':u(0x563d24),'filmCount':u(0x55b2d0),'filmLoaded':u(0x563d18),'filmStopped':u(0x563d28),
        'menu':u(0x55ace8),'state':u(0x557d38),'aviFrame':u(0x522d2c),'aviFrameCount':u(0x522cc0),
        'mode':[u(a) for a in (0x4d344c,0x4d3450,0x4d3454)],'fadeMode':u(0x55a924)&255,'fadeAlpha':u(0x55a918)}
def frame(name,row):
    raw=owned.window.get_image(0,0,640,480,X.ZPixmap,0xffffffff)
    Image.frombytes('RGB',(640,480),raw.data,'raw','BGRX').save(out/(name+'.png'))
    report['frames'].append({'file':name+'.png',**row})
try:
    default=subprocess.check_output(['pactl','get-default-sink'],text=True).strip()
    sink='kao_intro_'+os.urandom(6).hex()
    module=subprocess.check_output(['pactl','load-module','module-null-sink',f'sink_name={sink}','rate=48000','channels=2','channel_map=front-left,front-right'],text=True).strip()
    report['routing']={'sinkName':sink,'monitorName':sink+'.monitor','moduleId':module,'defaultSinkBefore':default,'scope':'Private game-only monitor; no microphone or shared desktop audio.'}
    disc=ROOT/'.local/reference/disc-files';assert (disc/'data').is_dir()
    for name in ('e:','f:'):
        p=PREFIX/'dosdevices'/name;p.unlink();p.symlink_to(disc)
    os.environ.update(PULSE_SINK=sink,DXVK_CONFIG='dxvk.maxFrameRate = 30')
    launch(label,False,desktop='640x480')
    deadline=time.monotonic()+30
    while not pid and time.monotonic()<deadline:
        for p in Path('/proc').glob('[0-9]*'):
            try:
                if (p/'cmdline').read_bytes().split(b'\0')[0]==str(game/'kao.exe').encode():pid=int(p.name);break
            except OSError:pass
        time.sleep(.02)
    assert pid,'Owned game did not start';report['process']=identity()
    fd=os.open(f'/proc/{pid}/mem',os.O_RDONLY)
    d=display.Display()
    while not owned and time.monotonic()<deadline:
        prop=d.screen().root.get_full_property(d.intern_atom('_NET_CLIENT_LIST'),X.AnyPropertyType)
        for wid in prop.value if prop else []:
            w=d.create_resource_object('window',int(wid))
            if str(w.get_wm_name()).startswith('KAOReference'):
                try:owned=OwnedWindow(int(wid));break
                except RuntimeError:pass
        time.sleep(.02)
    d.close();assert owned,'No active owned bounded window';report['window']=owned.inspect()
    target=next(s for s in pulse('sinks') if s['name']==sink)
    assert str(target['owner_module'])==module
    report['routing']['sinkIndex']=target['index']
    command=['ffmpeg','-hide_banner','-n','-thread_queue_size','512','-f','x11grab','-window_id',hex(owned.window.id),'-video_size','640x480','-framerate','30','-draw_mouse','0','-i',os.environ['DISPLAY'],
        '-thread_queue_size','512','-f','pulse','-sample_rate','48000','-channels','2','-i',sink+'.monitor','-t','130','-c:v','ffv1','-level','3','-c:a','pcm_s16le',str(out/'startup.mkv')]
    report['recording']={'command':command,'startUnix':time.time(),'startMonotonic':time.monotonic()}
    log=(out/'ffmpeg.log').open('x');recorder=subprocess.Popen(command,stdout=log,stderr=subprocess.STDOUT)
    deadline=time.monotonic()+125;lastkey=None;nextframe=nextaudio=0;menuat=None
    while time.monotonic()<deadline:
        identity();owned.inspect();row=sample();report['samples'].append(row)
        key=(row['scene'],row['filmIndex'] if row['filmLoaded'] else None,row['aviFrameCount'])
        if key!=lastkey or row['monotonic']>=nextframe:
            frame(f'frame-{len(report["frames"]):03}',row);nextframe=row['monotonic']+2
            if key!=lastkey:print(json.dumps({'transition':key,'tick':row['tick'],'wall':row['wall']}),flush=True)
            lastkey=key
        if row['monotonic']>=nextaudio:
            streams=[s for s in pulse('sink-inputs') if s['sink']==target['index']]
            assert all(str(s['properties'].get('application.process.id'))==str(pid) for s in streams),'Non-game audio in owned monitor'
            report['routingSamples'].append({'wall':time.time(),'streams':[{'index':s['index'],'pid':s['properties'].get('application.process.id'),'sampleSpecification':s['sample_specification'],'corked':s['corked']} for s in streams]})
            nextaudio=row['monotonic']+1
        if row['scene']=='menu' and row['menu']:
            menuat=menuat or row['monotonic']
            if row['monotonic']-menuat>=4:report['completed']=True;break
        time.sleep(.02)
    assert report.get('completed'),'Unskipped startup did not reach menu'
    # PE data starts with16bpp before the launcher-selected INI loads.
    initialized=next(i for i,s in enumerate(report['samples']) if s['mode']==[640,480,32])
    report['initialModeDefaults']=report['samples'][:initialized]
    report['mode32']=all(s['mode']==[640,480,32] for s in report['samples'][initialized:])
    assert report['mode32']
    for p in LOGS.glob('*.log'):
        if p.stat().st_mtime>=report['recording']['startUnix']-30:
            try:
                report['colorProof']=color_log_proof(p,report['process']['startTicks']);(out/'d7vk.log').write_bytes(p.read_bytes());break
            except RuntimeError:pass
finally:
    if recorder:
        if recorder.poll() is None:recorder.send_signal(signal.SIGINT)
        try:recorder.wait(timeout=15)
        except subprocess.TimeoutExpired:recorder.kill();recorder.wait()
        report['recording'].update(endUnix=time.time(),exitCode=recorder.returncode)
    if log:log.close()
    if fd is not None:os.close(fd)
    if pid and Path(f'/proc/{pid}').exists():
        identity();os.kill(pid,signal.SIGTERM)
        deadline=time.monotonic()+10
        while Path(f'/proc/{pid}').exists() and time.monotonic()<deadline:time.sleep(.05)
        assert not Path(f'/proc/{pid}').exists(),'Owned game still live; refuse restoration'
    if owned:owned.d.close()
    for path in game.glob('*.sav'):
        if path.name not in original:path.unlink()
    for name,data in original.items():(game/name).write_bytes(data)
    for name,target in drives.items():
        p=PREFIX/'dosdevices'/name
        if p.is_symlink():p.unlink()
        p.symlink_to(target)
    report['restored']={name:(game/name).read_bytes()==data for name,data in original.items()}
    report['driveLinksRestored']=all(os.readlink(PREFIX/'dosdevices'/name)==target for name,target in drives.items())
    if module:
        rows=[l.split('\t') for l in subprocess.check_output(['pactl','list','short','modules'],text=True).splitlines()]
        own=next((r for r in rows if r[0]==module),None)
        assert own and own[1]=='module-null-sink' and f'sink_name={sink}' in own[2]
        subprocess.run(['pactl','unload-module',module],check=True)
        report['sinkRemoved']=all(s['name']!=sink for s in pulse('sinks'))
        report['defaultSinkUnchanged']=subprocess.check_output(['pactl','get-default-sink'],text=True).strip()==default
    report['protectedAfter']=verify_sources()
    (out/'report.json').write_text(json.dumps(report,indent=2)+'\n')
print(out,flush=True)
