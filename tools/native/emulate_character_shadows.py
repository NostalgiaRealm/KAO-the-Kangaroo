#!/usr/bin/env python3
"""Original character shadow geometry and render-time gate/floor dispatch."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def setup(binary):
 u,put,word,ret,call=machine(binary)
 u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def values(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 put(0x5ccda8,0x30001000);u.hook_add(UC_HOOK_CODE,lambda *args:ret(),begin=0x30001000,end=0x30001000)
 return u,put,word,ret,call,floats,values

def geometry(binary,c):
 u,put,word,ret,call,floats,values=setup(binary);model,pos,plane,vertices,projected=0x30010000,0x30011000,0x30012000,0x30020000,0x30060000
 put(model,len(c['vertices']));put(model+24,projected);u.mem_write(model+0xa7,bytes([c['alpha']]))
 floats(pos,*c['position']);floats(plane,*c['plane'])
 for i,p in enumerate(c['vertices']):floats(vertices+i*16,*p,0)
 snapshots=[];draw=[];states=[]
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x494f00:
   dest,src,_,count=[word(sp+i)for i in(4,8,12,16)];snapshots.append([values(src+i*16,3)for i in range(count)])
   for i in range(count):floats(dest+i*32,0,0,1,1,i,0);put(dest+i*32+24,0)
   ret()
  elif address in(0x414bd0,0x414840):draw.append({'kind':'model','alpha':word(sp+12),'mode':word(sp+16)});ret()
  elif address==0x439550:
   ptr,count=word(sp+4),word(sp+8);draw.append({'kind':'quad','colors':[word(ptr+i*32+24)for i in range(count)],'uvs':[values(ptr+i*32+16,2)for i in range(count)]});ret()
  elif address==0x30001004:states.append([word(sp+4),word(sp+8)]);ret()
 for a in(0x494f00,0x414bd0,0x414840,0x439550,0x30001004):u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
 put(0x5ccda8,0x30001004);size=struct.unpack('<I',struct.pack('<f',c['size']))[0];call(0x4175a0,model,pos,plane,vertices,c['type'],size)
 return {'positions':snapshots[0]if snapshots else None,'draw':draw,'states':states}

def gate(binary,c):
 u,put,word,ret,call,floats,values=setup(binary);base=0x52b2f8;model=0x30010000
 put(0x53eb78,1);u.mem_write(base,bytes([c['removed'],c['enabled'],0,c['type']]));floats(base+4,24);put(base+8,model)
 u.mem_write(base+0x7f,bytes([c['alpha']]));floats(base+0x188,c['factor']);floats(base+0x44,12,80,35)
 queries=[];draw=[]
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x444d60:
   pos,info,mask,above=[word(sp+i)for i in(4,8,12,16)];queries.append({'position':values(pos,3),'objectMask':mask,'above':struct.unpack('<f',struct.pack('<I',above))[0]})
   floats(info,0,1,0,0);put(info+16,0x30070000);ret(c['floor'])
  elif address==0x413a60:ret(c['rendered'])
  elif address==0x4175a0:
   draw.append({'alpha':u.mem_read(model+0xa7,1)[0],'position':values(word(sp+8),3),'plane':values(word(sp+12),4),'type':word(sp+20),'size':values(sp+24,1)[0]});ret()
  else:ret()
 for a in(0x444d60,0x413a60,0x4175a0,0x417410,0x4173d0,0x415ad0):u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
 call(0x43c040,0);call(0x43c040,1);call(0x43c400)
 return{'queries':queries,'draw':draw,'renderPass':struct.unpack('<b',u.mem_read(base+2,1))[0],'effectiveAlpha':u.mem_read(base+0x80,1)[0]}

if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[];gates=[]
 points=[[12,80,35],[20,130,45],[-30,105,15],[1200,2500,-200]]
 for kind in range(5):
  for plane in [[0,1,0,0],[.3,.9,.31622776,-30],[0,.6999999,0,0],[0,-1,0,0]]:
   for alpha in[1,128,255]:
    c={'type':kind,'plane':plane,'position':[12,80,35],'vertices':points,'size':10.5,'alpha':alpha};c['native']=geometry(binary,c);cases.append(c)
 for enabled,removed,floor,rendered in[(1,0,1,1),(0,0,1,1),(1,1,1,1),(1,0,0,1),(1,0,1,0)]:
  for alpha in[0,1,128,255]:
   for factor in[0,.5,1]:
    c={'enabled':enabled,'removed':removed,'floor':floor,'rendered':rendered,'alpha':alpha,'factor':factor,'type':3};c['native']=gate(binary,c);gates.append(c)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':'Full4175a0 including original417df0 light projection and417b50 anvil quad. Projection-to-screen and draw leaves captured. Full43c040 both passes followed43c400; controlled floor/model-visible leaves isolate gate/order from geometry.','geometry':cases,'gates':gates}
 Path('evidence/native/character-shadows-emulated.json').write_text(json.dumps(result,separators=(',',':'))+'\n');print('Captured',len(cases),'shadow geometry cases and',len(gates),'render-time floor/gate sequences')
