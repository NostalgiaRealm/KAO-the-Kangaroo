#!/usr/bin/env python3
"""Original454010 health display state and rectangle/UV outputs; no native/GPU run."""
import hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_FPSW,UC_X86_REG_FPTAG
from emulate_particle_scheduler import machine
EXE=Path('/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe')
ROOT=Path(__file__).resolve().parents[2]
def signed(v):return v if v<0x80000000 else v-0x100000000
def run(binary,case):
 u,put,word,ret,call=machine(binary);u.reg_write(UC_X86_REG_FPSW,0);u.reg_write(UC_X86_REG_FPTAG,0xffff)
 put(0x5ccda8,0x30001000);put(0x55ae54,0x12345678);put(0x55a8fc,case.get('displayed',0));put(0x55a8c4,case.get('damageTick',0));put(0x55a900,case.get('blink',0));draws=[]
 def hook(uc,a,size,data):
  if a==0x30001000:ret()
  elif a==0x401447:
   sp=uc.reg_read(UC_X86_REG_ESP);args=[word(sp+4+i*4)for i in range(10)]
   draws.append({'x':signed(args[0]),'y':signed(args[1]),'width':signed(args[2]),'height':signed(args[3]),'color':args[4],'texture':args[5],'uv':list(struct.unpack('<4f',struct.pack('<4I',*args[6:])))})
   ret()
 u.hook_add(UC_HOOK_CODE,hook)
 rows=[]
 for tick,health in case['inputs']:
  draws.clear();put(0x557d3c,tick);call(0x454010,health)
  rows.append({'tick':tick,'health':health,'displayed':signed(word(0x55a8fc)),'damageTick':signed(word(0x55a8c4)),'draws':draws[:]})
 return rows
binary=EXE.read_bytes();cases=[]
for health in [-50,0,1,20,40,41,50,99,100,200]:
 for blink in [0,1]:cases.append({'name':f'clamp-fill/{health}/{blink}','displayed':health if 0<=health<=100 else 0,'damageTick':-1,'blink':blink,'inputs':[[1000,health]]})
for health in [0,20,50,80]:cases.append({'name':f'damage-quarter-clock/{health}','displayed':100,'damageTick':-1,'inputs':[[tick,health]for tick in range(100,301,4)]})
cases += [
 {'name':'startup-heal-rehit','inputs':[[0,100],[4,100],[8,20],[28,20],[32,60],[36,60],[40,40],[80,40],[84,100],[88,100]]},
 {'name':'checkpoint-clock-rewind','displayed':80,'damageTick':1000,'inputs':[[50,20],[54,100],[58,100]]},
 {'name':'unsigned-tick-wrap','displayed':80,'damageTick':0x7ffffffe,'inputs':[[0x8000001e,20],[0x80000022,20]]},
 {'name':'native-render-rate-sensitivity-125','displayed':100,'damageTick':-1,'inputs':[[tick,20]for tick in range(100,301)]},
]
for case in cases:case['native']=run(binary,case)
report={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':'Original454010 state update and floating-point rectangle/UV arithmetic. Only device state and final sprite submission are intercepted; original4b3040 integer conversion executes. Controlled blink input tests a conditional gate, not proof of a live blink producer.','cases':cases}
p=ROOT/'evidence/native/hud-health-emulated.json';p.write_text(json.dumps(report,indent=2)+'\n');print('Captured',len(cases),'cases',sum(len(c['native'])for c in cases),'draw steps')
