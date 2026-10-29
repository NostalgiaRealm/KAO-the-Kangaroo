#!/usr/bin/env python3
"""Read the owned native process's enemy records without input or memory writes."""
from pathlib import Path
import argparse,json,os,struct,time

FIELDS=[('position',0x08,'3f'),('yawIndex',0x18,'I'),('yawDegrees',0x24,'f'),
    ('motion',0x30,'I'),('frame',0x34,'I'),('sourceMotion',0x3c,'I'),('sourceFrame',0x40,'I'),
    ('pendingSlot',0x44,'I'),('pendingFrame',0x48,'I'),
    ('blendFrames',0x4c,'I'),('blendProgress',0x50,'I'),('cooldown',0x58,'i'),('contactCooldown',0x5c,'i'),
    ('state',0x60,'B'),('speed',0x74,'f'),('speedDelta',0x78,'f'),('pathIndex',0x7c,'i'),
    ('pathFraction',0x80,'f'),('clock',0x128,'I'),('bobScale',0x12c,'f'),('flags',0x140,'I'),('alpha',0x144,'I'),
    ('pathDirection',0x21c,'i'),('blockedTimer',0x220,'i'),('slot',0x228,'I'),('sourceSlot',0x22c,'I'),
    ('chaseBlockedTicksRaw',0x250,'I'),('chaseBlockedTicks',0x2c8,'i'),('randomReady',0x2a4,'I'),('noRespawn',0x2ac,'I'),
    ('pendingFlag',0x2c0,'I'),('avoidTicks',0x2cc,'i'),('avoidAngle',0x2d0,'i'),
    ('bossFade',0x24c,'i'),('bossFadeStart',0x250,'i'),('bossChaseTicks',0x254,'i'),
    ('anvilWait',0x258,'i'),('anvilFloor',0x260,'f'),('anvilVelocity',0x264,'f'),
    ('anvilPush',0x268,'f'),('anvilDirection',0x270,'3f'),
    ('attackPower',0x118,'i'),('bossAnchor',0x178,'3f'),('bossEndpoint',0x184,'3f'),
    ('shieldGroup',0x24c,'i'),('electricityRayGroup',0x254,'i'),
    ('vulnerableTicks',0x258,'i'),('recoveries',0x2a0,'i')]

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--pid',required=True,type=int);ap.add_argument('--ticks',type=int,default=128)
    ap.add_argument('--seconds',type=float,default=12)
    ap.add_argument('--label',required=True);a=ap.parse_args()
    root=Path(__file__).resolve().parents[1]
    expected=str(root/'.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe')
    cmd=Path(f'/proc/{a.pid}/cmdline').read_bytes().split(b'\0')[0].decode()
    if cmd!=expected:ap.error('PID is not the owned clone original')
    tracer=int(next(x.split(':',1)[1] for x in Path(f'/proc/{a.pid}/status').read_text().splitlines() if x.startswith('TracerPid:')))
    if tracer:ap.error('Detach the debugger before sampling')
    if not 1<=a.ticks<=1000:ap.error('Ticks must be1..1000')
    if not 1<=a.seconds<=30:ap.error('Duration must be1..30seconds')
    if any(c not in 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_' for c in a.label):ap.error('Unsafe label')
    fd=os.open(f'/proc/{a.pid}/mem',os.O_RDONLY)
    def read(addr,fmt):
        result=struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),addr))
        return result[0] if len(result)==1 else list(result)
    samples=[];last=None;started=time.perf_counter()
    try:
        while len(samples)<a.ticks and time.perf_counter()-started<a.seconds:
            count=read(0x513c30,'I')
            if count>256:raise RuntimeError(f'Unexpected enemy count{count}')
            raw=os.pread(fd,count*0x2e0,0x513c40)
            row={'tick':read(0x557d3c,'I'),'wallSeconds':time.perf_counter()-started,
                'rngState':read(0x4cd5b8,'I'),'contactCounter':read(0x566998,'I'),
                'playerPosition':read(0x578d24,'3f'),'playerYaw':read(0x578d1e,'H'),'health':read(0x4daad0,'i'),
                'cullingEnabled':read(0x55acf8,'I'),'farClip':read(0x55b1c8,'i'),'gameplay':read(0x55b07c,'I'),'enemies':[]}
            row['boss']={'hits':read(0x523860,'i'),'requiredHits':read(0x4cf1a0,'i'),
                'anvilHitLock':read(0x5238b8,'i'),'winLock':read(0x5238ac,'i'),
                'celebration':read(0x52389c,'i'),'cameraSmoothPosition':read(0x524920,'3f')}
            row['boss4']={'charge':read(0x4cf1a4,'f'),'maximum':read(0x4cf1b8,'i'),
                'draining':read(0x5238a0,'i'),'drainStep':read(0x5238a4,'f'),
                'buttonLatch':read(0x4cf1a8,'i'),'zoneLatch':read(0x4cf1ac,'i')}
            row['electricity']={'accumulator':read(0x5a95b4,'i'),
                'groupHighIndex':read(0x5ab27c,'i'),'visibleBeams':read(0x57fde4,'i'),'actorGroups':[]}
            for i in range(count):
                item={'index':i}
                for name,offset,fmt in FIELDS:
                    values=struct.unpack_from('<'+fmt,raw,i*0x2e0+offset)
                    item[name]=values[0] if len(values)==1 else list(values)
                row['enemies'].append(item)
            # Only referenced actor groups: index semantics are native pool slots.
            indices={v for item in row['enemies'] for v in (item['shieldGroup'],item['electricityRayGroup']) if 0<=v<512}
            for index in sorted(indices):
                base=0x58d5a8+index*0xe0
                row['electricity']['actorGroups'].append({'index':index,
                    'renderCallback':read(base+0xc,'I'),'updateCallback':read(base+0x10,'I'),
                    'enabled':read(base+0x18,'i'),'origin':read(base+0x28,'3f'),
                    'target':read(base+0x34,'3f'),'mode':read(base+0x64,'B'),
                    'age':read(base+0x88,'i'),'poolIndex':read(base+0x8c,'i'),
                    'active':read(base+0xcc,'i')})
            if last and last['tick']!=row['tick']:samples.append(last)
            last=row;time.sleep(.0005)
    finally:os.close(fd)
    report={'pid':a.pid,'exe':expected,'readOnly':True,'untraced':True,'noInput':True,
        'requestedSamples':a.ticks,'actualSamples':len(samples),'enemyBase':'0x513c40','enemyStride':0x2e0,
        'method':'Last sampled state per observed native tick; one pread for the complete enemy array; other fields are separate reads and are not atomic as a group.',
        'samples':samples}
    out=root/'evidence/reference'/(a.label+'.json');out.write_text(json.dumps(report,indent=2,allow_nan=False)+'\n')
    print(json.dumps({'path':str(out),'samples':len(samples),'enemies':len(samples[0]['enemies']) if samples else None,'ticks':[samples[0]['tick'],samples[-1]['tick']] if samples else None},indent=2))
if __name__=='__main__':main()
