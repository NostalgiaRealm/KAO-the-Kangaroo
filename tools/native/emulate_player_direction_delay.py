#!/usr/bin/env python3
"""Original wrap counter slice46b04a..46b0a8 and full465740 displacement.

Inputs at the counter slice are controlled already-filtered directions. All
instructions in465740 execute, using shipped AnimsWithDelay source flags.
No graph, input filtering, collision or complete live level claim is made.
"""
import argparse,hashlib,json,re,struct
from pathlib import Path
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_EBX
from emulate_particle_scheduler import machine

def fixture(binary,model,definition):
 u,put,word,ret,call=machine(binary)
 ids={m['name']:i for i,m in enumerate(model['motions'])}
 delayed=[s.strip() for s in re.search(r'^AnimsWithDelay\s*=\s*(.*)$',definition,re.M)[1].split(',')]
 for name,i in ids.items():u.mem_write(0x578c98+i,bytes([0x20 if name in delayed else 0]))
 coefficient=struct.unpack('<f',u.mem_read(0x4c77dc,4))[0]
 def floats(address,*v):u.mem_write(address,struct.pack('<'+'f'*len(v),*v))
 def run(case):
  before=case['counts'];held=case.get('held',[])
  put(0x578d9c,before['forward']);put(0x578d98,before['backward'])
  put(0x566bb4,int('FORW' in held));put(0x565c70,int('BACK' in held))
  if case.get('advance',True):
   u.reg_write(UC_X86_REG_ESP,0x100ff000);u.reg_write(UC_X86_REG_EBX,0)
   u.emu_start(0x46b04a,0x46b0a8,count=100)
   assert u.reg_read(UC_X86_REG_EIP)==0x46b0a8
  counts={'forward':word(0x578d9c),'backward':word(0x578d98)}
  for a,v in [(0x5669e4,0),(0x55a7c8,0),(0x5661c0,0),
              (0x5660a4,ids[case.get('source','jmp2')]),(0x5660ac,ids[case.get('target','jmp2')])]:put(a,v)
  floats(0x565fdc,case.get('forwardSpeed',2.3));floats(0x566b48,case.get('backwardSpeed',1.15))
  floats(0x565c78,case.get('strafeSpeed',.8));floats(0x565d48,1)
  mask=sum({'FORW':2,'BACK':4,'STRR':8,'STRL':16}[s] for s in held)
  call(0x465740,mask)
  return {'counts':counts,'forward':struct.unpack('<f',u.mem_read(0x5661a4,4))[0],
          'strafe':struct.unpack('<f',u.mem_read(0x5661b4,4))[0]}
 return run,delayed,coefficient

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 model=json.loads(Path('public/assets/models/charact/denis.win/output.bin.json').read_text())
 run,delayed,coefficient=fixture(binary,model,Path('public/assets/text/charact/denis.win/anim3.def').read_text())
 cases=[]
 for forward in [0,1,2,14,15,16,17]:
  for backward in [0,1,15,16,17]:
   for held in [[],['FORW'],['BACK'],['FORW','BACK']]:
    cases.append({'name':f'counter-{forward}-{backward}-{len(cases)}','counts':{'forward':forward,'backward':backward},'held':held})
 for source in ['stop','run','jmp1','jmp2','jmp3','jmp4']:
  for target in ['stop','jmp2']:
   for held in [[],['FORW'],['BACK'],['STRR'],['STRL'],['FORW','STRR']]:
    cases.append({'name':f'source-{source}-target-{target}-{len(cases)}','source':source,'target':target,
                  'counts':{'forward':15,'backward':3},'held':held,'advance':False})
 for speed in [0,.07,.5,2.3,4.6,123.456]:
  cases.append({'name':f'speed-{speed}','counts':{'forward':17,'backward':5},'held':[],
                'forwardSpeed':speed,'backwardSpeed':speed*.37,'advance':False})
 for c in cases:c['native']=run(c)
 sequences=[]
 for name,keys in [('press-release-repress',[['FORW']]*8+[[]]+[['FORW']]*3+[[]]*18),
                   ('reverse-direction',[['FORW']]*8+[['BACK']]*9+[[]]*18)]:
  state={'forward':0,'backward':0};rows=[]
  for tick,held in enumerate(keys):
   c={'counts':state.copy(),'held':held};actual=run(c);rows.append({'wrap':tick,'held':held,'native':actual});state=actual['counts']
  sequences.append({'name':name,'initial':{'forward':0,'backward':0},'rows':rows})
 report={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,
         'coefficient':coefficient,'delayedAnimations':delayed,'cases':cases,'sequences':sequences}
 Path('evidence/native/player-direction-delay-emulated.json').write_text(json.dumps(report,indent=2)+'\n')
 print(f'Captured{len(cases)} original cases and{sum(len(s["rows"]) for s in sequences)} sequential wrap/displacement pairs; coefficient{coefficient}')
if __name__=='__main__':main()
