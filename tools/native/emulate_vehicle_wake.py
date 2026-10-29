#!/usr/bin/env python3
"""Original487d20 wake geometry, alpha and UV construction without pose hooks."""
import argparse,hashlib,json,math,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x10000);u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes());triangles=[];vertices=[];rgba=[];device=0x30001000;u.mem_write(device,b'\xc3');put(0x5ccdd0,device)
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==device:put(word(sp+4),c.get('vendor',0));put(word(sp+8),c.get('device',0));ret()
  elif address==0x496940:
   a=word(sp+8)
   for i in range(82):vertices.append(list(struct.unpack('<3f',u.mem_read(a+i*16,12))));rgba.append(word(a+i*16+12))
   ret()
  elif address==0x4968c0:
   args=[word(sp+4+i*4)for i in range(12)];triangles.append({'index':args[1],'vertices':[args[2],args[5],args[8]],'uv':[[args[3]&255,args[4]&255],[args[6]&255,args[7]&255],[args[9]&255,args[10]&255]]});ret()
 u.hook_add(UC_HOOK_CODE,hook);history=0x20000000;current=history+0x1000
 for i,row in enumerate(c['history']):u.mem_write(history+i*12,struct.pack('<3f',*row['position']));put(0x5ab07c+i*4,row['water'])
 u.mem_write(current,struct.pack('<3f',*c['current']));bits=lambda v:struct.unpack('<I',struct.pack('<f',v))[0]
 call(0x487d20,1,history,current,bits(c['scale']),c['offset'],bits(c['width']),bits(c['alpha']))
 return {'vertices':vertices,'rgba':rgba,'triangles':triangles}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for shape in['flat','line','curve','turn','vertical']:
  for variant in range(3):
   history=[]
   for i in range(42):
    pos={'flat':[11,22,33],'line':[i*3,22,i*1.5],'curve':[math.sin(i*.1)*35,22+i*.25,math.cos(i*.1)*35],'turn':[i*3 if i<20 else 120-i*3,22,i*2],'vertical':[11,i*3,33]}[shape]
    history.append({'position':pos,'water':int(variant!=1 or i%3!=0)})
   c={'name':f'{shape}-{variant}','history':history,'current':[22,40,-77],'scale':[1.3,2.5,1][variant],'width':[1,.75,1.125][variant],'alpha':[1,.3,.55][variant],'offset':[0,-123456,12345][variant],'vendor':0x1002 if variant==1 else 0,'device':0x4742 if variant==1 else 0};c['native']=run(binary,c);cases.append(c)
 Path('evidence/native/vehicle-wake-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','scope':'Original487d20 and all original matrix/trig/math callees. Controlled input history, GPU vendor/device and mesh output interface; no geometry arithmetic hooks.','cases':cases},separators=(',',':'))+'\n');print('Captured',len(cases),'wake cases')
