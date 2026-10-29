#!/usr/bin/env python3
"""PD030: isolated original477610 tail; no pool or child execution."""
import hashlib,json,re,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE,UC_HOOK_MEM_WRITE
from unicorn.x86_const import UC_X86_REG_EIP,UC_X86_REG_ESP
from emulate_particle_scheduler import machine

DESIGN='evidence/native/PD030-retained-post-pool-probe-design-20261026.json'
TRACE='evidence/native/footprint-vehicle-hidden-entry-native-20261026-b.json'
OUT=Path('evidence/native/PD030-post-pool-original-before-20261026.json')
SNAP=Path('evidence/native/PD030-post-pool-native-helper-before-20261026.py')
sha=lambda p:hashlib.sha256(Path(p).read_bytes()).hexdigest()

def one(binary,case,ids,config,out):
 u,put,word,ret,_=machine(binary)
 u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 pe=struct.unpack_from('<I',binary,60)[0];base=struct.unpack_from('<I',binary,pe+52)[0];opt=struct.unpack_from('<H',binary,pe+20)[0];sections=[]
 for i in range(struct.unpack_from('<H',binary,pe+6)[0]):
  at=pe+24+opt+40*i;_,rva,size,offset=struct.unpack_from('<4I',binary,at+8)
  if struct.unpack_from('<I',binary,at+36)[0]&0x20000000:sections.append((base+rva,size,offset))
 code={};captures=[];writes=[];leaf_writes=[];active=False;total=0
 out.update(executedOriginalInstructions=code,rows=[])
 def floats(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,4*n)))
 def state():return {'runSmokeCount':word(0x5ab2cc),'stunLatch':word(0x5aaf88)}
 def hook(uc,a,size,user):
  nonlocal total
  s=next((s for s in sections if s[0]<=a and a+size<=s[0]+s[1]),None)
  if s is None:raise RuntimeError(f'Outside original executable mapping:{a:08x}')
  offset=s[2]+a-s[0];actual=bytes(u.mem_read(a,size))
  if actual!=binary[offset:offset+size]:raise RuntimeError(f'Changed original code:{a:08x}')
  code[f'{a:08x}']={'bytes':actual.hex(),'fileOffset':offset}
  if a!=0x477a10:return
  sp=u.reg_read(UC_X86_REG_ESP);kind=word(sp+4);pointer=word(sp+8);flags=word(sp+12);raw=bytes(u.mem_read(pointer,104))
  cap={'classId':kind,'dispatchFlags':flags,'descriptorHex':raw.hex(),'liveConstructorInputs':{'position':floats(0x578d24,3),'yaw':struct.unpack('<H',u.mem_read(0x578d1e,2))[0]}}
  captures.append(cap)
  if kind not in(45,46,51)or flags:raise RuntimeError(f'Unexpected dispatch:{kind}/{flags}')
  if total>=64:raise RuntimeError('Capture bound exceeded')
  defined={'classId':kind}
  if kind==45:
   defined.update(flags=struct.unpack_from('<I',raw,72)[0],param2=struct.unpack_from('<I',raw,56)[0])
   put(0x5aaf88,1);leaf_writes.append({'address':'005aaf88','value':1,'authority':'0048ebb3 constructor latch only; constructor not executed'})
  else:
   defined['position']=list(struct.unpack_from('<3f',raw))
   for i in range(4):defined[f'param{i+1}']=struct.unpack_from('<I',raw,52+4*i)[0]
   if kind==51:
    defined['flags']=struct.unpack_from('<I',raw,72)[0]
    if raw!=bytes(104):raise RuntimeError('Class51 producer descriptor not fully zeroed')
  cap['defined']=defined;ret(total);total+=1
 def write(uc,access,a,size,value,user):
  if not active:return
  if any(a<hi and a+size>lo for lo,hi in[(0x566040,0x566048),(0x578d1e,0x578d20),(0x578d24,0x578d30),(0x557d3c,0x557d40),(0x55b07c,0x55b080)]):raise RuntimeError('Native tail wrote frozen input')
  if a in(0x5ab2cc,0x5aaf88):writes.append({'pc':f'{u.reg_read(UC_X86_REG_EIP):08x}','address':f'{a:08x}','size':size,'value':value})
 u.hook_add(UC_HOOK_CODE,hook);u.hook_add(UC_HOOK_MEM_WRITE,write)
 for address,key in[(0x565934,'SplashAni'),(0x566b58,'PainFAni'),(0x565aa4,'PainBAni'),(0x5660a8,'RunAni')]:put(address,ids[config[key].lower()])
 put(0x5ab2cc,0);put(0x5aaf88,0);put(0x55b07c,1)
 for tick in range(0,189,4):
  selected=[e['state']for e in case['rows'][tick]['events']if e['event']=='dispatcher-entry'];assert len(selected)==1;s=selected[0]
  put(0x566040,s['completedDraw']['sourceFrame'],ids[s['completedDraw']['sourceAnimation']]);put(0x557d3c,tick)
  u.mem_write(0x578d24,struct.pack('<3f',*s['positionNative']));u.mem_write(0x578d1e,struct.pack('<H',s['yawUnits']))
  # Exact477610 prologue state:SUB ESP,74h;PUSH ESI;PUSH EDI.
  caller=0x100ff000;tail_sp=caller-0x7c
  u.mem_write(tail_sp,bytes(0x7c));put(caller,0x30000000);u.reg_write(UC_X86_REG_ESP,tail_sp)
  captures.clear();writes.clear();leaf_writes.clear()
  row={'tick':tick,'phase':'prefix'if tick<156 else'focus','input':s,'before':state(),'status':'running'};out['rows'].append(row);active=True
  try:
   u.emu_start(0x477768,0x30000000,timeout=1000000,count=100000)
   if u.reg_read(UC_X86_REG_EIP)!=0x30000000 or u.reg_read(UC_X86_REG_ESP)!=caller+4:raise RuntimeError('Tail return/stack or instruction bound failed')
   row['status']='complete'
  except Exception as e:row.update(status='failed',failure={'type':type(e).__name__,'message':str(e)});raise
  finally:
   active=False;row.update(captures=captures.copy(),nativeWrites=writes.copy(),substitutedLatchWrites=leaf_writes.copy(),after=state())
 out['status']='complete'

def main():
 for p in[OUT,SNAP]:
  if p.exists():raise RuntimeError(f'Immutable output exists:{p}')
 design=json.loads(Path(DESIGN).read_text())
 for p,h in design['inputs'].items():
  if sha(p)!=h:raise RuntimeError(f'Changed design input:{p}')
 helper=Path(__file__).relative_to(Path.cwd());SNAP.write_bytes(helper.read_bytes())
 trace=json.loads(Path(TRACE).read_text());assert trace['status']=='complete'and not trace['failures']and len(trace['cases'])==4
 hero=json.loads(Path('public/assets/models/charact/denis.win/output.bin.json').read_text());ids={m['name'].lower():i for i,m in enumerate(hero['motions'])}
 config={m.group(1):m.group(2).strip()for m in re.finditer(r'^(\w+)\s*=\s*([^;\r\n]+)',Path('public/assets/text/charact/denis.win/anim3.def').read_text(),re.M)}
 inputs={**design['inputs'],DESIGN:sha(DESIGN),str(helper):sha(helper)}
 out={'schema':1,'scope':'Isolated original477768..477936 producer tail on restored pre-player snapshots. No pool, leading displacement metric, child constructor/lifetime, scheduler or player execution.','inputs':inputs,'fpcw':'007f','coldCounter':0,'coldStunLatch':0,'cases':[],'failures':[]}
 binary=Path('recovered-source/inputs/installed-kao.exe/kao.exe').read_bytes()
 for case in trace['cases']:
  row={'scene':case['scene'],'branch':case['branch'],'status':'running','rows':[]};out['cases'].append(row)
  try:one(binary,case,ids,config,row)
  except Exception as e:row.update(status='failed',failure={'type':type(e).__name__,'message':str(e)});out['failures'].append({'scene':case['scene'],'branch':case['branch'],**row['failure']})
 out['inputsUnchanged']=all(sha(p)==h for p,h in inputs.items());out['status']='complete'if not out['failures']and out['inputsUnchanged']else'failed'
 with OUT.open('x')as f:json.dump(out,f,indent=2);f.write('\n')
 print(json.dumps({'path':str(OUT),'sha256':sha(OUT),'status':out['status'],'failures':out['failures']}))
 if out['status']!='complete':raise SystemExit(1)
if __name__=='__main__':main()
