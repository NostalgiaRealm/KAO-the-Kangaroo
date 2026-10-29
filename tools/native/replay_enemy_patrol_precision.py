#!/usr/bin/env python3
"""Compare original patrol precision modes to three constant-state live actors."""
import argparse,json,math
from pathlib import Path
from emulate_vehicle_motion import Kernel,f
ROOT=Path(__file__).resolve().parents[2]
def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('exe',type=Path);args=parser.parse_args();binary=args.exe.read_bytes()
    fixtures=json.loads((ROOT/'evidence/native/enemy-patrol-emulated.json').read_text())['cases'];trace=json.loads((ROOT/'evidence/reference/enemies-level1-bounded-complete.json').read_text());report=[]
    for cw in [0x7f,0x27f,0x37f]:
        k=Kernel(binary,cw)
        for index in [9,13,15]:
            c=next(c for c in fixtures if c['actor']['index']==index);raw=c['actor'];path=c['path'];a=k.heap;k.u.mem_write(a,bytes(0x300))
            k.write(a+8,'3f',*raw['position']);k.write(a+0x24,'f',raw['yawDegrees']);k.write(a+0x18,'I',raw['yawIndex']);k.write(a+0x60,'B',raw['state']);k.write(a+0x120,'I',bool(c['config'].get('usegravity',0)));k.write(a+0x21c,'i',raw['pathDirection']);k.write(a+0x2c4,'I',bool(c['config'].get('slow down turning',1)));k.write(0x61a410,'I',len(path));k.write(0x61a510,'If',raw['pathIndex'],raw['pathFraction'])
            for i,point in enumerate(path):k.write(0x5f6410+i*0x900,'9f',*point,0,0,0,0,0,0)
            k.write(k.stack+0x1f004,'3I',0x5f6410,len(path),0);k.call(0x4a3260)
            history={0:{'position':raw['position'],'yaw':raw['yawDegrees'],'path':[raw['pathIndex'],raw['pathFraction']]}};steps=0;maximum={'xz':0,'yaw':0,'pathFraction':0,'xzReadWindow':0};errors=[]
            for s in trace['samples'][1:]:
                expected=s['enemies'][index];wanted=(expected['clock']-raw['clock'])%1024
                while steps<wanted:
                    yaw=f(k.read(a+0x24,'f')+360);k.write(a+0x24,'f',f(yaw-math.trunc(yaw/360)*360))
                    k.write(k.stack+0x1f004,'IfI',a,raw['speed'],0);k.call(0x4099c0);steps+=1
                    history[steps]={'position':k.read(a+8,'3f'),'yaw':k.read(a+0x24,'f'),'path':[k.read(0x61a510,'I'),k.read(0x61a514,'f')]}
                actual=history[wanted];error=math.hypot(actual['position'][0]-expected['position'][0],actual['position'][2]-expected['position'][2]);near=min(math.hypot(history[t]['position'][0]-expected['position'][0],history[t]['position'][2]-expected['position'][2]) for t in range(max(0,wanted-2),wanted+1))
                maximum['xz']=max(maximum['xz'],error);maximum['xzReadWindow']=max(maximum['xzReadWindow'],near);maximum['yaw']=max(maximum['yaw'],abs(actual['yaw']-expected['yawDegrees']));maximum['pathFraction']=max(maximum['pathFraction'],abs(actual['path'][1]-expected['pathFraction']))
                if error>.1:errors.append({'tick':s['tick'],'error':error,'actual':actual,'expectedPosition':expected['position'],'expectedPath':[expected['pathIndex'],expected['pathFraction']]})
            report.append({'controlWord':f'{cw:04x}','actor':index,'maximum':maximum,'overTolerance':len(errors),'firstErrors':errors[:2]})
    output={'scope':'Original native patrol and spline repeatedly executed from first live sample; constant-state/speed actors9/13/15 only. Original path data, no collision or Y comparison. The original live FPCW remains unmeasured.','results':report};(ROOT/'evidence/native/enemy-precision-replay.json').write_text(json.dumps(output,indent=2)+'\n');print(json.dumps(output,indent=2))
if __name__=='__main__':main()
