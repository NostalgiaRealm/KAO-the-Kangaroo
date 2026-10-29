#!/usr/bin/env python3
"""Send one bounded key hold to the owned reference; sample its memory read-only.
Use an untraced reference process with its window focused and exclusive keyboard access.
This does not reset game state; choose and record the intended initial position first.
"""
from pathlib import Path
import argparse,json,os,struct,time
import pyautogui

FIELDS=[('tick',0x557d3c,'I'),('position',0x578d24,'3f'),('yaw',0x578d1e,'H'),('source_anim',0x5660a4,'i'),('target_anim',0x5660ac,'i'),('source_frame',0x578d08,'i'),('target_frame',0x578d0c,'i'),('subtick',0x566b40,'i'),('health',0x4daad0,'i'),('lives',0x56600c,'i')]
FIELDS += [('camera_position',0x57d768,'3f'),('camera_angles',0x57d774,'3H'),('camera_smooth',0x524920,'3f'),('camera_target',0x5248c0,'3f'),('camera_origin_height',0x5248f8,'f'),('camera_distance',0x5248fc,'f'),('camera_distance_config',0x52489c,'f')]

FIELDS += [('coins',0x566080,'I'),('gloves',0x4daad8,'i'),('checkpoints',0x566b74,'i'),('max_health',0x4daad4,'i'),('placed_checkpoint_active',0x523641,'B'),('placed_checkpoint_position',0x523618,'3f'),('placed_checkpoint_exists',0x523660,'I')]

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--pid',type=int,required=True);ap.add_argument('--key',default='space');ap.add_argument('--hold-ticks',type=int,required=True);ap.add_argument('--seconds',type=float,default=2);ap.add_argument('--label',required=True)
    a=ap.parse_args();root=Path(__file__).resolve().parents[1]
    cmdline=Path(f'/proc/{a.pid}/cmdline').read_bytes().split(b'\0')[0].decode()
    expected=str(root/'.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe')
    if cmdline!=expected:ap.error('PID is not the owned working-copy original game')
    status=Path(f'/proc/{a.pid}/status').read_text()
    tracer=int(next(line.split(':',1)[1] for line in status.splitlines() if line.startswith('TracerPid:')))
    if tracer:ap.error('Game is traced; use an untraced process for timing measurements')
    if not 1<=a.hold_ticks<=500 or not .5<=a.seconds<=10:ap.error('Hold or sample duration outside bounded range')
    if any(c not in 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_' for c in a.label):ap.error('Unsafe label')
    keys=a.key.split(',')
    if any(k not in pyautogui.KEYBOARD_KEYS and k!='kp0' for k in keys):ap.error('Unknown key name')
    from Xlib import display, X, XK
    from Xlib.ext import xtest
    xd=display.Display()
    def keychange(k,pressed):
        if k=='kp0':
            xtest.fake_input(xd, X.KeyPress if pressed else X.KeyRelease, xd.keysym_to_keycode(XK.string_to_keysym('KP_0')));xd.sync()
        elif pressed:pyautogui.keyDown(k)
        else:pyautogui.keyUp(k)
    fd=os.open(f'/proc/{a.pid}/mem',os.O_RDONLY)
    pyautogui.PAUSE=0
    samples=[];events=[];last=None;down=False;up=False;start=time.perf_counter();firsttick=None
    def read():
        d={'wall_seconds':time.perf_counter()-start}
        for n,addr,fmt in FIELDS:
            vs=struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),addr));d[n]=list(vs) if len(vs)>1 else vs[0]
        return d
    try:
        while time.perf_counter()-start<a.seconds:
            row=read()
            if firsttick is None:firsttick=row['tick']
            delta=(row['tick']-firsttick)&0xffffffff
            if not down and delta>=8:
                [keychange(k,True) for k in keys];down=True;events.append(dict(action='keydown',key=a.key,tick=row['tick'],wall_seconds=time.perf_counter()-start))
            if down and not up and ((row['tick']-events[0]['tick'])&0xffffffff)>=a.hold_ticks:
                [keychange(k,False) for k in keys];up=True;events.append(dict(action='keyup',key=a.key,tick=row['tick'],wall_seconds=time.perf_counter()-start))
            if last is not None and row['tick']!=last['tick']:samples.append(last)
            last=row;time.sleep(.0006)
    finally:
        for k in keys:keychange(k,False)
        os.close(fd)
    if last:samples.append(last)
    report=dict(pid=a.pid,cmdline=cmdline,requested_key=a.key,requested_hold_ticks=a.hold_ticks,untraced=True,method='Read-only /proc/PID/mem sampling; last sample per observed game tick; XTest keyboard input; no process pause or patches.',limits='Game process is untraced. Early pre-21:31 measurements had a shared wineserver filesystem trace; subsequent runs have fully untraced game and server. Injected-event delivery may lag by a native tick. Tick/field reads are not atomic as a group. Initial pose and geometry must be checked before comparisons.',events=events,samples=samples)
    out=root/'evidence/reference'/f'{a.label}.json';out.write_text(json.dumps(report,indent=2)+'\n')
    y0=samples[0]['position'][1];peak=max(samples,key=lambda s:s['position'][1]);air=[s for s in samples if s['position'][1]>y0+.1]
    print(json.dumps(dict(path=str(out),events=events,samples=len(samples),baseline_y=y0,apex_y=peak['position'][1],rise=peak['position'][1]-y0,apex_tick=peak['tick'],air_first=air[0]['tick'] if air else None,air_last=air[-1]['tick'] if air else None),indent=2))
if __name__=='__main__':main()
