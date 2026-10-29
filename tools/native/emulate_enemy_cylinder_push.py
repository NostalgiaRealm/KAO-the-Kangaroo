#!/usr/bin/env python3
"""Original 0046a490 enemy-cylinder push on explicit actor records.

The unchanged executable runs in Unicorn at the gameplay FPCW 0x007f (PC24).
Inputs are the player position 578d24/28/2c, the actor count 513c30 and the
actor records at 513c40 (stride 0x2e0: +0x08 position, +0x140 flags,
+0x2d8 height, +0x2dc radius). The routine calls nothing, so no hooks exist.
"""
import argparse,hashlib,json,math,random,struct
from pathlib import Path
from emulate_particle_scheduler import machine

ROOT=Path(__file__).resolve().parents[2]
EXE=ROOT/'recovered-source/inputs/installed-kao.exe/kao.exe'
ACTORS,STRIDE=0x513c40,0x2e0
f32=lambda v:struct.unpack('<f',struct.pack('<f',v))[0]

def run(u,put,call,case):
    u.mem_write(0x578d24,struct.pack('<3f',*case['position']))
    put(0x513c30,len(case['actors']))
    for i,a in enumerate(case['actors']):
        base=ACTORS+i*STRIDE
        u.mem_write(base+8,struct.pack('<3f',*a['position']));put(base+0x140,a['flags'])
        u.mem_write(base+0x2d8,struct.pack('<2f',a['height'],a['radius']))
    call(0x46a490)
    return list(struct.unpack('<3f',u.mem_read(0x578d24,12)))

def cases(seed):
    r=random.Random(seed);out=[]
    def actor(x,y,z,radius=16.0,height=80.0,flags=1):return {'position':[f32(x),f32(y),f32(z)],'radius':f32(radius),'height':f32(height),'flags':flags}
    # Edge cases: zero distance (+X), exactly on the radius, the d+10==r cap boundary,
    # vertical span ends, a dead actor, and chained actors that see earlier pushes.
    out.append({'name':'zero distance','position':[10.0,5.0,-20.0],'actors':[actor(10,5,-20)]})
    out.append({'name':'on radius','position':[16.0,0.0,0.0],'actors':[actor(0,0,0)]})
    out.append({'name':'cap boundary','position':[6.0,0.0,0.0],'actors':[actor(0,0,0)]})
    out.append({'name':'just inside cap','position':[5.9999995,0.0,0.0],'actors':[actor(0,0,0)]})
    out.append({'name':'at top of span','position':[3.0,80.0,4.0],'actors':[actor(0,0,0)]})
    out.append({'name':'above span','position':[3.0,80.00001,4.0],'actors':[actor(0,0,0)]})
    out.append({'name':'below span','position':[3.0,-0.0001,4.0],'actors':[actor(0,0,0)]})
    out.append({'name':'dead actor','position':[3.0,10.0,4.0],'actors':[actor(0,0,0,flags=2)]})
    out.append({'name':'chained','position':[1.0,10.0,1.0],'actors':[actor(0,0,0),actor(14,0,2,radius=20),actor(-5,0,30,radius=130)]})
    out.append({'name':'boss2 missed radius','position':[-60.25,3.5,40.125],'actors':[actor(0.5,0,0.25,radius=130,height=80)]})
    for i in range(4000):
        n=r.choice([1,1,1,2,3,5])
        p=[f32(r.uniform(-3000,3000)),f32(r.uniform(-500,500)),f32(r.uniform(-3000,3000))]
        acts=[]
        for _ in range(n):
            radius=r.choice([16.0,20.0,32.0,80.0,90.0,128.0,130.0,f32(r.uniform(1,200))])
            off=r.uniform(0,radius*1.3)
            angle=r.uniform(0,6.283185307179586)
            acts.append(actor(p[0]+off*math.cos(angle),p[1]-r.uniform(-20,100),p[2]+off*math.sin(angle),radius,r.choice([80.0,130.0,f32(r.uniform(10,300))]),r.choice([1,1,1,3,0])))
        out.append({'name':f'random {i}','position':p,'actors':acts})
    for c in out:c['position']=[f32(v) for v in c['position']]
    return out

def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--out',default=str(ROOT/'evidence/native/enemy-cylinder-push-emulated.json'));ap.add_argument('--seed',type=int,default=20261028)
    a=ap.parse_args();binary=EXE.read_bytes()
    u,put,word,ret,call=machine(binary)
    rows=[]
    for c in cases(a.seed):rows.append({**c,'native':run(u,put,call,c)})
    report={'format':'kao-enemy-cylinder-push-emulation-v1','binarySha256':hashlib.sha256(binary).hexdigest(),'function':'0x46a490','fpcw':'0x007f',
            'tool':'tools/native/emulate_enemy_cylinder_push.py','seed':a.seed,'cases':rows}
    Path(a.out).write_text(json.dumps(report,separators=(',',':'))+'\n');print(len(rows),'cases ->',a.out)

if __name__=='__main__':main()
