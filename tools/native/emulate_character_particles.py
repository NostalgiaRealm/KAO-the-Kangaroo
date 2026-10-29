#!/usr/bin/env python3
"""Original43cb50 attachment producer, activation, removal and restore gates."""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

def run(binary,commands):
 u,put,word,ret,call=machine(binary);events=[];rows=[];frame=0;vertices=[[12.25,30,-100],[22.5,40,-110],[38.75,50,-120]]
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def values(a,n):return list(struct.unpack('<'+'f'*n,u.mem_read(a,n*4)))
 def descriptor(p):return{'position':values(p,3),'min':values(p+12,3),'max':values(p+24,3),'parameters':[word(p+52+4*k)for k in range(4)],'color':word(p+68),'flags':word(p+72)}
 def hook(uc,a,size,data):
  sp=u.reg_read(UC_X86_REG_ESP)
  if a==0x43d090:u.mem_write(word(sp+4),bytes(48));ret()
  elif a==0x416440:
   events.append({'kind':'pose','motion':word(sp+20),'frame':word(sp+24),'indices':list(struct.unpack('<3H',u.mem_read(word(sp+12),6)))});
   floats(word(sp+8),*[n+frame for v in vertices for n in v]);ret()
  elif a==0x4764e0:events.append({'kind':'spawn','classId':word(sp+4),'descriptor':descriptor(word(sp+8))});ret(12)
  elif a==0x477190:events.append({'kind':'update','handle':word(sp+4),'descriptor':descriptor(sp+8)});ret()
  elif a==0x479300:events.append({'kind':'remove','handle':word(sp+4),'immediate':word(sp+8),'journal':word(sp+12)});ret()
  elif a==0x418140:ret();u.reg_write(UC_X86_REG_ESP,sp+12)
  elif a in [0x45ac80,0x42ebd0]:ret()
 u.hook_add(UC_HOOK_CODE,hook)
 put(0x53eb78,1);put(0x52b384,17);put(0x52b390,-1);put(0x528ce0,0);put(0x528cf4,0x30001000)
 for a,v in[(0x30001000,3),(0x30001004,5),(0x30001008,7)]:put(a,v)
 floats(0x52b394,4,5,6);floats(0x52b3a0,-1,-2,-3)
 for k,v in enumerate([99,0,1,2,0xff8040,0]):put(0x52b3ac+52+4*k,v)
 for step,command in enumerate(commands):
  events.clear();frame=step;floats(0x52b350,step+.75);put(0x52b358,3)
  if command=='on':call(0x43cac0,0)
  elif command=='off':call(0x43ca30,0)
  elif command=='reset':call(0x43d1a0)
  elif command=='restore':put(0x30002000,1);call(0x43d260,0x30002000)
  else:call(0x43cb50,1 if command=='quarter'else 0)
  rows.append({'command':command,'frame':frame,'events':events.copy(),'active':word(0x52b388),'pending':word(0x52b38c),'handle':word(0x52b390)})
 return{'vertices':vertices,'rows':rows}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 cases=[{'name':'spawn-follow-stop','commands':['on','quarter','batch','batch','off','batch']},{'name':'pending-cancel','commands':['on','off','batch','on','batch']},{'name':'native-checkpoint-restart','commands':['on','batch','restore','quarter','batch','reset','batch','on','batch']}]
 for c in cases:c['native']=run(binary,c['commands'])
 configs=[];placements=[]
 for p in sorted(Path('public/assets/text/charact').glob('*/enemy.def')):
  text=p.read_text(errors='replace')
  for line in text.splitlines():
   if line.lower().strip().startswith('particle class')and'class_none'not in line.lower():configs.append({'id':p.parent.name,'line':line.strip()})
 ids={c['id']for c in configs}
 for p in sorted(Path('public/assets/scenes').glob('*.json')):
  found=[{'id':a['id'],'name':a.get('enemyname'),'enabledWin':a.get('enabledWin')}for a in json.loads(p.read_text()).get('enemies',[])if a.get('id')in ids]
  if found:placements.append({'scene':p.stem,'actors':found})
 Path('evidence/native/character-particles-emulated.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':'Original43cac0/43ca30/43cb50/43d1a0 and43d260 restore logic.416440 vertex posing is a controlled boundary supplying three recorded vertices; dispatch/update/remove captured. Native model posing is separately validated by actor-anchor evidence. Archive transfer is captured without replacing current bytes to isolate source active/pending/handle reconstruction.','cases':cases,'configurations':configs,'placements':placements,'placementCount':sum(len(p['actors'])for p in placements)},indent=2)+'\n');print('Captured',len(cases),'character attachment traces,',sum(len(p['actors'])for p in placements),'placements')
