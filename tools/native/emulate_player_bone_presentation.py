#!/usr/bin/env python3
"""Execute the original blink block, presentation snapshot and overridden hero pose."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EAX,UC_X86_REG_EBP
from emulate_vehicle_motion import Kernel,ROOT

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();k=Kernel(binary,0x007f);u=k.u;u.mem_map(0x40000000,0x1000000);cursor=0x40000000
 def alloc(n):
  nonlocal cursor
  out=cursor;cursor+=(n+15)&~15;return out
 def ret(value=0):
  sp=u.reg_read(UC_X86_REG_ESP);u.reg_write(UC_X86_REG_EIP,k.read(sp,'I'));u.reg_write(UC_X86_REG_ESP,sp+4);u.reg_write(UC_X86_REG_EAX,value)
 def call(address,*args):
  sp=k.stack+0x1f000;k.write(sp,'I'*(len(args)+1),k.finish,*args);u.reg_write(UC_X86_REG_ESP,sp);u.emu_start(address,k.finish,count=1000000,timeout=3000000);assert u.reg_read(UC_X86_REG_EIP)==k.finish
 bits=lambda f:struct.unpack('<I',struct.pack('<f',f))[0]
 for address in[0x465740,0x4a09f0,0x45b090,0x45ada0]:u.hook_add(UC_HOOK_CODE,lambda u,a,s,d:ret(),begin=address,end=address)
 k.write(0x5660ac,'I',2);k.write(0x5660a4,'I',3);k.write(0x56594c,'I',13);k.write(0x565d5c+13*4,'I',5);k.write(0x565d54,'I',16);k.write(0x565c74,'I',60);k.write(0x565acc,'I',0);k.write(0x565fec,'I',0);k.write(0x5ccd24,'I',0x12345678)
 timer=[]
 for step in range(96):
  sourceNoEyes=10<=step<16;targetNoEyes=40<=step<46;k.write(0x578c98+3,'B',8 if sourceNoEyes else 0);k.write(0x578c98+2,'B',8 if targetNoEyes else 0)
  u.reg_write(UC_X86_REG_EBP,0);u.reg_write(UC_X86_REG_ESP,k.stack+0x1f000);u.emu_start(0x46b498,0x46b538,count=10000);assert u.reg_read(UC_X86_REG_EIP)==0x46b538
  timer.append({'step':step,'sourceNoEyes':sourceNoEyes,'targetNoEyes':targetNoEyes,'eyeFrame':k.read(0x565acc,'I'),'eyeInterval':k.read(0x565fec,'I'),'rng':k.read(0x5ccd24,'I')})
 snapshot=[]
 k.write(0x56621c,'I',62);k.write(0x565a84,'i',-248);k.write(0x557d3c,'I',100);k.write(0x565ffc,'I',23);k.write(0x565d5c+23*4,'I',41);k.write(0x578de0,'I',0)
 for eyeFrame,interval,underwater,waterHeight,y,hidden in[(0,16,False,100,10,False),(3,16,True,100,20,False),(4,16,True,100,31.5,False),(5,10,True,100,32,False),(0,0,True,100,0,False),(1,16,True,100,0,True)]:
  k.write(0x565acc,'I',eyeFrame);k.write(0x565fec,'I',interval);k.write(0x565fb8,'I',underwater);k.write(0x566a7c,'f',waterHeight);k.write(0x4daadc,'f',68.5);k.write(0x578d28,'f',y);k.write(0x578d7c,'I',hidden);k.write(0x56605a,'2B',1,1);k.write(0x566060,'2f',7.25,2.5)
  call(0x4695f0);snapshot.append({'eyeFrame':eyeFrame,'eyeInterval':interval,'underwater':underwater,'waterHeight':waterHeight,'y':y,'hidden':hidden,'native':{'eyeActive':bool(k.read(0x56605b,'B')),'eyeFrame':k.read(0x566064,'f'),'headActive':bool(k.read(0x56605a,'B')),'headOffset':k.read(0x566060,'f')}})
 model=json.loads((ROOT/'public/assets/models/charact/denis.win/output.bin.json').read_text());record=alloc(0x100);motions=alloc(len(model['motions'])*40);objects=alloc(len(model['objects'])*96);keys=bytearray();prefix=0
 for i,m in enumerate(model['motions']):
  k.write(motions+i*40,'I',m['frameCount']);k.write(motions+i*40+36,'I',prefix);prefix+=m['frameCount']
  for frame in m['keys']:
   for key in frame:keys+=struct.pack('<BB3H3f',*key)
 keyptr=alloc(len(keys));u.mem_write(keyptr,bytes(keys));k.write(record+0x38,'4I',motions,len(model['objects']),objects,keyptr)
 count=sum(o['vertexCount']for o in model['objects']);output=alloc(count*16+16);k.write(record,'I',count);k.write(record+0x14,'I',output);k.write(record+0x20,'2I',alloc(count*16),alloc(count*16))
 for i,obj in enumerate(model['objects']):
  groups=b''.join(struct.pack('<4f',*v,0)for group in obj['groups']for v in group)+bytes(16);ptr=alloc(len(groups));u.mem_write(ptr,groups);k.write(objects+i*96,'I',obj['vertexCount']);k.write(objects+i*96+40,'i',obj['parentIndex']);k.write(objects+i*96+44,'I',ptr)
 descriptor=alloc(72);k.write(descriptor,'I',6);k.write(descriptor+68,'f',1);translation=alloc(12);poses=[]
 for source,sf,target,tf,blend,eyeFrame,q,headOffset in[(2,0,2,1,0,0,0,0),(3,4,3,5,.75,2,3,0),(3,4.5,2,5.5,.5,3,2,13.25),(2,11,2,12,.25,None,1,27.5)]:
  call(0x4112c0,record,source,bits(sf),target,bits(tf),bits(blend))
  if eyeFrame is not None:
   for bone in[7,6]:call(0x4116a0,record,bone,13,bits(eyeFrame),13,bits(eyeFrame+1),bits(q*.25),1)
  if headOffset:k.write(translation,'3f',0,headOffset,0);call(0x415b70,record,4,translation,1)
  call(0x411d70,record,descriptor);vertices=[]
  for i in range(count):x,y,z=k.read(output+i*16,'3f');vertices.extend([x,y,-z])
  poses.append({'source':source,'sourceFrame':sf,'target':target,'targetFrame':tf,'blend':blend,'eyeFrame':eyeFrame,'quarter':q,'headOffset':headOffset,'vertices':vertices})
 out={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,'timer':timer,'snapshots':snapshot,'poses':poses,'sourcePhase':'46b498..46b538 inside46a7b0 after animation selection;465740 control leaf captured.4112c0,4116a0,415b70,411d70 and their full pose/matrix arithmetic execute on shipped keys/groups/parent indices.4695f0 only sound/sea observer leaves captured.'}
 (ROOT/'evidence/native/player-bone-presentation-emulated.json').write_text(json.dumps(out,separators=(',',':'))+'\n');print('Captured96 blink updates,6 snapshots,4 original overridden hero poses')
if __name__=='__main__':main()
