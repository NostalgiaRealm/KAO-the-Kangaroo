#!/usr/bin/env python3
"""Original water-height cache blocks and complete4689f0 producer."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
from emulate_particle_scheduler import machine

def context(binary,c):
 u,put,word,ret,call=machine(binary);events=[];queries=[]
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def values(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x444d60:
   pointer=word(sp+4);queries.append({'position':values(pointer,3),'above':values(sp+16,1)[0],'objectMask':word(sp+12)})
   floor=c.get('floor')
   if floor is None:ret(0)
   else:
    floats(pointer+4,floor);put(word(sp+8)+0x10,0x30080000);u.mem_write(0x30080018,struct.pack('<H',c.get('floorMaterial',6)*4));ret(1)
  elif a==0x4764e0:
   kind,pointer=word(sp+4),word(sp+8);event={'classId':kind}
   if kind!=27:event['position']=values(pointer,3)
   if kind==25:event['max']=values(pointer+24,3)
   if kind==6:event['parameters']=[word(pointer+0x34+i*4)for i in range(3)]
   if kind==5:event.update({'min':values(pointer+12,3),'max':values(pointer+24,3),'parameters':[word(pointer+0x34),word(pointer+0x38),word(pointer+0x40)],'flags':word(pointer+0x48)})
   events.append(event);ret(15)
  elif a==0x49e620:
   callback=word(sp+20)
   if callback:put(callback,1)
   events.append({'sound':'play','sample':{1:'engine/brodzeni',2:'engine/splash'}[word(sp+4)]});ret(77)
  elif a==0x49e950:put(0x578df8,0);events.append({'sound':'stop','id':word(sp+4)});ret()
 u.hook_add(UC_HOOK_CODE,hook);floats(0x578d24,*c['position']);put(0x557d3c,c['tick']);put(0x565914,c.get('material',7));floats(0x566a7c,c.get('waterHeight',50));put(0x565d58,c.get('lastProbeTick',0))
 return u,put,word,call,floats,values,events,queries

def floor_state(binary,c):
 u,put,word,call,floats,values,events,queries=context(binary,c);sp=0x100ff000;u.reg_write(UC_X86_REG_ESP,sp);u.reg_write(UC_X86_REG_ESI,c['material']);u.reg_write(UC_X86_REG_EDI,0);put(sp+0x18,c['previousMaterial'])
 u.emu_start(0x45f6b8,0x45f731,count=1000)
 u.reg_write(UC_X86_REG_ESP,sp);u.reg_write(UC_X86_REG_ESI,1);u.reg_write(UC_X86_REG_EDI,0);floats(sp+8,c['resolvedY']);put(0x566008,c.get('enabled',1));u.emu_start(0x46008d,0x4600bb,count=1000)
 return {'waterHeight':values(0x566a7c,1)[0],'lastProbeTick':word(0x565d58),'underwater':bool(word(0x565fb8)),'queries':queries}

def producer(binary,c):
 u,put,word,call,floats,values,events,queries=context(binary,c)
 u.reg_write(UC_X86_REG_FPCW,0x027f);call(0x401299);u.reg_write(UC_X86_REG_FPCW,0x007f)
 put(0x5ccd24,c.get('seed',1));put(0x4daad0,c.get('health',100));put(0x55ad34,int(c.get('seaHeight')is not None));put(0x5ef38c,1);floats(0x55b1a0,c.get('seaHeight')or 0)
 for a,key in [(0x565fb8,'underwater'),(0x578d94,'seaInside'),(0x578d90,'wadingInside'),(0x578df8,'loopActive')]:put(a,int(c.get(key,False)))
 put(0x5669ac,1);put(0x566b78,2);put(0x4dab00,77);call(0x4689f0)
 return {'events':events,'queries':queries,'seaInside':bool(word(0x578d94)),'wadingInside':bool(word(0x578d90)),'loopActive':bool(word(0x578df8)),'randomState':word(0x5ccd24)}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();floors=[];producers=[]
 for material in [0,7]:
  for previous in [0,7]:
   for tick in [31,32]:
    for floor in [None,40]:
     for resolved in [39,40,50]:floors.append({'position':[100,20,-300],'material':material,'previousMaterial':previous,'tick':tick,'floor':floor,'resolvedY':resolved})
 floors.extend([{'position':[100,20,-300],'material':7,'previousMaterial':0,'tick':100,'floor':40,'floorMaterial':5,'resolvedY':45},{'position':[100,20,-300],'material':7,'previousMaterial':0,'tick':100,'floor':40,'resolvedY':30,'enabled':0}])
 for tick in [0,1,20,40,200]:
  for underwater in [False,True]:
   for sea in [None,0]:
    for inside in [False,True]:producers.append({'position':[100,-20,-300],'waterHeight':50,'tick':tick,'underwater':underwater,'seaHeight':sea,'seaInside':inside,'wadingInside':inside,'loopActive':inside,'floor':50})
 producers.extend([{'position':[100,20,-300],'tick':20,'underwater':True,'floor':None},{'position':[100,20,-300],'tick':20,'underwater':True,'floor':20},{'position':[100,-20,-300],'tick':0,'underwater':True,'seaHeight':0,'health':0,'loopActive':True}])
 for c in floors:c['native']=floor_state(binary,c)
 for c in producers:c['native']=producer(binary,c)
 report={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','trigInitializationFpcw':'027f','method':'Original45f6b8..45f731 water-height cache and46008d..4600bb wading test, caller stack/register inputs supplied; complete4689f0 and4a09f0. Floor, sound and4764e0 dispatch boundaries captured; uninitialized descriptor fields excluded unless consumed by the requested effect.','floorCases':floors,'producerCases':producers}
 Path('evidence/native/player-water-emulated.json').write_text(json.dumps(report,indent=2)+'\n');print('Captured',len(floors),'water floor and',len(producers),'producer cases')
