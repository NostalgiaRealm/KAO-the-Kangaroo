"""Static Level12 ship topology. No live runtime reads or path-safety claim."""
import json, hashlib, re
from pathlib import Path
import numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.collections import PolyCollection
root=Path(__file__).resolve().parents[1]
source=root/'.local/reference/validated-D7-wt8RR-site/assets/scenes/level.12.json'
d=json.loads(source.read_text());out=root/'evidence/native/campaign-level12';out.mkdir(exist_ok=True)
tri=[];rows=[]
for c in d['collisions']:
 if c['kind']!='static':continue
 p=np.array(c['positions']).reshape(-1,3)
 for i,ids in enumerate(np.array(c['indices']).reshape(-1,3)):
  t=p[ids];n=np.cross(t[1]-t[0],t[2]-t[0]);length=np.linalg.norm(n)
  if length and abs(n[1]/length)>.55:
   tri.append(t);rows.append({'name':c['name'],'y':float(t[:,1].mean()),'material':(c['types'][i]&60)>>2,'damage':c['damage']})
def supports(x,z):
 vals=[]
 for t,r in zip(tri,rows):
  a=t[0,[0,2]];v=t[1,[0,2]]-a;w=t[2,[0,2]]-a
  det=v[0]*w[1]-v[1]*w[0]
  if abs(det)<1e-5:continue
  p=np.array([x,z])-a;u=(p[0]*w[1]-p[1]*w[0])/det;v2=(v[0]*p[1]-v[1]*p[0])/det
  if u>=-1e-4 and v2>=-1e-4 and u+v2<=1.0001:
   y=float(t[0,1]+u*(t[1,1]-t[0,1])+v2*(t[2,1]-t[0,1]));r={**r,'y':round(y,3)}
   if not any(abs(x['y']-y)<.1 for x in vals):vals.append(r)
 return sorted(vals,key=lambda r:r['y'])
summary={'scope':'Static prepared D7 authored data, not a traversed route','source':str(source),'sha256':hashlib.sha256(source.read_bytes()).hexdigest(),'spawn':d['spawn'],'config':d['config'],'zones':d['zones'],'moving':[],'specialPickups':[{'index':i,**b} for i,b in enumerate(d['bonuses']) if b['difficulty']&2 and b['type']],'normalLifeCount':sum(b['type']==2 and bool(b['difficulty']&2) for b in d['bonuses']),'pushables':[o for o in d['objectStates'] if o['kind']=='pushable'],'materialIds':sorted(set(r['material'] for r in rows))}
emitters=[]
for block in d['scripts']['particle'].split('Emiter Class')[1:]:
 fields={k.strip().lower():v.strip() for k,v in re.findall(r'(?m)^Emiter ([^=]+)=\s*(.*)$','Emiter Class'+block)}
 if not int(fields['skill'])&2:continue
 emitters.append({'name':fields['name'],'class':fields['class'],'min':[float(v)*(-1 if i==2 else 1) for i,v in enumerate(fields['min'].split(','))],'max':[float(v)*(-1 if i==2 else 1) for i,v in enumerate(fields['max'].split(','))]})
summary['normalEmitters']=emitters
for m in d['motionObjects']:
 o=next(o for o in d['objectStates'] if o['id']==m['id']);summary['moving'].append({**m,'localBounds':o['bounds']})
(out/'authored-topology.json').write_text(json.dumps(summary,indent=2)+'\n')
probes=[{'x':x,'z':z,'supports':supports(x,z)} for z in [128,384,416] for x in range(-18300,-12799,64)]
(out/'support-probes.json').write_text(json.dumps(probes,indent=2)+'\n')
for name,xrange,yrange,axes,zband,yband in [('ship-side',(-18500,-12500),(-500,2500),(0,1),(-200,600),None),('opening-top',(-16900,-13800),(-40,650),(0,2),None,(-400,50)),('upper-top',(-16300,-12600),(-2200,650),(0,2),None,(1350,2450))]:
 fig,ax=plt.subplots(figsize=(16,9));selected=[i for i,t in enumerate(tri) if (zband is None or (t[:,2].max()>=zband[0] and t[:,2].min()<=zband[1])) and (yband is None or yband[0]<=t[:,1].mean()<=yband[1])]
 coll=PolyCollection([tri[i][:,axes] for i in selected],array=np.array([rows[i]['y'] for i in selected]),cmap='terrain',clim=(-400,2400),edgecolors='#33333355',linewidth=.3);ax.add_collection(coll)
 for m in summary['moving']:
  keys=m['tracks'][0]['positionKeys'];p=np.array([k['position'] for k in keys]);ax.plot(p[:,axes[0]],p[:,axes[1]],color='purple',lw=2);ax.annotate(m['name'],p[0,list(axes)],fontsize=8,color='purple')
 for i,b in enumerate(d['bonuses']):
  if not b['difficulty']&2:continue
  p=b['position']
  if yband and not yband[0]-30<p[1]<yband[1]+100:continue
  ax.scatter(p[axes[0]],p[axes[1]],s=18 if not b['type'] else 40,c='gold' if not b['type'] else 'magenta',edgecolors='black',linewidths=.3)
  if b['type']:ax.annotate(f'B{i}/type{b["type"]}',(p[axes[0]],p[axes[1]]),fontsize=8)
 for z in d['zones']:
  if z.get('type')!=0:continue
  p=np.array(z['position']) if 'position' in z else (np.array(z['min'])+np.array(z['max']))/2
  ax.annotate(z['name'],p[list(axes)],fontsize=7,color='#005588')
 for e in emitters:
  if e['class']!='CLASS_FLAMER':continue
  p=(np.array(e['min'])+np.array(e['max']))/2
  if yband and not yband[0]-150<p[1]<yband[1]+150:continue
  ax.scatter(p[axes[0]],p[axes[1]],marker='x',s=35,color='red');ax.annotate(e['name'],(p[axes[0]],p[axes[1]]),fontsize=7,color='red')
 p=d['spawn']['position'];ax.scatter(p[axes[0]],p[axes[1]],marker='*',s=130,color='red');ax.annotate('spawn',(p[axes[0]],p[axes[1]]))
 ax.set(xlim=xrange,ylim=yrange,xlabel='prepared X',ylabel='prepared '+('Y' if axes[1]==1 else 'Z'),title=f'Level12 {name}: static authored topology; purple motion tracks, magenta special pickups')
 ax.grid(alpha=.2);fig.colorbar(coll,ax=ax,label='Static surface Y');fig.savefig(out/f'{name}.png',dpi=140,bbox_inches='tight');plt.close(fig)
print(out)
