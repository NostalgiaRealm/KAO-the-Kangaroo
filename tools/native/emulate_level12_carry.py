#!/usr/bin/env python3
"""Original carry arithmetic on prepared actual Level12 triangle/track inputs.

Only the owner pose-update callback is an inert RET: its already posed matrix
and collision vertices are supplied explicitly. Not a live support acquisition,
full player update, script phase, tangent-loader, or native traversal test.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from emulate_particle_scheduler import machine

def main():
    p=argparse.ArgumentParser();p.add_argument('exe',type=Path);p.add_argument('--output',type=Path,default=Path('evidence/native/level12-platform-carry.json'));a=p.parse_args()
    if a.output.exists():raise ValueError('Fresh output required')
    binary=a.exe.read_bytes();sha=lambda b:hashlib.sha256(b).hexdigest()
    assert sha(binary)=='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
    fixture_path=Path('evidence/native/level12-motion-sampler.json');fixture=json.loads(fixture_path.read_text());scene_path=Path(fixture['scene']);scene_bytes=scene_path.read_bytes();assert sha(scene_bytes)==fixture['sceneSha256'];scene=json.loads(scene_bytes)
    u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x10000)
    owner,face,vertices,source,previous=0x20000000,0x20000300,0x20000400,0x20000800,0x20000c00
    callback=0x30001000;u.mem_write(callback,b'\xc3');sine=Path('evidence/reference/native-sine-table.bin').read_bytes();u.mem_write(0x628c7c,sine)
    f=lambda v:struct.unpack('<f',struct.pack('<f',v))[0]
    def floats(address,values):u.mem_write(address,struct.pack('<'+'f'*len(values),*values))
    def readf(address,count):return list(struct.unpack('<'+'f'*count,u.mem_read(address,count*4)))
    reflect=lambda v:[v[0],v[1],-v[2]]
    def pose(position):
        matrix=[1,0,0,0,0,1,0,0,0,0,1,0,*reflect(position),1]
        floats(owner+0xb8,matrix);call(0x494e60,vertices,source,owner+0xb8,3)
    cases=[]
    for obj in scene['motionObjects']:
        part=next(v for v in scene['collisions'] if v.get('motionId')==obj['id'])
        face_index=next(i for i,plane in enumerate(part['planes']) if plane[1]>.99)
        indices=part['indices'][face_index*3:face_index*3+3];indices=[indices[0],indices[2],indices[1]]
        local=[reflect(part['positions'][i*3:i*3+3]) for i in indices]
        floats(source,[v for point in local for v in point+[1]])
        rows=[c for c in fixture['cases'] if c['object']==obj['name'] and c['track']==0]
        frames=sorted(set(c['frame'] for c in rows));frames=[frames[0],frames[len(frames)//2],frames[-1]]
        probes=[(frame,None) for frame in frames]
        if obj is scene['motionObjects'][0]:probes.extend((0,delta) for delta in [99,100,101])
        for frame,cutoff_delta in probes:
            old=next(c for c in rows if c['frame']==frame and c['quarter']==0)['native'];new=next(c for c in rows if c['frame']==frame and c['quarter']==1)['native']
            if cutoff_delta is not None:new=[old[0]+cutoff_delta,old[1],old[2]]
            u.mem_write(owner,bytes(0x200));u.mem_write(face,bytes(32));put(owner+0x20,callback);put(owner+0x38,vertices)
            u.mem_write(face+0x10,struct.pack('<3H',0,1,2));u.mem_write(face+0x1a,struct.pack('<h',-1))
            put(0x565964,owner);put(0x566098,face);put(0x565a94,0);put(0x566a34,1);floats(0x56593c,[100])
            pose(old);world=readf(vertices,12);start=[f(sum(world[j*4+i] for j in range(3))/3) for i in range(3)]
            floats(0x578d24,start);floats(previous,start);u.mem_write(0x578d1e,struct.pack('<H',49152))
            call(0x467550,previous,49152);anchor=readf(0x5669f4,3)
            pose(new);call(0x4671c0)
            cases.append({'kind':'authored-quarter' if cutoff_delta is None else 'synthetic-cutoff-control','syntheticDisplacement':cutoff_delta,'object':obj['name'],'track':0,'frame':frame,'fromQuarter':0,'toQuarter':1,'sourceTriangle':face_index,'localTriangle':[[v[0],v[1],-v[2]] for v in local],
                'previousTranslation':old,'translation':new,'start':reflect(start),'nativeLocalAnchor':reflect(anchor),'nativePosition':reflect(readf(0x578d24,3)),
                'nativeSupportRetained':word(0x565964)==owner,'nativeYaw':struct.unpack('<H',u.mem_read(0x578d1e,2))[0],
                'nativeWorldTriangle':[[world[j*4],world[j*4+1],-world[j*4+2]] for j in range(3)]})
    result={'scope':__doc__,'binarySha256':sha(binary),'fpcw':'007f','functions':['00467550','004671c0','00466f50','00494e60','0042e030'],
      'dependencies':{'ownerPoseCallback':'inert RET; exact prepared pose supplied','trigonometry':'retained native table'},'sources':{str(fixture_path):sha(fixture_path.read_bytes()),str(scene_path):sha(scene_bytes),'evidence/reference/native-sine-table.bin':sha(sine)},'cases':cases}
    a.output.write_text(json.dumps(result,indent=2)+'\n');print(json.dumps({'output':str(a.output),'cases':len(cases),'retained':sum(c['nativeSupportRetained'] for c in cases)}))
if __name__=='__main__':main()
