"""Read-only authored geometry survey; does not establish runtime traversal."""
import json, hashlib
from pathlib import Path
import numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.collections import PolyCollection
from matplotlib.patches import Rectangle
root=Path(__file__).resolve().parents[1]
source=root/'public/assets/scenes/level.11.json'
d=json.loads(source.read_text())
out=root/'evidence/native/level11-rest';out.mkdir(exist_ok=True)
states={s['id']:s for s in d['objectStates']}
summary={'scope':'Static authored geometry, not runtime observations or a traversed route','sceneSha256':hashlib.sha256(source.read_bytes()).hexdigest(),'moving':[],'specialPickups':[],'enemies':[]}
for m in d['motionObjects']:
 b=states[m['id']]['bounds'];t=m['tracks'][0]
 summary['moving'].append({'name':m['name'],'id':m['id'],'xz':[m['position'][0],m['position'][2]],'topYKeys':[k['position'][1]+b['max'][1] for k in t['positionKeys']],'localBounds':b,'frameCount':t['frameCount'],'frameTicks':t['frameTicks'],'startDelay':80 if int(m['name'][3:])%2==0 else 0})
for i,b in enumerate(d['bonuses']):
 if b['difficulty']&2 and b['type']: summary['specialPickups'].append({'index':i,**b})
for i,e in enumerate(d['enemies']):
 if e['enabledWin']: summary['enemies'].append({'index':i,'id':e['id'],'position':e['position']})
(out/'authored-summary.json').write_text(json.dumps(summary,indent=2)+'\n')
triangles=[];colors=[];ice=[];hurt=[]
for c in d['collisions']:
 if c['kind']!='static':continue
 p=np.array(c['positions']).reshape(-1,3)
 for ti,ids in enumerate(np.array(c['indices']).reshape(-1,3)):
  tri=p[ids];normal=np.cross(tri[1]-tri[0],tri[2]-tri[0]);length=np.linalg.norm(normal)
  if not length or abs(normal[1]/length)<.55 or tri[:,1].mean() < -500:continue
  triangles.append(tri[:,[0,2]]);colors.append(tri[:,1].mean())
  if (c['types'][ti]&60)>>2==1:ice.append(tri[:,[0,2]])
  if c['damage']:hurt.append(tri[:,[0,2]])
regions={'island-east':(1800,5200,-3150,-1000),'middle':(4900,9000,-3100,-400),'water-chain':(8500,12200,-3300,-400),'upper-chain':(11400,14300,-4700,-700),'final-ice':(13800,17700,-5400,-3100),'overview':(1600,17500,-5400,-500)}
for label,(x0,x1,z0,z1) in regions.items():
 fig,ax=plt.subplots(figsize=(15,8))
 mesh=PolyCollection(triangles,array=np.array(colors),cmap='terrain',clim=(-400,500),linewidth=.12,edgecolors='#33333330');ax.add_collection(mesh)
 ax.add_collection(PolyCollection(ice,facecolor='#00ffff60',edgecolor='none'))
 ax.add_collection(PolyCollection(hurt,facecolor='#ff0000a0',edgecolor='red',linewidth=.5))
 for m in summary['moving']:
  x,z=m['xz']; ax.add_patch(Rectangle((x-73,z-73),146,146,facecolor='#ae64ff',edgecolor='purple')); ax.annotate(m['name'],(x,z),fontsize=8)
 for i,b in enumerate(d['bonuses']):
  if not b['difficulty']&2:continue
  x,y,z=b['position']
  if x0<x<x1 and z0<z<z1:
   ax.scatter(x,z,c='gold' if b['type']==0 else 'magenta',edgecolors='black',linewidths=.3,s=14 if b['type']==0 else 35,zorder=5)
   if b['type']:ax.annotate(f"B{i}/t{b['type']}",(x,z),fontsize=9)
 for e in summary['enemies']:
  x,y,z=e['position']
  if x0<x<x1 and z0<z<z1:ax.scatter(x,z,c='red',marker='x',s=30,zorder=6);ax.annotate(f"E{e['index']}:{e['id']}",(x,z),fontsize=8,color='darkred')
 for p in d['proxies']:
  if p['damage'] and x0<p['position'][0]<x1 and z0<p['position'][2]<z1:
   x,y,z=p['position'];ax.scatter(x,z,c='red',marker='^',s=45);ax.annotate(p['name'],(x,z),fontsize=8)
 ax.set(xlim=(x0,x1),ylim=(z0,z1),xlabel='Prepared X',ylabel='Prepared Z',title=f'Level11 {label}: authored upper surfaces, cyan ice, red damaging surfaces, purple moving supports')
 ax.set_aspect('equal');ax.grid(alpha=.2);fig.colorbar(mesh,ax=ax,label='Authored surface Y');fig.savefig(out/f'{label}.png',dpi=135,bbox_inches='tight');plt.close(fig)
print(out)
