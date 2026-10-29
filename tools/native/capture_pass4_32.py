#!/usr/bin/env python3
"""PD077-PD085 native32 reference: Restore Keys, sound registry, renderer
device/Z-bias state, 1:1 2D frames, the level.25 background and a boss.02 push.

Default is a plan-only print. --run uses the copied 32-bit reference with the
same protections as capture_frontend_submenus32.py: ordinary keys only while
the owned window is active, read-only process memory, a private null audio
sink, and byte-exact backup/restore of clone saves, kao.ini, kao.set and drive
links. DXVK_CONFIG adds `d7vk.resolution = unforced` for this run only, so the
640x480 back buffer is presented 1:1; no file in the prefix changes.
"""
import argparse,hashlib,json,math,os,re,signal,struct,subprocess,sys,time
from pathlib import Path
from PIL import Image
from Xlib import X,XK,display
from Xlib.ext import xtest

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT))
from tools.reference_runtime import PREFIX,GAME_REL,LOGS,launch
from tools.native.capture_player_controls import OwnedWindow,process_identity,verify_sources,color_log_proof
PAGES={'main':0x4d5ff8,'difficulty':0x4d6168,'options':0x4d8a18,'optionsPause':0x4d8bb8,'optionsMap':0x4d8d58,'pause':0x4d8078,'mapPause':0x4d88d0}
PROGRESSION=json.loads((ROOT/'public/assets/progression.json').read_text())
INDEX={l['scene']:l['index'] for l in PROGRESSION['levels']}
DIRECTION_KEYS={'left':'Left','right':'Right','up':'Up','down':'Down'}
# AllLevels in text/cheatspc.def with the default bindings (004a4f00).
ALL_LEVELS=['Up','Down','Right','Left','Up','Shift_L']
STEPS=['Startup without skip input until the in-engine intro; frames of the Titus splash; skip only the intro.',
       'Main menu: sound registry and rdx6f device/Z-bias globals; Options > Restore Keys (expected to stay open).',
       'New Game / Normal: level.01 loading frames; level pause > Options > Restore Keys (expected to resume).',
       'Back To Map: bare-map frames and menu.enable; map pause > Options > Restore Keys (predicted to close).',
       'AllLevels cheat on the map; level.25 loading and start frames, Kao standing still.',
       'Back To Map; boss.02: stand still until a missed attack sets radius 130, then walk into the boss; per-tick samples.',
       'Close the owned process; restore clone files and drive links.']

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('label');ap.add_argument('--run',action='store_true')
    ap.add_argument('--section',choices=['all','split','boss02'],default='all',help='split: level.25 Look-mode background frames; boss02: per-tick boss2 opening from scene load')
    args=ap.parse_args()
    if not re.fullmatch(r'pass4-native32-[A-Za-z0-9-]+',args.label):ap.error('Use pass4-native32- followed by letters/digits/dashes')
    game=PREFIX/GAME_REL;executable=str(game/'kao.exe')
    protected=verify_sources();assert protected['allUnchanged']
    for p in Path('/proc').glob('[0-9]*'):
        try:
            if (p/'cmdline').read_bytes().split(b'\0')[0]==executable.encode():raise RuntimeError(f'Reference already running: {p.name}')
        except (FileNotFoundError,PermissionError,ProcessLookupError):pass
    if args.section=='split':STEPS[1:]=[STEPS[2].split(';')[0],'Back To Map; AllLevels cheat; level.25.','Hold Look; turn through 360 degrees at look pitch 0, then pitches -2048/+2048/-8192/+8192; frames with camera angles.',STEPS[-1]]
    if args.section=='boss02':STEPS[1:]=[STEPS[2].split(';')[0],'Back To Map; AllLevels cheat; boss.02.','Sample boss2 (state, cooldown, position) and Kao every tick from scene load until about 2 s of play; no input.',STEPS[-1]]
    plan={'label':args.label,'section':args.section,'steps':STEPS,'maximumSeconds':600,'originalsReadOnly':True,'gameMemory':'O_RDONLY only',
          'referenceDisplay':'640x480x32; D7VK XP; 30Hz presentation cap; d7vk.resolution unforced (1:1) for this run',
          'backup':['all *.sav','kao.ini','kao.set','e:','f:','e::','f::'],'audio':'private48kHz stereo null sink, no default-device change, no recording'}
    if not args.run:print(json.dumps(plan,indent=2));return
    out=ROOT/'evidence/reference'/args.label;out.mkdir(exist_ok=False)
    (out/'capture-source.py').write_bytes(Path(__file__).read_bytes())
    backup=ROOT/'.local/reference'/f'{args.label}-backup';backup.mkdir(exist_ok=False)
    original={p.name:p.read_bytes() for p in game.iterdir() if p.is_file() and (p.suffix.lower()=='.sav' or p.name.lower() in ['kao.ini','kao.set'])}
    for name,data in original.items():(backup/name).write_bytes(data)
    drives={name:os.readlink(PREFIX/'dosdevices'/name) for name in ['e:','f:','e::','f::']}
    (backup/'manifest.json').write_text(json.dumps({'files':{n:hashlib.sha256(b).hexdigest() for n,b in original.items()},'drives':drives},indent=2)+'\n')
    report={**plan,'protectedBefore':protected,'frames':[],'keys':[],'samples':[],'checks':{},'observations':{}}
    pid=fd=owned=None;module=None;held=set();game_closed=True;deadline=time.monotonic()+600
    def identity():
        current=process_identity(pid)
        if report.get('process'):assert current==report['process'],'Owned process identity changed'
        return current
    def u(a):return struct.unpack('<I',os.pread(fd,4,a))[0]
    def i32(a):return struct.unpack('<i',os.pread(fd,4,a))[0]
    def fl(a,n=1):
        v=struct.unpack('<'+'f'*n,os.pread(fd,4*n,a));return v[0] if n==1 else list(v)
    def text(a,n=64):return os.pread(fd,n,a).split(b'\0')[0].decode('ascii',errors='replace')
    def sample(extra=False):
        identity()
        row={'wall':time.time(),'monotonic':time.monotonic(),'scene':text(0x55a888),'worldTick':u(0x557d3c),'mode':[u(a) for a in (0x4d344c,0x4d3450,0x4d3454)],
             'filmLoaded':u(0x563d18),'playing':u(0x55b07c),'menuVisible':u(0x557d40),'menuPage':u(0x55ac40),'selectedIndex':u(0x55ac3c),
             'transitioning':u(0x55ac4c),'fadeMode':u(0x55a924)&255,'maskActive':u(0x55aac0),'mapMode':u(0x6473cc),'menuEnable':u(0x55ace8),
             'closeRequest':u(0x5581b8),'pauseBits':u(0x632cb4),'mapSelected':i32(0x6473c4),'activeLevel':i32(0x55819c),'transitionState':u(0x557d38)}
        if extra:
            row.update({'position':fl(0x578d24,3),'yaw':struct.unpack('<H',os.pread(fd,2,0x578d1e))[0],'health':i32(0x4daad0),'contactCooldown':i32(0x566998),
                        'cameraPosition':fl(0x57d768,3),'cameraAngles':list(struct.unpack('<3H',os.pread(fd,6,0x57d774))),'skyType':u(0x55b1c4),'actorCount':i32(0x513c30)})
            actors=[]
            for i in range(max(0,min(row['actorCount'],64))):
                b=0x513c40+i*0x2e0
                actors.append({'index':i,'position':fl(b+8,3),'flags':u(b+0x140),'state':os.pread(fd,1,b+0x60)[0],'motion':u(b+0x30),'frame':u(b+0x34),
                               'attackPower':i32(b+0x118),'height':fl(b+0x2d8),'radius':fl(b+0x2dc),'slot':u(b+0x228),
                               'cooldown':i32(b+0x58),'pathBlocked':i32(b+0x220),'chaseBlocked':i32(b+0x2c8),'yawIndex':u(b+0x18)&0xffff})
            row['actors']=actors
        report['samples'].append(row);return row
    def frame(name,row=None):
        owned.inspect();row=row or sample()
        if (out/(name+'.png')).exists():name=f'{name}-{len(report["frames"]):03}'
        raw=owned.window.get_image(0,0,640,480,X.ZPixmap,0xffffffff)
        Image.frombytes('RGB',(640,480),raw.data,'raw','BGRX').save(out/(name+'.png'))
        report['frames'].append({'file':name+'.png',**{k:v for k,v in row.items() if k!='actors'}});print(json.dumps({'capture':name,'scene':row['scene'],'tick':row['worldTick']}),flush=True)
        return row
    def active():
        try:owned.inspect();return True
        except RuntimeError as error:
            if 'not active' not in str(error):raise
            return False
    def wait(predicate,seconds=8,every=None,extra=False,cap=30):
        end=min(deadline,time.monotonic()+seconds);lost=None;row=None;next_frame=0;count=0
        while time.monotonic()<end:
            if not active():
                lost=lost or time.monotonic()
                if time.monotonic()-lost>3:raise RuntimeError('Owned reference lost focus')
                time.sleep(.05);continue
            lost=None;row=sample(extra)
            if every and count<cap and time.monotonic()>=next_frame:frame(f'{every}-{count:02}',row);count+=1;next_frame=time.monotonic()+.35
            if predicate(row):return row
            time.sleep(.02)
        raise RuntimeError(f'Timed out waiting; last state { {k:v for k,v in (row or {}).items() if k!="actors"} }')
    def code(key):
        c=owned.d.keysym_to_keycode(XK.string_to_keysym(key));assert c,key;return c
    def down(key):
        identity();owned.inspect();c=code(key);xtest.fake_input(owned.d,X.KeyPress,c);owned.d.sync();held.add(c);report['keys'].append({'key':key,'action':'down','wall':time.time()})
    def up(key):
        c=code(key);xtest.fake_input(owned.d,X.KeyRelease,c);owned.d.sync();held.discard(c);report['keys'].append({'key':key,'action':'up','wall':time.time()})
    def press(key,duration=.09):
        bitmap=owned.d.query_keymap();c=code(key);assert not bitmap[c//8]&(1<<(c%8)),f'Key {key} already held'
        down(key)
        try:time.sleep(duration)
        finally:up(key)
        time.sleep(.075)
    def page(name,seconds=8):
        row=wait(lambda s:s['menuPage']==PAGES[name] and not s['transitioning'] and s['menuVisible'],seconds)
        time.sleep(.3);return row  # a freshly opened page can drop the first key
    def select(index):
        row=wait(lambda s:not s['transitioning'])
        for _ in range(20):
            if row['selectedIndex']==index:return row
            previous=row['selectedIndex']
            for attempt in range(3):  # the game occasionally drops a short press
                press('Down' if previous<index else 'Up',.14);row=sample()
                if row['selectedIndex']!=previous:break
                report.setdefault('retriedPresses',[]).append({'page':hex(row['menuPage']),'from':previous,'attempt':attempt})
            assert row['selectedIndex']!=previous,f'Cannot select menu row{index}; stopped at{previous}'
        raise RuntimeError('Menu selection exceeded bounded20steps')
    def dll_globals():
        base=None
        for line in Path(f'/proc/{pid}/maps').read_text().splitlines():
            if line.lower().endswith('rdx6f.dll'):
                start=int(line.split('-')[0],16);base=start if base is None else min(base,start)
        assert base is not None,'rdx6f.dll mapping not found'
        delta=base-0x10000000;index=u(0x10025cbc+delta)
        return {'base':hex(base),'noHardwareZBias':u(0x10025d2c+delta),'deviceIndex':index,
                'vendorId':hex(u(0x10028ddc+delta+index*12228)),'deviceId':hex(u(0x10028de0+delta+index*12228))}
    def registry(name_pointer):
        handle=i32(name_pointer);rows=[]
        for h in (handle-1,handle):
            b=0x5cd418+h*0x58
            rows.append({'handle':h,'name':text(b+0xc,64),'inUse':u(b+8),'evictable':u(b+0x54)})
        return rows
    def navigate(target):
        graph={l['index']:l['neighbors'] for l in PROGRESSION['levels']}
        for _ in range(40):
            row=sample()
            if row['mapSelected']==target:return row
            start=row['mapSelected'];queue=[(start,None)];seen={start};first={}
            while queue:
                node,via=queue.pop(0)
                for direction,nxt in graph[node].items():
                    if nxt in seen:continue
                    seen.add(nxt);first[nxt]=via or direction;queue.append((nxt,first[nxt]))
            assert target in first,f'No map route from {start} to {target}'
            press(DIRECTION_KEYS[first[target]]);time.sleep(.15)
        raise RuntimeError('Map navigation exceeded40 presses')
    def enter_level(scene,label):
        navigate(INDEX[scene]);frame(f'map-{label}-selected')
        press('Return')
        row=wait(lambda s:s['scene']==scene and s['playing'] and s['mapMode']==0 and not s['fadeMode'] and not s['maskActive'] and not s['menuVisible'],45,every=f'{label}-loading')
        return row
    def back_to_map():
        press('Escape');page('pause');select(1);press('Return')
        return wait(lambda s:s['mapMode']==2 and not s['menuVisible'] and not s['transitioning'],10)
    try:
        default=subprocess.check_output(['pactl','get-default-sink'],text=True).strip()
        sink='kao_pass4_'+os.urandom(6).hex()
        module=subprocess.check_output(['pactl','load-module','module-null-sink',f'sink_name={sink}','rate=48000','channels=2','channel_map=front-left,front-right'],text=True).strip()
        report['routing']={'sinkName':sink,'moduleId':module,'defaultSinkBefore':default}
        disc=ROOT/'.local/reference/disc-files';assert (disc/'data').is_dir()
        for name in ('e:','f:'):
            p=PREFIX/'dosdevices'/name;p.unlink();p.symlink_to(disc)
        os.environ.update(PULSE_SINK=sink,DXVK_CONFIG='dxvk.maxFrameRate = 30; d7vk.resolution = unforced')
        launch(args.label,False,desktop='640x480');game_closed=False
        launch_end=time.monotonic()+30
        while not pid and time.monotonic()<launch_end:
            for p in Path('/proc').glob('[0-9]*'):
                try:
                    if (p/'cmdline').read_bytes().split(b'\0')[0]==executable.encode():pid=int(p.name);break
                except OSError:pass
            time.sleep(.025)
        assert pid,'Owned game did not start';report['process']=identity();fd=os.open(f'/proc/{pid}/mem',os.O_RDONLY)
        d=display.Display()
        try:
            while not owned and time.monotonic()<launch_end:
                prop=d.screen().root.get_full_property(d.intern_atom('_NET_CLIENT_LIST'),X.AnyPropertyType)
                for wid in prop.value if prop else []:
                    w=d.create_resource_object('window',int(wid))
                    if str(w.get_wm_name()).startswith('KAOReference'):
                        try:owned=OwnedWindow(int(wid));break
                        except RuntimeError:pass
                time.sleep(.025)
        finally:d.close()
        assert owned,'No active owned reference window';report['window']=owned.inspect()
        # 1. Startup: periodic frames before the in-engine intro capture the Titus splash.
        row=wait(lambda s:(s['filmLoaded'] and s['scene'].startswith('movies/intro')) or (s['scene']=='menu' and s['menuVisible'] and s['menuPage']==PAGES['main']),110,every='startup')
        assert row['mode']==[640,480,32]
        intro_end=min(deadline,time.monotonic()+65)
        while row['scene']!='menu' and time.monotonic()<intro_end:
            assert row['filmLoaded'] and row['scene'].startswith('movies/intro'),'Skip input is restricted to in-engine intro'
            press('Escape');time.sleep(.75);row=sample()
        page('main',15);frame('main-initial')
        if args.section=='boss02':
            select(1);press('Return');page('difficulty');select(1);press('Return')
            wait(lambda s:s['scene']=='level.01' and s['playing'] and s['worldTick']>=300,40)
            back_to_map()
            down('space');time.sleep(.25)
            try:
                for key in ALL_LEVELS:press(key,.15);time.sleep(.1)
            finally:up('space')
            time.sleep(.4);assert all(u(0x645264+i*0x110) for i in range(30)),'AllLevels cheat failed'
            navigate(INDEX['boss.02']);press('Return')
            rows=[];last=None;end=time.monotonic()+40;started=None
            while time.monotonic()<end:
                row=sample(True) if text(0x55a888)=='boss.02' else sample()
                key=(row['scene'],row['worldTick'],row['playing'])
                if row['scene']=='boss.02' and key!=last:rows.append(row);last=key
                if row['scene']=='boss.02' and row['playing'] and row['worldTick']>=40 and started is None:started=time.monotonic()
                if started and time.monotonic()-started>2:break
                time.sleep(.0005)
            (out/'boss02-opening.json').write_text(json.dumps(rows,separators=(',',':'))+'\n')
            report['observations']['boss02Opening']={'rows':len(rows),'firstTick':rows[0]['worldTick'] if rows else None}
            report['completed']=True
            return
        if args.section=='split':
            select(1);press('Return');page('difficulty');select(1);press('Return')
            wait(lambda s:s['scene']=='level.01' and s['playing'] and s['worldTick']>=300,40)
            back_to_map()
            down('space');time.sleep(.25)
            try:
                for key in ALL_LEVELS:press(key,.15);time.sleep(.1)
            finally:up('space')
            time.sleep(.4);assert all(u(0x645264+i*0x110) for i in range(30)),'AllLevels cheat failed'
            enter_level('level.25','level25');time.sleep(1.0)
            def look_frame(name):time.sleep(.25);sample(True);sample(True);time.sleep(.12);return frame(name,sample(True))
            down('KP_0')
            try:
                time.sleep(.6)
                for n in range(16):
                    look_frame(f'look-yaw-{n:02}');press('Left',.36)
                for name,key,seconds in [('pitch-up-2048','Up',.13),('pitch-down-2048','Down',.26),('pitch-down-8192','Down',.6),('pitch-up-8192','Up',1.3)]:
                    press(key,seconds);look_frame('look-'+name)
            finally:up('KP_0')
            report['completed']=True
            for p in LOGS.glob('*.log'):
                if p.stat().st_mtime>=report['process']['startTicks']/os.sysconf('SC_CLK_TCK'):
                    try:report['colorProof']=color_log_proof(p,report['process']['startTicks']);(out/'d7vk.log').write_bytes(p.read_bytes());break
                    except RuntimeError:pass
            return
        # 2. Registry and renderer globals; main-menu Restore Keys.
        report['observations']['soundRegistry']={'torchVariable':'0x58d124','entries':registry(0x58d124)}
        report['observations']['renderer']=dll_globals()
        select(3);press('Return');page('options');select(2);frame('main-options-restore-selected')
        press('Return');time.sleep(1.0);row=sample();frame('main-options-after-restore',row)
        report['observations']['restoreMainMenu']=row;report['checks']['restoreMainMenuStaysOpen']=bool(row['menuVisible']) and row['menuPage']==PAGES['options']
        press('Escape');page('main')
        # 3. New Game; level pause Restore Keys.
        select(1);press('Return');page('difficulty');select(1);press('Return')
        wait(lambda s:s['scene']=='level.01' and s['playing'] and s['worldTick']>=300,40,every='level01-loading')
        time.sleep(.3);press('Escape');page('pause');select(2);press('Return');page('optionsPause');select(2);frame('level-options-restore-selected')
        before=sample();press('Return')
        row=wait(lambda s:not s['menuVisible'] and s['worldTick']>before['worldTick'],5)
        report['observations']['restoreLevelPause']={'before':before,'after':row,'menuEnable':row['menuEnable']};report['checks']['restoreLevelPauseResumes']=True
        # 4. Back To Map; map-pause Restore Keys.
        row=back_to_map();report['observations']['mapAfterBackToMap']=row
        for n in range(3):frame(f'bare-map-{n}');time.sleep(.37)
        press('Escape');page('mapPause');select(3);press('Return');page('optionsMap');select(2);frame('map-options-restore-selected')
        before=sample();press('Return');time.sleep(1.0);after=sample();frame('map-after-restore',after)
        report['observations']['restoreMapPause']={'before':before,'after':after}
        report['checks']['restoreMapPauseObserved']=True
        if after['menuVisible']:press('Escape');time.sleep(.5);press('Escape');wait(lambda s:not s['menuVisible'] and s['mapMode']==2,8)
        # 5. AllLevels cheat; level.25 start.
        down('space');time.sleep(.25)
        try:
            for key in ALL_LEVELS:press(key,.15);time.sleep(.1)
        finally:up('space')
        time.sleep(.4);unlocked=[u(0x645264+i*0x110) for i in range(len(PROGRESSION['levels']))]
        report['observations']['allLevelsCheat']={'unlocked':unlocked,'cheated':u(0x647340)};assert all(unlocked[:30]),'AllLevels cheat did not unlock the thirty regular map levels'  # EXTRA (30) is not unlocked by it
        frame('map-all-levels')
        row=enter_level('level.25','level25')
        for n in range(4):row=frame(f'level25-start-{n}',sample(True));time.sleep(.5)
        report['observations']['level25Start']=row
        # 6. boss.02 push trace.
        back_to_map();row=enter_level('boss.02','boss02')
        frame('boss02-start',sample(True))
        trace=[];last=None;phase='stand';phase_end=time.monotonic()+25;steer_end=None;keys=set()
        def steer(desired):
            nonlocal keys
            for key in sorted(keys-desired):up(key)
            for key in sorted(desired-keys):down(key)
            keys=set(desired)
        try:
            while time.monotonic()<phase_end and time.monotonic()<deadline:
                if not active():raise RuntimeError('Owned reference lost focus during the push trace')
                row=sample(True)
                if row['worldTick']==last:time.sleep(.001);continue
                last=row['worldTick'];trace.append(row)
                boss=max((a for a in row['actors'] if a['flags']&1),key=lambda a:a['radius'],default=None)
                if row['health']<=0 or not row['playing']:break
                if boss and phase=='stand' and boss['radius']>=129.5:phase='steer';steer_end=time.monotonic()+4
                if phase=='steer':
                    dx=boss['position'][0]-row['position'][0];dz=boss['position'][2]-row['position'][2]
                    desired_yaw=round(math.atan2(-dx,-dz)*65536/(2*math.pi))&65535;error=(desired_yaw-row['yaw']+32768)%65536-32768
                    desired=set()
                    if abs(error)>512:desired.add('Right' if error>0 else 'Left')
                    if abs(error)<4096:desired.add('Up')
                    steer(desired)
                    if time.monotonic()>steer_end or boss['radius']<129.5:steer(set());phase='after';phase_end=min(phase_end,time.monotonic()+2)
        finally:steer(set())
        report['observations']['boss02Push']={'phaseReached':phase,'ticks':len(trace)}
        (out/'boss02-push-trace.json').write_text(json.dumps(trace,separators=(',',':'))+'\n')
        for p in LOGS.glob('*.log'):
            if p.stat().st_mtime>=report['process']['startTicks']/os.sysconf('SC_CLK_TCK'):
                try:report['colorProof']=color_log_proof(p,report['process']['startTicks']);(out/'d7vk.log').write_bytes(p.read_bytes());break
                except RuntimeError:pass
        assert report.get('colorProof'),'Missing fresh32bit render proof'
        report['completed']=True
    except BaseException as error:
        report['failure']=repr(error);raise
    finally:
        cleanup_errors=[]
        if owned:
            for c in list(held):
                try:xtest.fake_input(owned.d,X.KeyRelease,c)
                except Exception as error:cleanup_errors.append(repr(error))
            try:owned.d.sync()
            except Exception:pass
        if fd is not None:os.close(fd)
        if pid:
            try:
                if Path(f'/proc/{pid}').exists():
                    identity();os.kill(pid,signal.SIGTERM);end=time.monotonic()+10
                    while Path(f'/proc/{pid}').exists() and time.monotonic()<end:time.sleep(.05)
                game_closed=not Path(f'/proc/{pid}').exists()
            except Exception as error:cleanup_errors.append(repr(error));game_closed=False
        if owned:owned.d.close()
        if game_closed:
            try:
                for p in game.iterdir():
                    if p.is_file() and (p.suffix.lower()=='.sav' or p.name.lower() in ['kao.ini','kao.set']) and p.name not in original:p.unlink()
                for name,data in original.items():(game/name).write_bytes(data)
                for name,target in drives.items():
                    path=PREFIX/'dosdevices'/name
                    if path.is_symlink():path.unlink()
                    path.symlink_to(target)
                report['restored']={name:(game/name).read_bytes()==data for name,data in original.items()}
                report['driveLinksRestored']=all(os.readlink(PREFIX/'dosdevices'/name)==target for name,target in drives.items())
            except Exception as error:cleanup_errors.append(repr(error))
        if module:
            try:subprocess.run(['pactl','unload-module',module],check=True)
            except Exception as error:cleanup_errors.append(repr(error))
        report['protectedAfter']=verify_sources();report['cleanupErrors']=cleanup_errors
        (out/'report.json').write_text(json.dumps(report,indent=2)+'\n')
        print(json.dumps({'completed':report.get('completed',False),'failure':report.get('failure'),'checks':report['checks'],'restored':report.get('restored'),'cleanupErrors':cleanup_errors}))

if __name__=='__main__':main()
