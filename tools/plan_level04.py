#!/usr/bin/env python3
"""Read-only original Level4 terrain, hazards and script-zone route inventory."""
import json
from pathlib import Path
import numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.collections import PolyCollection
D=json.load(open('public/assets/scenes/level.04.json'));root=Path('evidence/browser');root.mkdir(exist_ok=True)
report={'scope':'Offline original source terrain, trigger and object inventory. No live route, collision-safe trajectory or completion is established. Dynamic transforms, visibility and hazards require trusted-input validation.','spawn':D['spawn'],'config':D['config'],'zones':D['zones'],'bonuses':D['bonuses'],'enemies':[{k:e.get(k)for k in['id','position','path','flags','difficultyMask']}for e in D['enemies']],'movingObjects':[{'name':m['name'],'sourceOffset':m['id'],'position':m['position'],'tracks':[{k:t.get(k)for k in['frameCount','loop','frameTicks','positionKeys']}for t in m['tracks']]}for m in D['motionObjects']],'hazards':[{'name':o['name'],'sourceOffset':o['id'],'damage':o.get('damage'),'flags':o.get('flags'),'bounds':o.get('bounds')}for o in D['objectStates']if o.get('damage')],'interestingStatic':[{'name':c['name'],'sourceOffset':c['sourceOffset'],'bounds':c['bounds'],'damage':c['damage'],'flags':c['flags']}for c in D['collisions']if any(s in c['name'].lower()for s in ['most','brama','button','kladka','totem','urw'])]}
(root/'level04-source-route-inventory.json').write_text(json.dumps(report,indent=2)+'\n')
for coord,label in [([0,2],'top'),([0,1],'side')]:
 fig,ax=plt.subplots(figsize=(20,7));polys=[];colors=[]
 for o in D['collisions']:
  p=np.array(o['positions']).reshape(-1,3)
  for i in range(len(o['indices'])//3):
   if label=='top'and o['planes'][i][1]<.2:continue
   q=p[np.array(o['indices'][i*3:i*3+3])];polys.append(q[:,coord]);colors.append((o['types'][i]&60)>>2)
 ax.add_collection(PolyCollection(polys,array=np.array(colors),cmap='tab10',alpha=.4,edgecolors='gray',linewidths=.08))
 b=np.array([p['position']for p in D['bonuses']if p['type']==0]);ax.scatter(b[:,coord[0]],b[:,coord[1]],s=9,c='gold',edgecolors='k',linewidths=.2)
 for z in D['zones']:
  if any(t in z['name']for t in ['cam','trig','ambient','wodospad','z1','z2','z3','z4','z5','z6']):continue
  lo=z['min'];hi=z['max'];a,c=coord;ax.plot([lo[a],hi[a],hi[a],lo[a],lo[a]],[lo[c],lo[c],hi[c],hi[c],lo[c]],c='red',lw=.6);ax.text((lo[a]+hi[a])/2,(lo[c]+hi[c])/2,z['name'].replace('zone_',''),fontsize=6,rotation=30)
 p=D['spawn']['position'];ax.scatter([p[coord[0]]],[p[coord[1]]],c='red',s=40);ax.text(p[coord[0]],p[coord[1]],'SPAWN',fontsize=9)
 ax.autoscale();ax.grid();ax.set_aspect('equal');ax.set_xlabel('X');ax.set_ylabel('Z'if label=='top'else'Y');fig.savefig(root/f'level04-source-{label}-map.png',dpi=150,bbox_inches='tight');plt.close(fig)
print('Wrote offline Level4 inventory and source terrain maps')
