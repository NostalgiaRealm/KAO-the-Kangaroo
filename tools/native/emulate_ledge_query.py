#!/usr/bin/env python3
"""Original00443710 marked-face query fixtures. No process or input-file writes."""
import argparse,hashlib,json,struct,random
from pathlib import Path
from emulate_vehicle_motion import Kernel,f
from unicorn.x86_const import UC_X86_REG_EAX
ROOT=Path(__file__).resolve().parents[2]
def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('exe',type=Path);args=parser.parse_args();binary=args.exe.read_bytes();kernel=Kernel(binary,0x7f)
    vertices=[[-50,75,-20],[50,75,-20],[50,75,-100],[-50,75,-100]]
    cases=[]
    for n,(query,yaw,flags) in enumerate([
        ([0,70,-15],0,0x140),([0,70,-15],0,0x40),([0,70,-15],16383,0x140),([0,70,-15],16384,0x140),
        ([-50,75,-20],0,0x140),([50,75,-20],0,0x140),([50.01,75,-20],0,0x140),([-50.01,75,-20],0,0x140),
        ([0,45,-20],0,0x140),([0,44.999,-20],0,0x140),([60,75,-50],16384,0x240),
        ([0,75,-110],32768,0x440),([-60,75,-50],49152,0x840),([0,70,-15],32768,0xf40)]):
        cases.append({'id':f'quad-{n}','vertices':vertices,'type':flags,'query':query,'yaw':yaw,'radius':30,'maxYawDelta':16384})
    for n,v in enumerate([
        [[-13.7,75.1,-21.2],[63.4,95.6,-54.7],[80,50,-100]],
        [[-6042.1,123.4,5198.2],[-5979.7,135.6,5178.9],[-5920,0,5110]],
        [[1,2,3],[1,2,3],[20,4,8]],
    ]):
        center=[(v[0][i]+v[1][i])*.5+(3 if i==1 else 0) for i in range(3)]
        cases.append({'id':f'triangle-{n}','vertices':v,'type':0x100,'query':center,'yaw':0,'radius':30,'maxYawDelta':32768})
    rng=random.Random(443710)
    for i in range(512):
        a=[rng.uniform(-10000,10000) for _ in range(3)];b=[a[k]+rng.uniform(-125,125) for k in range(3)];v=[a,b,[a[k]+rng.uniform(-125,125) for k in range(3)]]
        t=rng.uniform(-.1,1.1);query=[a[k]+(b[k]-a[k])*t+rng.uniform(-15,15) for k in range(3)]
        cases.append({'id':f'oblique-{i}','vertices':v,'type':0x100,'query':query,'yaw':0,'radius':30,'maxYawDelta':32768})
    for c in cases:
        c['vertices']=[[f(x) for x in v] for v in c['vertices']];c['query']=[f(x) for x in c['query']]
        p=kernel.heap;v=p+0x100;o=p+0x300;query=c['query'];radius=f(c['radius'])
        kernel.write(p,'4f4H2H',0,1,0,0,*range(4),c['type'],0)
        for i,vertex in enumerate(c['vertices']):kernel.write(v+i*16,'4f',*vertex,0)
        kernel.write(0x54dd2c,'3f',*(f(x-radius) for x in query));kernel.write(0x54dd20,'3f',*(f(x+radius) for x in query))
        kernel.write(0x54dd3c,'3f',*query);kernel.write(0x54dd38,'f',radius);kernel.write(0x54dd4c,'f',f(radius*radius))
        kernel.write(0x54dd18,'I',c['yaw']);kernel.write(0x54dd50,'I',c['maxYawDelta']);kernel.write(0x54dd1c,'I',o);kernel.write(0x54dd48,'I',o+4)
        kernel.write(o,'4I',0,0,0,0);kernel.write(kernel.stack+0x1f004,'2I',p,v);kernel.call(0x443710)
        c['native']={'hit':bool(kernel.u.reg_read(UC_X86_REG_EAX)),'yawUnits':kernel.read(o,'I'),'position':kernel.read(o+4,'3f')}
    report={'binarySha256':hashlib.sha256(binary).hexdigest(),'function':'00443710','controlWord':'007f','scope':'Original unmodified x86 polygon edge query. World broadphase, hand-height/clearance and animation are outside this fixture.','cases':cases}
    (ROOT/'evidence/native/ledge-emulated.json').write_text(json.dumps(report,indent=2)+'\n');print(f'{len(cases)} original-instruction ledge fixtures')
if __name__=='__main__':main()
