#!/usr/bin/env python3
"""Original416440 source-key pose and type6 vehicle emitter transform."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP
from emulate_vehicle_motion import Kernel,ROOT

def emitters(model):
 faces=list(model['facesRaw']);i=0;end=len(faces)
 while i<end:
  if faces[i][6]&2:end-=1;faces[i],faces[end]=faces[end],faces[i]
  else:i+=1
 return [[f[0],f[2],f[4]]for f in faces[end:]]

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();k=Kernel(binary,0x007f);k.u.mem_map(0x40000000,0x1000000)
 measured=(ROOT/'evidence/reference/native-sine-table.bin').read_bytes();assert bytes(k.u.mem_read(0x628c7c,len(measured)))==measured
 def call(address,*args):
  sp=k.stack+0x1f000;k.write(sp,'I'*(len(args)+1),k.finish,*args);k.u.reg_write(UC_X86_REG_ESP,sp);k.u.emu_start(address,k.finish,count=500000,timeout=3000000)
  assert k.u.reg_read(UC_X86_REG_EIP)==k.finish
 cases=[];models={}
 transforms=[{'rotationRaw':[0,0,0],'position':[0,0,0],'scale':1},{'rotationRaw':[12345,23456,34567],'position':[-4328.4658,77.5133133,16704.3359],'scale':1.25},{'rotationRaw':[65535,8191,16383],'position':[12.5,-33.25,99.125],'scale':.125}]
 for name in['aligator','decha','decha_ex','lotnia','skuter','slizgacz']:
  path=ROOT/'public/assets/models/objects'/name/'output.bin.json';model=json.loads(path.read_text());models[name]=hashlib.sha256(path.read_bytes()).hexdigest();cursor=0x40000000
  def allocate(size):
   nonlocal cursor
   out=cursor;cursor+=(size+15)&~15;k.u.mem_write(out,bytes((size+15)&~15));return out
  record=allocate(0x60);motions=allocate(len(model['motions'])*0x28);objects=allocate(len(model['objects'])*0x60)
  keys=bytearray();prefix=0
  for i,m in enumerate(model['motions']):
   k.write(motions+i*40+36,'I',prefix);prefix+=m['frameCount']
   for frame in m['keys']:
    for key in frame:keys+=struct.pack('<BB3H3f',*key)
  keyptr=allocate(len(keys));k.u.mem_write(keyptr,bytes(keys));k.write(record+0x38,'4I',motions,len(model['objects']),objects,keyptr)
  for i,o in enumerate(model['objects']):
   vertices=bytearray()
   for group in o['groups']:
    for v in group:vertices+=struct.pack('<4f',*v[:3],0)
   pointer=allocate(len(vertices));k.u.mem_write(pointer,bytes(vertices));k.write(objects+i*96,'I',o['vertexCount']);k.write(objects+i*96+0x2c,'I',pointer)
  out=allocate(36);indices=allocate(8);descriptor=allocate(0x50)
  for motion,m in enumerate(model['motions']):
   for frame in sorted(set([0,m['frameCount']//2,m['frameCount']-1])):
    for index,triangle in enumerate(emitters(model)):
     for tr in transforms:
      k.write(indices,'3H',*triangle);k.write(descriptor,'I',6);k.write(descriptor+4,'3H',*tr['rotationRaw']);pos=tr['position'];k.write(descriptor+0x34,'3f',pos[0],pos[1],-pos[2]);k.write(descriptor+0x44,'f',tr['scale'])
      call(0x416440,record,out,indices,3,motion,frame,descriptor)
      cases.append({'model':name,'motion':motion,'frame':frame,'index':index,**tr,'vertices':k.read(out,'9f')})
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','trigTableSha256':hashlib.sha256(measured).hexdigest(),'modelSha256':models,'scope':'Original416440 and all pose/matrix/trig callees without hooks. Expanded20-byte keys and vertex groups are reconstructed from six prepared shipped models; first/middle/final frames of every motion, all emitter triangles and three type6 transforms. Position inputs are prepared Z-reflected; resulting vertices are native XYZ.','cases':cases}
 (ROOT/'evidence/native/vehicle-emitters-emulated.json').write_text(json.dumps(result,separators=(',',':'))+'\n');print('Captured',len(cases),'original source-pose triangles')
if __name__=='__main__':main()
