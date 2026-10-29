#!/usr/bin/env python3
"""PD084: compare native run j level.25 Look frames with port frames rendered at
the same camera states. Reports background colour-1/colour-2 regions (+-2 per
channel), their overlap, the split boundary row per column, and the mean RGB
difference outside the original HUD corners. Writes JSON and a contact sheet."""
import json,sys
from pathlib import Path
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
native_dir=ROOT/'evidence/reference/pass4-native32-20261028-j';port_dir=ROOT/sys.argv[1];out=ROOT/sys.argv[2]
C1,C2=(233,253,253),(28,125,228)
def hud(x,y):return (y<64 and (x<96 or x>548)) or (y>412 and x>280)
near=lambda p,c:all(abs(a-b)<=2 for a,b in zip(p,c))
rows=json.loads((port_dir/'frames.json').read_text())['rows'];report=[];tiles=[]
for r in rows:
    n=Image.open(native_dir/r['file']).convert('RGB');p=Image.open(port_dir/r['file']).convert('RGB');a=n.load();b=p.load()
    m={'n1':0,'p1':0,'both1':0,'n2':0,'p2':0,'both2':0};diff=0;count=0;lowest=[]
    for x in range(640):
        last=-1
        for y in range(480):
            if hud(x,y):continue
            pa,pb=a[x,y],b[x,y];n1,p1,n2,p2=near(pa,C1),near(pb,C1),near(pa,C2),near(pb,C2)
            m['n1']+=n1;m['p1']+=p1;m['both1']+=n1 and p1;m['n2']+=n2;m['p2']+=p2;m['both2']+=n2 and p2
            diff+=sum(abs(i-j) for i,j in zip(pa,pb))/3;count+=1
    iou=lambda k:(m['both'+k]/(m['n'+k]+m['p'+k]-m['both'+k])) if (m['n'+k]+m['p'+k]-m['both'+k]) else None
    report.append({'file':r['file'],'angles':r['native']['angles'],**m,'iouColor1':iou('1'),'iouColor2':iou('2'),'meanAbsDiff':round(diff/count,2)})
    tiles.append((n,p))
sheet=Image.new('RGB',(640,240*len(tiles)))
for i,(n,p) in enumerate(tiles):sheet.paste(n.resize((320,240)),(0,i*240));sheet.paste(p.resize((320,240)),(320,i*240))
out.mkdir(exist_ok=True);sheet.save(out/'native-left-port-right.png')
(out/'comparison.json').write_text(json.dumps({'native':str(native_dir.relative_to(ROOT)),'port':str(port_dir.relative_to(ROOT)),'tolerance':2,'hudMasked':'y<64 and (x<96 or x>548); y>412 and x>280','frames':report},indent=1)+'\n')
for f in report:print(f['file'],f['angles'],'c1 n/p/both',f['n1'],f['p1'],f['both1'],'iou',None if f['iouColor1'] is None else round(f['iouColor1'],4),'c2',f['n2'],f['p2'],'diff',f['meanAbsDiff'])
