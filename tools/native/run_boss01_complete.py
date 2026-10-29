#!/usr/bin/env python3
"""Ordinary Boss1 map entry, bounded three-hit observer, then input-free exit tail.

Requires an already running owned640x480x32 clone on its verified Boss1 map.
Does not launch, install saves, focus windows or write native process memory.
Only Return enters the map selection; Escape pauses after a failed attempt.
"""
import argparse
import json
import os
from pathlib import Path
import re
import struct
import sys
import time
import traceback

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from tools.native.capture_player_controls import OwnedWindow, process_identity, GAME, ROOT, digest
from tools.native.capture_boss01_first_cycle import sample_native, main as capture_hits

MAP_FIELDS = {'mapMode':0x6473cc, 'selectedMapLevel':0x6473c4,
              'mapRecordCount':0x6473c0, 'activeLevel':0x55819c,
              'pendingSceneState':0x557d38, 'gameplay':0x55b07c,
              'health':0x4daad0, 'hits':0x523860, 'requiredHits':0x4cf1a0,
              'winLock':0x5238ac, 'celebration':0x52389c,
              'width':0x4d344c, 'height':0x4d3450, 'bpp':0x4d3454}


def tail_sample(pread):
    def integer(address):
        return struct.unpack('<i',pread(4,address))[0]
    row = {'worldTick':integer(0x557d3c), **{k:integer(a) for k,a in MAP_FIELDS.items()}}
    row['scene'] = pread(64,0x55a888).split(b'\0')[0].decode('ascii',errors='replace')
    row['actorCount'] = integer(0x513c30)
    if row['scene'] == 'boss.01' and row['actorCount'] == 2:
        try:row['actors'] = sample_native(pread)
        except RuntimeError as error:
            if 'Expected two Boss1 actors' not in str(error):raise
            row['actorTransitionRead'] = str(error)
    if row['mapRecordCount'] == 31:
        row['unlocked'] = [integer(0x645264+i*0x110) for i in range(31)]
    row.update(tickAfter=integer(0x557d3c),wallUnix=time.time())
    return row


def main(argv=None):
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--pid',type=int,required=True)
    parser.add_argument('--window',type=lambda v:int(v,0),required=True)
    parser.add_argument('--label',required=True)
    parser.add_argument('--d7vk-log',type=Path,required=True)
    args=parser.parse_args(argv)
    if not re.fullmatch(r'[A-Za-z0-9_-]+',args.label):parser.error('Unsafe unique label')
    output=ROOT/'evidence/reference'/f'{args.label}-wrapper.json'
    tail_path=output.with_name(f'{args.label}-exit-tail.jsonl')
    result_save=output.with_name(f'{args.label}-result-current.sav')
    if any(p.exists() for p in (output,tail_path,result_save,output.with_name(f'{args.label}.json'))):parser.error('Use a fresh evidence label')
    report={'scope':'Ordinary Return from verified Boss1 map, existing radial controls to three accepted hits, then input-free observation of death/celebration/normal map. No native-memory writes, save installation or focus changes. Separate prior browser-earned save fixture does not establish native-earned campaign progression.',
            'startedUnix':time.time(),'pid':args.pid,'window':hex(args.window),'readySamples':[],
            'bounds':{'hits':3,'controlSeconds':50,'controlTicks':5500,'idleSeconds':10,'entrySeconds':12,'exitTailSeconds':12},
            'tailFields':{k:hex(a) for k,a in MAP_FIELDS.items()},'toolSources':{}}
    window=fd=journal=None;code=1;ui_held=set()
    try:
        from Xlib import X,XK
        from Xlib.ext import xtest
        identity=process_identity(args.pid);report['process']=identity
        window=OwnedWindow(args.window);fd=os.open(f'/proc/{args.pid}/mem',os.O_RDONLY)
        read=lambda size,address:os.pread(fd,size,address)
        def verify():
            window.inspect()
            if process_identity(args.pid)!=identity:raise RuntimeError('Owned process identity changed')
        def press(name):
            verify();key=window.d.keysym_to_keycode(XK.string_to_keysym(name))
            bitmap=window.d.query_keymap()
            if not key or bitmap[key//8]&(1<<(key%8)):raise RuntimeError('UI key absent/already held')
            try:
                ui_held.add(key);xtest.fake_input(window.d,X.KeyPress,key);window.d.sync();time.sleep(.12)
            finally:
                xtest.fake_input(window.d,X.KeyRelease,key);window.d.sync();ui_held.discard(key)
        before=report['mapBefore']=tail_sample(read)
        if before['mapMode']!=2 or before['selectedMapLevel']!=6 or before['mapRecordCount']!=31 or before.get('unlocked',[0]*31)[6]!=1:
            raise RuntimeError('Expected ordinary unlocked Boss1 map selection6')
        if [before[k] for k in ('width','height','bpp')]!=[640,480,32]:raise RuntimeError('Map display is not640x480x32')
        report['enterRequestUnix']=time.time();press('Return');deadline=time.monotonic()+12
        while time.monotonic()<deadline:
            verify()
            try:row=sample_native(read)
            except RuntimeError as error:
                if 'Expected two Boss1 actors' not in str(error):raise
                time.sleep(.004);continue
            compact={k:row[k] for k in ('scene','worldTick','gameplay','pendingSceneState','health','lives','hits','grounded','sourceAnimation','targetAnimation')}
            compact['actors']=[{'type':a['specialType'],'state':a['state']} for a in row['actors']]
            if not report['readySamples'] or compact!=report['readySamples'][-1]:report['readySamples'].append(compact)
            if row['scene']=='boss.01' and row['gameplay']==1 and row['pendingSceneState']==0 and row['grounded'] and row['sourceAnimation']==row['targetAnimation']==2:
                if row['health']!=100 or row['hits'] or any(a['state'] not in (1,8) for a in row['actors']):raise RuntimeError('Fresh settled state was not reached before combat')
                report['controllerStartUnix']=time.time()
                code=capture_hits(['--pid',str(args.pid),'--window',hex(args.window),'--label',args.label,'--strategy','radial',
                                  '--target-hits','3','--seconds','50','--max-ticks','5500','--d7vk-log',str(args.d7vk_log)])
                report['controllerReturnUnix']=time.time();report['controllerExit']=code;break
            time.sleep(.004)
        else:raise RuntimeError('Fresh entry deadline expired')
        if code:raise RuntimeError('Bounded hit observer did not reach three hits')
        hit_report=json.loads(output.with_name(f'{args.label}.json').read_text())
        final=hit_report['lastObservation']
        if final['hits']!=3 or final['requiredHits']!=3 or not hit_report['cleanup'].get('allOwnedKeysReleased'):raise RuntimeError('Third-hit/key-release admission failed')
        report['thirdHit']={k:final[k] for k in ('worldTick','hits','requiredHits','health','celebration','winLock')}
        report['thirdHit']['bossState']=next(a for a in final['actors'] if a['specialType']==6)['state']
        report['tailStartUnix']=time.time();journal=tail_path.open('x',buffering=1)
        deadline=time.monotonic()+12;sequence=0;map_since=None
        while time.monotonic()<deadline:
            verify();row=tail_sample(read);row['sequence']=sequence;sequence+=1
            journal.write(json.dumps(row)+'\n');report['tailLast']=row
            if [row[k] for k in ('width','height','bpp')]!=[640,480,32]:raise RuntimeError('Display changed during exit tail')
            if row['health']!=100:raise RuntimeError('Health changed during input-free victory tail')
            if row['celebration']:report.setdefault('celebrationObserved',{'worldTick':row['worldTick'],'wallUnix':row['wallUnix']})
            complete=(row['mapMode']==2 and row['selectedMapLevel']==7 and row['mapRecordCount']==31 and row.get('unlocked',[0]*31)[7]==1)
            if complete:
                if map_since is None:map_since=time.monotonic()
                if time.monotonic()-map_since>=.1:
                    if 'celebrationObserved' not in report:raise RuntimeError('Map reached but celebration was not observed')
                    report['mapAfter']=row;result_save.write_bytes((GAME/'current.sav').read_bytes());report['resultSave']={'path':str(result_save),'bytes':result_save.stat().st_size,'sha256':digest(result_save)}
                    report['success']=True;code=0;break
            else:map_since=None
            time.sleep(.008)
        else:raise RuntimeError('Input-free defeat/exit tail deadline expired')
        report['tailSamples']=sequence
    except Exception as error:
        report['error']=repr(error);report['traceback']=traceback.format_exc();code=1
    finally:
        if journal:journal.close()
        if window:
            try:
                for key in ui_held:xtest.fake_input(window.d,X.KeyRelease,key)
                window.d.sync();ui_held.clear()
                if not report.get('success'):
                    report['pauseRequestUnix']=time.time();press('Escape');report['pauseSent']=True
            except Exception as error:report['cleanupError']=repr(error)
            window.d.close()
        if fd is not None:os.close(fd)
        report['endedUnix']=time.time();report['runtimeLeftRunning']=True
        for file in ('tools/native/run_boss01_complete.py','tools/native/capture_boss01_first_cycle.py','tools/native/capture_player_controls.py','tools/native/boss01_radial_controller.py'):
            report['toolSources'][file]=digest(ROOT/file)
        output.write_text(json.dumps(report,indent=2)+'\n')
        print(json.dumps({k:report[k] for k in ('success','error','thirdHit','resultSave','controllerExit') if k in report}))
    return code


if __name__=='__main__':raise SystemExit(main())
