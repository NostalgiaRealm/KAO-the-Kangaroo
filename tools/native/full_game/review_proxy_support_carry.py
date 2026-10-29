#!/usr/bin/env python3
"""Bounded original support carry on shipped animated proxy parts.

No runtime, input, save, binary or product mutation. Actual source keys and
placements are supplied; the owner's pose callback is inert because this
fixture supplies the exact original part transform and transformed triangle.
Support acquisition by the full floor traversal is not executed.
"""
import argparse
import hashlib
import json
import math
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from emulate_particle_scheduler import machine
from kao_formats import read_model

SHA = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
def sha(p): return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def reflect(p): return [p[0], p[1], -p[2]]
def cross(a,b): return [a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]]

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--output',type=Path,required=True);a=ap.parse_args()
    if a.output.exists():raise ValueError('Fresh output required')
    exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe');assert sha(exe)==SHA
    latestpath=Path('recovered-source/modules/installed-kao.exe/latest.json');latest=json.loads(latestpath.read_text());assert latest['state']=='export_verified'
    export=Path(latest['attempt_path'])/'export';sine=Path('evidence/reference/native-sine-table.bin')
    files={exe,latestpath,sine,Path(__file__),Path('tools/native/emulate_particle_scheduler.py'),Path('tools/kao_formats.py')}
    for addr in ['004554c0','0045f4b0','00466f50','004671c0','00467550','00410960','004109f0','00494e60']:
        files.update([export/'functions'/f'{addr}.c',export/'assembly'/f'{addr}.asm'])
    cases=[]
    for sceneid,name,bone in [('level.03','tasciag1',3),('level.08','kladka_1',1)]:
        scenepath=Path(f'public/assets/scenes/{sceneid}.json');scene=json.loads(scenepath.read_text());placement=next(p for p in scene['proxies'] if p['name']==name)
        modelpath=Path(f'public/assets/models/objects/{placement["model"].lower()}/output.bin.json');data=json.loads(modelpath.read_text())
        rawpath=Path('extracted')/data['source'];raw=rawpath.read_bytes();parsed=read_model(raw,str(rawpath))
        # Older prepared proxy files omit parentIndex; this support query uses
        # original flat vertex/part ownership, not a hierarchy traversal.
        assert [{k:o[k] for k in ['name','vertexCount','groupCount','groups']} for o in data['objects']]==[{k:o[k] for k in ['name','vertexCount','groupCount','groups']} for o in parsed['objects']]
        assert data['motions']==parsed['motions'] and data['facesRaw']==parsed['facesRaw']
        files.update([scenepath,modelpath,rawpath])
        keybytes=b''.join(struct.pack('<BB3H3f',*key) for m in data['motions'] for frame in m['keys'] for key in frame)
        keyoffset=raw.find(keybytes);assert keyoffset>=0
        offset=sum(o['vertexCount'] for o in data['objects'][:bone]);obj=data['objects'][bone]
        candidates=[(i,[face[0],face[4],face[2]]) for i,face in enumerate(data['facesRaw']) if not(face[6]&4) and all(offset<=face[j]<offset+obj['vertexCount'] for j in [0,2,4])]
        for frame,quarter,newframe,newquarter in [(0,0,0,1),(0,0,1,0)]:
            u,put,word,ret,call=machine(exe.read_bytes());u.mem_map(0x20000000,0x100000)
            owner,face,vertices,source,prior,model,motions,keys,matrix= [0x20000000+n for n in [0,0x300,0x400,0x800,0xc00,0x1000,0x1200,0x2000,0x60000]]
            callback=0x30001000;u.mem_write(callback,b'\xc3');u.mem_write(0x628c7c,sine.read_bytes())
            def floats(at,values):u.mem_write(at,struct.pack('<'+'f'*len(values),*values))
            def readf(at,count):return list(struct.unpack('<'+'f'*count,u.mem_read(at,4*count)))
            put(owner+0x20,callback);put(owner+0x34,placement['flags']);put(owner+0x38,vertices);put(owner+0x18c,model)
            put(model+0x38,motions,len(data['objects']),0,keys);prefix=0
            for i,m in enumerate(data['motions']):put(motions+i*40,m['frameCount']);put(motions+i*40+36,prefix);prefix+=m['frameCount']
            u.mem_write(keys,keybytes);put(owner+0x144,6);u.mem_write(owner+0x148,struct.pack('<3H',*placement['rotationRaw']))
            floats(owner+0x178,reflect(placement['position']));floats(owner+0x188,[placement['scale']])
            u.mem_write(face+0x10,struct.pack('<3H',0,1,2));u.mem_write(face+0x1a,struct.pack('<h',bone))
            put(0x565964,owner);put(0x566098,face);put(0x565a94,face);put(0x566a34,1);floats(0x56593c,[100])
            def pose(fr,qu):
                put(owner+0x100,fr,0,0,0);put(0x557d3c,qu);call(0x42cad0,matrix);call(0x466f50,matrix)
                return readf(matrix,16)
            oldmatrix=pose(frame,quarter)
            selected=None
            for faceindex,indices in candidates:
                group=obj['groups'][data['motions'][0]['keys'][frame][bone][0]]
                local=[group[i-offset] for i in indices];floats(source,[v for point in local for v in point+[1]])
                call(0x494e60,vertices,source,matrix,3);v=[readf(vertices+i*16,3) for i in range(3)]
                n=cross([v[1][j]-v[0][j] for j in range(3)],[v[2][j]-v[0][j] for j in range(3)]);length=math.sqrt(sum(x*x for x in n))
                if length and n[1]/length>.9:selected=(faceindex,indices,local,v,n[1]/length);break
            assert selected is not None,(sceneid,name,bone)
            faceindex,indices,local,oldvertices,normaly=selected
            start=[struct.unpack('<f',struct.pack('<f',sum(v[j] for v in oldvertices)/3))[0] for j in range(3)]
            floats(0x578d24,start);floats(prior,start);u.mem_write(0x578d1e,struct.pack('<H',8192));call(0x467550,prior,8192)
            anchor=readf(0x5669f4,3);heading=readf(0x5660c4,3)
            newmatrix=pose(newframe,newquarter);call(0x494e60,vertices,source,matrix,3);newvertices=[readf(vertices+i*16,3) for i in range(3)]
            call(0x4671c0);end=readf(0x578d24,3);yaw=struct.unpack('<H',u.mem_read(0x578d1e,2))[0]
            cases.append({'scene':sceneid,'name':name,'placement':placement|{'colorsBGRA':None},'modelPath':str(modelpath),'rawModelPath':str(rawpath),'rawKeysOffset':keyoffset,'rawKeysBytes':len(keybytes),'rawKeysSha256':hashlib.sha256(keybytes).hexdigest(),'bone':bone,'boneName':obj['name'],'faceIndex':faceindex,'nativeSourceIndices':indices,'localVertices':local,'sourceFaceFlags':data['facesRaw'][faceindex][6],'oldFrame':frame,'oldQuarter':quarter,'newFrame':newframe,'newQuarter':newquarter,'nativeOldMatrix':oldmatrix,'nativeNewMatrix':newmatrix,'nativeOldVertices':oldvertices,'nativeNewVertices':newvertices,'normalY':normaly,'start':reflect(start),'startYaw':8192,'nativeEnd':reflect(end),'nativeDelta':reflect([end[i]-start[i] for i in range(3)]),'nativeYaw':yaw,'supportRetained':word(0x565964)==owner,'nativeLocalAnchor':anchor,'nativeHeadingAnchor':heading,'scriptActivation':[line.strip() for line in scene['scripts']['prog_ini'].splitlines() if name.lower()+'.vplay' in line.lower()]})
    report={'schema':1,'scope':__doc__,'fpcw':'007f','exeSha256':SHA,'cases':cases,'inputs':{str(p):sha(p) for p in sorted(files)},'admission':'Original same-part face index is reconstructed from unchanged source vertices exactly as4554c0. Actual scripted placement and motion0 are supplied. Each selected original triangle faces up. Full native floor acquisition/body queries are outside this fixture.','findingBoundary':'Native carry outputs are original execution, not an earned campaign or native live observation. The follow-up port comparison must exercise actual proxy collision and TriangleWorld paths.'}
    with a.output.open('x') as f:json.dump(report,f,indent=2);f.write('\n')
    print(json.dumps({'output':str(a.output),'sha256':sha(a.output),'cases':[{'scene':c['scene'],'name':c['name'],'to':[c['newFrame'],c['newQuarter']],'delta':c['nativeDelta'],'yaw':c['nativeYaw'],'support':c['supportRetained']} for c in cases]}))
if __name__=='__main__':main()
