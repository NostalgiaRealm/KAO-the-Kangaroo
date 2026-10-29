#!/usr/bin/env python3
"""Complete465cb0 glove launch with one controlled target-point query.

Original origin/sector/rotation/arc-length/CRT/consumption instructions execute.
Only40f010 target eligibility/point and4764e0 particle allocation are captured.
This is bounded launch arithmetic, not enemy selection or full flight parity.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_FPCW,UC_X86_REG_FPSW,UC_X86_REG_FPTAG,UC_X86_REG_EAX
from emulate_particle_scheduler import machine

def launcher(binary):
 u,put,word,ret,call=machine(binary);events=[];state={}
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def values(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,address,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x40f010:
   floats(word(sp+8),*state['case']['target']);ret(1)
  elif address==0x4764e0:
   events.append({'kind':'particle','classId':word(sp+4)});ret(42)
  elif address==0x4660fe:state['conversion']={'eax':u.reg_read(UC_X86_REG_EAX),'fpsw':u.reg_read(UC_X86_REG_FPSW)}
  elif address==0x4660b3:
   state['arcOperands']={'a':values(sp+0x18,1)[0],'b':values(sp+8,1)[0],'root':struct.unpack('<d',u.mem_read(sp+0x30,8))[0]}
 u.hook_add(UC_HOOK_CODE,hook)
 u.reg_write(UC_X86_REG_FPCW,0x027f);call(0x401299);u.reg_write(UC_X86_REG_FPCW,0x007f)
 def launch(case):
  state.clear();state['case']=case;events.clear()
  u.reg_write(UC_X86_REG_FPSW,0);u.reg_write(UC_X86_REG_FPTAG,0xffff)
  put(0x5660a4,2);put(0x566c78,2);put(0x578d08,15);put(0x566a78,15)
  put(0x566218,0);put(0x4daad8,3);put(0x513c30,1);put(0x578d50,0);put(0x565938,0)
  put(0x578d1c,case.get('yaw',0)<<16)
  floats(0x578d24,*case.get('player',[0,0,0]))
  floats(0x5669bc,*case.get('offset',[0,60,-15]))
  call(0x465cb0)
  return {'origin':values(0x566c4c,3),'axes':[values(0x565904,1)[0],values(0x565900,1)[0]],
          'duration':word(0x565938),'active':word(0x566218),'gloves':word(0x4daad8),
          'selected':word(0x578e18),'forward':values(0x5660b4,3),'perpendicular':values(0x5661a8,3),'events':events.copy(),'conversion':state.get('conversion'),'arcOperands':state.get('arcOperands')}
 return launch

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[{'name':'ordinary','target':[0,160,-180]},
        {'name':'small-height','target':[0,60,-115]},
        {'name':'near-high','target':[0,160,-15]},
        {'name':'near-diagonal','target':[0,60,-15]},
        {'name':'far-flat','target':[0,60,-1015]},
        {'name':'oblique','target':[30,110,-215]}]
 axes=[(0,0),(0,100),(100,0),(1000,0),(1000,.01),(1000,.1),(1000,1)]
 axes += [(x,y) for x in [10,20,50,100,200,500,1000,5000] for y in [1,10,25,50,100,500,1000]]
 for x,y in axes:
  cases.append({'name':f'axes-{x}-{y}','yaw':49152,'target':[x,60+y,-15]})
 launch=launcher(binary)
 for case in cases:case['native']=launch(case)
 report={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,'cases':cases}
 Path('evidence/native/glove-launch-emulated.json').write_text(json.dumps(report,indent=2)+'\n')
 print(json.dumps(cases,indent=2))
