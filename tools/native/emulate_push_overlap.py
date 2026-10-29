#!/usr/bin/env python3
"""Original 424840 polyhedron query on explicit meshes; world-coordinate callback is a RET."""
import argparse,copy,hashlib,json,math,random,struct
from pathlib import Path
from emulate_vehicle_motion import Kernel,ROOT,f
from unicorn.x86_const import UC_X86_REG_EAX

def owner(vertices,faces,id=1,kind='static',flags=0):
    return dict(id=id,kind=kind,runtimeFlags=flags,vertices=vertices,faces=faces,bounds={'min':[min(v[i] for v in vertices) for i in range(3)],'max':[max(v[i] for v in vertices) for i in range(3)]})

def box(lo,hi,id=1,kind='static'):
    vertices=[[x,y,z] for x in (lo[0],hi[0]) for y in (lo[1],hi[1]) for z in (lo[2],hi[2])]
    faces=[]
    for axis in range(3):
        for side in range(2):
            indices=[i for i,v in enumerate(vertices) if v[axis]==[lo,hi][side][axis]]
            # Counterclockwise polygon, not a crossed quad; order does not affect plane-straddling.
            indices=[indices[0],indices[1],indices[3],indices[2]]
            plane=[0,0,0,0];plane[axis]=[-1,1][side];plane[3]=-plane[axis]*[lo,hi][side][axis]
            faces.append(dict(indices=indices,type=64,plane=plane))
    return owner(vertices,faces,id,kind)

def fixtures():
    result=[]
    q=box([-1,-1,-1],[1,1,1],99,'pushable')
    for name,lo,hi in [('apart',[2,-1,-1],[4,1,1]),('touch',[1,-1,-1],[3,1,1]),('cross',[.5,-.5,-.5],[2,.5,.5]),('inside',[-.5,-.5,-.5],[.5,.5,.5]),('contains',[-2,-2,-2],[2,2,2]),('same',[-1,-1,-1],[1,1,1]),('corner',[.9,.9,.9],[2,2,2])]:
        result.append(dict(id=name,query=q,owners=[box(lo,hi)]))
    for flag in [1,2,0x20,0x40,0x60,0x80,0x4000]:
        o=box([.5,-.5,-.5],[2,.5,.5]);o['runtimeFlags']=flag
        result.append(dict(id=f'owner-flag-{flag:x}',query=q,owners=[o]))
    o=box([.5,-.5,-.5],[2,.5,.5]);disabled=copy.deepcopy(o)
    for face in disabled['faces']:face['type']|=0x4000
    result.append(dict(id='disabled-candidate-faces',query=q,owners=[disabled]))
    for face_index in range(6):
        query=copy.deepcopy(q);query['faces'][face_index]['type']|=0x4000
        result.append(dict(id=f'disabled-query-face-{face_index}',query=query,owners=[o]))
    result.append(dict(id='source-owner-order',query=q,owners=[box([.5,-.5,-.5],[2,.5,.5],3,'pushable'),box([.5,-.5,-.5],[2,.5,.5],2,'moving'),o]))
    result.append(dict(id='self-owner',query=q,owners=[q]))
    # 0.01 is a double comparison constant, not a float32 threshold.
    for n in [-.010000000707805157,-.009999999776482582,0,.009999999776482582,.010000000707805157]:
        vertices=[[n,-2,-2],[n,2,-2],[n,2,2],[n,-2,2]]
        target=owner(vertices,[dict(indices=[0,1,2,3],type=64,plane=[1,0,0,-n])])
        for seed in [0,1,4,5]:
            result.append(dict(id=f'threshold-{n}-{seed}',query=q,owners=[target],scratch=[seed]*8))
        # Add query vertices inside the classification dead band while other
        # vertices still straddle the plane, exposing the persistent byte rule.
        query=copy.deepcopy(q);query['vertices'][0][0]=n;query['vertices'][1][0]=n
        target=owner([[0,-2,-2],[0,2,-2],[0,2,2],[0,-2,2]],[dict(indices=[0,1,2,3],type=64,plane=[1,0,0,0])])
        for seed in [0,1,4,5]:result.append(dict(id=f'near-query-vertex-{n}-{seed}',query=query,owners=[target],scratch=[seed]*8))
    rng=random.Random(424840)
    for i in range(160):
        vertices=[[f(rng.uniform(-2,2)) for _ in range(3)] for _ in range(3+(i%2))]
        a,b,c=vertices[:3];u=[b[j]-a[j] for j in range(3)];v=[c[j]-a[j] for j in range(3)];n=[u[1]*v[2]-u[2]*v[1],u[2]*v[0]-u[0]*v[2],u[0]*v[1]-u[1]*v[0]]
        length=math.sqrt(sum(x*x for x in n));n=list(map(f,[x/length for x in n]));plane=n+[f(-sum(n[j]*a[j] for j in range(3)))]
        target=owner(vertices,[dict(indices=list(range(len(vertices))),type=64 if len(vertices)==4 else 0,plane=plane)])
        result.append(dict(id=f'oblique-{i}',query=q,owners=[target],scratch=[rng.choice([0,1,4]) for _ in range(8)]))
    return result

def main():
    ap=argparse.ArgumentParser();ap.add_argument('exe',type=Path);a=ap.parse_args();binary=a.exe.read_bytes();k=Kernel(binary,0x7f)
    k.u.mem_write(k.finish+8,b'\xc3');cases=fixtures()
    for case in cases:
        cursor=k.heap+0x6000;address_ids={}
        def put(row,address):
            nonlocal cursor
            vertices=cursor;cursor+=len(row['vertices'])*16;faces=cursor;cursor+=len(row['faces'])*32
            k.u.mem_write(address,bytes(512));k.write(address,'I',row['runtimeFlags']);k.write(address+4,'6f',*(row['bounds']['min']+row['bounds']['max']))
            k.write(address+0x20,'I',k.finish+8);k.write(address+0x38,'I',vertices);k.write(address+0x44,'I',len(row['vertices']));k.write(address+0x4c,'I',faces);k.write(address+0x58,'I',len(row['faces']))
            for i,v in enumerate(row['vertices']):k.write(vertices+i*16,'4f',*v,0)
            for i,face in enumerate(row['faces']):
                indices=face['indices']+[0]*(4-len(face['indices']));k.write(faces+i*32,'4f4H4H',*face['plane'],*indices,face['type'],0,0,0)
            address_ids[address]=row['id']
        query_ptr=k.heap;put(case['query'],query_ptr)
        for category,base in [('static',0x635738),('moving',0x635740),('pushable',0x635748)]:
            rows=[o for o in case['owners'] if o['kind']==category]
            start=k.heap+{'static':0x1000,'moving':0x2000,'pushable':0x3000}[category]
            k.write(base,'2I',len(rows),start)
            for i,row in enumerate(rows):put(row,start+i*512)
        # Same owner pointer is excluded, rather than merely an equal numeric label.
        if case['id']=='self-owner':k.write(0x635748,'2I',1,query_ptr)
        k.u.mem_write(0x523994,bytes(1024));k.u.mem_write(0x523994,bytes(case.get('scratch',[])))
        k.write(k.stack+0x1f004,'3I',query_ptr,k.heap+0x5000,case.get('objectMask',1));k.call(0x424840)
        address=k.read(k.heap+0x5000,'I');case['expected']={'blocked':bool(k.u.reg_read(UC_X86_REG_EAX)),'owner':address_ids.get(address),'scratch':list(k.u.mem_read(0x523994,len(case['query']['vertices']))),'center':k.read(0x523984,'3f'),'radius':k.read(0x523980,'f')}
    translations=[]
    for name in ['bonus.18','level.11']:
        data=json.loads((ROOT/'public/assets/scenes'/f'{name}.json').read_text())
        for part in [p for p in data['collisions'] if p['kind']=='pushable'][:2]:
            for offset in [[0,0,0],[.0031,1.27,-.005],[125.2,0,36.1],[-1234.567,8.3,5678.912]]:
                offset=list(map(f,offset));vertices=[part['positions'][i:i+3] for i in range(0,len(part['positions']),3)]
                native=[[v[0],v[1],-v[2]] for v in vertices];faces=[]
                for fi,indices in enumerate(part['polygons']):
                    t=part['faceIndices'].index(fi);p=part['planes'][t]
                    faces.append(dict(indices=list(reversed(indices)),plane=[p[0],p[1],-p[2],p[3]],type=part['types'][t]))
                row=owner(native,faces,part['sourceOffset'],'pushable');cursor=k.heap+0x6000;put(row,k.heap)
                source=k.heap+0x18000
                for i,v in enumerate(native):k.write(source+i*16,'4f',*v,0)
                k.write(k.heap+0x114,'I',source);k.write(k.heap+0x120,'3f',offset[0],offset[1],-offset[2]);k.write(k.heap+0x12c,'3f',999,999,999)
                k.write(k.stack+0x1f004,'2I',k.heap,1);k.call(0x4acfd0)
                vp=k.read(k.heap+0x38,'I');fp=k.read(k.heap+0x4c,'I');expected_vertices=[];expected_planes=[]
                for i in range(len(vertices)):
                    v=k.read(vp+i*16,'3f');expected_vertices.append([v[0],v[1],-v[2]])
                for i in range(len(faces)):
                    p=k.read(fp+i*32,'4f');expected_planes.append([p[0],p[1],-p[2],p[3]])
                translations.append(dict(id=f'{name}-{part["sourceOffset"]}-{offset}',part=part,offset=offset,expectedVertices=expected_vertices,expectedPlanes=expected_planes))
    result={'binarySha256':hashlib.sha256(binary).hexdigest(),'method':'Original 00424840,00424a00,00424bb0 executed unchanged in Unicorn. Synthetic owner callbacks return immediately because fixture vertices already have world coordinates. Original004acfd0 additionally translates shipped pushable vertices and regenerates planes. FPCW007f from live gameplay evidence.','scope':'Plane-straddling and source owner ordering on controlled meshes plus shipped mesh translations; does not prove full puzzle routes or lazy moving-object transforms.','cases':cases,'translations':translations}
    output=ROOT/'evidence/native/push-overlap-emulated.json';output.write_text(json.dumps(result,indent=2)+'\n');print(json.dumps({'cases':len(cases),'blocked':sum(c['expected']['blocked'] for c in cases),'output':str(output)}))
if __name__=='__main__':main()
