#!/usr/bin/env python3
"""Original frustum, camera matrices, group bounds and visibility predicate."""
import argparse,hashlib,json,random,struct,re
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EAX,UC_X86_REG_EIP
from emulate_vehicle_motion import Kernel,ROOT
from emulate_particle_scheduler import machine

def ctor_bounds(binary,address,r):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x100000);cursor=0x20000000;result=None
 put(0x5ccdd0,0x30001000);u.mem_write(0x30001000,b'\xc3')
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,a,size,data):
  nonlocal cursor,result
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x30001000:put(word(sp+4),0);put(word(sp+8),0);ret()
  elif a==0x4794d0:
   g=word(sp+4);u.mem_write(g+0x1c,bytes(u.mem_read(sp+0x10,104)));put(g+0x68,0);put(g+0x14,0x20010000);ret()
  elif a==0x496c30:
   x,y=floats(word(sp+8),3),floats(word(sp+12),3);result={'min':[min(x[k],y[k])for k in range(3)],'max':[max(x[k],y[k])for k in range(3)]};uc.emu_stop()
  elif a==0x49a380:ret(cursor);cursor+=0x1000
  elif a in [0x499e10,0x49e620,0x49e5c0,0x496410,0x4964a0,0x477a10,0x499eb0,0x49e950]:ret(0)
  elif a==0x42ec60:raise RuntimeError('native fatal')
 u.hook_add(UC_HOOK_CODE,hook);put(0x5ccd24,1)
 d=bytearray(104);struct.pack_into('<9f',d,0,*r.get('position',r['min']),*r['min'],*r['max'])
 for off,key in[(0x34,'param1'),(0x38,'param2'),(0x3c,'param3'),(0x40,'param4'),(0x44,'color'),(0x48,'flags')]:struct.pack_into('<I',d,off,r.get(key,0))
 put(0x200fff00,0x3f19999a)
 try:call(address,*struct.unpack('<26I',d),0x200fff00)
 except RuntimeError:
  if result is None:raise
 return result

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();k=Kernel(binary,0x007f)
 measured=(ROOT/'evidence/reference/native-sine-table.bin').read_bytes();assert bytes(k.u.mem_read(0x628c7c,len(measured)))==measured
 def call(address,*args):
  sp=k.stack+0x1f000;k.write(sp,'I'*(len(args)+1),k.finish,*args);k.u.reg_write(UC_X86_REG_ESP,sp);k.u.emu_start(address,k.finish,count=500000,timeout=3000000);return k.u.reg_read(UC_X86_REG_EAX)
 transformed=[]
 def capture_corners(u,address,size,data):
  nonlocal transformed
  if address==0x4a5fed and not transformed:transformed=k.read(u.reg_read(UC_X86_REG_ESP),'24f')
 k.u.hook_add(UC_HOOK_CODE,capture_corners)
 rnd=random.Random(801);cases=[]
 for angle in[0,1,7,8,16384,32768,49152,65535]:
  for z in[0,15.999,16,16.001,16.01,100,999.999,1000,1000.001,1500]:
   cases.append({'name':'near-far-boundary','pose':{'position':[0,0,0],'angles':[0,0,0]},'fovUnits':angle,'farClip':1000,'bounds':{'min':[-1,-1,z],'max':[1,1,z]}})
  for x in[-100.001,-100,-99.999,0,99.999,100,100.001]:
   cases.append({'name':'side-boundary','pose':{'position':[0,0,0],'angles':[0,0,0]},'fovUnits':angle,'farClip':1000,'bounds':{'min':[x,0,100],'max':[x,0,100]}})
 for i in range(1000):
  pos=[rnd.uniform(-10000,10000)for _ in range(3)];mi=[pos[j]+rnd.uniform(-4000,4000)for j in range(3)];ma=[v+rnd.uniform(0,800)for v in mi]
  cases.append({'name':str(i),'pose':{'position':pos,'angles':[rnd.randrange(65536)for _ in range(3)]},'fovUnits':rnd.choice([0,0x4000,0x2000,0x6000,0xffff]),'farClip':rnd.choice([1000,2500,32767]),'bounds':{'min':mi,'max':ma}})
 for c in cases:
  pose=c['pose'];pose['position']=[struct.unpack('<f',struct.pack('<f',v))[0]for v in pose['position']]
  for bound in['min','max']:c['bounds'][bound]=[struct.unpack('<f',struct.pack('<f',v))[0]for v in c['bounds'][bound]]
  view=0x57d728;call(0x42cad0,view);k.write(view+48,'3f',*[-v for v in pose['position']]);pitch,yaw,roll=pose['angles'];call(0x42d230,view,yaw);call(0x42d0c0,view,pitch);call(0x42d3b0,view,roll);call(0x472040,c['fovUnits']);k.write(0x4de7e8,'f',c['farClip']);k.write(k.heap,'6f',*c['bounds']['min'],*c['bounds']['max'])
  c['nativeView']=k.read(view,'16f');c['nativePlanes']=[k.read(0x57d6a8+i*16,'4f')for i in range(4)];transformed=[];c['visible']=bool(call(0x4a5be0,k.heap));c['nativeCorners']=[transformed[i*3:i*3+3]for i in range(8)]
 constructors={};source=(ROOT/'evidence/native/pseudocode/004922e0.c').read_text()
 for cl,b in re.findall(r'case (0x[0-9a-f]+|\d+):(.*?)(?=case (?:0x[0-9a-f]+|\d+):|default:|\Z)',source,re.S):
  m=re.search(r'thunk_FUN_([0-9a-f]+)\(',b)
  if m:constructors[int(cl,0)]=int(m[1],16)
 bounds=[];constructors[100]=0x47a180
 for cl in[1,3,4,5,6,7,8,9,10,11,13,14,15,16,17,18,19,21,22,23,24,25,26,27,28,30,31,33,34,35,36,37,39,40,41,42,43,44,45,46,47,48,49,50,51,52,100]:
  for inverse in[False,True]:
   lo=[10.25,20.5,30.75];hi=[70.5,150.25,90.75]
   r={'min':hi if inverse else lo,'max':lo if inverse else hi,'position':[91.25,-35.75,123.125],'param1':10,'param2':0 if inverse else 2,'param3':3,'param4':192,'color':0xaabbcc,'flags':0}
   try:b=ctor_bounds(binary,constructors[cl],r);bounds.append({'classId':cl,'constructor':hex(constructors[cl]),'record':r,'bounds':b})
   except Exception as error:print('FAILED ctor',cl,hex(constructors[cl]),str(error));break
 def empty_renderer_hook(u,address,size,data):
  if address in[0x49a380,0x30000100,0x4973e0,0x497900,0x497730]:
   sp=u.reg_read(UC_X86_REG_ESP);u.reg_write(UC_X86_REG_EAX,k.heap+0x1000);u.reg_write(UC_X86_REG_ESP,sp+4);u.reg_write(UC_X86_REG_EIP,k.read(sp,'I'))
 k.u.hook_add(UC_HOOK_CODE,empty_renderer_hook);k.write(0x5ccda8,'I',0x30000100);k.write(0x5c8bd8,'I',0)
 call(0x42cad0,0x57d728);call(0x472040,0);k.write(0x4de7e8,'f',1000)
 boxes=[{'min':[-1,-1,99],'max':[1,1,101]},{'min':[-1,-1,-100],'max':[1,1,-99]},{'min':[-1,-1,-100],'max':[1,1,-99]}];handles=[]
 for box in boxes:
  h=call(0x4969b0,0,0,0,0);handles.append(h);k.write(k.heap,'6f',*box['min'],*box['max']);call(0x496c30,h,k.heap,k.heap+12)
 cached=lambda:[k.read(0x5b4c20+h*0x50,'I')for h in handles]
 before=cached();k.write(0x5b4c24+2*0x50,'I',1);call(0x496e50);after=cached()
 renderCache={'boxes':boxes,'handles':handles,'before':before,'freeHandle':2,'after':after,'particleCounts':[0,0,0]}
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','scope':'Original42cad0/Y/X/Z camera matrices,472040 side planes and4a5be0 AABB predicate execute without hooks. Constructor bounds stop at496c30; common initializer4794d0 and external allocation/light/audio/child dispatch are substituted, so only constructor bound arithmetic is claimed. Cache4969b0/496e50 fixture substitutes allocation/GPU draw interfaces with zero particles, preserving original gate/store calls.','cases':cases,'bounds':bounds,'renderCache':renderCache}
 (ROOT/'evidence/native/particle-visibility-emulated.json').write_text(json.dumps(result,separators=(',',':'))+'\n');print('Captured',len(cases),'visibility cases,',len(bounds),'constructor bounds')
if __name__=='__main__':main()
