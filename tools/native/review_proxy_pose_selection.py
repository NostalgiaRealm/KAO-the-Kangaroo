#!/usr/bin/env python3
"""Original4ac6e0 source/target selection, with zero-vertex model to isolate it.

Shipped Bonus16 wheel motion length/flags are retained; explicit controlled
flag/paused variations cover loop, clamp and disabled interpolation branches.
No arithmetic, callback or frame-selection instruction is replaced.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from emulate_particle_scheduler import machine
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def main():
 ap=argparse.ArgumentParser();ap.add_argument('--output',type=Path,required=True);a=ap.parse_args()
 exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe');assert sha(exe)=='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
 scene_path=Path('public/assets/scenes/bonus.16.json');scene=json.loads(scene_path.read_text());placement=next(p for p in scene['proxies']if p['name']=='kolo1')
 model_path=Path(f'public/assets/models/objects/{placement["model"].lower()}/output.bin.json');data=json.loads(model_path.read_text());count=data['motions'][0]['frameCount'];rows=[]
 cases=[{'frame':frame,'reverse':reverse,'loop':loop,'interpolation':True,'paused':False}for frame in (0,count-1)for reverse in (False,True)for loop in (False,True)]
 cases += [{'frame':4,'reverse':reverse,'loop':False,'interpolation':interpolation,'paused':paused}for reverse in (False,True)for interpolation,paused in ((False,False),(True,True))]
 for c in cases:
  u,put,word,ret,call=machine(exe.read_bytes());u.mem_map(0x20000000,0x10000);owner,model,motions,keys,vertices=[0x20000000+i*0x1000 for i in range(5)]
  flags=(placement['flags']&~0x300000)|(0x100000 if c['interpolation']else 0)|(0x200000 if c['loop']else 0)
  put(model+0x38,motions,0,0,keys,0);put(motions,count);put(motions+36,0)
  put(owner+0x18c,model);put(owner+0x38,vertices);put(owner+0xf8,1);put(owner+0x100,c['frame'],0,0,int(c['paused']));put(owner+0x8c,int(c['reverse']));put(owner+0x34,flags);put(owner+0x28,0xffffffff,0xffffffff,0xffffffff);put(owner+0x144,6);put(owner+0x188,0x3f800000);put(0x557d3c,3)
  call(0x4ac6e0,owner,0)
  selected={'sourceFrame':struct.unpack('<f',u.mem_read(model+0x90,4))[0],'targetFrame':struct.unpack('<f',u.mem_read(model+0x98,4))[0],'weight':struct.unpack('<f',u.mem_read(model+0x9c,4))[0]}
  rows.append(c|{'flags':flags,'quarter':3,'selected':selected})
 paths=[exe,scene_path,model_path,Path(__file__),Path('tools/native/emulate_particle_scheduler.py')]
 paths += [Path('recovered-source/modules/installed-kao.exe/attempt-0003/export/functions')/(x+'.c')for x in ('004ac6e0','00413360','004136d0','00411d70')]
 result={'schema':1,'scope':__doc__,'fpcw':'007f','motionFrameCount':count,'sourceOwner':placement['sourceOffset'],'sourceFlags':placement['flags'],'cases':rows,'inputs':{str(p):sha(p)for p in paths},'limits':['Zero vertices deliberately bypass pose arithmetic; these expected values only establish source frame selection.','Loop/interpolation flag variations are controlled branch cases, not asserted shipped Bonus16 configuration.']}
 with a.output.open('x')as f:json.dump(result,f,indent=2);f.write('\n')
 print(json.dumps({'output':str(a.output),'cases':len(rows),'motionFrameCount':count}))
if __name__=='__main__':main()
