#!/usr/bin/env python3
"""Execute original494f00 camera transform and4a8a60 camera-normal UV writes.

No game/native process or GPU. Original PC24 arithmetic, topology, shared
normal accumulation and unsigned-short truncation execute unchanged.
"""
import argparse,hashlib,json,struct,sys
from pathlib import Path
from unicorn.x86_const import UC_X86_REG_FPSW,UC_X86_REG_FPTAG
from emulate_particle_scheduler import machine
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools'))
from kao_formats import read_level
IDENTITY=[1.,0.,0.,0.,0.,1.,0.,0.,0.,0.,1.,0.,0.,0.,100.,1.]
MIXED=[.8,.1,.6,0.,-.2,.95,.05,0.,-.6,-.2,.8,0.,123.25,-20.5,300.,1.]
def execute(binary,positions,polygons,view):
 u,put,word,ret,call=machine(binary);u.reg_write(UC_X86_REG_FPSW,0);u.reg_write(UC_X86_REG_FPTAG,0xffff);u.mem_map(0x20000000,0x100000)
 owner,vertices,projected,faces,scratch,stream,matrix=[0x20000000+x for x in (0,0x1000,0x20000,0x40000,0x60000,0x80000,0xf0000)]
 n=len(positions)//3;u.mem_write(vertices,b''.join(struct.pack('<4f',*positions[i:i+3],0.)for i in range(0,len(positions),3)))
 u.mem_write(matrix,struct.pack('<16f',*view));put(0x4de82c,0x41800000);put(0x4de7e8,0x46fffe00)
 call(0x494f00,projected,vertices,matrix,n)
 transformed=[struct.unpack('<f',u.mem_read(projected+i*32+j*4,4))[0]for i in range(n)for j in range(3)]
 u.mem_write(faces,b''.join(struct.pack('<4f4H2I',0.,0.,0.,0.,*p[:3],p[3]if len(p)==4 else 0,64 if len(p)==4 else 0,0)for p in polygons))
 #Two display lists and duplicate indices exercise every stream write while
 #the original shared normal array remains independent of display splitting.
 indices=list(range(n))+list(reversed(range(min(n,5))));chunks=[indices[i:i+200]for i in range(0,len(indices),200)];half=max(1,len(chunks)//2)
 blocks=[chunks[:half],chunks[half:]];data=bytearray();offsets=[]
 for strips in blocks:
  data+=struct.pack('<HH',7,len(strips)*8)
  for strip in strips:
   data+=struct.pack('<BB',len(strip),173)
   for index in strip:offsets.append(len(data));data+=struct.pack('<HHH',index,17,29)
 u.mem_write(stream,bytes(data));put(owner+0x3c,projected);put(owner+0x44,n);put(owner+0x4c,faces);put(owner+0x58,len(polygons));put(owner+0x1c8,stream);put(owner+0x1d0,1);put(owner+0x1dc,1)
 call(0x4a8a60,scratch,owner)
 written=[struct.unpack('<3H',u.mem_read(stream+offset,6))for offset in offsets]
 expected=[None]*(n*2)
 for index,a,b in written:
  if expected[index*2]is not None:assert expected[index*2:index*2+2]==[a,b]
  expected[index*2:index*2+2]=[a,b]
 return{'positions':positions,'polygons':polygons,'view':view,'viewPositions':transformed,'uv':expected,'displayWrites':len(written)}
def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[];inventory=[]
 synthetic=[('triangle',[0.,0.,0.,0.,1.,0.,0.,0.,1.],[[0,1,2]]),('unequal-areas',[0.,0.,0.,0.,1.,0.,0.,0.,1.,1000.,0.,0.],[[0,1,2],[0,2,3]]),('nonplanar-quad',[0.,0.,0.,3.,0.,0.,3.,2.,0.,0.,2.,1.],[[0,1,2,3]]),('degenerate-orphan',[0.,0.,0.,0.,0.,0.,0.,0.,0.,17.,23.,41.],[[0,1,2]])]
 for name,positions,polygons in synthetic:
  for index,view in enumerate((IDENTITY,MIXED)):cases.append({'name':f'{name}/{index}',**execute(binary,positions,polygons,view)})
 for path in sorted((ROOT/'extracted/world').rglob('map-win.bin')):
  raw=path.read_bytes();data=read_level(raw,str(path));flagged=[o for o in data['objectStates']if o['flags']&16]
  if not flagged:continue
  inventory.append({'source':path.relative_to(ROOT).as_posix(),'sourceSha256':hashlib.sha256(raw).hexdigest(),'owners':[{'id':o['id'],'name':o['name'],'kind':o['kind'],'flags':o['flags']}for o in flagged]})
  #One original object per scene, plus the moving-object topology if present.
  selected=[flagged[0]]+[o for o in flagged if o['kind']=='moving'][:1]
  for owner in selected:
   collision=next(c for c in data['collisions']if c['sourceOffset']==owner['id']);positions=[v if i%3!=2 else -v for i,v in enumerate(collision['positions'])];polygons=[list(reversed(p))for p in collision['polygons']]
   for index,view in enumerate((IDENTITY,MIXED)):cases.append({'name':f'{path.parent.name}/{owner["name"]}/{index}','source':path.relative_to(ROOT).as_posix(),'sourceOffset':owner['id'],**execute(binary,positions,polygons,view)})
 report={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,'cases':cases,'inventory':inventory}
 (ROOT/'evidence/native/environment-uv-emulated.json').write_text(json.dumps(report,separators=(',',':'))+'\n');print(f'Captured{len(cases)} original cases;{sum(len(x["owners"])for x in inventory)} flagged owners in{len(inventory)} scenes')
if __name__=='__main__':main()
