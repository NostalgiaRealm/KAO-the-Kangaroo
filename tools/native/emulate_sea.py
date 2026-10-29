#!/usr/bin/env python3
"""Execute original sea construction, draw UV generation and height query."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary)
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def getfloats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 put(0x55ad34,int(c.get('enabled',True)));put(0x55b194,c.get('alpha',200));put(0x55b088,c.get('color',0xff3587f4))
 floats(0x55b19c,*c['point1']);floats(0x55b1a8,*c['point2']);floats(0x55ae5c,c.get('uTile',.5));floats(0x55b1b8,c.get('vTile',.3))
 floats(0x57d728,1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1)
 arena=0x30010000;states=[];draws=[];matrices=[]
 def hook(uc,address,size,data):
  nonlocal arena
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a540:
   result=arena;arena+=(word(sp+4)+15)&~15;ret(result)
  elif address==0x494050:ret(0)
  elif address==0x494020:ret(42)
  elif address==0x494c90:ret()
  elif address==0x30001000:states.append([word(sp+4),word(sp+8)]);ret()
  elif address==0x494f00:
   dest,src,mat,count=[word(sp+i) for i in (4,8,12,16)];matrices.append(getfloats(mat,16))
   for i in range(count):
    # Capture draw topology/UVs with all vertices inside the projection frustum.
    # Leave the source alpha from49ffc0 intact at+28.
    floats(dest+i*32,0,0,1,1,float(i),0);put(dest+i*32+24,0)
   ret()
  elif address==0x439550:
   ptr,count=word(sp+4),word(sp+8);draws.append([{'index':int(getfloats(ptr+i*32,1)[0]),'uv':getfloats(ptr+i*32+16,2),'color':word(ptr+i*32+24)}for i in range(count)]);ret()
 for address in [0x49a540,0x494050,0x494020,0x494c90,0x494f00,0x439550,0x30001000]:u.hook_add(UC_HOOK_CODE,hook,begin=address,end=address)
 put(0x5ccda8,0x30001000);call(0x49ffc0)
 result={'configured':word(0x5ef388),'active':word(0x5ef38c),'columns':word(0x5ef374),'rows':word(0x5ef378),'vertices':[]}
 for i in range(word(0x5ef37c)):
  result['vertices'].append({'position':getfloats(word(0x5ef380)+i*16,3),'color':word(word(0x5ef384)+i*32+28)})
 put(0x557d3c,c.get('tick',0));call(0x4a0470);result.update(states=states,quads=draws,matrices=matrices)
 queries=[]
 for tick in [0,1,4,8,125,327,328,4095,65535,0x12345678]:
  for enabled,active,y in [(1,1,c['point1'][1]-1),(1,1,c['point1'][1]),(1,1,c['point1'][1]+1),(0,1,c['point1'][1]-1),(1,0,c['point1'][1]-1)]:
   put(0x557d3c,tick);put(0x55ad34,enabled);put(0x5ef38c,active);floats(0x300f0000,123456,y,-999999)
   found=call(0x4a09f0,0x300f0010,0x300f0000)
   queries.append({'tick':tick,'enabled':enabled,'active':active,'position':getfloats(0x300f0000,3),'found':found,'height':getfloats(0x300f0010,1)[0]})
 result['queries']=queries
 return result

if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for props in json.loads(Path('evidence/assets-sea-inventory.json').read_text()):
  c={'name':props['scene'],'point1':list(map(float,props['sea.point1'].split(','))),'point2':list(map(float,props['sea.point2'].split(','))),'alpha':int(props.get('sea.alpha',200)),'uTile':float(props.get('sea.utile',.5)),'vTile':float(props.get('sea.vtile',.3)),'tick':125}
  rgb=list(map(int,props.get('sea.color','53,135,244').split(',')));c['color']=0xff000000|rgb[0]<<16|rgb[1]<<8|rgb[2];cases.append(c)
 cases.extend([{'name':'degenerate','point1':[1,2,3],'point2':[1,2,3],'uTile':-.7,'vTile':-.3,'tick':327},{'name':'unit-length','point1':[0,0,0],'point2':[1,0,0],'alpha':300},{'name':'disabled','point1':[0,0,0],'point2':[4096,0,0],'enabled':False}])
 for c in cases:c['native']=run(binary,c)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','sineTable':'live initialized source table; initializer PC53, runtime PC24','scope':'Full49ffc0 grid/alpha; allocator and procedural texture handles captured. Full4a0470 UV/topology/render state, projection leaf replaces projected XY/clip flags only. Full4a09f0 query with distantXZ and exactY-boundary.','cases':cases}
 Path('evidence/native/sea-emulated.json').write_text(json.dumps(result,separators=(',',':'))+'\n');print('Captured',len(cases),'sea grids,',sum(len(c['native']['vertices'])for c in cases),'vertices,',sum(len(c['native']['quads'])for c in cases),'draw quads and',sum(len(c['native']['queries'])for c in cases),'height queries')
