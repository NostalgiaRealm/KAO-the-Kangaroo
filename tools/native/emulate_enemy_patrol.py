#!/usr/bin/env python3
"""Execute native patrol and its real spline routines using captured actor inputs."""
import argparse,hashlib,json,re
from pathlib import Path
from emulate_vehicle_motion import Kernel,f
ROOT=Path(__file__).resolve().parents[2]
def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('exe',type=Path);parser.add_argument('--control-word',type=lambda s:int(s,0),default=0x27f);parser.add_argument('--output',type=Path,default=ROOT/'evidence/native/enemy-patrol-emulated.json');args=parser.parse_args();binary=args.exe.read_bytes();k=Kernel(binary,args.control_word)
    trace=json.loads((ROOT/'evidence/reference/enemies-level1-bounded-complete.json').read_text());scene=json.loads((ROOT/'public/assets/scenes/level.01.json').read_text())
    placements=[p for p in scene['enemies'] if p['enabledWin'] and not(p['flags']&255) and p['id']!='none'];cases=[]
    for sample in trace['samples']:
        for actor in sample['enemies']:
            p=placements[actor['index']];path=[[f(v*(-1 if i==2 else 1)) for i,v in enumerate(a)] for a in p['path']]
            if not path:continue
            config={}
            for line in (ROOT/'decoded/charact'/p['id']/'enemy.def').read_text().splitlines():
                line=re.split(r'//|;',line)[0];m=re.match(r'\s*([^=]+)=\s*(-?(?:\d+\.?\d*|\.\d+))\s*$',line)
                if m:config[m[1].strip().lower()]=float(m[2])
            a=k.heap;k.u.mem_write(a,bytes(0x300))
            k.write(a+8,'3f',*actor['position']);k.write(a+0x24,'f',actor['yawDegrees']);k.write(a+0x18,'I',actor['yawIndex']);k.write(a+0x60,'B',actor['state'])
            k.write(a+0x120,'I',bool(config.get('usegravity',0)));k.write(a+0x21c,'i',actor['pathDirection']);k.write(a+0x220,'i',actor['blockedTimer']);k.write(a+0x230,'I',0);k.write(a+0x2c4,'I',bool(config.get('slow down turning',1)))
            k.write(0x61a410,'I',len(path));k.write(0x61a510,'If',actor['pathIndex'],actor['pathFraction'])
            for i,point in enumerate(path):k.write(0x5f6410+i*0x900,'9f',*point,0,0,0,0,0,0)
            k.write(k.stack+0x1f004,'3I',0x5f6410,len(path),0);k.call(0x4a3260)
            k.write(k.stack+0x1f004,'IfI',a,actor['speed'],0);k.call(0x4099c0)
            cases.append({'id':f"{sample['tick']}-{actor['index']}-{p['id']}",'actor':actor,'path':path,'config':config,'native':{'position':k.read(a+8,'3f'),'yawDegrees':k.read(a+0x24,'f'),'yawIndex':k.read(a+0x18,'I'),'pathIndex':k.read(0x61a510,'I'),'pathFraction':k.read(0x61a514,'f'),'blockedTimer':k.read(a+0x220,'i')}})
    out={'binarySha256':hashlib.sha256(binary).hexdigest(),'function':'004099c0','controlWord':f'{args.control_word:04x}','scope':'Unmodified patrol with original spline/tangent/path advancement and no collision; each input seeded independently from original memory capture.','cases':cases}
    args.output.write_text(json.dumps(out,indent=2)+'\n');print(f'{len(cases)} original patrol fixtures')
if __name__=='__main__':main()
