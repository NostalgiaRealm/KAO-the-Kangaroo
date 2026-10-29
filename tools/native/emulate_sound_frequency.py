#!/usr/bin/env python3
"""Run original 49de80 pitch conversion, capturing its DirectSound call."""
import argparse, hashlib, json, struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,rate,multiplier):
 u,put,word,ret,call=machine(binary);frequency=[]
 put(0x5e3564,0);put(0x5ccf80,rate);put(0x5ccfa8,0)
 put(0x5ccf98,0x30002000);put(0x30002000,0x30003000);put(0x30003044,0x30004000)
 u.mem_write(0x30004000,b'\xc2\x08\x00')
 def hook(uc,address,size,data):
  if address==0x30004000:frequency.append(word(uc.reg_read(UC_X86_REG_ESP)+8))
 u.hook_add(UC_HOOK_CODE,hook)
 call(0x49de80,0,struct.unpack('<I',struct.pack('<f',multiplier))[0],1)
 return frequency
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[{'rate':rate,'multiplier':m,'frequency':run(binary,rate,m)} for rate in [11025,22050,44100] for m in [0,.001,.1,.333333333,.55,.994444444,1,1.4999999,2]]
 Path('evidence/native/sound-frequency-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'0x007f','method':'Original49de80 and CRT conversion; DirectSound vtable call captured without replacing conversion. 49d800 resamples effects to min(mixerRate,22050).','cases':cases},indent=2)+'\n')
 print('Captured',len(cases),'original pitch conversions')
