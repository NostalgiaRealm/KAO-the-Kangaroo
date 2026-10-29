#!/usr/bin/env python3
"""Pair retained direct native PNGs with nearest browser observation ticks."""
import sys
from pathlib import Path
import json
from PIL import Image,ImageDraw
base=Path(sys.argv[1]);p=json.loads((base/'capture.json').read_text());native=Path(p['nativeDir']);nr=json.loads((native/'report.json').read_text());sheet=Image.new('RGB',(1280,1040),(25,25,25));draw=ImageDraw.Draw(sheet);matches=[]
for i,target in enumerate(p['targets']):
 rows=[r for r in p['rows'] if r.get('scene')==target['scene'] and r['mode']=='intro']
 bf=[]
 for frame in p['frames']:
  if frame['observedAtReceipt']['scene']!=target['scene']:continue
  t=frame['metadata']['timestamp']*1000;s=min(rows,key=lambda r:abs(r['wallMs']-t));bf.append({**frame,'sample':s})
 low=min(f['sample']['tick'] for f in bf);high=max(f['sample']['tick'] for f in bf)
 nf=[f for f in nr['frames'] if f['filmLoaded'] and not f['filmStopped'] and f['filmIndex']==i and low-16<=f['tick']<=high+16]
 if not nf:raise Exception((i,low,high))
 n=min(nf,key=lambda f:abs(f['tick']-target['tick']));b=min(bf,key=lambda f:abs(f['sample']['tick']-n['tick']));matches.append({'scene':target['scene'],'native':n,'browser':b,'tickDelta':b['sample']['tick']-n['tick']})
 a=Image.open(native/n['file']).convert('RGB');im=Image.open(base/b['file']).convert('RGB');x=(i%4)*320;y=(i//4)*520
 for j,(img,label,tick) in enumerate([(a,'Native direct',n['tick']),(im,'Browser',b['sample']['tick'])]):
  yy=y+j*260;sheet.paste(img.resize((320,240)),(x,yy));draw.text((x+4,yy+243),f'{label} shot{i+1}, tick{tick}',fill='white')
 pair=Image.new('RGB',(1280,480));pair.paste(a,(0,0));pair.paste(im,(640,0));pair.save(base/f'direct-comparison-shot-{i+1}.png')
(base/'direct-comparison.json').write_text(json.dumps({'scope':'Native direct XGetImage PNG and adjacent read-only state avoids video timeline offset; rendering may lag simulation. Browser CDP frame timestamp is aligned to nearest read-only RAF state.','matches':matches},indent=2)+'\n');sheet.save(base/'direct-comparison-contact-sheet.png')
print([(m['native']['tick'],m['browser']['sample']['tick'],m['tickDelta']) for m in matches])
