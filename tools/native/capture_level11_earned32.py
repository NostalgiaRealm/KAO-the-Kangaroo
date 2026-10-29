#!/usr/bin/env python3
"""Bounded native32 Level11 reference from the exact earned Level10 save.

Default is a plan-only inspection. --run requires the caller to hold the shared
reference/UI lease. Saves/configuration/drive links are backed up and restored
only after the exact owned game closes. Original source files remain read-only.
"""
import argparse, hashlib, json, os, signal, struct, subprocess, sys, time
from pathlib import Path
from PIL import Image
from Xlib import X, XK, display
from Xlib.ext import xtest

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT))
from tools.reference_runtime import PREFIX,GAME_REL,LOGS,launch
from tools.native.capture_player_controls import OwnedWindow,process_identity,verify_sources,color_log_proof,FIELDS
from tools.native.earned_entry_profile import load_profile
from tools.native.platform_route_observer import PLATFORMS, load_route as load_platform_route, sample_platforms, run_route as run_platform_route
from tools.native.checkpoint_preview_observer import read_checkpoint, run_preview as run_checkpoint_preview
from tools.native.saved_map_observer import expected_map, read_saved_map, validate_saved_map
PAGES={'main':0x4d5ff8,'difficulty':0x4d6168,'options':0x4d8a18,'controls':0x4d7508,'pause':0x4d8078,'mapPause':0x4d88d0,'save':0x4d8660,'loadMap':0x4d83f0,'load':0x4d8180}
SAVE = ROOT/'evidence/browser/earned-level10-crp-slot0.sav'
SAVE_SHA256 = '27f6b518c097b6b88664cf3ca51ade0965449239c81108f860755a804159c357'
STEPS=['Verify exact earned Level10 save; back up all clone saves/settings/drive links.',
       'Install unchanged earned save as clone Current; observe AVIs and skip only in-engine intro.',
       'Ordinary Continue; verify map selects index10 with544coins and0reserve lives.',
       'Ordinary Enter; capture Level11 loading, entry, and settled presentation.',
       'Optionally perform a bounded prevalidated ordinary-key route; stop on scene, health, pose or timing mismatch.',
       'Close exact owned game; restore all cloned files, drive links and private audio routing.']
ALLOWED_KEYS={'Up','Down','Left','Right','space','Control_L','Alt_L','c','x','z'}

def validate_route(route):
    if route.get('scene') != 'level.11':raise ValueError('Route must begin in level.11')
    steps=route.get('steps',[])
    if not steps or len(steps)>80:raise ValueError('Route needs1..80bounded steps')
    total=0
    for step in steps:
        if not isinstance(step.get('ticks'),int) or not 1<=step['ticks']<=250:raise ValueError('Each step needs1..250ticks')
        keys=step.get('keys',[])
        if not isinstance(keys,list) or len(keys)!=len(set(keys)) or not set(keys)<=ALLOWED_KEYS:raise ValueError('Invalid ordinary keys')
        pose=step.get('startPosition')
        if not isinstance(pose,list) or len(pose)!=3 or not all(isinstance(x,(int,float)) for x in pose):raise ValueError('Each step needs native XYZ startPosition')
        if not 0<step.get('startRadius',0)<=40:raise ValueError('Start radius must be0..40')
        if not isinstance(step.get('minimumY'),(int,float)):raise ValueError('Each step needs minimumY')
        if not isinstance(step.get('health'),int) or not 1<=step['health']<=100:raise ValueError('Each step needs exact health')
        total+=step['ticks']
    if total>3000:raise ValueError('Route exceeds3000ticks; use separate bounded sections')
    return route

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('label');ap.add_argument('--run',action='store_true');ap.add_argument('--route',type=Path)
    ap.add_argument('--profile',type=Path,help='Validated actual Level11 completion profile for Level12 entry')
    ap.add_argument('--platform-route',type=Path,help='Bounded ordinary Level12 route bound to an actual native32 start; requires --profile')
    ap.add_argument('--checkpoint-preview',action='store_true',help='Place the genuine fresh Level11 carried checkpoint through ordinary Return and observe three animation cycles; no movement/retry')
    args=ap.parse_args()
    if args.checkpoint_preview and (args.route or args.profile or args.platform_route):ap.error('--checkpoint-preview is a separate bounded fresh Level11 observation')
    profile=None;save=SAVE;save_sha=SAVE_SHA256;scene='level.11';stage='level11';map_index=10;inventory={'health':100,'coins':544,'lives':0}
    if args.profile:
        profile,save,payload=load_profile(ROOT,args.profile)
        scene=profile['scene'];stage=scene.replace('.','');map_index=profile['mapIndex'];inventory=profile['inventory'];save_sha=profile['saveSha256']
        if args.route:ap.error('Level12 route input requires a separately observed native start; this profile supports stationary capture only')
    else:
        payload=SAVE.read_bytes();assert len(payload)==1296 and hashlib.sha256(payload).hexdigest()==SAVE_SHA256,'Earned save identity mismatch'
    expected_saved_map=expected_map(payload)
    if not args.label.startswith(stage+'-earned32-') or not args.label.replace('-','').isalnum():ap.error(f'Use {stage}-earned32- followed by letters/digits/dashes')
    if args.platform_route and (not profile or args.route):ap.error('--platform-route requires --profile and cannot be combined with --route')
    platform_route=load_platform_route(ROOT,args.platform_route,save_sha) if args.platform_route else None
    route=validate_route(json.loads(args.route.read_text())) if args.route else None
    game=PREFIX/GAME_REL;executable=str(game/'kao.exe')
    protected=verify_sources();assert protected['allUnchanged']
    for p in Path('/proc').glob('[0-9]*'):
        try:
            if (p/'cmdline').read_bytes().split(b'\0')[0]==executable.encode():raise RuntimeError(f'Reference already running: {p.name}')
        except (FileNotFoundError,PermissionError,ProcessLookupError):pass
    steps=STEPS if not profile else [STEPS[0].replace('Level10','Level11'),STEPS[1],f'Ordinary Continue; verify map index{map_index} and bound earned inventory.',f'Ordinary Enter; capture {scene} loading, entry and idle presentation; no movement route.',STEPS[-1]]
    if platform_route:steps=steps[:-1]+['Execute only the bounded ordinary-input platform route from its observed native pose/phase; record support/carry or stop on mismatch.',STEPS[-1]]
    if args.checkpoint_preview:steps=steps[:4]+['Place the genuine carried checkpoint with ordinary Return at settled spawn; retain marker/texture/draw-frame fields and three124-tick cycles without movement or retry.',STEPS[-1]]
    plan={'label':args.label,'save':str(save),'saveSha256':save_sha,'profile':profile,'scene':scene,'expectedInventory':inventory,'provenance':'Browser-earned native-format save transfer, not native-earned prior campaign','route':route,'platformRoute':platform_route,'steps':steps,'maximumSeconds':300,'originalsReadOnly':True,'gameMemory':'O_RDONLY only','referenceDisplay':'640x480x32; D7VK XP;30Hz presentation cap',
          'requiredLease':'No other native reference/UI owner. Paused earned4179 remains untouched.',
          'backup':['all *.sav','kao.ini','kao.set','e:','f:','e::','f::'],'audio':'private48kHz stereo null sink, no default-device change, no microphone/shared-desktop capture'}
    if args.checkpoint_preview:plan['checkpointPreview']={'ordinaryKey':'Return','heldTicks':8,'placementTimeoutTicks':64,'observationTicksAfterCommit':372,'maximumSecondsAfterEntry':12,'noMovementOrRetry':True}
    if not args.run:print(json.dumps(plan,indent=2));return
    out=ROOT/'evidence/reference'/args.label;out.mkdir(exist_ok=False)
    backup=ROOT/'.local/reference'/f'{args.label}-backup';backup.mkdir(exist_ok=False)
    original={p.name:p.read_bytes() for p in game.iterdir() if p.is_file() and (p.suffix.lower()=='.sav' or p.name.lower() in ['kao.ini','kao.set'])}
    for name,data in original.items():(backup/name).write_bytes(data)
    drives={name:os.readlink(PREFIX/'dosdevices'/name) for name in ['e:','f:','e::','f::']}
    (backup/'manifest.json').write_text(json.dumps({'files':{n:hashlib.sha256(b).hexdigest() for n,b in original.items()},'drives':drives},indent=2)+'\n')
    current=next(p for p in game.iterdir() if p.name.lower()=='current.sav')
    report={**plan,'protectedBefore':protected,'frames':[],'keys':[],'samples':[],'routingSamples':[],'checks':{}}
    pid=fd=owned=recorder=log=None;module=None;held=set();game_closed=True
    default=sink=None;deadline=time.monotonic()+300
    def pulse(kind):return json.loads(subprocess.check_output(['pactl','-f','json','list',kind],text=True))
    def identity():
        current=process_identity(pid)
        if report.get('process'):assert current==report['process'],'Owned process identity changed'
        return current
    def sample():
        identity()
        def u(a):return struct.unpack('<I',os.pread(fd,4,a))[0]
        def f(a):return struct.unpack('<f',os.pread(fd,4,a))[0]
        row={'wall':time.time(),'monotonic':time.monotonic(),'scene':os.pread(fd,64,0x55a888).split(b'\0')[0].decode('ascii',errors='replace'),
            'worldTick':u(0x557d3c),'mode':[u(a) for a in (0x4d344c,0x4d3450,0x4d3454)],'filmLoaded':u(0x563d18),'playing':u(0x55b07c),
            'menuVisible':u(0x557d40),'menuPage':u(0x55ac40),'selectedIndex':u(0x55ac3c),'transitioning':u(0x55ac4c),'transitionStart':u(0x55ac50),
            'fadeMode':u(0x55a924)&255,'maskActive':u(0x55aac0),'maskDuration':u(0x55aac4),'maskStartTick':u(0x55aac8),'pauseScriptGate':u(0x5581f0),
            'selectedMapLevel':u(0x6473c4),'activeLevel':u(0x55819c),'coins':u(0x566080),'logo':u(0x4d5d94),'mapMode':u(0x6473cc),'musicVolume':f(0x4d5da4),'effectsVolume':f(0x4d5da0),'brightness':f(0x4d5da8),'gamma':f(0x4d2d4c),'keyCapture':u(0x55ac58)}
        for name,(address,fmt) in FIELDS.items():
            values=struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),address));row[name]=values[0] if len(values)==1 else list(values)
        if row['mapMode']==2 and not row['menuVisible']:
            def read_map(address,fmt):return struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),address))[0]
            row['savedMap']=read_saved_map(read_map)
        if scene=='level.12' and row['scene']==scene and row['playing'] and row['worldTick']>=300:
            def read_platform(address,fmt):
                values=struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),address))
                return values[0] if len(values)==1 else list(values)
            row['platformObservation']=sample_platforms(read_platform,sorted(PLATFORMS))
        if args.checkpoint_preview and row['scene']=='level.11' and row['playing'] and row['worldTick']>=300:
            def read_marker(address,fmt):
                values=struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),address))
                return values[0] if len(values)==1 else list(values)
            row['checkpointObservation']=read_checkpoint(read_marker)
        report['samples'].append(row);return row
    def frame(name,row=None):
        owned.inspect();row=row or sample()
        if (out/(name+'.png')).exists():name=f'{name}-{len(report["frames"]):03}'
        raw=owned.window.get_image(0,0,640,480,X.ZPixmap,0xffffffff)
        Image.frombytes('RGB',(640,480),raw.data,'raw','BGRX').save(out/(name+'.png'))
        report['frames'].append({'file':name+'.png',**row});print(json.dumps({'capture':name,'page':hex(row['menuPage']),'selected':row['selectedIndex'],'logo':row['logo']}),flush=True)
        return row
    def wait(predicate,seconds=8,transition_name=None):
        end=min(deadline,time.monotonic()+seconds);next_frame=0;number=0;lost_focus=None
        while time.monotonic()<end:
            try:owned.inspect()
            except RuntimeError as error:
                if 'not active' not in str(error):raise
                lost_focus=lost_focus or time.monotonic()
                if time.monotonic()-lost_focus>3:raise
                time.sleep(.05);continue
            if lost_focus:
                report.setdefault('passiveFocusWaits',[]).append({'start':lost_focus,'end':time.monotonic()});lost_focus=None
            row=sample()
            if transition_name and row['transitioning'] and time.monotonic()>=next_frame:
                frame(f'{transition_name}-transition-{number}',row);number+=1;next_frame=time.monotonic()+.12
            if predicate(row):return row
            time.sleep(.025)
        raise RuntimeError(f'Timed out waiting; last state {row}')
    def press(key,duration=.09):
        identity();owned.inspect();code=owned.d.keysym_to_keycode(XK.string_to_keysym(key));assert code
        bitmap=owned.d.query_keymap();assert not bitmap[code//8]&(1<<(code%8)),f'Key {key} already held'
        before=sample();held.add(code)
        try:
            xtest.fake_input(owned.d,X.KeyPress,code);owned.d.sync();time.sleep(duration)
        finally:
            xtest.fake_input(owned.d,X.KeyRelease,code);owned.d.sync();held.discard(code)
        time.sleep(.075);after=sample();report['keys'].append({'key':key,'durationSeconds':duration,'before':before,'after':after})
    def page(name,seconds=8):return wait(lambda s:s['menuPage']==PAGES[name] and not s['transitioning'] and s['menuVisible'],seconds,transition_name=name)
    def select(index):
        row=wait(lambda s:not s['transitioning'])
        for _ in range(20):
            if row['selectedIndex']==index:return row
            previous=row['selectedIndex'];press('Down' if previous<index else 'Up');row=sample()
            assert row['selectedIndex']!=previous,f'Cannot select menu row{index}; stopped at{previous}'
        raise RuntimeError('Menu selection exceeded bounded20steps')
    try:
        current.write_bytes(payload)
        assert current.read_bytes()==payload
        default=subprocess.check_output(['pactl','get-default-sink'],text=True).strip()
        sink='kao_submenus_'+os.urandom(6).hex()
        module=subprocess.check_output(['pactl','load-module','module-null-sink',f'sink_name={sink}','rate=48000','channels=2','channel_map=front-left,front-right'],text=True).strip()
        report['routing']={'sinkName':sink,'moduleId':module,'defaultSinkBefore':default}
        disc=ROOT/'.local/reference/disc-files';assert (disc/'data').is_dir()
        for name in ('e:','f:'):
            p=PREFIX/'dosdevices'/name;p.unlink();p.symlink_to(disc)
        os.environ.update(PULSE_SINK=sink,DXVK_CONFIG='dxvk.maxFrameRate = 30')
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
        target=next(s for s in pulse('sinks') if s['name']==sink);assert str(target['owner_module'])==module
        row=wait(lambda s:(s['filmLoaded'] and s['scene'].startswith('movies/intro')) or (s['scene']=='menu' and s['menuVisible'] and s['menuPage']==PAGES['main']),110)
        assert row['mode']==[640,480,32]
        intro_end=min(deadline,time.monotonic()+65)
        while row['scene']!='menu' and time.monotonic()<intro_end:
            assert row['filmLoaded'] and row['scene'].startswith('movies/intro'),'Skip input is restricted to in-engine intro'
            press('Escape');time.sleep(.75);row=sample()
        page('main',15);frame('main-initial')
        streams=[s for s in pulse('sink-inputs') if s['sink']==target['index']]
        assert all(str(s['properties'].get('application.process.id'))==str(pid) for s in streams),'Foreign stream in private audio sink'
        report['routingSamples'].append(streams)
        command=['ffmpeg','-hide_banner','-n','-f','pulse','-sample_rate','48000','-channels','2','-i',sink+'.monitor','-t','90','-c:a','pcm_s16le',str(out/(stage+'-audio.wav'))]
        log=(out/'ffmpeg.log').open('x');recorder=subprocess.Popen(command,stdout=log,stderr=subprocess.STDOUT);report['audio']={'command':command,'startWall':time.time()}
        select(0);press('Return')
        row=wait(lambda s:s['mapMode']==2 and not s['menuVisible'],20)
        frame('earned-map',row)
        assert row['selectedMapLevel']==map_index, 'Expected bound earned map selection'
        validate_saved_map(row['savedMap'],expected_saved_map)
        report['mapBoundary']={'selectedMapLevel':row['selectedMapLevel'],'coins':row['savedMap']['coins'],'lives':row['savedMap']['lives'],'savedMap':row['savedMap'],'expectedSaveContext':expected_saved_map,'playerGlobalsBeforeEntry':{'coins':row['coins'],'lives':row['lives']}}
        report['checks']['loadedMapMatchesGenuineSave']=True
        press('Return')
        row=wait(lambda s:s['scene']==scene and s['playing'] and s['worldTick']>=300,30)
        frame(stage+'-entry',row)
        assert all(row[key]==value for key,value in inventory.items()),'Unexpected earned-entry inventory'
        report['checks']['earnedEntry']=True
        # Native XYZ is retained unchanged. Browser comparisons must reflect Z.
        # No simulation pause, teleport, state injection or runtime memory writes.
        if route:
            for index,step in enumerate(route['steps']):
                row=sample();owned.inspect()
                assert row['scene']=='level.11' and row['playing'] and not row['menuVisible'],'Route scene changed'
                distance=sum((a-b)**2 for a,b in zip(row['position'],step['startPosition']))**.5
                assert distance<=step['startRadius'],f'Route start mismatch at{index}: {distance}'
                assert row['health']==step['health'],'Unexpected health before step'
                start_tick=row['worldTick'];previous=start_tick;step_start=time.monotonic()
                codes=[owned.d.keysym_to_keycode(XK.string_to_keysym(key)) for key in step['keys']]
                bitmap=owned.d.query_keymap()
                assert all(code and not bitmap[code//8]&(1<<(code%8)) for code in codes),'Key already held'
                try:
                    for code in codes:held.add(code);xtest.fake_input(owned.d,X.KeyPress,code)
                    owned.d.sync()
                    while row['worldTick']-start_tick<step['ticks']:
                        assert time.monotonic()<min(deadline,step_start+15),'Bounded route timeout'
                        owned.inspect();row=sample()
                        assert row['scene']=='level.11' and row['playing'] and not row['menuVisible'],'Scene transitioned; retain evidence and stop'
                        assert row['health']==step['health'] and row['position'][1]>=step['minimumY'],'Damage/fall guard stopped route'
                        assert 0<=row['worldTick']-previous<=12,'Tick rewind or observation gap'
                        previous=row['worldTick'];time.sleep(.004)
                finally:
                    for code in codes:xtest.fake_input(owned.d,X.KeyRelease,code);held.discard(code)
                    owned.d.sync()
                report['keys'].append({'routeStep':index,'keys':step['keys'],'startTick':start_tick,'endTick':row['worldTick']})
                frame(f'route-{index:02}',row)
        elif platform_route or args.checkpoint_preview:
            def release_route_keys():
                for code in list(held):
                    xtest.fake_input(owned.d,X.KeyRelease,code);held.discard(code)
                owned.d.sync()
            def set_route_keys(names):
                owned.inspect();desired={owned.d.keysym_to_keycode(XK.string_to_keysym(name)) for name in names}
                assert all(desired),'Missing ordinary keycode'
                for code in held-desired:xtest.fake_input(owned.d,X.KeyRelease,code)
                held.intersection_update(desired)
                bitmap=owned.d.query_keymap()
                for code in desired-held:
                    assert not bitmap[code//8]&(1<<(code%8)),'A route key is already held'
                    held.add(code);xtest.fake_input(owned.d,X.KeyPress,code)
                owned.d.sync()
            if platform_route:
                observed=run_platform_route(platform_route,sample,owned.inspect,set_route_keys,release_route_keys,time.sleep,time.monotonic,deadline)
                rows=observed.pop('samples');report['platformRouteResult']={**observed,'sampleCount':len(rows),'startTick':rows[0]['worldTick'],'endTick':rows[-1]['worldTick']}
                frame(stage+'-platform-observed')
            else:
                report['checkpointPreviewResult']=run_checkpoint_preview(sample,owned.inspect,set_route_keys,release_route_keys,frame,time.sleep,time.monotonic,deadline)
                report['checks']['ordinaryCheckpointPlacementAndObservation']=True
        else:
            wait(lambda s:s['scene']==scene and s['worldTick']>=1000,15)
            row=frame(stage+'-settled')
            assert all(row[key]==value for key,value in inventory.items()),'Inventory changed during stationary observation'
        report['checks']['mode32']=sample()['mode']==[640,480,32]
        for p in LOGS.glob('*.log'):
            if p.is_file():
                try:report['colorProof']=color_log_proof(p,report['process']['startTicks']);(out/'d7vk.log').write_bytes(p.read_bytes());break
                except RuntimeError:pass
        assert report.get('colorProof'),'Missing fresh32bit render proof'
        assert all(report['checks'].values()),'A source-derived behavior differed; retained captures require review'
        report['completed']=True
    except BaseException as error:
        report['failure']=repr(error);raise
    finally:
        cleanup_errors=[]
        if owned:
            for code in held:
                try:xtest.fake_input(owned.d,X.KeyRelease,code)
                except Exception as error:cleanup_errors.append(repr(error))
            try:owned.d.sync()
            except Exception:pass
        if recorder:
            if recorder.poll() is None:recorder.send_signal(signal.SIGINT)
            try:recorder.wait(timeout=10)
            except subprocess.TimeoutExpired:recorder.kill();recorder.wait()
            report['audio'].update(endWall=time.time(),exitCode=recorder.returncode)
        if log:log.close()
        if fd is not None:os.close(fd)
        if not pid and not game_closed:
            candidates=[]
            for process in Path('/proc').glob('[0-9]*'):
                try:
                    if (process/'cmdline').read_bytes().split(b'\0')[0]==executable.encode():candidates.append(int(process.name))
                except OSError:pass
            if len(candidates)==1:pid=candidates[0]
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
        else:cleanup_errors.append('Exact owned game not proven closed; files intentionally not restored while live. Backup path: '+str(backup))
        if module:
            try:
                own=next((r for r in [line.split('\t') for line in subprocess.check_output(['pactl','list','short','modules'],text=True).splitlines()] if r[0]==module),None)
                assert own and own[1]=='module-null-sink' and f'sink_name={sink}' in own[2]
                subprocess.run(['pactl','unload-module',module],check=True)
                report['sinkRemoved']=all(s['name']!=sink for s in pulse('sinks'))
                report['defaultSinkUnchanged']=subprocess.check_output(['pactl','get-default-sink'],text=True).strip()==default
            except Exception as error:cleanup_errors.append(repr(error))
        report['protectedAfter']=verify_sources();report['cleanupErrors']=cleanup_errors
        (out/'report.json').write_text(json.dumps(report,indent=2)+'\n')
        if cleanup_errors:raise RuntimeError('Cleanup incomplete: '+'; '.join(cleanup_errors))
    print(out,flush=True)

if __name__=='__main__':main()
