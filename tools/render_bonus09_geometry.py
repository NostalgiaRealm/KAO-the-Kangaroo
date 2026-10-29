#!/usr/bin/env python3
"""Plot the retained initial bonus09 floor queries, without simulating a route."""
from pathlib import Path
import hashlib,json
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle

root=Path(__file__).resolve().parents[1]
source=root/'evidence/browser/bonus09-initialized-geometry-C4EJp4cE.json'
data=json.loads(source.read_text())
out=root/'evidence/browser/bonus09-initialized-geometry-C4EJp4cE.png'
if out.exists():raise SystemExit('Refusing to overwrite retained image')
fig,ax=plt.subplots(figsize=(10,10),layout='constrained')
categories=[('Below Y0','#a0afbb',lambda f:f is not None and f['y']<0),
            ('Static floor Y≥0','#e6edf1',lambda f:f is not None and f['y']>=0 and f['kind']=='static'),
            ('Paused moving floor','#efc98d',lambda f:f is not None and f['y']>=0 and f['kind']=='moving')]
for label,color,fn in categories:
    rows=[p for p in data['grid'] if fn(p['floor'])]
    ax.scatter([r['x'] for r in rows],[r['z'] for r in rows],s=45,marker='s',c=color,label=label,linewidths=0)
for p in data['moving']:
    lo,hi=p['bounds']['min'],p['bounds']['max']
    ax.add_patch(Rectangle((lo[0],lo[2]),hi[0]-lo[0],hi[2]-lo[2],fill=False,edgecolor='#945c19',linewidth=1.2))
    ax.text(p['position'][0],p['position'][2],p['name'],ha='center',va='center',fontsize=8,color='#734306')
for b in data['pickups']:
    x,y,z=b['position'];ax.scatter([x],[z],s=18,c='#f0c000',edgecolors='#57450b',linewidths=.4,zorder=4)
    ax.annotate(str(b['index']),(x,z),xytext=(4,3),textcoords='offset points',fontsize=6,zorder=5)
x,y,z=data['spawn']['position'];ax.scatter([x],[z],c='#bc2b2b',marker='*',s=100,label='Authored entry',zorder=6)
x,y,z=data['exit']['center'];ax.scatter([x],[z],c='#1465b0',marker='*',s=100,label='Exit centre',zorder=6)
ax.set_xlim(-4800,-2100);ax.set_ylim(-1100,1850);ax.set_aspect('equal');ax.grid(alpha=.15)
ax.set_xlabel('Prepared X');ax.set_ylabel('Prepared Z = −native Z')
ax.set_title('Bonus09 initial floor queries — numbered60 coins\n40-unit point grid; no clearance, collapse or route validation')
ax.legend(loc='upper left',fontsize=8)
fig.savefig(out,dpi=160);plt.close(fig)
record={'scope':'Plot of retained initialized floor queries only; no simulation or query rerun. Empty white cells have no floor at queryY100/+50. Grid does not prove support or clearance between points.',
        'sourceSha256':hashlib.sha256(source.read_bytes()).hexdigest(),'toolSha256':hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),'imageSha256':hashlib.sha256(out.read_bytes()).hexdigest()}
out.with_name(out.stem+'-image-provenance.json').write_text(json.dumps(record,indent=2)+'\n')
print(out)
