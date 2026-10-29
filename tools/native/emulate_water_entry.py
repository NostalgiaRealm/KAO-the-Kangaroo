#!/usr/bin/env python3
"""Original water entry, child effects and4689f0 producer boundaries."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,c):
 u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x100000);cursor=0x20000000;effects=[];sounds=[]
 def alloc(n):
  nonlocal cursor
  result=cursor;cursor+=(n+15)&~15;return result
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def values(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def target(a):return a+5+struct.unpack('<i',u.mem_read(a+1,4))[0]if u.mem_read(a,1)==b'\xe9'else a
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x49a380:ret(alloc(word(sp+4)))
  elif a==0x496250:
   board=alloc(64);u.mem_write(board+0x3f,b'\x01');floats(board+0x28,1,1);ret(board)
  elif a==0x496020:ret(alloc(48))
  elif a==0x4969b0:ret(1)
  elif a==0x496c30:ret()
  elif a==0x4790a0:put(word(sp+4)+0x18,0);ret()
  elif a==0x49e620:
   pointer=word(sp+8);sounds.append({'sample':{1:'engine/splash',2:'engine/babelki'}[word(sp+4)],'position':values(pointer,3)if pointer else None,'near':values(sp+12,1)[0],'far':values(sp+16,1)[0]});ret(1)
  elif a==0x477a10:
   kind,pointer=word(sp+4),word(sp+8)
   if kind in [5,6]:effects.append({'classId':kind,'position':values(pointer,3),'min':values(pointer+12,3),'max':values(pointer+24,3),'parameters':[word(pointer+0x34+i*4)for i in range(4)],'flags':word(pointer+0x48)})
  elif a==0x47a180:effects.append({'kind':'splash','position':values(sp+4,3),'scale':values(word(sp+108),1)[0]})
 u.hook_add(UC_HOOK_CODE,hook)
 put(0x5ccd24,c.get('seed',1));put(0x58d134,1);put(0x58d0e4,2);floats(0x578d24,*c['hero'])
 r=c['record'];record=[*r['position'],*r.get('min',[0,0,0]),*r['max']];pointer=alloc(104);floats(pointer,*record)
 index=call(0x477a10,25,pointer,0);group=0x58d5a8+index*0xe0;rows=[]
 for step in range(c.get('steps',64)+1):
  particles=[];alive=bool(word(group+0x18))
  if alive:
   for i in range(word(group)):
    p=word(group+0x14)+i*0x60;b=word(p+0x54)
    particles.append({'position':values(p,3),'velocity':values(p+12,3),'acceleration':values(p+24,3),'age':word(p+0x48),'dead':bool(word(p+0x4c)),'growth':values(p+0x3c,1)[0],'size':values(b+0x1c,1)[0],'drawPosition':values(b+12,3),'rgba':word(b+0x34),'drawFlags':u.mem_read(b+0x3f,1)[0]})
  if step in [0,1,2,3,4,8,12,16,20,24,28,32,36,40,48,64]or effects or not alive:
   rows.append({'step':step,'alive':alive,'age':word(group+0x88),'randomState':word(0x5ccd24),'particles':particles,'effects':effects.copy(),'sounds':sounds.copy(),'activeSlots':[[i,hex(target(word(0x58d5a8+i*0xe0+0x10)))]for i in range(word(0x5ab27c)+1)if word(0x58d5a8+i*0xe0+0x18)]})
  effects.clear();sounds.clear()
  if not alive:break
  # Original slot traversal includes effects born in later slots this batch.
  i=0
  while i<=word(0x5ab27c):
   g=0x58d5a8+i*0xe0
   if word(g+0x18):call(word(g+0x10),g)
   i+=1
 return {'slot':index,'samples':rows}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[{'name':'entry-level-water','hero':[100,20,-300],'record':{'position':[100,20,-300],'max':[100,50,-300]}},
  {'name':'entry-below-water','hero':[-3090,-150,6500],'record':{'position':[-3090,-150,6500],'max':[-3090,-100,6500]},'seed':0x12345678},
  {'name':'entry-player-offset','hero':[250,30,310],'record':{'position':[10,20,30],'max':[10,60,30]},'seed':0xffffffff}]
 for c in cases:c['native']=run(binary,c)
 report={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':'Original484820/4844c0/484600 and complete child5/6/47a180 constructors and kernels, original slot traversal and RNG. Render allocation/audio boundary calls captured; no host process.','cases':cases}
 Path('evidence/native/water-entry-emulated.json').write_text(json.dumps(report,indent=2)+'\n');print('Captured',len(cases),'original water entry sequences')
