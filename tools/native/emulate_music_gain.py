#!/usr/bin/env python3
"""Execute original4070e0 volume setter; only two DirectSound COM calls stubbed."""
import hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine
from emulate_sound_spatial import EXE,bits
binary=Path(EXE).read_bytes();u,put,word,ret,call=machine(binary)
put(0x5ccf78,1);put(0x5ccf7c,2)
put(0x50bdc8,0x30010000);put(0x4e4c94,0x30010100)
put(0x30010000,0x30011000);put(0x30010100,0x30011000);put(0x3001103c,0x30012000)
rows=[];calls=[]
def hook(uc,address,size,data):
 if address==0x30012000:
  sp=u.reg_read(UC_X86_REG_ESP);v=word(sp+8);calls.append({'buffer':word(sp+4),'hundredthDb':v if v<0x80000000 else v-0x100000000});ret();u.reg_write(UC_X86_REG_ESP,u.reg_read(UC_X86_REG_ESP)+8)
u.hook_add(UC_HOOK_CODE,hook)
for i in range(101):
 calls.clear();call(0x4070e0,bits(i/100));rows.append({'slider':i/100,'nativeCalls':calls.copy(),'floatStored':struct.unpack('<f',u.mem_read(0x50bdd0,4))[0]})
result={'binarySha256':hashlib.sha256(binary).hexdigest(),'method':'Original004070e0 instructions, PC24 control007f; only two DirectSound SetVolume COM calls stubbed. Full game/device not executed.','constants':{hex(a):struct.unpack('<d',u.mem_read(a,8))[0] for a in [0x4c7050,0x4c7060,0x4c7070]},'unityLimitation':'Unicorn x87 log(0) boundary is not authoritative; separate host original-instruction sequence covers unity.','cases':rows}
p=Path('evidence/native/music-gain-emulated.json')
with p.open('x') as f:json.dump(result,f,indent=2);f.write('\n')
print(p)
