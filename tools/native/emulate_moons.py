#!/usr/bin/env python3
"""Original sky moon geometry/projection plus the empty Windows flare pass."""
import argparse,hashlib,json,struct,subprocess
from pathlib import Path
from unicorn import UC_HOOK_CODE,UC_HOOK_MEM_WRITE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EAX,UC_X86_REG_EIP
from emulate_vehicle_motion import Kernel,ROOT

def descriptors(properties):
 out=[]
 for i in range(8):
  prefix='moon'+(str(i)if i else'')+'.'
  if str(properties.get(prefix+'enable','0')).lower()not in['true','t','1']:continue
  out.append({'index':i,'texture':properties.get(prefix+'texture','none').lower(),'angle':float(properties.get(prefix+'angle',0)),'height':float(properties.get(prefix+'height',128)),'alpha':int(properties.get(prefix+'alpha',128)),'scale':float(properties.get(prefix+'scale',1)),'scaleX':float(properties.get(prefix+'scalex',1)),'scaleY':float(properties.get(prefix+'scaley',1)),'horizontal':int(properties.get(prefix+'horizontal',0))})
 return out

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();k=Kernel(binary,0x007f)
 measured=(ROOT/'evidence/reference/native-sine-table.bin').read_bytes();assert bytes(k.u.mem_read(0x628c7c,len(measured)))==measured
 def call(address,*args):
  sp=k.stack+0x1f000;k.write(sp,'I'*(len(args)+1),k.finish,*args);k.u.reg_write(UC_X86_REG_ESP,sp);k.u.emu_start(address,k.finish,count=500000,timeout=3000000)
  return k.u.reg_read(UC_X86_REG_EAX)
 observed=[];writes=[]
 trace=k.u.hook_add(UC_HOOK_CODE,lambda u,a,s,d:observed.append(hex(a)))
 write=k.u.hook_add(UC_HOOK_MEM_WRITE,lambda u,a,addr,size,value,d:writes.append([hex(addr),size,value]))
 k.u.reg_write(UC_X86_REG_EAX,0x12345678);result=call(0x40222a);k.u.hook_del(trace);k.u.hook_del(write)
 flares={'entryThunk':'0x40222a','function':'0x444630','bytes':bytes(k.u.mem_read(0x444630,1)).hex(),'executed':observed,'memoryWrites':writes,'eax':result}
 cases=[];manifest=json.loads((ROOT/'public/assets/manifest.json').read_text())
 for scene in manifest['scenes']:
  data=json.loads((ROOT/'public'/scene['url'].lstrip('/')).read_text())
  for record in descriptors(data.get('config',{})):cases.append({'scene':scene['id'],'record':record})
 shipped=len(cases)
 for horizontal in[0,1]:
  for angle in[-360,-120,-.01,0,.01,90,190,359.999,360]:
   for alpha in[0,128,255]:cases.append({'scene':'boundary','record':{'index':0,'texture':'sun','angle':angle,'height':130.25,'alpha':alpha,'scale':.7,'scaleX':1.25,'scaleY':1.4,'horizontal':horizontal}})
 desc=k.heap;view=desc+0x1000;matrix=view+0x100;output=matrix+0x100
 poses=[[0,0,0],[0,32768,0],[8192,16384,0],[59782,65229,0],[65535,48123,2345]]
 for c in cases:
  r=c['record'];k.u.mem_write(desc,bytes(0x1d4));k.write(desc+0xb0,'I2fI3fI',1,r['angle'],r['height'],r['alpha'],r['scale'],r['scaleX'],r['scaleY'],r['horizontal'])
  # Store the actual float inputs so JS and original start from the same data.
  r.update(dict(zip(['angle','height'],k.read(desc+0xb4,'2f'))));r.update(dict(zip(['scale','scaleX','scaleY'],k.read(desc+0xc0,'3f'))))
  call(0x4a2190,desc)
  c['vertices']=[k.read(desc+i*32,'3f')for i in range(4)];c['rgba']=[list(k.u.mem_read(desc+i*32+20,4))for i in range(4)];c['indices']=k.read(desc+0x80,'4I');c['u']=k.read(desc+0x90,'4f');c['v']=k.read(desc+0xa0,'4f');c['projections']=[]
  for angles in poses:
   call(0x42cad0,view);pitch,yaw,roll=angles;call(0x42d230,view,yaw);call(0x42d0c0,view,pitch);call(0x42d3b0,view,roll)
   call(0x42cad0,matrix);call(0x42cd70,matrix,0x42200000,0x40000000,0x42200000);call(0x42cbd0,matrix,matrix,view)
   k.u.mem_write(output,bytes(128));k.write(0x632c88,'I',640);k.write(0x628c74,'I',480);call(0x4a2f80,desc,output,matrix,4,0x3f800000,0)
   c['projections'].append({'angles':angles,'matrix':k.read(matrix,'16f'),'vertices':[{'eye':k.read(output+i*32,'3f'),'screen':k.read(output+i*32+12,'2f'),'visible':k.read(output+i*32+8,'f')>=32}for i in range(4)]})
 # Prove the fourth UV reaches the actual renderer interface: execute the
 # original quad gather, vertex packing and unclipped polygon dispatch.
 draws=[]
 def renderer(u,address,size,data):
  if address not in[0x30000100,0x30000200]:return
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x30000200:
   p,n=k.read(sp+4,'2I');draws.append({'count':n,'uvs':[k.read(p+i*32+16,'2f')for i in range(n)],'rgba':[list(u.mem_read(p+i*32+24,4))for i in range(n)]})
  u.reg_write(UC_X86_REG_ESP,sp+4);u.reg_write(UC_X86_REG_EIP,k.read(sp,'I'))
 k.u.hook_add(UC_HOOK_CODE,renderer);k.write(0x5ccda8,'I',0x30000100);k.write(0x5ccda0,'I',0x30000200);k.write(0x52863c,'I',0)
 call(0x42cad0,view);call(0x42d230,view,32768);call(0x42cad0,matrix);call(0x42cd70,matrix,0x42200000,0x40000000,0x42200000);call(0x42cbd0,matrix,matrix,view)
 call(0x4a2f80,desc,output,matrix,4,0x3f800000,0);call(0x4a1fc0,desc+0x80,output,1,0x1234)
 # Asset preparation uses system Python/Pillow; the isolated RE interpreter
 # deliberately contains only analysis dependencies.
 textures=json.loads(subprocess.run(['python3',str(ROOT/'tools/audit_moon_textures.py')],check=True,capture_output=True,text=True,cwd=ROOT).stdout)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','trigTableSha256':hashlib.sha256(measured).hexdigest(),'scope':'Unmodified original4a2190 geometry/color/UV generator and4a2f80 fixed sky projection; original42cad0/42cd70/42cbd0 andY/X/Z camera rotations. No called-code hooks in those kernels. Additional4a1fc0→4a1ea0→439550 draw fixture captures only external renderer interfaces, proving fourth-corner UV consumption. Shipped properties are read from prepared config; misc parser itself is not emulated. Flare thunk40222a/body444630 traced independently.','flares':flares,'nativeDraws':draws,'textures':textures,'shippedRecords':shipped,'cases':cases}
 (ROOT/'evidence/native/moon-sky-emulated.json').write_text(json.dumps(result,separators=(',',':'))+'\n');print('Captured',shipped,'shipped moon records,',len(cases),'geometry cases,',len(cases)*len(poses)*4,'projected vertices; flares',flares)
if __name__=='__main__':main()
