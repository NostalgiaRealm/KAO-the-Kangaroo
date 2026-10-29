#!/usr/bin/env python3
"""Compare a focused shot4 capture against the same retained original frame."""
from pathlib import Path
import argparse,hashlib,json
import numpy as np
from PIL import Image,ImageDraw
ap=argparse.ArgumentParser();ap.add_argument('capture',type=Path);args=ap.parse_args();base=args.capture
native=Path('evidence/reference/intro-complete32-20261025-b/frame-030.png');before=Path('evidence/browser/intro-comparison-D12DEEVQ-a');before_meta=json.loads((before/'direct-comparison.json').read_text())['matches'][3];before_file=before/before_meta['browser']['file'];cumulative=Path('evidence/browser/intro-sky-v-bqjlfh-a/shot4.png');p=json.loads((base/'capture.json').read_text());a=Image.open(native).convert('RGB');images=[('Before local U',before_file),('Cumulative U',cumulative),('Cumulative reflected V',base/'shot4.png')];array=np.asarray(a,dtype=float);mask=np.zeros((480,640),bool);mask[:240,:350]=True;metrics=[]
for name,file in images:
 b=np.asarray(Image.open(file).convert('RGB'),dtype=float);delta=abs(b-array);metrics.append({'case':name,'file':str(file),'wholeImageMAE':delta.mean(axis=(0,1)).tolist(),'upperLeftSkyRegionMAE':delta[mask].mean(axis=0).tolist()})
pair=Image.new('RGB',(1280,510),(20,20,20));pair.paste(a,(0,0));pair.paste(Image.open(base/'shot4.png'),(640,0));d=ImageDraw.Draw(pair);d.text((8,487),'Original32bit, adjacent native sample tick255',fill='white');d.text((648,487),f'{p["bundle"]}, nearest sampled tick{p["match"]["nearestState"]["tick"]}',fill='white');pair.save(base/'native-browser-sky.png')
report={'scope':__doc__,'native':str(native),'nativeTick':255,'browserTick':p['match']['nearestState']['tick'],'metrics':metrics,'region':'x0..349,y0..239; same upper-left sky rectangle includes small butterfly','limits':['Asynchronous native memory/last-rendered-frame and browser read-only state/capture timestamps.','Descriptive image error is not pixel-identical parity or a full scene/gameplay test.'],'errors':p['errors'],'missing':p['missing'],'bundle':p['bundle'],'bundleSha256':p['bundleSha256']};(base/'analysis.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report,indent=2))
rows=[]
for file in sorted(base.rglob('*')):
 if not file.is_file() or file.name=='manifest.json':continue
 with file.open('rb') as stream:digest=hashlib.file_digest(stream,'sha256').hexdigest()
 rows.append({'path':str(file),'bytes':file.stat().st_size,'sha256':digest})
(base/'manifest.json').write_text(json.dumps({'scope':'Focused original shot4 sky comparison; exact served browser bundle and selected candidate frames retained.','files':rows},indent=2)+'\n')
