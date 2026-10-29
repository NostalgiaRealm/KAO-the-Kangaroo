#!/usr/bin/env python3
"""Original hero draw selection and space-accessory attachment matrices.

46c3b0 executes with shipped hero keys reconstructed as native 20-byte keys.
416de0 and all matrix/quaternion callees execute unchanged. Full mesh posing
and final draw calls are captured boundaries; no graphics driver is invoked.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EAX
from emulate_vehicle_motion import Kernel,ROOT

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();k=Kernel(binary,0x007f);u=k.u;u.mem_map(0x40000000,0x1000000)
 modelpath=ROOT/'public/assets/models/charact/denis.win/output.bin.json';model=json.loads(modelpath.read_text());cursor=0x40000000
 def allocate(n):
  nonlocal cursor
  ptr=cursor;cursor+=(n+15)&~15;return ptr
 def call(address,*args):
  sp=k.stack+0x1f000;k.write(sp,'I'*(len(args)+1),k.finish,*args);u.reg_write(UC_X86_REG_ESP,sp);u.emu_start(address,k.finish,count=1000000,timeout=3000000)
  assert u.reg_read(UC_X86_REG_EIP)==k.finish
 def ret(value=0):
  sp=u.reg_read(UC_X86_REG_ESP);u.reg_write(UC_X86_REG_EIP,k.read(sp,'I'));u.reg_write(UC_X86_REG_ESP,sp+4);u.reg_write(UC_X86_REG_EAX,value)
 motions=allocate(len(model['motions'])*40);keys=bytearray();prefix=0
 for i,m in enumerate(model['motions']):
  k.write(motions+i*40,'I',m['frameCount']);k.write(motions+i*40+36,'I',prefix);prefix+=m['frameCount']
  for frame in m['keys']:
   for key in frame:keys+=struct.pack('<BB3H3f',*key)
 keyptr=allocate(len(keys));u.mem_write(keyptr,bytes(keys));k.write(0x5660d0+0x38,'4I',motions,len(model['objects']),0,keyptr)
 k.write(0x565934,'I',28);k.write(0x566c70,'I',0);k.write(0x565a30,'I',4);k.write(0x566194,'I',3);k.write(0x5658e4,'I',7);k.write(0x5658e8,'I',6);k.write(0x56594c,'I',13)
 k.write(0x566a20,'I',0);statecb=allocate(16);u.mem_write(statecb,b'\xc3');k.write(0x5ccda8,'I',statecb)
 snapshot=allocate(0x50);rows=[];states=[];bonecalls=[];current={}
 def capture(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP);arg=lambda i:k.read(sp+4*i,'I');fl=lambda i:k.read(sp+4*i,'f')
  if address==statecb:states.append([arg(1),arg(2)]);ret();return
  if address in[0x411970,0x413a60]:
   pointer=arg(2)if address==0x411970 else arg(7);mode=k.read(pointer,'I');matrix=k.read(pointer+4,'12f')+k.read(pointer+52,'3f')+[1]if mode==0xfffe else None
   record=arg(1);row={'model':hex(record),'reflected':arg(3)if address==0x411970 else arg(8),'passMask':arg(4)if address==0x411970 else arg(9),'rgba':k.read(record+0xa4,'4B')[::-1],'flags':k.read(record+0xa0,'I'),'texture':k.read(record+0x28,'I'),'descriptorType':mode,'matrix':matrix,'scale':k.read(pointer+68,'f'),'position':k.read(pointer+52,'3f')}
   if address==0x413a60:row['pose']={'source':arg(2),'sourceFrame':fl(3),'target':arg(4),'targetFrame':fl(5),'blend':fl(6)}
   elif mode!=0xfffe:row['_descriptor']=bytes(u.mem_read(pointer,72)).hex()
   rows.append(row);ret(1);return
  if address==0x416de0:
   bonecalls.append({'source':arg(3),'sourceFrame':fl(4),'target':arg(5),'targetFrame':fl(6),'blend':fl(7),'bone':arg(8)})
   return
  if address in[0x4112c0,0x4116a0,0x415b70]:ret()
 for address in[statecb,0x411970,0x413a60,0x416de0,0x4112c0,0x4116a0,0x415b70]:u.hook_add(UC_HOOK_CODE,capture,begin=address,end=address)
 cases=[]
 for case in[
  *[{'name':f'alpha-{alpha}-health-{health}','alpha':alpha,'health':health}for alpha in[0,1,178,254,255]for health in[0,100]],
  {'name':'cosmos-stop','alpha':255,'health':100,'cosmos':True,'source':2,'target':2},
  {'name':'cosmos-run','alpha':178,'health':100,'cosmos':True,'source':3,'sourceFrame':4,'target':3,'targetFrame':5,'quarter':3},
  {'name':'cosmos-enter-splash','alpha':255,'health':100,'cosmos':True,'source':0,'sourceFrame':17,'target':28,'targetFrame':23,'quarter':2,'blendFrames':5,'blendProgress':2},
  {'name':'cosmos-leave-splash','alpha':255,'health':100,'cosmos':True,'source':28,'sourceFrame':18,'target':2,'targetFrame':5,'quarter':1,'blendFrames':7,'blendProgress':4},
  {'name':'cosmos-splash','alpha':255,'health':100,'cosmos':True,'source':28,'sourceFrame':31,'target':28,'targetFrame':32,'quarter':2,'reflection':True},
  *[{'name':f'portal-scale-{elapsed}-alpha-{alpha}','alpha':alpha,'health':100,'cosmos':True,'leaveElapsed':elapsed}for elapsed in[0,62,124]for alpha in[178,255]],
 ]:
  rows.clear();states.clear();bonecalls.clear();u.mem_write(snapshot,bytes(0x50));k.write(snapshot,'I',case.get('quarter',0));k.write(snapshot+4,'3f',12.5,30.25,-87.75);k.write(snapshot+16,'3H',8192,16384,24576)
  k.write(snapshot+24,'6I',case.get('sourceFrame',0),case.get('source',2),case.get('targetFrame',1),case.get('target',2),case.get('blendProgress',0),case.get('blendFrames',0));k.write(snapshot+48,'4B',case['alpha'],bool(case.get('reflection')),0,0);k.write(snapshot+52,'f',10)
  k.write(0x4daad0,'i',case['health']);k.write(0x55acfc,'I',bool(case.get('cosmos')));k.write(0x5660c0,'I',2 if 'leaveElapsed'in case else 0)
  k.write(0x565a7c,'I',case.get('leaveElapsed',0));k.write(0x566a2c,'I',124)
  for rec in[0x5660d0,0x565c80,0x565ef8]:k.write(rec+0xa0,'I',0);k.write(rec+0xa4,'I',0xffffffff);k.write(rec+0x28,'I',123)
  outputs=[]
  for worldpass in[0,1]:
   rows.clear();states.clear();bonecalls.clear();call(0x46c3b0,snapshot,worldpass);outputs.append({'pass':worldpass,'draws':rows.copy(),'states':states.copy(),'bones':bonecalls.copy()})
  for outputPass in outputs:
   for draw in outputPass['draws']:
    if '_descriptor'in draw:
     desc=allocate(72);output=allocate(64);u.mem_write(desc,bytes.fromhex(draw.pop('_descriptor')));call(0x42dc50,output,desc);draw['matrix']=k.read(output,'16f')
  boneMatrices=[]
  for request in outputs[0]['bones']:
   output=allocate(64);bits=lambda n:struct.unpack('<I',struct.pack('<f',n))[0]
   call(0x416de0,0x5660d0,output,request['source'],bits(request['sourceFrame']),request['target'],bits(request['targetFrame']),bits(request['blend']),request['bone'])
   boneMatrices.append({**request,'matrix':k.read(output,'16f')})
  cases.append({**case,'native':outputs,'boneMatrices':boneMatrices})
 #Execute the source shell expansion separately with its lighting table and
 #final reproject/clip boundaries controlled. Normal calculation is original.
 for address in[0x4954a0,0x4953b0]:u.hook_add(UC_HOOK_CODE,lambda u,a,s,d:ret(),begin=address,end=address)
 for i in range(512):k.write(0x521954+i*4,'f',1)
 shells=[]
 for name,positions,faces in[
  ('shared-edge',[0,0,0,10,0,0,0,10,0,0,0,10],[[0,1,2],[0,3,1]]),
  ('oblique',[12.125,-5.75,8.5,-7.25,21.5,2.125,4.75,9.875,-13.25,19.5,5.125,17.25],[[0,1,2],[0,3,1],[1,3,2]]),
  ('shipped-hero',model['mesh']['sourcePositions'],model['normalFaces'])]:
  record=allocate(0x100);count=len(positions)//3;projected=allocate(count*32);normals=allocate(count*16);triangles=allocate(len(faces)*16)
  for i in range(count):k.write(projected+i*32,'3f',positions[i*3],positions[i*3+1],-positions[i*3+2])
  for i,face in enumerate(faces):k.write(triangles+i*16,'8H',face[0],0,face[1],0,face[2],0,0,0)
  k.write(record,'2I',count,len(faces));k.write(record+24,'2I',projected,triangles);k.write(record+36,'I',normals);k.write(record+0xa4,'I',0xffff0000);k.write(0x578e20,'I',1);call(0x415580,record)
  result=[]
  for i in range(count):x,y,z=k.read(projected+i*32,'3f');result.extend([x,y,-z])
  shells.append({'name':name,'positions':positions,'faces':faces,'expanded':result})
 out={'binarySha256':hashlib.sha256(binary).hexdigest(),'modelSha256':hashlib.sha256(modelpath.read_bytes()).hexdigest(),'fpcw':'007f','scope':__doc__,'cases':cases,'shells':shells}
 (ROOT/'evidence/native/player-presentation-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print('Captured',len(cases),'hero presentation cases, including original accessory matrix arithmetic')
if __name__=='__main__':main()
