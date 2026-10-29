#!/usr/bin/env python3
"""Audit direct global references and execute original lifecycle entry points."""
import argparse,hashlib,json,struct
from pathlib import Path
import capstone,pefile
from capstone.x86_const import X86_OP_MEM,X86_OP_IMM
from unicorn import UC_HOOK_CODE,UC_HOOK_MEM_WRITE
from unicorn.x86_const import UC_X86_REG_EIP
from emulate_particle_scheduler import machine

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);args=p.parse_args();binary=args.exe.read_bytes()
 pe=pefile.PE(data=binary);dis=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32);dis.detail=True;dis.skipdata=True;references=[]
 def selected(value):return 0x565918<=value<0x565924 or value==0x5ab2cc
 for section in pe.sections:
  if not section.Characteristics&0x20000000:continue
  for instruction in dis.disasm(section.get_data(),pe.OPTIONAL_HEADER.ImageBase+section.VirtualAddress):
   if instruction.id and any((o.type==X86_OP_MEM and selected(o.mem.disp))or(o.type==X86_OP_IMM and selected(o.imm))for o in instruction.operands):
    references.append({'address':f'{instruction.address:08x}','instruction':f'{instruction.mnemonic} {instruction.op_str}'})
 u,put,word,ret,call=machine(binary);writes=[];rows=[]
 boundaries={0x492d00:'asset-load',0x49e5c0:'sound-load',0x49e620:'sound-play',0x49e950:'sound-stop',0x415940:'model-dispose',0x45aa70:'sound-list-dispose',0x45b050:'sound-state-dispose',0x45b090:'sound-state-reset'}
 def code(uc,address,size,data):
  if address in boundaries:ret(1)
 def written(uc,access,address,size,value,data):
  if any(address<=target<address+size for target in [0x565918,0x56591c,0x565920,0x5ab2cc]):writes.append({'address':f'{address:08x}','size':size,'value':value})
 u.hook_add(UC_HOOK_CODE,code);u.hook_add(UC_HOOK_MEM_WRITE,written)
 u.mem_write(0x565918,struct.pack('<3f',345,-67,890));put(0x5ab2cc,5);put(0x55b07c,1);put(0x578d44,1);put(0x557d44,1);put(0x565d5c,60);put(0x578d04,10);put(0x569c84,2);put(0x4cd5b8,0x12345678)
 for address,name in [(0x475b10,'particle-clear'),(0x475a20,'particle-initialize'),(0x475bd0,'named-particle-rebuild'),(0x460600,'player-reset'),(0x460b50,'player-unload'),(0x40e5f0,'enemy-reset-empty-records')]:
  writes.clear()
  try:call(address)
  except Exception as error:raise RuntimeError(f'{name} at{u.reg_read(UC_X86_REG_EIP):08x}')from error
  rows.append({'entry':f'{address:08x}','name':name,'glovePosition':list(struct.unpack('<3f',u.mem_read(0x565918,12))),'runSmokeCount':word(0x5ab2cc),'writes':writes.copy(),'enemyRandomState':word(0x4cd5b8)})
 out={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':'Direct references in executable sections from Capstone linear disassembly with invalid-byte skipping; static call-chain audit covers address-taking and bulk-clear ranges. Original lifecycle entries execute with empty pools/actor lists, valid player reset data and output/resource callbacks captured. This is not a live whole-scene load trace.','boundaries':{f'{a:08x}':n for a,n in boundaries.items()},'references':references,'lifecycle':rows}
 Path('evidence/native/glove-global-lifetime-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print('Captured',len(references),'direct references and',len(rows),'original lifecycle entries')
if __name__=='__main__':main()
