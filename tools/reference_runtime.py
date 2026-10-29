#!/usr/bin/env python3
"""Prepare/run a disposable, original-binary reference without modifying the source prefix."""
from pathlib import Path
import argparse, hashlib, json, os, re, subprocess, time

ROOT = Path(__file__).resolve().parents[1]
SOURCE = Path('/home/rick/Games/kao-original-disc')
ISO = Path('/home/rick/Games/KAO The Kangaroo.iso')
WINE = Path('/home/rick/.local/share/lutris/runners/wine/wine-11.15-amd64/bin/wine')
GAME_REL = Path('drive_c/Program Files (x86)/KAO the Kangaroo')
PREFIX = ROOT / '.local/reference/prefix'
LOGS = ROOT / '.local/reference/logs'
EVIDENCE = ROOT / 'evidence/reference'

def sha256(p):
    h = hashlib.sha256()
    with p.open('rb') as f:
        for block in iter(lambda: f.read(1024*1024), b''): h.update(block)
    return h.hexdigest()

def manifest():
    files = list((SOURCE/GAME_REL).iterdir()) + [SOURCE/p for p in ['user.reg','userdef.reg','system.reg']]
    files += [Path('/home/rick/.local/share/lutris/games/kao-original-disc-1792517108.yml'), Path('/home/rick/.local/share/lutris/runners/wine.yml')]
    return [dict(path=str(p), bytes=p.stat().st_size, sha256=sha256(p)) for p in files if p.is_file()]

def verify():
    before = json.loads((EVIDENCE/'source-before.json').read_text())
    results = [dict(path=r['path'], unchanged=Path(r['path']).is_file() and sha256(Path(r['path'])) == r['sha256']) for r in before]
    (EVIDENCE/'source-preservation.json').write_text(json.dumps(dict(checked_unix=time.time(), all_unchanged=all(r['unchanged'] for r in results), files=results), indent=2)+'\n')
    if not all(r['unchanged'] for r in results): raise SystemExit('Source changes detected; inspect source-preservation.json')
    print(f'All {len(results)} recorded source files unchanged.')

def prepare():
    EVIDENCE.mkdir(parents=True, exist_ok=True)
    if not (EVIDENCE/'source-before.json').exists():
        (EVIDENCE/'source-before.json').write_text(json.dumps(manifest(), indent=2)+'\n')
    if not PREFIX.exists():
        PREFIX.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run(['cp','-a','--reflink=auto',str(SOURCE),str(PREFIX)], check=True)
    if not ISO.is_file(): raise SystemExit(f'Required supplied disc image unavailable: {ISO}')
    # Clone-only correction: inaccessible loop device and stale physical optical path.
    for drive in ['e::', 'f::']:
        target=PREFIX/'dosdevices'/drive
        if target.is_symlink(): target.unlink()
        elif target.exists(): raise SystemExit(f'Refusing to replace non-symlink: {target}')
        target.symlink_to(ISO)
    LOGS.mkdir(parents=True, exist_ok=True)
    print(PREFIX)

def launch(label, trace, contained=False, desktop=None):
    prepare()
    # The user selected the original launcher's 32-bit mode for all subsequent
    # reference runs. Refuse a silently regressed clone, while never changing
    # the original installation or selecting an unconfirmed configuration.
    ini=(PREFIX/GAME_REL/'kao.ini').read_text()
    if not re.search(r'^\s*BPP\s*=\s*32\s*$',ini,re.MULTILINE):
        raise SystemExit('Reference must use the confirmed launcher setting BPP=32. Configure only the copied reference; see docs/reference-environment.md.')
    executable = str(PREFIX/GAME_REL/'kao.exe')
    for procdir in Path('/proc').glob('[0-9]*'):
        try:
            args = (procdir/'cmdline').read_bytes().split(b'\0')
            if args and args[0].decode(errors='replace') == executable:
                raise SystemExit(f'Reference game already running as PID {procdir.name}; close it before launching again.')
        except (PermissionError, FileNotFoundError, ProcessLookupError):
            pass
    env=os.environ.copy()
    env.update(WINEPREFIX=str(PREFIX), DXVK_LOG_PATH=str(LOGS), DXVK_LOG_LEVEL='info', WINEDEBUG='-all', LC_ALL='')
    cmd=[str(WINE),str(PREFIX/GAME_REL/'kao.exe')]
    server=None
    if contained:
        # Separate X server plus Wine desktop: no host desktop focus or mode
        # changes, while keeping the original logical mode and D7VK override.
        readfd,writefd=os.pipe()
        with (LOGS/(label+'-xvfb.log')).open('wb') as out:
            server=subprocess.Popen(['Xvfb','-displayfd',str(writefd),'-screen','0','2560x1440x24','-nolisten','tcp'],
                pass_fds=(writefd,),stdout=out,stderr=subprocess.STDOUT,start_new_session=True)
        os.close(writefd)
        display=os.read(readfd,64).strip().decode('ascii');os.close(readfd)
        if not display or not display.isdecimal():
            server.terminate();raise SystemExit('Contained X server failed to initialize')
        env['DISPLAY']=':'+display
        env.pop('WAYLAND_DISPLAY',None)
        desktop=desktop or '2560x1440'
    if desktop:
        cmd=[str(WINE),'explorer','/desktop=KAOReference,'+desktop,str(PREFIX/GAME_REL/'kao.exe')]
    if trace:
        cmd=['strace','-f','-tt','-o',str(LOGS/(label+'-files.trace')),'-e','trace=openat,newfstatat,readlink']+cmd
    with (LOGS/(label+'.log')).open('wb') as out:
        proc=subprocess.Popen(cmd,cwd=PREFIX/GAME_REL,env=env,stdout=out,stderr=subprocess.STDOUT,start_new_session=True)
    report=dict(pid=proc.pid, started_unix=time.time(),command=cmd,cwd=str(PREFIX/GAME_REL),env={k:env[k] for k in ['WINEPREFIX','DXVK_LOG_PATH','DXVK_LOG_LEVEL','WINEDEBUG','LC_ALL','DISPLAY','DXVK_CONFIG','DXVK_FILTER_DEVICE_NAME'] if k in env})
    if server:report['contained']={'xvfbPid':server.pid,'display':env['DISPLAY'],'wineDesktop':'KAOReference','desktopSize':[2560,1440],'noHostFocus':True}
    if desktop:report['wineDesktop']={'name':'KAOReference','requestedSize':[int(v) for v in desktop.split('x')],'hostDisplay':not contained}
    (EVIDENCE/(label+'-launch.json')).write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report,indent=2))

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('action',choices=['prepare','launch','verify'])
    ap.add_argument('--label',default='reference')
    ap.add_argument('--trace',action='store_true',help='Trace filesystem reads; adds timing overhead, do not use for physics measurements.')
    ap.add_argument('--contained',action='store_true',help='Run on a dedicated Xvfb display and Wine virtual desktop without host focus changes.')
    ap.add_argument('--desktop',help='Use a bounded Wine desktop, e.g. 1280x960; host display unless --contained is also given.')
    a=ap.parse_args()
    if a.action=='verify': verify()
    elif a.action=='prepare': prepare()
    else:
        if not a.label or any(c not in 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_' for c in a.label): ap.error('Label must be letters, digits, dash or underscore')
        if a.desktop:
            parts=a.desktop.split('x')
            if len(parts)!=2 or not all(p.isdecimal() and 320<=int(p)<=4096 for p in parts):ap.error('Desktop must be WIDTHxHEIGHT within320..4096')
        launch(a.label,a.trace,a.contained,a.desktop)
