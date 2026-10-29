#!/usr/bin/env python3
"""Read-only Level10 material3 topology and course map; no physics or route."""
import hashlib
import json
from pathlib import Path
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.collections import PolyCollection
from matplotlib.patches import Rectangle

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / '.local/reference/validated-C4EJp4cE-site/assets/scenes/level.10.json'
OUT = ROOT / 'evidence/browser/level10-course-geometry-C4EJp4cE-v2'
if any(OUT.with_suffix(s).exists() for s in ('.json', '.png')):
    raise SystemExit('Refusing to overwrite geometry evidence')
data = json.loads(SOURCE.read_text())
faces, other = [], []
for part in data['collisions']:
    for i, kind in enumerate(part['types']):
        triangle = [part['positions'][3*v:3*v+3] for v in part['indices'][3*i:3*i+3]]
        if (kind & 60) >> 2 == 3:
            faces.append(dict(owner=part['sourceOffset'], name=part['name'], triangle=i,
                nativeFace=part['faceIndices'][i], type=kind, flags=part['flags'],
                damage=part['damage'], vertices=triangle, normalY=part['planes'][i][1]))
        else:
            other.append([[p[0],p[2]] for p in triangle])

def topology(quantum=None):
    parent=list(range(len(faces)))
    def find(i):
        while parent[i]!=i:
            parent[i]=parent[parent[i]];i=parent[i]
        return i
    def point(p):
        return tuple(p) if quantum is None else tuple(round(v/quantum) for v in p)
    edges={}
    for i,face in enumerate(faces):
        v=[point(p)for p in face['vertices']]
        for a,b in [(0,1),(1,2),(2,0)]:
            edge=tuple(sorted((v[a],v[b])))
            if edge in edges:parent[find(i)]=find(edges[edge])
            else:edges[edge]=i
    groups={}
    for i in range(len(faces)):groups.setdefault(find(i),[]).append(i)
    result=[]
    for indices in groups.values():
        verts=[v for i in indices for v in faces[i]['vertices']]
        area=sum(abs((v[1][0]-v[0][0])*(v[2][2]-v[0][2])-(v[1][2]-v[0][2])*(v[2][0]-v[0][0]))/2 for v in [faces[i]['vertices']for i in indices])
        result.append(dict(triangles=len(indices),projectedArea=area,
            min=[min(v[a]for v in verts)for a in range(3)],max=[max(v[a]for v in verts)for a in range(3)],
            owners=sorted(set(faces[i]['owner']for i in indices))))
    return sorted(result,key=lambda c:-c['projectedArea'])

exact,rounded=topology(),topology(.01)
spawn=data['spawn']['position']
ride=next(p for p in data['proxies']if p['flags']&0x2000)
finish=next(z for z in data['zones']if z['name'].lower()=='zone_the_end')
floor_faces=[f for f in faces if f['normalY']>0]
report=dict(scope='Authored immutable scene geometry only. Material3 edge connectivity is not floor admission, obstacle clearance, a safe route, jump feasibility or earned play. No initial scripts, proxy poses, physics, AI or input executed. Exact XYZ edges and separately disclosed0.01-unit rounded vertices are compared; rounded adjacency is an inference and does not bridge or validate jumps.',
    bundle='index-C4EJp4cE.js',sources={str(SOURCE.relative_to(ROOT)):hashlib.sha256(SOURCE.read_bytes()).hexdigest(),str(Path(__file__).relative_to(ROOT)):hashlib.sha256(Path(__file__).read_bytes()).hexdigest()},
    material3Triangles=len(faces),positiveNormalYTriangles=len(floor_faces),
    exactComponents=exact,roundedVertexQuantum=.01,roundedComponents=rounded,
    spawn=data['spawn'],vehicle={k:ride[k]for k in ['name','model','position','rotationRaw','sourceOffset','flags']},
    finish=finish,pickups=[dict(index=i,**b)for i,b in enumerate(data['bonuses'])],
    triangleOwners=sorted(set(f['owner']for f in faces)),
    proxyModels={model:sum(p['model']==model for p in data['proxies'])for model in sorted(set(p['model']for p in data['proxies']))},
    map='Material3 triangles colored by mean authored height; other triangles gray; proxy origins are markers only. Geometry before initialization, not a collision or route guarantee.')

fig,axes=plt.subplots(1,2,figsize=(13,10),gridspec_kw={'width_ratios':[1.3,1]},layout='constrained')
polys=[[[v[0],v[2]]for v in f['vertices']]for f in faces]
heights=[sum(v[1]for v in f['vertices'])/3 for f in faces]
for ax in axes:
    ax.add_collection(PolyCollection(other,facecolor='#e1e4e7',edgecolor='none'))
    col=PolyCollection(polys,array=heights,cmap='viridis',edgecolor='none');ax.add_collection(col)
    for name,models,color in [('tree',{'DRZEWO4'},'#3b5c2a'),('rock',{'KMIEN1B','KMIEN3B'},'#6c3e2b')]:
        points=[p['position']for p in data['proxies']if p['model'] in models]
        if points:ax.scatter([p[0]for p in points],[p[2]for p in points],s=5,c=color,alpha=.6,label=name+' origin')
    ax.scatter([spawn[0]],[spawn[2]],c='red',s=35,marker='*',label='authored entry',zorder=5)
    ax.scatter([ride['position'][0]],[ride['position'][2]],c='orange',s=25,marker='s',label='board origin',zorder=5)
    for i,b in enumerate(data['bonuses']):
        x,y,z=b['position'];ax.scatter([x],[z],s=25,c='#ffd84d',edgecolors='black',linewidths=.5,zorder=4)
        ax.annotate(str(i),(x,z),xytext=(4,4),textcoords='offset points',fontsize=8,zorder=6)
    lo,hi=finish['min'],finish['max'];ax.add_patch(Rectangle((lo[0],lo[2]),hi[0]-lo[0],hi[2]-lo[2],fill=False,edgecolor='red',linewidth=2))
    ax.set_aspect('equal');ax.set_xlabel('Prepared X');ax.set_ylabel('Prepared Z = −native Z');ax.grid(alpha=.15)
axes[0].autoscale_view();axes[0].set_title('Whole authored course; numbered ten-coin items')
axes[1].set_xlim(5100,9000);axes[1].set_ylim(-8200,-3500);axes[1].set_title('Entry and first descent; proxy origins only')
axes[1].legend(loc='lower left',fontsize=8)
fig.colorbar(col,ax=axes,shrink=.5,label='Mean triangle Y (source units)')
fig.suptitle('Level10 source geometry — not a verified snowboard route',fontsize=14)
fig.savefig(OUT.with_suffix('.png'),dpi=160);plt.close(fig)
report['imageSha256']=hashlib.sha256(OUT.with_suffix('.png').read_bytes()).hexdigest()
OUT.with_suffix('.json').write_text(json.dumps(report,indent=2)+'\n')
print(json.dumps(dict(report=str(OUT.with_suffix('.json')),material3Triangles=len(faces),exactComponents=len(exact),roundedComponents=len(rounded),largestExact=exact[:3])))
