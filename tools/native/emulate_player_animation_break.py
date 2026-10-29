#!/usr/bin/env python3
"""Original ceiling/failure latch, collision gates, sampling and graph consumer.

Executes46acdc..46ae67 (stopping at the death branch), real469ed0 callbacks,
whole45d6f0 with controlled key queries, and whole460600 resets. The423820
geometry leaf supplies bounded outcomes; its independent original geometry
fixtures are unchanged. Original464b90 consumes the authored ANIMBREAK rule.
No live process, complete-controller, level or pixel claim.
"""
import argparse,hashlib,json,re,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EAX,UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EBP
from emulate_particle_scheduler import machine

def capture(binary,case):
 u,put,word,ret,call=machine(binary);current={};calls=[]
 floats=lambda a,*v:u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 contact,face,direction,stub=0x30001000,0x30002000,0x30003000,0x30008000
 put(contact+16,face);floats(direction,0,1,0)
 for a,v in [(0x55b07c,1),(0x578d44,1),(0x557d44,1),(0x566c70,0),(0x565d5c,40),(0x578d04,100),(0x569c84,20),(0x4daad4,100),(0x5ccd24,12345),(0x5660b0,-1),(0x566b54,1),(0x569c80,160)]:put(a,v)
 put(0x565fc8,case.get('initial',0));put(0x578da0,case.get('initial',0));put(0x566b40,case.get('phase',4))
 def hook(uc,a,size,user):
  if a==0x423820:
   calls.append('body');sp=uc.reg_read(UC_X86_REG_ESP);floats(word(sp+4),0,0,0)
   code=bytearray()
   for mode in current.get('modes',[]):
    for value in [mode,direction,contact]:code+=b'\x68'+struct.pack('<I',value)
    code+=b'\xe8'+struct.pack('<i',0x469ed0-(stub+len(code)+5))+b'\x83\xc4\x0c'
   code+=b'\xb8'+struct.pack('<I',int(current.get('success',True)))+b'\xc3'
   uc.mem_write(stub,bytes(code));uc.ctl_remove_cache(stub,stub+0x1000);uc.reg_write(UC_X86_REG_EIP,stub)
  elif a in [0x46a490,0x42ebd0,0x45b090]:ret()
  elif a==0x46ae6f:uc.emu_stop()
  elif a==0x4a5600:ret(int(word(uc.reg_read(UC_X86_REG_ESP)+4)==12))
 u.hook_add(UC_HOOK_CODE,hook);rows=[]
 for index,step in enumerate(case['steps']):
  current=step;calls.clear()
  if step.get('reset'):
   call(0x460600);rows.append({'reset':True,'native':{'latch':bool(word(0x565fc8)),'forcedGround':word(0x578da0),'gravityTicks':word(0x566c5c)}});continue
  tick=case.get('tick',125)+index;put(0x557d3c,tick)
  phase=word(0x566b40);u.reg_write(UC_X86_REG_ESP,0x100ff000);u.reg_write(UC_X86_REG_EBX,0);u.reg_write(UC_X86_REG_ESI,1)
  u.emu_start(0x46a929,0x46a93e,count=20);quarter=bool(u.reg_read(UC_X86_REG_EBP))
  put(0x578de0,int(step.get('vehicle',False)));put(0x4daad0,step.get('health',100));put(0x5660ac,0)
  u.mem_write(0x578c98,bytes([2 if step.get('noCollision') else 0]))
  put(0x566898,7);put(0x566c5c,7);floats(0x565ac4,-3.5);floats(0x578d24,1,2,3)
  u.reg_write(UC_X86_REG_ESP,0x100ff000);floats(0x100ff024,10,20,30)
  u.emu_start(0x46acdc,0x46ae67,count=10000)
  assert u.reg_read(UC_X86_REG_EIP) in [0x46ae67,0x46ae6f]
  latch=bool(word(0x565fc8));velocity=struct.unpack('<f',u.mem_read(0x565ac4,4))[0]
  mask=call(0x45d6f0) if quarter else None
  rows.append({**step,'native':{'tick':tick,'phaseBefore':phase,'quarterStep':quarter,'bodyCollisionRan':bool(calls),'latch':latch,'sampledBreak':bool(mask&0x80000000) if mask is not None else None,'retainedAfterSample':bool(word(0x565fc8)),'verticalVelocity':velocity,'noGndFrames':word(0x566898),'forcedGround':word(0x578da0),'gravityTicks':word(0x566c5c)}})
  u.emu_start(0x46b664,0x46b66a,count=2)
 return rows

def graph(binary,case,model,definition):
 u,put,word,ret,call=machine(binary);motions=model['motions'];ids={m['name']:i for i,m in enumerate(motions)}
 aliases=dict(re.findall(r'^alias\s+(\w+)\s+(\w+)',definition,re.M|re.I))
 for i,m in enumerate(motions):
  put(0x565d5c+i*4,m['frameCount']);u.mem_write(0x566bcc+i,bytes([ids[aliases.get(m['name'],m['name'])]]));u.mem_write(0x56624c+i*16,bytes([i])*16)
 for a,v in [(0x5660a4,ids['jmp2']),(0x5660ac,ids['jmp2']),(0x578d08,case['frame']),(0x578d0c,case['frame']+1),(0x566b70,case['blend']),(0x578d18,0),(0x56592c,-1),(0x565fe0,ids['stop']),(0x565ffc,ids['falldie']),(0x566244,ids['pusse']),(0x565a68,1)]:put(a,v)
 # Exact authored line129: all,jmp3,0,0,ANIMBREAK,2,1,1,1,1,0.
 base=0x569cb4;put(base-24,-1,0,0,0,0x80000000,0,ids['jmp2'],ids['jmp3'])
 u.mem_write(base+8,struct.pack('<5f',1,1,2,1,1));put(base+28,0)
 call(0x464b90,0x800|int(case['animbreak'])*0x80000000)
 return {'source':motions[word(0x5660a4)]['name'],'target':motions[word(0x5660ac)]['name'],'sourceFrame':word(0x578d08),'targetFrame':word(0x578d0c),'blend':word(0x566b70)}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[]
 for initial in [0,1]:
  for gate in [{},{'vehicle':True},{'noCollision':True},{'health':0}]:
   for modes,success in [([],True),([0],True),([1],True),([2],True),([2,0],True),([],False)]:
    cases.append({'name':f'initial{initial}-{gate}-modes{modes}-success{success}','initial':initial,'steps':[{**gate,'modes':modes,'success':success}]})
 for phase in range(5):
  cases.append({'name':f'ceiling-phase{phase}-then-clear','phase':phase,'steps':[{'modes':[2]},*({} for _ in range(5))]})
 cases += [{'name':'retain-until-ordinary-body','steps':[{'modes':[2]},{'noCollision':True},{'health':0},{'vehicle':True},{'reset':True},{}]}, {'name':'reset-retains-one','initial':1,'steps':[{'reset':True}]}]
 for c in cases:c['native']=capture(binary,c)
 model=json.loads(Path('public/assets/models/charact/denis.win/output.bin.json').read_text());definition=Path('decoded/charact/denis.win/anim3.def').read_text()
 graphs=[{'frame':frame,'blend':blend,'animbreak':br}for frame in [0,1,7]for blend in[0,3]for br in[False,True]]
 for c in graphs:c['native']=graph(binary,c,model,definition)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,'cases':cases,'graphs':graphs}
 Path('evidence/native/player-animation-break-emulated.json').write_text(json.dumps(result,indent=2)+'\n')
 print(f'Captured {sum(len(c["native"])for c in cases)} original latch/gate/phase/reset steps and{len(graphs)} graph cases')
