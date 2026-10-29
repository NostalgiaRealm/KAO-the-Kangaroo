#!/usr/bin/env python3
"""Execute the original film-tail/outro-entry/DW2-tail dispatcher boundaries.

Film tail executes44b345..44b3c1/44b415 plus original45c520,429e40,
45d190 and457b10. Outro entry executes44aea6..44af3f with load/output
boundaries captured and original mask/fade setters. DW2 executes448b80,
with the decoded replay remaining count supplied at437c00; it does not
claim to execute the recorded replay itself. No original file is changed.
"""
import argparse,hashlib,json,struct
import capstone,pefile
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EAX,UC_X86_REG_EBX,UC_X86_REG_ECX,UC_X86_REG_EIP,UC_X86_REG_ESP
from emulate_particle_scheduler import machine
from emulate_checkpoint_suspension import THUNKS
ROOT=Path(__file__).resolve().parents[2]
SHA='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'

def film(binary,case):
 u,put,word,ret,call=machine(binary);calls=[];queried=[];continued=[]
 for a,v in [(0x557d3c,case['tick']),(0x557d38,0),(0x563d18,int(case['active'])),(0x563d28,0),
             (0x55b1b4,int(case['cameraEnabled'])),(0x5247fc,case['frameCount']),
             (0x563d24,case['index']),(0x55b2d0,case['count']),(0x55aac0,0)]:put(a,v)
 u.reg_write(UC_X86_REG_EBX,0);u.reg_write(UC_X86_REG_ECX,0)
 def hook(uc,address,size,data):
  if address in[0x44b3c1,0x44b415]:continued.append(address==0x44b3c1);u.reg_write(UC_X86_REG_EIP,0x30000000)
  elif address==0x44b3a4:queried.append(struct.unpack('<i',struct.pack('<I',u.reg_read(UC_X86_REG_EAX)))[0])
  elif address==0x457b10:
   sp=u.reg_read(UC_X86_REG_ESP);calls.append({'duration':word(sp+4),'model':word(sp+8)})
 u.hook_add(UC_HOOK_CODE,hook);call(0x44b345)
 return {'remaining':queried[0]if queried else None,'closeMask':calls[0]if calls else None,'nextScene':word(0x557d38)==15},continued[0]

def outro(binary,case):
 u,put,word,ret,call=machine(binary);calls=[]
 for a,v in [(0x557d38,case['state']),(0x5581ac,case['countdown']),(0x55a0c8,int(case['enabled'])),
             (0x557d3c,2000),(0x55aac0,0),(0x55a924,2),(0x55a918,255)]:put(a,v)
 u.reg_write(UC_X86_REG_EBX,0)
 inert={0x44a7f0:'load',0x4a4dc0:'resume-clock',0x41b9a0:'checkpoint',0x46d8b0:'vehicle-reset'}
 def hook(uc,address,size,data):
  if address in[0x44af3f,0x44b1e9]:u.reg_write(UC_X86_REG_EIP,0x30000000)
  elif address in inert:
   calls.append({'call':inert[address]})
   if address==0x44a7f0:
    sp=u.reg_read(UC_X86_REG_ESP);pointer=word(sp+4)
    calls[-1]['scene']=bytes(u.mem_read(pointer,64)).split(b'\0')[0].decode();put(0x557d3c,case['loadedTick'])
   ret()
  elif address==0x457ad0:
   sp=u.reg_read(UC_X86_REG_ESP);calls.append({'call':'open','tick':word(0x557d3c),'duration':word(sp+4),'model':word(sp+8)})
 u.hook_add(UC_HOOK_CODE,hook);call(0x44aea6)
 return {'calls':calls,'mode':word(0x55aac0),'start':word(0x55aac8),'fadeMode':u.mem_read(0x55a924,1)[0],'fadeAlpha':word(0x55a918),'state':word(0x557d38)}

def demo(binary,case):
 u,put,word,ret,call=machine(binary);calls=[]
 for a,v in[(0x557d3c,case['tick']),(0x55a0c8,int(case['enabled'])),(0x5581c4,int(case['exitAfter'])),(0x5581a8,1),(0x557d38,0)]:put(a,v)
 def hook(uc,address,size,data):
  if address==0x437c00:ret(case['remaining'])
  elif address==0x457b10:
   sp=u.reg_read(UC_X86_REG_ESP);calls.append({'call':'close','duration':word(sp+4),'model':word(sp+8),'tick':word(0x557d3c)})
  elif address in[0x437fe0,0x4a79b0]:calls.append({'call':'replay-dispose'if address==0x437fe0 else'exit'});ret()
  elif address in THUNKS:ret()
 u.hook_add(UC_HOOK_CODE,hook);call(0x448b80)
 return {'calls':calls,'replayActive':word(0x5581a8),'state':word(0x557d38)}

def demo_reachability(binary):
 pe=pefile.PE(data=binary);md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32);md.skipdata=True;refs=[]
 for section in pe.sections:
  if not section.Characteristics&0x20000000:continue
  for ins in md.disasm(section.get_data(),0x400000+section.VirtualAddress):
   if '0x5581e8'in ins.op_str:refs.append({'address':f'{ins.address:08x}','instruction':ins.mnemonic+' '+ins.op_str})
 def read(a,n):return pe.get_data(a-0x400000,n)
 def string(a):return read(a,200).split(b'\0')[0].decode('cp1252')
 visited=set();pending=[0x4d5ff8,0x4d88d0];commands=[]
 while pending:
  address=pending.pop()
  if address in visited:continue
  visited.add(address)
  for i in range(80):
   a=address+i*52;v=struct.unpack('<13I',read(a,52))
   if v[3]==10:break
   commands.append({'address':f'{a:08x}','label':string(v[0]),'command':v[4],'type':v[3]})
   if 0x4d0000<=v[7]<0x4e0000:pending.append(v[7])
  else:raise ValueError(f'Unterminated menu table{address:x}')
 _,_,word,_,_=machine(binary)
 return {'automaticEnableGlobal':'005581e8','initialValue':word(0x5581e8),'directCodeReferences':refs,
  'menuRoots':['004d5ff8','004d88d0'],'menuTables':len(visited),'menuRecords':len(commands),
  'reachableDemoCommands':[c for c in commands if c['command']in[2,6]],
  'scope':'Static direct references and linked shipped main/pause menus; no runtime enabling producer proven. Does not establish arbitrary pointer-write absence.'}

def main():
 ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('exe',type=Path);a=ap.parse_args();binary=a.exe.read_bytes();assert hashlib.sha256(binary).hexdigest()==SHA
 manifest=json.loads((ROOT/'public/assets/manifest.json').read_text());corpus=[];cases=[]
 for kind in['intro','outro']:
  sequence=manifest[kind]
  for index,item in enumerate(sequence):
   path=ROOT/'public/assets/scenes'/f"{item['scene']}.json";scene=json.loads(path.read_text());count=scene['camera']['tracks'][0]['frameCount'];end=count*8-8
   row={'kind':kind,'index':index,'count':len(sequence),'scene':item['scene'],'frameCount':count,'endTick':end,'tailTick':end-124,'sourceSha256':hashlib.sha256((ROOT/'extracted/world'/item['scene']/'camera.bin').read_bytes()).hexdigest()};corpus.append(row)
   for tick in sorted(set([0,*range(max(0,end-128),max(0,end-119)),*range(max(0,end-4),end+5)])):
    c={'tick':tick,'frameCount':count,'index':index,'count':len(sequence),'active':True,'cameraEnabled':True};c['native'],c['continuedToOrdinaryDispatch']=film(binary,c);cases.append(c)
 for active,camera in[(False,True),(True,False),(False,False)]:
  for tick in[556,557,680]:
   c={'tick':tick,'frameCount':86,'index':7,'count':8,'active':active,'cameraEnabled':camera};c['native'],c['continuedToOrdinaryDispatch']=film(binary,c);cases.append(c)
 outros=[]
 for state,countdown,enabled,tick in[(16,0,True,0),(16,0,True,17),(16,0,False,0),(16,1,True,0),(15,0,True,0)]:
  c={'state':state,'countdown':countdown,'enabled':enabled,'loadedTick':tick};c['native']=outro(binary,c);outros.append(c)
 demos=[]
 for remaining in[126,125,124,3,2,1,0]:
  for tick in[0,1,2,3]:
   for enabled,exitAfter in[(True,False),(False,False),(True,True)]:
    c={'remaining':remaining,'tick':tick,'enabled':enabled,'exitAfter':exitAfter};c['native']=demo(binary,c);demos.append(c)
 demoFiles=[]
 for path in sorted((ROOT/'extracted/demos.win').glob('*.dw2')):
  b=path.read_bytes();demoFiles.append({'file':path.name,'sha256':hashlib.sha256(b).hexdigest(),'magic':b[:8].decode(),'version':struct.unpack_from('<I',b,8)[0],'frames':struct.unpack_from('<I',b,12)[0],'scene':b[16:48].split(b'\0')[0].decode(),'listed':path.name in(ROOT/'public/assets/text/demos.win/demos.def').read_text().split()})
 report={'binarySha256':SHA,'scope':__doc__,'film':cases,'outroEntry':outros,'demoTail':demos,'corpus':corpus,'demoFiles':demoFiles,'demoReachability':demo_reachability(binary)}
 out=ROOT/'evidence/native/film-transition-emulated.json';out.write_text(json.dumps(report,indent=2)+'\n');print(f'Captured{len(cases)} film boundary cases,{len(outros)} outro entries,{len(demos)} DW2 tails;12 films and9 original replay headers inventoried.')
if __name__=='__main__':main()
