#!/usr/bin/env python3
"""Original4aa890 selection over an explicit controlled three-frame short cache."""
import argparse,hashlib,json,struct
from pathlib import Path
from emulate_particle_scheduler import machine
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
ap=argparse.ArgumentParser();ap.add_argument('--output',type=Path,required=True);args=ap.parse_args()
if args.output.exists():raise FileExistsError(args.output)
exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe');assert sha(exe)=='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
u,put,word,ret,call=machine(exe.read_bytes());owner,model,motion,table,cache=0x20000000,0x20001000,0x20002000,0x20003000,0x20004000;u.mem_map(owner,0x100000)
put(owner+0x18c,model);put(model+0x38,motion);put(motion,3);put(owner+0x24,table);put(table,cache)
boxes=[[x,0,0,x+10,10,10]for x in[0,20,40]]
for i,b in enumerate(boxes):u.mem_write(cache+i*12,struct.pack('<6h',*b))
specs=[(1,0,False,True,0x100000),(1,1,False,True,0x100000),(1,2,False,True,0x100000),(1,3,True,True,0x100000),(0,1,True,True,0x100000),(0,1,True,True,0x300000),(2,3,False,True,0x100000),(2,3,False,True,0x300000),(1,3,False,False,0x100000),(1,3,False,True,0)]
cases=[]
for frame,tick,reverse,playing,flags in specs:
 put(owner+0x100,frame,0,0,int(not playing));put(owner+0x8c,int(reverse));put(owner+0x34,flags);put(0x557d3c,tick);call(0x4aa890,owner)
 cases.append({'frame':frame,'tick':tick,'reverse':reverse,'playing':playing,'flags':flags,'nativeBounds':list(struct.unpack('<6f',u.mem_read(owner+4,24)))})
paths=[exe,Path(__file__),Path('tools/native/emulate_particle_scheduler.py')]
for a in['004aa890','00413dd0']:
 for folder,ext in[('functions','c'),('assembly','asm')]:paths.append(Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')/folder/(a+'.'+ext))
report={'schema':1,'scope':__doc__,'fpcw':'007f','controlledInput':{'frameCount':3,'nativeShortBoxes':boxes},'cases':cases,'limitations':['Controlled cache values, not a shipped three-frame animation or native pose-generation test.','Only original bound selection runs; no calls or instructions are replaced.'],'inputs':{str(p):sha(p)for p in paths}}
args.output.write_text(json.dumps(report,indent=2)+'\n');print(args.output,sha(args.output))
