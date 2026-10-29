#!/usr/bin/env python3
"""Offline map of sampled Level6 support. No browser or source edits."""
import json
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
d=json.load(open('evidence/browser/level06-source-geometry.json'))
for name,limits,size in [('opening',(-3000,950,0,1250),(15,6)),('course',(-1200,1000,-8100,200),(6,16))]:
 fig,ax=plt.subplots(figsize=size)
 g=[v for v in d['grid'] if limits[0]<=v['x']<=limits[1] and limits[2]<=v['z']<=limits[3]]
 sc=ax.scatter([v['x'] for v in g],[v['z'] for v in g],c=[v['y'] for v in g],s=15,cmap='terrain',vmin=1600,vmax=2100,marker='s')
 for z in d['zones']:
  if z['name'].startswith('zone_krople'):continue
  lo,hi=z['min'],z['max']
  if hi[0]<limits[0] or lo[0]>limits[1] or hi[2]<limits[2] or lo[2]>limits[3]:continue
  c='red' if 'hole' in z['name'] or 'kill' in z['name'] else 'blue'
  ax.add_patch(Rectangle((lo[0],lo[2]),hi[0]-lo[0],hi[2]-lo[2],fill=False,ec=c,lw=.7))
  ax.text((lo[0]+hi[0])/2,(lo[2]+hi[2])/2,z['name'].replace('zone_',''),fontsize=6,color=c)
 for v in d['coinFloor']:
  p=v['position']
  if limits[0]<=p[0]<=limits[1] and limits[2]<=p[2]<=limits[3]:ax.scatter(p[0],p[2],c='gold' if v['type']==0 else 'magenta',s=12,edgecolors='k',linewidths=.3)
 p=d['spawn']['position'];ax.scatter(p[0],p[2],marker='*',c='red',s=80);ax.text(p[0],p[2],'spawn',fontsize=8)
 ax.set(xlim=limits[:2],ylim=limits[2:],xlabel='Prepared X',ylabel='Prepared Z',title='Level6 '+name+' — offline support survey, not a verified route')
 ax.set_aspect('equal');ax.grid(alpha=.2);fig.colorbar(sc,ax=ax,label='Highest sampled floor below Y2100')
 fig.savefig(f'evidence/browser/level06-{name}-survey.png',dpi=150,bbox_inches='tight');plt.close(fig)
