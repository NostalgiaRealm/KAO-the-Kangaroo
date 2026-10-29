#!/usr/bin/env python3
"""Original integer proxy vertices(416440/type6), world bounds4a7cf0,
4aa890 adjacent-bound selection and4aac30 prior-bound sound position.
Native model parser structures are populated from unchanged decoded assets.
Short bound rounding is explicit host floor/ceil from4ad250; no Wine/audio.
"""
import hashlib,json,math,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EAX,UC_X86_REG_EIP,UC_X86_REG_ESP
from emulate_vehicle_motion import Kernel,ROOT
exe=Path('/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe');binary=exe.read_bytes();k=Kernel(binary,0x007f);k.u.mem_map(0x40000000,0x2000000);cursor=0x40000000

def allocate(size):
 global cursor
 out=cursor;cursor+=(size+15)&~15;k.u.mem_write(out,bytes((size+15)&~15));return out

def call(address,*args):
 sp=k.stack+0x1f000;k.write(sp,'I'*(len(args)+1),k.finish,*args);k.u.reg_write(UC_X86_REG_ESP,sp);k.u.emu_start(address,k.finish,count=1000000,timeout=3000000)
 assert k.u.reg_read(UC_X86_REG_EIP)==k.finish
 return k.u.reg_read(UC_X86_REG_EAX)

cases=[]
for sceneid,modelname in [('level.17','SZYLD.1'),('level.18','wahadlo.1_2'),('level.29','klska-52'),('level.28','kolyska')]:
 scene=json.loads((ROOT/f'public/assets/scenes/{sceneid}.json').read_text());proxy=next(p for p in scene['proxies']if p['model'].lower()==modelname.lower() and (sceneid!='level.17' or p['name']=='szyld_04'))
 path=ROOT/f'public/assets/models/objects/{modelname.lower()}/output.bin.json';model=json.loads(path.read_text());record=allocate(0x100);motions=allocate(len(model['motions'])*40);objects=allocate(len(model['objects'])*96);keys=bytearray();prefix=0
 for i,m in enumerate(model['motions']):
  k.write(motions+i*40+36,'I',prefix);k.write(motions+i*40+32,'I',m['frameCount']);prefix+=m['frameCount']
  for frame in m['keys']:
   for key in frame:keys+=struct.pack('<BB3H3f',*key)
 keyptr=allocate(len(keys));k.u.mem_write(keyptr,bytes(keys));k.write(record+0x38,'4I',motions,len(model['objects']),objects,keyptr)
 count=0
 for i,o in enumerate(model['objects']):
  count+=o['vertexCount'];vertices=b''.join(struct.pack('<4f',*v[:3],0)for group in o['groups']for v in group);pointer=allocate(len(vertices));k.u.mem_write(pointer,vertices);k.write(objects+i*96,'I',o['vertexCount']);k.write(objects+i*96+0x2c,'I',pointer)
 output=allocate(count*12);indices=allocate(count*2);k.write(indices,'H'*count,*range(count));descriptor=allocate(0x50);worldrecord=allocate(0x200);padded=allocate(count*16)
 k.write(descriptor,'I',6);k.write(descriptor+4,'3H',*proxy['rotationRaw']);p=proxy['position'];k.write(descriptor+0x34,'3f',p[0],p[1],-p[2]);k.write(descriptor+0x44,'f',proxy['scale']);k.write(worldrecord+0x38,'I',padded);k.write(worldrecord+0x44,'I',count)
 motionindex=model['soundEvents'][0]['motionIndex'];motion=model['motions'][motionindex];bounds=[]
 # Full first cue-bearing motion for the cached bounds lookup. Small fixed4-model corpus.
 for frame in range(motion['frameCount']):
  call(0x416440,record,output,indices,count,motionindex,frame,descriptor)
  for i in range(count):k.write(padded+i*16,'4f',*k.read(output+i*12,'3f'),0)
  call(0x4a7cf0,worldrecord);raw=k.read(worldrecord+4,'6f');bounds.append({'raw':raw,'short':[math.floor(v)if i<3 else math.ceil(v)for i,v in enumerate(raw)]})
 table=allocate(4);shorts=allocate(len(bounds)*12);k.write(table,'I',shorts)
 for i,b in enumerate(bounds):k.write(shorts+i*12,'6h',*b['short'])
 k.write(worldrecord+0x24,'I',table);k.write(worldrecord+0x18c,'I',record);k.write(worldrecord+0xf8,'I',1);k.write(worldrecord+0x190,'I',0x30001000);k.write(worldrecord+0x6c,'i',-1)
 k.write(0x635750,'I',1);k.write(0x635754,'I',worldrecord);k.write(0x635740,'I',0);k.write(0x635738,'I',0);k.write(0x635748,'I',0);k.write(0x635798,'I',0);k.write(0x4d2d48,'I',2)
 captured=[]
 def hook(uc,address,size,data):
  if address==0x413dd0:k.u.reg_write(UC_X86_REG_EAX,len(bounds));sp=k.u.reg_read(UC_X86_REG_ESP);k.u.reg_write(UC_X86_REG_EIP,k.read(sp,'I'));k.u.reg_write(UC_X86_REG_ESP,sp+4)
  if address==0x45ada0:
   sp=k.u.reg_read(UC_X86_REG_ESP);ptr=k.read(sp+8,'I');captured.append({'nativePosition':k.read(ptr,'3f'),'cueFrame':k.read(sp+16,'f')});k.u.reg_write(UC_X86_REG_EIP,k.finish)
 handle=k.u.hook_add(UC_HOOK_CODE,hook)
 selections=[]
 for frame in sorted({0,1,len(bounds)//2,len(bounds)-1}):
  for reverse in[False,True]:
   for wrap in[False,True]:
    for phase in[0,3]:
     flags=2|0x100000|(0x200000 if wrap else 0);k.write(worldrecord+0x34,'I',flags);k.write(worldrecord+0x100,'II',frame,0);k.write(worldrecord+0x8c,'I',int(reverse));k.write(worldrecord+0x10c,'I',0);k.write(0x557d3c,'I',phase)
     call(0x4aa890,worldrecord);selected=k.read(worldrecord+4,'6f');captured.clear();call(0x4aac30,0);assert len(captured)==1
     selections.append({'frame':frame,'reverse':reverse,'wrapBounds':wrap,'priorPhase':phase,'selectedBounds':selected,**captured[0]})
 k.u.hook_del(handle)
 cases.append({'scene':sceneid,'proxy':proxy,'modelSha256':hashlib.sha256(path.read_bytes()).hexdigest(),'motionIndex':motionindex,'motion':motion['name'],'bounds':bounds,'selections':selections})
path=ROOT/'evidence/native/proxy-sound-center-emulated.json';path.write_text(json.dumps({'scope':__doc__,'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','cases':cases},separators=(',',':'))+'\n');print('Captured',sum(len(c['bounds'])for c in cases),'integer native proxy poses and',sum(len(c['selections'])for c in cases),'native bounds/sound selections')
