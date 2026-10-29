#!/usr/bin/env python3
"""49f7a0 manual balance plus49f370 spatial composition, captured at49e060."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine
def run(binary,c):
 u,put,word,ret,call=machine(binary);u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 bits=lambda v:struct.unpack('<I',struct.pack('<f',v))[0]
 put(0x5e3564,0);put(0x5e7d68,c['flags']);put(0x5e7d64,bits(300));put(0x5e7d18,0)
 u.mem_write(0x5e7d3c,struct.pack('<3f',*c['position']));u.mem_write(0x5e7d20,bytes(12));put(0x5ccfac,bits(99))
 put(0x5ccf98,0x30002000);put(0x30002000,0x30003000);put(0x30003040,0x30004000);u.mem_write(0x30004000,b'\x31\xc0\xc2\x08\x00');balance=[]
 def hook(uc,address,size,data):
  if address==0x30004000:balance.append(struct.unpack('<i',u.mem_read(u.reg_read(UC_X86_REG_ESP)+8,4))[0])
 u.hook_add(UC_HOOK_CODE,hook);call(0x49f7a0,0,bits(c['pan']),0)
 # Return float is on ST0; caller stores it without modifying arithmetic.
 stub=0x30005000;out=0x30006000
 code=b'\x68'+struct.pack('<I',0x5e7d38)+b'\xe8'+struct.pack('<i',0x49f370-(stub+10))+b'\x83\xc4\x04\xd9\x1d'+struct.pack('<I',out)+b'\xc3'
 u.mem_write(stub,code);call(stub);result=word(out);call(0x49e060,0,result)
 return {'storedPan':struct.unpack('<f',u.mem_read(0x5e7d88,4))[0],'combinedPan':struct.unpack('<f',u.mem_read(out,4))[0],'directSoundBalance':balance}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[{'flags':flags,'position':position,'pan':pan}for flags in[1,2,4]for position in[[0,0,0],[200,0,0],[-200,0,0],[100,50,200]]for pan in[-1.4,-.1,0,.1,1.4]]
 for c in cases:c['native']=run(binary,c)
 Path('evidence/native/sound-pan-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':'Original49f7a0,49f370 and49e060 plus original rotation/trig; only DirectSound SetPan captured. Flags1 zone,2 nonpositional,4 point.','cases':cases},indent=2)+'\n');print('Captured',len(cases),'sound-pan cases')
