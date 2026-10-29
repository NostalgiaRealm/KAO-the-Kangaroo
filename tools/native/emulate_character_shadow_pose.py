#!/usr/bin/env python3
"""Original shipped-model pose, actor AABB cull and projected shadow vertices.

Uses the actual level01 pig placement and source collision planes. Floor
selection is a host reproduction, not execution of the complete native world
query. Original416440,42dc50,4a5a20 and4175a0 execute unchanged; screen/draw
leaves are captured by emulate_character_shadows.geometry.
"""
import argparse,hashlib,json,math,struct
from pathlib import Path
from unicorn.x86_const import UC_X86_REG_EAX,UC_X86_REG_EIP,UC_X86_REG_ESP
from emulate_vehicle_motion import Kernel,ROOT,f
from emulate_character_shadows import geometry

def floor(scene,position):
    x,y,z=position;best=None
    for part in scene['collisions']:
        if part['kind']!='static':continue
        for i in range(0,len(part['indices']),3):
            plane=part['planes'][i//3];nx,ny,nz,d=plane
            if ny<=1e-5 or part['types'][i//3]&0x4000:continue
            v=[part['positions'][index*3:index*3+3] for index in part['indices'][i:i+3]]
            sides=[(b[0]-a[0])*(z-a[2])-(b[2]-a[2])*(x-a[0])for a,b in zip(v,v[1:]+v[:1])]
            if not(all(s>=0 for s in sides)or all(s<=0 for s in sides)):continue
            h=f(-(nx*x+nz*z+d)/ny)
            if h>y+10 or best and h<=best['y']:continue
            best={'y':h,'plane':plane,'sourceOffset':part['sourceOffset'],'faceIndex':part['faceIndices'][i//3]}
    if best is None:raise RuntimeError('Shipped placement has no static floor')
    return best

def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('exe',type=Path);args=ap.parse_args();binary=args.exe.read_bytes();k=Kernel(binary,0x007f);k.u.mem_map(0x40000000,0x1000000)
    def call(address,*args):
        sp=k.stack+0x1f000;k.write(sp,'I'*(len(args)+1),k.finish,*args);k.u.reg_write(UC_X86_REG_ESP,sp);k.u.emu_start(address,k.finish,count=1000000,timeout=3000000)
        assert k.u.reg_read(UC_X86_REG_EIP)==k.finish
        return k.u.reg_read(UC_X86_REG_EAX)
    model_path=ROOT/'public/assets/models/charact/swinia/output.bin.json';scene_path=ROOT/'public/assets/scenes/level.01.json'
    model=json.loads(model_path.read_text());scene=json.loads(scene_path.read_text());enemy_index=next(i for i,e in enumerate(scene['enemies'])if e['id']=='swinia');placement=scene['enemies'][enemy_index]
    position=list(map(f,placement['position']));hit=floor(scene,position);cursor=0x40000000
    def allocate(size):
        nonlocal cursor
        out=cursor;cursor+=(size+15)&~15;k.u.mem_write(out,bytes((size+15)&~15));return out
    record=allocate(0x100);motions=allocate(len(model['motions'])*40);objects=allocate(len(model['objects'])*96);keys=bytearray();prefix=0
    for i,m in enumerate(model['motions']):
        k.write(motions+i*40+36,'I',prefix);prefix+=m['frameCount']
        for frame in m['keys']:
            for key in frame:keys+=struct.pack('<BB3H3f',*key)
    keyptr=allocate(len(keys));k.u.mem_write(keyptr,bytes(keys));k.write(record+0x38,'4I',motions,len(model['objects']),objects,keyptr)
    count=0
    for i,o in enumerate(model['objects']):
        count+=o['vertexCount'];vertices=b''.join(struct.pack('<4f',*v[:3],0)for group in o['groups']for v in group)
        pointer=allocate(len(vertices));k.u.mem_write(pointer,vertices);k.write(objects+i*96,'I',o['vertexCount']);k.write(objects+i*96+0x2c,'I',pointer)
    output=allocate(count*12);indices=allocate(count*2);k.write(indices,'H'*count,*range(count));descriptor=allocate(0x50);matrix=allocate(64);composed=allocate(64);box=allocate(40);cases=[]
    yaw=math.trunc(f((placement['angle']%360)*(8192/360)))&8191
    for motion,frame,angles,scale in[(2,0,[0,(yaw+4096)*8&65535,0],1),(2,8,[1232,23456,3456],1.25),(0,5,[0,32768,0],.5)]:
        k.write(descriptor,'I',36);k.write(descriptor+4,'3H',*angles);native_position=[position[0],position[1],-position[2]];k.write(descriptor+0x34,'3f',*native_position);k.write(descriptor+0x44,'f',scale)
        call(0x416440,record,output,indices,count,motion,frame,descriptor);world=[k.read(output+i*12,'3f')for i in range(count)]
        call(0x42dc50,matrix,descriptor);world_matrix=k.read(matrix,'16f')
        bounds=model['motions'][motion]['frameBoundsRaw'][frame];k.write(box,'10f',*bounds)
        cameras=[]
        for offset in[[0,80,-600],[3500,80,-600]]:
            cam=[f(native_position[i]+offset[i])for i in range(3)];call(0x42cad0,0x57d728);k.write(0x57d728+48,'3f',*[-v for v in cam]);call(0x472040,0);k.write(0x4de7e8,'f',32767)
            visible=bool(call(0x4a5a20,box,matrix));call(0x42cbd0,composed,matrix,0x57d728)
            cameras.append({'position':cam,'visible':visible,'modelView':k.read(composed,'16f')})
        projections=[]
        for kind in[2,3]:
            plane=hit['plane'];g={'type':kind,'position':native_position,'plane':[plane[0],plane[1],-plane[2],plane[3]],'vertices':world,'size':24,'alpha':255}
            projections.append({'type':kind,'positions':geometry(binary,g)['positions']})
        cases.append({'motion':motion,'frame':frame,'angles':angles,'scale':scale,'position':position,'bounds':bounds,'worldMatrix':world_matrix,'vertices':world,'cameras':cameras,'projections':projections})
    result={'binarySha256':hashlib.sha256(binary).hexdigest(),'modelSha256':hashlib.sha256(model_path.read_bytes()).hexdigest(),'sceneSha256':hashlib.sha256(scene_path.read_bytes()).hexdigest(),'model':'charact/swinia/output.bin','scene':'level.01','enemyIndex':enemy_index,'floor':hit,'fpcw':'007f','scope':__doc__,'cases':cases}
    path=ROOT/'evidence/native/character-shadow-pose-emulated.json';path.write_text(json.dumps(result,separators=(',',':'))+'\n');print(f'Captured {len(cases)} shipped pig poses, {len(cases)*count} world vertices, {len(cases)*2*count} shadow vertices and {len(cases)*2} original AABB culls')
if __name__=='__main__':main()
