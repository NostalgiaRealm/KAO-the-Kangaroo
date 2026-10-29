#!/usr/bin/env python3
"""Bounded keyboard steering in the owned original clone; memory reads only."""
from pathlib import Path
import argparse,json,math,os,struct,time
from Xlib import display,X,XK
from Xlib.ext import xtest

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--pid',required=True,type=int);ap.add_argument('--seconds',default=12,type=float)
    ap.add_argument('--x',required=True,type=float);ap.add_argument('--z',required=True,type=float)
    ap.add_argument('--label',required=True);ap.add_argument('--attack-vulnerable',action='store_true')
    ap.add_argument('--lure-anvil',action='store_true',help='Approach boss, retreat under anvil, then dodge before falling')
    ap.add_argument('--boss-index',type=int,default=1,help='Native actor index; boss1=1, boss4=0')
    a=ap.parse_args();root=Path(__file__).resolve().parents[1]
    expected=str(root/'.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe')
    if Path(f'/proc/{a.pid}/cmdline').read_bytes().split(b'\0')[0].decode()!=expected:ap.error('Not the owned original clone')
    if not 1<=a.seconds<=30:ap.error('Bounded duration must be1..30seconds')
    if not 0<=a.boss_index<256:ap.error('Boss index must be0..255')
    if any(c not in 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_' for c in a.label):ap.error('Unsafe label')
    tracer=int(next(x.split(':',1)[1] for x in Path(f'/proc/{a.pid}/status').read_text().splitlines() if x.startswith('TracerPid:')))
    if tracer:ap.error('Detach debugger before input capture')
    fd=os.open(f'/proc/{a.pid}/mem',os.O_RDONLY);xd=display.Display();held=set();events=[];samples=[];last_tick=None;start=time.perf_counter();phase='lure' if a.lure_anvil else 'target';dodge_target=None
    codes={key:xd.keysym_to_keycode(XK.string_to_keysym(name)) for key,name in [('up','Up'),('left','Left'),('right','Right'),('ctrl','Control_L')]}
    def read(address,fmt):
        v=struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),address));return v[0] if len(v)==1 else list(v)
    def keys(desired,tick):
        nonlocal held
        for key in sorted(held^desired):
            pressed=key in desired;xtest.fake_input(xd,X.KeyPress if pressed else X.KeyRelease,codes[key]);events.append({'tick':tick,'wallSeconds':time.perf_counter()-start,'key':key,'action':'down' if pressed else 'up'})
        held=desired;xd.sync()
    try:
        while time.perf_counter()-start<a.seconds:
            tick=read(0x557d3c,'I')
            if tick==last_tick:time.sleep(.001);continue
            last_tick=tick;position=read(0x578d24,'3f');yaw=read(0x578d1e,'H');health=read(0x4daad0,'i')
            boss_state=read(0x513c40+a.boss_index*0x2e0+0x60,'B');boss_position=read(0x513c40+a.boss_index*0x2e0+8,'3f')
            target=[a.x,a.z];attacking=a.attack_vulnerable and boss_state==0x41
            anvil_state=read(0x513c40+0x60,'B');anvil_wait=read(0x513c40+0x258,'i')
            if a.lure_anvil:
                bx,bz=boss_position[0]-a.x,boss_position[2]-a.z;length=math.hypot(bx,bz) or 1
                if phase=='lure':
                    target=[a.x+bx/length*140,a.z+bz/length*140]
                    if boss_state in (2,4):phase='trap';target=[a.x,a.z]
                if phase=='trap' and anvil_state==0x40 and anvil_wait<25:
                    phase='dodge';dodge_target=[a.x-bx/length*80,a.z-bz/length*80]
                if phase=='dodge':
                    target=dodge_target
                    if anvil_state==8:phase='lure'
            if attacking:target=[boss_position[0],boss_position[2]]
            dx=target[0]-position[0];dz=target[1]-position[2];distance=math.hypot(dx,dz)
            desired_yaw=round(math.atan2(-dx,-dz)*65536/(2*math.pi))&65535;error=(desired_yaw-yaw+32768)%65536-32768
            desired=set()
            if health>0 and read(0x55b07c,'I'):
                if abs(error)>512 and distance>10:desired.add('right' if error>0 else 'left')
                if distance>(55 if attacking else 18) and abs(error)<4096:desired.add('up')
                if attacking and distance<100 and abs(error)<4096:desired.add('ctrl')
            keys(desired,tick)
            samples.append({'tick':tick,'wallSeconds':time.perf_counter()-start,'playerPosition':position,'yaw':yaw,'health':health,'bossState':boss_state,'bossPosition':boss_position,'target':target,'phase':phase,'distance':distance,'held':sorted(desired)})
    finally:keys(set(),last_tick);os.close(fd)
    report={'pid':a.pid,'readOnlyMemory':True,'untraced':True,'keyboardMethod':'XTest held arrows; closed-loop steering from sampled position/yaw, not native movement or memory mutation',
        'target':[a.x,a.z],'bossIndex':a.boss_index,'attackVulnerable':a.attack_vulnerable,'lureAnvil':a.lure_anvil,'requestedWallSeconds':a.seconds,'events':events,'samples':samples}
    path=root/'evidence/reference'/(a.label+'.json');path.write_text(json.dumps(report,indent=2)+'\n');print(json.dumps({'path':str(path),'samples':len(samples),'keyEvents':len(events),'minimumDistance':min(s['distance'] for s in samples)}))
if __name__=='__main__':main()
