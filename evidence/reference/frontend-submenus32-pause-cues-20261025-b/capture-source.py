#!/usr/bin/env python3
"""Bounded native32 submenu reference using ordinary keys and read-only memory.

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
PAGES={'main':0x4d5ff8,'difficulty':0x4d6168,'options':0x4d8a18,'optionsPause':0x4d8bb8,'controls':0x4d7508,'pause':0x4d8078,'mapPause':0x4d88d0,'save':0x4d8660,'loadMap':0x4d83f0,'load':0x4d8180}
STEPS=['Observe all startup AVIs without skip input; skip only the in-engine intro.',
       'Options, Controls initial Menu selection, Music/Sound sliders and Brightness focus.',
       'Difficulty initial Normal and cached Easy after ordinary Escape/re-entry.',
       'Normal New Game, level pause, Back To Map, map pause.',
       'Save one temporary clone-only named slot; load it normally; return to main menu.',
       'Main-menu Load dialog then Escape; close owned process and restore clone files/links/audio.']

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('label');ap.add_argument('--run',action='store_true');ap.add_argument('--section',choices=['all','gameplay','pause-audio','pause-cues'],default='all')
    args=ap.parse_args()
    if not args.label.startswith('frontend-submenus32-') or not args.label.replace('-','').isalnum():ap.error('Use frontend-submenus32- followed by letters/digits/dashes')
    game=PREFIX/GAME_REL;executable=str(game/'kao.exe')
    protected=verify_sources();assert protected['allUnchanged']
    for p in Path('/proc').glob('[0-9]*'):
        try:
            if (p/'cmdline').read_bytes().split(b'\0')[0]==executable.encode():raise RuntimeError(f'Reference already running: {p.name}')
        except (FileNotFoundError,PermissionError,ProcessLookupError):pass
    plan={'label':args.label,'section':args.section,'steps':STEPS,'maximumSeconds':240,'originalsReadOnly':True,'gameMemory':'O_RDONLY only','referenceDisplay':'640x480x32; D7VK XP;30Hz presentation cap',
          'requiredLease':'No other native reference/UI owner. Paused earned4179 remains untouched.',
          'backup':['all *.sav','kao.ini','kao.set','e:','f:','e::','f::'],'audio':'private48kHz stereo null sink, no default-device change, no microphone/shared-desktop capture'}
    if args.section in ('pause-audio','pause-cues'):plan['steps']=[STEPS[0],'Ordinary New Game / Normal; wait past fade/mask with grounded living hero.','Observe5seconds active,8seconds ordinary pause,5seconds resumed; retain private audio and clocks.',STEPS[-1].replace('Main-menu Load dialog then Escape; ','')]
    if args.section=='pause-cues':plan['steps'][2]='Observe paused silence, Down/Up navigation, paused Options and Music/Sound preview selection, then Resume; retain private audio and clocks.'
    if not args.run:print(json.dumps(plan,indent=2));return
    out=ROOT/'evidence/reference'/args.label;out.mkdir(exist_ok=False)
    (out/'capture-source.py').write_bytes(Path(__file__).read_bytes())
    backup=ROOT/'.local/reference'/f'{args.label}-backup';backup.mkdir(exist_ok=False)
    original={p.name:p.read_bytes() for p in game.iterdir() if p.is_file() and (p.suffix.lower()=='.sav' or p.name.lower() in ['kao.ini','kao.set'])}
    for name,data in original.items():(backup/name).write_bytes(data)
    drives={name:os.readlink(PREFIX/'dosdevices'/name) for name in ['e:','f:','e::','f::']}
    (backup/'manifest.json').write_text(json.dumps({'files':{n:hashlib.sha256(b).hexdigest() for n,b in original.items()},'drives':drives},indent=2)+'\n')
    report={**plan,'protectedBefore':protected,'frames':[],'keys':[],'samples':[],'routingSamples':[],'checks':{}}
    pid=fd=owned=recorder=log=None;module=None;held=set();game_closed=True
    default=sink=None;deadline=time.monotonic()+240
    def pulse(kind):return json.loads(subprocess.check_output(['pactl','-f','json','list',kind],text=True))
    def identity():
        current=process_identity(pid)
        if report.get('process'):assert current==report['process'],'Owned process identity changed'
        return current
    def sample():
        identity()
        def u(a):return struct.unpack('<I',os.pread(fd,4,a))[0]
        def f(a):return struct.unpack('<f',os.pread(fd,4,a))[0]
        tick_before=u(0x557d3c)
        row={'wall':time.time(),'monotonic':time.monotonic(),'scene':os.pread(fd,64,0x55a888).split(b'\0')[0].decode('ascii',errors='replace'),
            'worldTick':u(0x557d3c),'mode':[u(a) for a in (0x4d344c,0x4d3450,0x4d3454)],'filmLoaded':u(0x563d18),'playing':u(0x55b07c),
            'menuVisible':u(0x557d40),'menuPage':u(0x55ac40),'selectedIndex':u(0x55ac3c),'transitioning':u(0x55ac4c),'transitionStart':u(0x55ac50),
            'fadeMode':u(0x55a924)&255,'maskActive':u(0x55aac0),'maskDuration':u(0x55aac4),'maskStartTick':u(0x55aac8),'pauseScriptGate':u(0x5581f0),
            'logo':u(0x4d5d94),'mapMode':u(0x6473cc),'musicVolume':f(0x4d5da4),'effectsVolume':f(0x4d5da0),'brightness':f(0x4d5da8),'gamma':f(0x4d2d4c),'keyCapture':u(0x55ac58)}
        if args.section in ('pause-audio','pause-cues'):
            for name,(address,fmt) in FIELDS.items():
                values=struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),address));row[name]=values[0] if len(values)==1 else list(values)
            row['tickBefore']=tick_before;row['tickAfter']=u(0x557d3c);row['sameTick']=row['tickBefore']==row['worldTick']==row['tickAfter']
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
        command=['ffmpeg','-hide_banner','-n','-f','pulse','-sample_rate','48000','-channels','2','-i',sink+'.monitor','-t','90','-c:a','pcm_s16le',str(out/'submenu-audio.wav')]
        log=(out/'ffmpeg.log').open('x');recorder=subprocess.Popen(command,stdout=log,stderr=subprocess.STDOUT);report['audio']={'command':command,'startWall':time.time()}
        if args.section=='all':
            select(3);press('Return');page('options');frame('options-default')
            select(1);press('Return');row=page('controls');frame('controls-default',row);report['checks']['controlsDefaultMenu']=row['selectedIndex']==15
            select(1);frame('controls-forward-selected');press('Escape');page('options')
            select(3);frame('music-selected');press('Left',.32);frame('music-adjusted')
            select(4);frame('effects-selected');press('Left',.32);frame('effects-adjusted')
            select(5);frame('brightness-selected');press('Escape');page('main')
            select(1);press('Return');row=page('difficulty');frame('difficulty-default',row);report['checks']['difficultyDefaultNormal']=row['selectedIndex']==1
            select(0);press('Escape');page('main');press('Return');row=page('difficulty');frame('difficulty-reentered',row);report['checks']['difficultyRemembersEasy']=row['selectedIndex']==0
        else:
            select(1);press('Return');page('difficulty')
        select(1);press('Return');wait(lambda s:s['scene']=='level.01' and s['playing'] and s['worldTick']>=300,30)
        if args.section in ('pause-audio','pause-cues'):
            baseline=wait(lambda s:s['grounded'] and s['health']>0 and not s['fadeMode'] and not s['maskActive'],5)
            def phase(name,seconds,paused,expected_page='pause'):
                begin=sample();finish=min(deadline,time.monotonic()+seconds);rows=[]
                while time.monotonic()<finish:
                    owned.inspect();row=sample();rows.append(row)
                    assert row['scene']=='level.01' and row['playing'] and row['mode']==[640,480,32],'Scene/display changed during pause observation'
                    assert row['health']==baseline['health'] and row['lives']==baseline['lives'],'Health/lives changed during pause observation'
                    assert bool(row['menuVisible'])==paused and (not paused or row['menuPage']==PAGES[expected_page]),'Unexpected pause page'
                    if paused:assert row['worldTick']==begin['worldTick'],'World tick advanced during ordinary pause'
                    time.sleep(.025)
                end=sample();report.setdefault('pauseAudioPhases',[]).append({'name':name,'requestedSeconds':seconds,'start':begin,'end':end,'sampleCount':len(rows)})
                frame(name,end)
            phase('active-before',5,False)
            press('Escape');row=page('pause');frame('pause-entered',row)
            phase('ordinary-pause',8 if args.section=='pause-audio' else 2,True)
            if args.section=='pause-cues':
                press('Down');phase('pause-down',2,True)
                press('Up');phase('pause-up',2,True)
                select(2);press('Return');page('optionsPause');phase('paused-options',2,True,'optionsPause')
                select(3);phase('paused-music-selected',3,True,'optionsPause')
                select(4);phase('paused-effects-selected',3,True,'optionsPause')
                select(5);phase('paused-effects-unselected',2,True,'optionsPause')
                press('Escape');page('pause');phase('pause-returned',2,True)
            select(0);press('Return');wait(lambda s:not s['menuVisible'] and s['worldTick']>row['worldTick'],5)
            phase('active-resumed',5,False)
            report['checks']['pauseClockHeld']=True
            report['checks']['resumeClockAdvanced']=report['pauseAudioPhases'][-1]['end']['worldTick']>report['pauseAudioPhases'][-1]['start']['worldTick']
        else:
            time.sleep(.3);press('Escape');row=page('pause');frame('level-pause',row);report['checks']['levelPauseCenter330']=row['logo']==1 and row['selectedIndex']==0
            select(1);press('Return');wait(lambda s:s['mapMode']==2 and not s['menuVisible']);frame('bare-map')
            press('Escape');row=page('mapPause');frame('map-pause',row);report['checks']['mapPauseCenter240']=row['logo']==0 and row['selectedIndex']==0
            select(2);press('Return');page('save');frame('save-default')
            # Prefer an empty named clone slot; overwrite only if all nine exist,
            # after byte-for-byte backup. Both paths restore exact original bytes.
            names={p.name.lower() for p in game.iterdir() if p.is_file() and p.suffix.lower()=='.sav'};slot=next((n for n in range(1,10) if f'kao{n}.sav' not in names),9);report['temporaryNamedSlot']=slot
            select(slot);frame('save-selected');press('Return');wait(lambda s:s['mapMode']==2 and not s['menuVisible'])
            saved=next(p for p in game.iterdir() if p.name.lower()==f'kao{slot}.sav');report['temporarySaveSha256']=hashlib.sha256(saved.read_bytes()).hexdigest()
            press('Escape');page('mapPause');select(1);press('Return');page('loadMap');select(slot);frame('map-load-populated')
            press('Return');wait(lambda s:s['mapMode']==2 and not s['menuVisible']);frame('map-after-load')
            press('Escape');page('mapPause');select(4);press('Return');page('main',20);frame('main-return')
            select(2);press('Return');page('load');select(slot);frame('main-load-populated');press('Escape');page('main')
        for p in LOGS.glob('*.log'):
            if p.stat().st_mtime>=report['process']['startTicks']/os.sysconf('SC_CLK_TCK'):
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
