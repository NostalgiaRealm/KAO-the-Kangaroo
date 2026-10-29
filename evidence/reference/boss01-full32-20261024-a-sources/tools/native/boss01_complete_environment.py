#!/usr/bin/env python3
"""Prepare/restore only the owned Boss1 reference fixture and private audio sink."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import time
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from tools.native.capture_player_controls import ROOT,GAME,PREFIX,digest,verify_sources


def owned_processes():
    rows=[]
    for proc in Path('/proc').glob('[0-9]*'):
        try:
            if ('WINEPREFIX='+str(PREFIX)).encode() in (proc/'environ').read_bytes().split(b'\0'):
                rows.append({'pid':int(proc.name),'command':(proc/'cmdline').read_bytes().split(b'\0')[0].decode(errors='replace')})
        except OSError:pass
    return rows


def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('action',choices=('prepare','restore'));parser.add_argument('--label',required=True);args=parser.parse_args()
    if not re.fullmatch(r'boss01-full32-[A-Za-z0-9_-]+',args.label):parser.error('Unique boss01-full32-* label required')
    if owned_processes():raise RuntimeError('Close owned clone normally before preparation/restoration')
    backup=ROOT/'.local/reference'/f'{args.label}-backup';before=ROOT/'evidence/reference'/f'{args.label}-preservation-before.json';routing=before.with_name(f'{args.label}-audio-routing.json');cleanup=before.with_name(f'{args.label}-cleanup.json')
    if args.action=='prepare':
        if any(p.exists() for p in (backup,before,routing,cleanup)):raise RuntimeError('Evidence label already exists')
        proof=verify_sources()
        if not proof['allUnchanged']:raise RuntimeError('Protected original source changed')
        if not re.search(r'^\s*BPP\s*=\s*32\s*$',(GAME/'kao.ini').read_text(),re.M):raise RuntimeError('Clone launcher must remain32bpp')
        fixture=ROOT/'evidence/reference/boss01-earned-slot6-current.sav'
        if digest(fixture)!='322bd96c2e869062b1d8f46ead134e384f61bdacb61261dbcf71621cd120e47b':raise RuntimeError('Earned fixture changed')
        backup.mkdir();files=[]
        for name in ['kao.ini','kao.set','current.sav',*[f'kao{i}.sav' for i in range(1,10)]]:
            source=GAME/name;entry={'name':name,'exists':source.exists()}
            if source.exists():
                if not source.is_file() or source.is_symlink():raise RuntimeError('Unexpected clone fixture type')
                shutil.copy2(source,backup/name);entry.update(bytes=source.stat().st_size,sha256=digest(source))
                if digest(backup/name)!=entry['sha256']:raise RuntimeError('Backup hash mismatch')
            files.append(entry)
        report={'scope':'Owned clone only, exact browser-earned Level6 fixture. Original installation/prefix and browser profiles are untouched. Back up current/controls/INI and every native named-save slot, including prior absence.',
                'createdUnix':time.time(),'label':args.label,'backup':str(backup),'game':str(GAME),'files':files,'fixture':{'path':str(fixture),'sha256':digest(fixture)},'protectedSources':proof}
        before.write_text(json.dumps(report,indent=2)+'\n')
        default=subprocess.check_output(['pactl','get-default-sink'],text=True).strip();sink='kao_full_'+os.urandom(6).hex()
        module=subprocess.check_output(['pactl','load-module','module-null-sink',f'sink_name={sink}','rate=48000','channels=2','channel_map=front-left,front-right'],text=True).strip()
        route={'createdUnix':time.time(),'sinkName':sink,'monitorName':sink+'.monitor','moduleId':module,'defaultSinkBefore':default,'scope':'Private game-only output monitor; not microphone or shared desktop capture.'}
        routing.write_text(json.dumps(route,indent=2)+'\n')
        shutil.copy2(fixture,GAME/'current.sav')
        if digest(GAME/'current.sav')!=digest(fixture):raise RuntimeError('Fixture copy mismatch')
        print(json.dumps({'before':str(before),'routing':str(routing),'sinkName':sink,'moduleId':module,'sourceFiles':len(proof['files'])}))
    else:
        if cleanup.exists():raise RuntimeError('Restore already recorded')
        report=json.loads(before.read_text());result={'startedUnix':time.time(),'files':[],'ownedProcessesBeforeRestore':owned_processes()}
        for entry in report['files']:
            target=GAME/entry['name']
            if entry['exists']:
                source=backup/entry['name']
                if digest(source)!=entry['sha256']:raise RuntimeError('Backup changed')
                shutil.copy2(source,target);ok=digest(target)==entry['sha256']
            else:
                if target.exists():
                    if not target.is_file() or target.is_symlink():raise RuntimeError('Unexpected created named-save type')
                    target.unlink()
                ok=not target.exists()
            result['files'].append({'name':entry['name'],'restored':ok,'priorExists':entry['exists']})
        if routing.exists():
            route=json.loads(routing.read_text())
            # PipeWire's pactl JSON module rows omit indices. The short listing
            # retains them; match both the saved ID and unique sink argument.
            modules=[]
            for line in subprocess.check_output(['pactl','list','short','modules'],text=True).splitlines():
                columns=line.split('\t')
                if len(columns)>=3:modules.append({'index':columns[0],'name':columns[1],'argument':columns[2]})
            owner=next((m for m in modules if str(m['index'])==str(route['moduleId'])),None)
            if owner and (owner['name']!='module-null-sink' or f"sink_name={route['sinkName']}" not in owner.get('argument','')):raise RuntimeError('Audio module identity changed')
            if owner:subprocess.run(['pactl','unload-module',route['moduleId']],check=True)
            sinks=json.loads(subprocess.check_output(['pactl','-f','json','list','sinks'],text=True));sources=json.loads(subprocess.check_output(['pactl','-f','json','list','sources'],text=True))
            result['sinkRemoved']=all(s['name']!=route['sinkName'] for s in sinks) and all(s['name']!=route['monitorName'] for s in sources)
            result['defaultSinkAfter']=subprocess.check_output(['pactl','get-default-sink'],text=True).strip();result['defaultSinkUnchanged']=result['defaultSinkAfter']==route['defaultSinkBefore']
        result['protectedSources']=verify_sources();result['bpp32']=bool(re.search(r'^\s*BPP\s*=\s*32\s*$',(GAME/'kao.ini').read_text(),re.M));result['endedUnix']=time.time()
        result['allRestored']=all(f['restored'] for f in result['files']) and result['protectedSources']['allUnchanged'] and result['bpp32'] and result.get('sinkRemoved',True) and result.get('defaultSinkUnchanged',True)
        cleanup.write_text(json.dumps(result,indent=2)+'\n');print(json.dumps({'cleanup':str(cleanup),'allRestored':result['allRestored']}))
        if not result['allRestored']:raise RuntimeError('Restoration verification failed')


if __name__=='__main__':main()
