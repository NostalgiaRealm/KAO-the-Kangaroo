"""Static authored Level11 topology for ordinary-input route planning only."""
import json
from pathlib import Path
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.collections import PolyCollection
import numpy as np
root=Path(__file__).resolve().parents[1]
d=json.loads((root/'public/assets/scenes/level.11.json').read_text())
fig,ax=plt.subplots(figsize=(13,8))
triangles=[];colors=[]
for part in d['collisions']:
 p=np.array(part['positions']).reshape(-1,3)
 for ids in np.array(part['indices']).reshape(-1,3):
  tri=p[ids];normal=np.cross(tri[1]-tri[0],tri[2]-tri[0]);length=np.linalg.norm(normal)
  if length and abs(normal[1]/length)>.55:
   triangles.append(tri[:,[0,2]]);colors.append(tri[:,1].mean())
mesh=PolyCollection(triangles,array=np.array(colors),cmap='terrain',linewidth=.15,edgecolors='#44444430');ax.add_collection(mesh)
for i,b in enumerate(d['bonuses']):
 if not b['difficulty']&2:continue
 x,y,z=b['position'];kind=b['type'];ax.scatter(x,z,c='gold' if kind==0 else '#b40066',s=10 if kind==0 else 35,zorder=3)
 if kind:ax.annotate(f'{i}:type{kind}',(x,z),fontsize=8)
for i,e in enumerate(d['enemies']):
 if not e['enabledWin']:continue
 x,y,z=e['position'];ax.scatter(x,z,c='red',marker='x',s=24,zorder=4);ax.annotate(f'{i}:{e["id"]}',(x,z),fontsize=7,color='#9a0000')
x,y,z=d['spawn']['position'];ax.scatter(x,z,c='blue',s=45,zorder=5);ax.annotate('spawn',(x,z))
ax.set(xlim=(-1000,4000),ylim=(-3000,700),xlabel='Prepared X',ylabel='Prepared Z',title='Level11 authored opening: support, pickups and initial enemy records')
ax.set_aspect('equal');ax.grid(alpha=.2);fig.colorbar(mesh,ax=ax,label='Prepared floor height')
out=root/'evidence/browser/level11-authored-opening.png';fig.savefig(out,dpi=150,bbox_inches='tight');print(out)
