#!/usr/bin/env python3
"""Bounded native32 sampled-scene/menu audio using ordinary keys and read-only memory.

Default is a plan-only inspection. --run requires the caller to hold the shared
reference/UI lease. Saves/configuration/drive links are backed up and restored
only after the exact owned game closes. Original source files remain read-only.
"""
import argparse, hashlib, json, os, signal, struct, subprocess, sys, time
from pathlib import Path
from PIL import Image
import re
from Xlib import X, XK, display
from Xlib.ext import xtest

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT))
from tools.reference_runtime import PREFIX,GAME_REL,LOGS,launch
from tools.native.audio_mixer_observer import observe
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
    ap.add_argument('label');ap.add_argument('--run',action='store_true');ap.add_argument('--scene',default='menu');ap.add_argument('--music-only',action='store_true',help='Targeted isolated-music follow-up; no effects/action phases')
    args=ap.parse_args()
    manifest=json.loads((ROOT/'evidence/native/audio-parity-fixtures-20261025/manifest.json').read_text())
    fixture=next((r for r in manifest['records'] if r['scene']==args.scene),None)
    if args.scene!='menu' and not fixture:ap.error('Only the frozen audio sample scenes are admitted')
    if not args.label.startswith('audio-sample32-') or not args.label.replace('-','').isalnum():ap.error('Use unique audio-sample32- label')
    args.section='audio-sample'
    game=PREFIX/GAME_REL;executable=str(game/'kao.exe')
    protected=verify_sources();assert protected['allUnchanged']
    for p in Path('/proc').glob('[0-9]*'):
        try:
            if (p/'cmdline').read_bytes().split(b'\0')[0]==executable.encode():raise RuntimeError(f'Reference already running: {p.name}')
        except (FileNotFoundError,PermissionError,ProcessLookupError):pass
    plan={'label':args.label,'scene':args.scene,'musicOnly':args.music_only,'fixture':fixture,'scope':'Isolated synthetic audio reference, not earned progression. Ordinary menus/keys and read-only game memory.','maximumSeconds':300,'originalsReadOnly':True,'gameMemory':'O_RDONLY only','referenceDisplay':'640x480x32; D7VK XP;30Hz presentation cap','audio':'private48k stereo game-only sink; unchanged user default device'}
    if not args.run:print(json.dumps(plan,indent=2));return
    out=ROOT/'evidence/reference'/args.label;out.mkdir(exist_ok=False)
    (out/'capture-source.py').write_bytes(Path(__file__).read_bytes())
    (out/'audio-mixer-observer.py').write_bytes((ROOT/'tools/native/audio_mixer_observer.py').read_bytes())
    backup=ROOT/'.local/reference'/f'{args.label}-backup';backup.mkdir(exist_ok=False)
    original={p.name:p.read_bytes() for p in game.iterdir() if p.is_file() and (p.suffix.lower()=='.sav' or p.name.lower() in ['kao.ini','kao.set'])}
    for name,data in original.items():(backup/name).write_bytes(data)
    drives={name:os.readlink(PREFIX/'dosdevices'/name) for name in ['e:','f:','e::','f::']}
    (backup/'manifest.json').write_text(json.dumps({'files':{n:hashlib.sha256(b).hexdigest() for n,b in original.items()},'drives':drives},indent=2)+'\n')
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
        tick_before=u(0x557d3c)
        row={'wall':time.time(),'monotonic':time.monotonic(),'scene':os.pread(fd,64,0x55a888).split(b'\0')[0].decode('ascii',errors='replace'),
            'worldTick':u(0x557d3c),'selectedMapLevel':u(0x6473c4),'activeLevel':u(0x55819c),'coins':u(0x566080),'mode':[u(a) for a in (0x4d344c,0x4d3450,0x4d3454)],'filmLoaded':u(0x563d18),'playing':u(0x55b07c),
            'menuVisible':u(0x557d40),'menuPage':u(0x55ac40),'selectedIndex':u(0x55ac3c),'transitioning':u(0x55ac4c),'transitionStart':u(0x55ac50),
            'fadeMode':u(0x55a924)&255,'maskActive':u(0x55aac0),'maskDuration':u(0x55aac4),'maskStartTick':u(0x55aac8),'pauseScriptGate':u(0x5581f0),
            'logo':u(0x4d5d94),'mapMode':u(0x6473cc),'musicVolume':f(0x4d5da4),'effectsVolume':f(0x4d5da0),'brightness':f(0x4d5da8),'gamma':f(0x4d2d4c),'keyCapture':u(0x55ac58)}
        if True:
            for name,(address,fmt) in FIELDS.items():
                values=struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),address));row[name]=values[0] if len(values)==1 else list(values)
            row['tickBefore']=tick_before;row['tickAfter']=u(0x557d3c);row['sameTick']=row['tickBefore']==row['worldTick']==row['tickAfter']
        row['mixer']=observe(fd)
        row['tickAfterMixer']=u(0x557d3c);row['mixerSameTick']=row['tickBefore']==row['tickAfterMixer']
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
        if fixture:
            payload=(ROOT/fixture['path']).read_bytes();assert hashlib.sha256(payload).hexdigest()==fixture['sha256']
            current=next(p for p in game.iterdir() if p.name.lower()=='current.sav');current.write_bytes(payload);assert current.read_bytes()==payload
        setpath=next(p for p in game.iterdir() if p.name.lower()=='kao.set')
        setpath.write_bytes(re.sub(rb'MusicVolume[ \t]*=[^\r\n]*',b'MusicVolume          = 1.000000',setpath.read_bytes()))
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
        # Normalize only our freshly created sink and exact owned game streams.
        # Never alter the user's default sink or another application's stream.
        report['routingGainBefore']={'sink':target,'streams':streams}
        subprocess.run(['pactl','set-sink-volume',sink,'100%'],check=True)
        subprocess.run(['pactl','set-sink-mute',sink,'0'],check=True)
        for stream in streams:
            subprocess.run(['pactl','set-sink-input-volume',str(stream['index']),'100%'],check=True)
            subprocess.run(['pactl','set-sink-input-mute',str(stream['index']),'0'],check=True)
        target=next(s for s in pulse('sinks') if s['name']==sink)
        streams=[s for s in pulse('sink-inputs') if s['sink']==target['index']]
        assert streams and all(str(s['properties'].get('application.process.id'))==str(pid) for s in streams)
        assert all(not s['mute'] and all(v['value']==65536 for v in s['volume'].values()) for s in [target,*streams])
        report['routingGainAtCapture']={'sink':target,'streams':streams} 
        command=['ffmpeg','-hide_banner','-n','-f','pulse','-sample_rate','48000','-channels','2','-i',sink+'.monitor','-t','180','-c:a','pcm_s16le',str(out/'submenu-audio.wav')]
        log=(out/'ffmpeg.log').open('x');recorder=subprocess.Popen(command,stdout=log,stderr=subprocess.STDOUT);report['audio']={'command':command,'startWall':time.time()}
        def phase(name,seconds,expected_scene=None):
            begin=sample();finish=min(deadline,time.monotonic()+seconds);rows=[]
            while time.monotonic()<finish:
                owned.inspect();row=sample();rows.append(row)
                assert row['mode']==[640,480,32],'Display changed'
                if expected_scene:
                    assert row['scene']==expected_scene,'Scene changed'
                    if expected_scene!='menu':assert row['playing'] and not row['menuVisible'],'Gameplay context changed'
                    if expected_scene!='menu':assert row['health']>0 and row['lives']==3,'Death/life boundary; retain partial audio'
                time.sleep(.025)
            end=sample();report.setdefault('audioPhases',[]).append({'name':name,'requestedSeconds':seconds,'start':begin,'end':end,'sampleCount':len(rows)})
            frame(name,end)
        def slider(index,target_value):
            select(index);field='musicVolume' if index==3 else 'effectsVolume';begin=sample()
            # Native slider uses float32 .01 per presentation poll. Match the
            # reachable value, recording its actual float rather than patching it.
            for attempt in range(4):
                value=sample()[field]
                if (value==target_value if target_value in (0,1) else abs(value-target_value)<.005):break
                direction=1 if target_value>value else -1;key='Right' if direction>0 else 'Left'
                code=owned.d.keysym_to_keycode(XK.string_to_keysym(key));owned.inspect()
                assert not owned.d.query_keymap()[code//8]&(1<<(code%8))
                held.add(code);xtest.fake_input(owned.d,X.KeyPress,code);owned.d.sync();end=min(deadline,time.monotonic()+8)
                try:
                    while time.monotonic()<end:
                        value=struct.unpack('<f',os.pread(fd,4,0x4d5da4 if index==3 else 0x4d5da0))[0]
                        if (value==target_value if target_value in (0,1) else direction*(value-target_value)>=-.004):break
                        time.sleep(.002)
                    else:raise RuntimeError('Slider timed out')
                finally:xtest.fake_input(owned.d,X.KeyRelease,code);owned.d.sync();held.discard(code)
                time.sleep(.1)
            row=sample();assert abs(row[field]-target_value)<.005,f'Slider target unreachable: {row[field]}'
            report.setdefault('sliderChanges',[]).append({'field':field,'target':target_value,'actual':row[field],'before':begin,'after':row})
            return row
        assert abs(sample()['musicVolume']-1)<1e-6 and abs(sample()['effectsVolume']-1)<1e-6
        if args.scene=='menu':
            phase('menu-baseline-1-1',6,'menu')
            select(3);press('Return');page('options')
            slider(4,0);select(5);phase('music-only-1',6,'menu')
            slider(3,.5);select(5);phase('music-only-half',6,'menu')
            slider(3,0);select(5);phase('both-zero',2,'menu')
            for gain,label in [(1,'full'),(.5,'half')]:
                slider(4,gain);phase('sfx-preview-'+label,3,'menu')
                select(5);phase('sfx-preview-stopped-'+label,1,'menu')
                # Four isolated ordinary arrow cues between Brightness and Menu.
                for n,key in enumerate(['Down','Up','Down','Up']):
                    press(key);phase(f'sfx-navigation-{label}-{n}',1,'menu')
            slider(4,0);select(5);phase('both-zero-final',2,'menu')
            report['checks']['menuLevelsRecorded']=True
        else:
            if args.music_only:
                select(3);press('Return');page('options');slider(4,0);press('Escape');page('main')
                assert sample()['effectsVolume']==0 and sample()['musicVolume']==1,'Music-only settings not established'
            select(0);press('Return');row=wait(lambda s:s['mapMode']==2 and not s['menuVisible'],20)
            frame('fixture-map',row);assert row['selectedMapLevel']==fixture['index'],'Synthetic saved map selection differs' # Player inventory is initialized only on gameplay entry.
            press('Return');row=wait(lambda s:s['scene']==args.scene and s['playing'] and s['worldTick']>=300 and not s['fadeMode'] and not s['maskActive'],35)
            frame('scene-entry',row);assert row['lives']==3 and row['coins']==0,'Unexpected scene-entry inventory';report['checks']['syntheticFixtureEntry']=True
            if args.music_only:
                phase('stationary-music-only',10,args.scene)
                report['checks']['isolatedMusicRecorded']=True
            else:
                phase('stationary-baseline',10,args.scene)
                press('Escape');page('pause');select(2);press('Return');page('optionsPause')
                slider(3,0);press('Escape');page('pause');select(0);press('Return')
                wait(lambda r:r['scene']==args.scene and not r['menuVisible'],5)
                phase('stationary-effects-only',10,args.scene)
                row=sample()
                # Ordinary controls only; attachment may consume/reject these inputs.
                # Actual animation/mixer observations determine whether a cue occurred.
                press('space',.24);phase('after-jump',3,args.scene)
                press('Control_L',.12);phase('after-punch',3,args.scene)
                report['checks']['stationaryAndActionsRecorded']=True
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
