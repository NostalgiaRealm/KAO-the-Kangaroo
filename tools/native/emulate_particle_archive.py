#!/usr/bin/env python3
"""Original4922e0/418140 archive roundtrip, with effect bodies at call boundaries.

The archive copier and selection/order control flow execute unchanged. Group
destruction and constructors are captured, not their independently tested kernels.
"""
import argparse,hashlib,json,re,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_ECX
from emulate_particle_scheduler import machine

def constructors():
 text=Path('evidence/native/pseudocode/004922e0.c').read_text();out={}
 for match in re.finditer(r'case (0x[0-9a-f]+|\d+):([\s\S]*?)(?=case |default:|\Z)',text):
  call=re.search(r'uVar2 = thunk_FUN_([0-9a-f]+)\(',match[2])
  if call:out[int(match[1],0)]=int(call[1],16)
 return out

def record(index,kind,active,skill):
 name=f'fx{index:02d}';descriptor=[0x10000+index*32+j for j in range(26)]
 raw=name.encode().ljust(16,b'\0')+struct.pack('<26I',*descriptor)+struct.pack('<5I',active,300+index,kind,active,skill)
 return {'name':name,'classId':kind,'active':bool(active),'skill':skill,'initialActive':bool(active),'descriptorWords':descriptor},raw

def run(binary,difficulty,all_enabled=False):
 u,put,word,ret,call=machine(binary);ctors=constructors();byaddress={v:k for k,v in ctors.items()};records=[];raw=b''
 # Every defined constructor plus disabled and excluded records in mixed order.
 for index,kind in enumerate(ctors):
  r,b=record(index,kind,1 if all_enabled or index%5 else 0,15 if all_enabled else [15,1,2,4][index%4]);records.append(r);raw+=b
 u.mem_write(0x57fe00,raw);put(0x5a95a8,len(records));put(0x4d2d48,difficulty)
 archive,data=0x30001000,0x30010000;put(archive,2,0x10000,data,0,0)
 trace=[];phase='save';constructor_index=0
 def hook(uc,address,size,user):
  nonlocal constructor_index
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x418140:trace.append({'type':'archive','phase':phase,'address':word(sp+4),'size':word(sp+8)})
  elif address==0x4790a0:
   group=word(sp+4);slot=(group-0x58d5a8)//0xe0;trace.append({'type':'remove','slot':slot,'immediate':word(sp+8)});put(group+0x18,0);ret()
  elif address in byaddress:
   desc=list(struct.unpack('<26I',u.mem_read(sp+4,104)));handle=100+constructor_index;constructor_index+=1
   trace.append({'type':'spawn','classId':byaddress[address],'descriptorWords':desc,'arg27':word(sp+108),'handle':handle});ret(handle)
  elif address==0x42ec60:raise RuntimeError('Native archive rejected a class')
 u.hook_add(UC_HOOK_CODE,hook);call(0x4922e0,archive)
 saved=bytes(u.mem_read(data,word(archive+16)));assert saved==struct.pack('<I',len(records))+raw
 # This state was not in the archive; it must survive load unchanged when
 # constructor bodies are intercepted (real constructors can consume RNG).
 retained={0x5ccd24:0xdeadbeef,0x57e5a8:0x3f800000,0x57e5ac:0x40000000,0x57e5b0:0x40400000,
           0x57fdcc:17,0x5a95ac:23,0x5ab2c8:1,0x58abe8:0x3e800000,0x58bfe8:0x12345678}
 for a,v in retained.items():put(a,v)
 for slot,active in [(0,1),(2,2),(7,1),(511,1)]:put(0x58d5a8+slot*0xe0+0x18,active)
 u.mem_write(0x57fe00,b'\xcc'*len(raw));put(0x5a95a8,3);put(0x5ab27c,511);put(archive,1,0x10000,data,0,0);phase='load';call(0x4922e0,archive)
 final=[]
 for index,r in enumerate(records):
  ptr=0x57fe00+index*0x8c;state=struct.unpack('<5I',u.mem_read(ptr+0x78,20));final.append({'name':r['name'],'active':bool(state[0]),'handle':state[1]if state[1]!=0xffffffff else None,'classId':state[2],'initialActive':bool(state[3]),'skill':state[4]})
 return {'difficulty':difficulty,'records':records,'archiveBytes':len(saved),'archiveSha256':hashlib.sha256(saved).hexdigest(),'trace':trace,'result':final,'highWater':word(0x5ab27c),'retainedGlobals':[{'address':f'{a:08x}','before':v,'after':word(a)}for a,v in retained.items()]}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[run(binary,difficulty)for difficulty in [1,2,4,3]]+[run(binary,15,True)]
 out={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':'Original4922e0 save/load and418140 byte copier. Group destructor4790a0 and every defined constructor are boundary hooks; constructor descriptors/return handles and removal order captured. No game process launched.','cases':cases}
 Path('evidence/native/particle-archive-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print('Captured',len(cases),'archive roundtrips with',len(cases[0]['records']),'named records each')
