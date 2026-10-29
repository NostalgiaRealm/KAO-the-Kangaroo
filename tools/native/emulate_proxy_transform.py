#!/usr/bin/env python3
"""Execute original type6 proxy matrix creation over every shipped proxy."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_vehicle_motion import Kernel,ROOT

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();k=Kernel(binary,0x007f)
 # The initializer's result is already verified byte-for-byte against this dump.
 measured=(ROOT/'evidence/reference/native-sine-table.bin').read_bytes();assert bytes(k.u.mem_read(0x628c7c,len(measured)))==measured
 def call(address,*args):
  sp=k.stack+0x1f000;k.write(sp,'I'*(len(args)+1),k.finish,*args);k.u.reg_write(UC_X86_REG_ESP,sp);k.u.emu_start(address,k.finish,count=500000,timeout=3000000)
 cases=[]
 for path in sorted((ROOT/'public/assets/scenes').glob('*.json')):
  for proxy in json.loads(path.read_text()).get('proxies',[]):cases.append({'scene':path.stem,'name':proxy['name'],'rotationRaw':proxy.get('rotationRaw',[0,0,0]),'position':proxy['position'],'scale':proxy['scale']})
 for index,angles in enumerate([[0,0,0],[1,7,8],[8191,8192,8199],[16383,16384,16391],[32767,32768,32775],[49151,49152,49159],[65527,65528,65535],[-1,-9,65536],[12345,23456,34567]]):
  for scale in [1,.125,25.347900390625]:cases.append({'scene':'boundary','name':str(index),'rotationRaw':angles,'position':[12.5,-33.25,99.125],'scale':scale})
 out=k.heap;descriptor=k.heap+0x100
 for c in cases:
  k.write(descriptor,'I',6);k.write(descriptor+4,'3H',*[v&65535 for v in c['rotationRaw']]);pos=c['position'];k.write(descriptor+0x34,'3f',pos[0],pos[1],-pos[2]);k.write(descriptor+0x44,'f',c['scale'])
  call(0x42cad0,out);call(0x42dc50,out,descriptor);native=k.read(out,'16f');c['nativeMatrix']=native;c['matrix']=[v*(-1 if (i%4==2)^(i//4==2) else 1)for i,v in enumerate(native)]
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'007f','trigTableSha256':hashlib.sha256(measured).hexdigest(),'scope':'Original42cad0 identity and42dc50 transform type6 including original matrix/trig helpers; no called code hooks used. All2001 prepared proxy transforms plus27 boundary inputs. Position is preparedZ-reflected, matrices are column-major forThree afterS*M*S reflection.','cases':cases}
 (ROOT/'evidence/native/proxy-transform-emulated.json').write_text(json.dumps(result,separators=(',',':'))+'\n');print('Captured',len(cases),'native proxy transforms')
if __name__=='__main__':main()
