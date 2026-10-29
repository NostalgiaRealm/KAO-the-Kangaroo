#!/usr/bin/env python3
"""Original rule-stop dispatch, sea switches/archive/query and attack range.

All functions and their internal callees run unchanged. Synthetic rules,
object bounds and native sine samples provide the controlled inputs.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from emulate_particle_scheduler import machine

def continued(binary,case):
 u,put,word,ret,call=machine(binary);base=0x30002000;cursor=base+256
 def command(method,index=0,value=0,delay=0):
  return struct.pack('<BBH6I',0,method,index,value,0,*([delay]*4))
 def rule(actions,condition=None,otherwise=False):
  nonlocal cursor
  record=cursor;cursor+=28;act=cursor;u.mem_write(act,b''.join(actions));cursor+=28*len(actions)
  cond=cursor
  if condition is not None:u.mem_write(cond,command(24,3));cursor+=28
  put(record,int(condition is not None),cond,0 if otherwise else len(actions),act,len(actions) if otherwise else 0,act,case['mask'])
  return record
 actions=[command(27,0,1),command(40,delay=case['delay']),command(27,1,1)]
 first=rule(actions,condition=case['gate'] if case['otherwise'] else None,otherwise=case['otherwise'])
 second=rule([command(27,2,1)])
 put(base,first,second);put(0x4d2d48,case['difficulty']);put(0x5435cc,case['gate']);put(0x54c06c,1);put(0x557d3c,0)
 call(0x4429a0,base,2)
 def state():return {'values':[word(0x5435b4+i*8) for i in range(3)],'continue':word(0x54c06c),'queue':word(0x5495c4)}
 initial=state();put(0x557d3c,4);call(0x443150);queued=state()
 # The next execute resets the stop flag, even when it was set by a due command.
 for i in range(3):put(0x5435b4+i*8,0)
 call(0x4429a0,base+4,1)
 return {'initial':initial,'queued':queued,'next':state()}

def sea(binary,case):
 u,put,word,ret,call=machine(binary);out,point,archive,data=0x30002000,0x30002100,0x30002200,0x30003000
 u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 put(0x55ad34,int(case['enabled']));put(0x5ef38c,int(case['initial']));put(0x557d3c,case['tick'])
 u.mem_write(0x55b1a0,struct.pack('<f',case['height']));u.mem_write(point,struct.pack('<3f',0,case['y'],0))
 result=call(0x43f010 if case['action']=='enable' else 0x43f030,0,0,0)
 hit=call(0x4a09f0,out,point);active=word(0x5ef38c)
 # Original archive method persists the script switch, not configuration.
 put(archive,2,0x1000,data,0,0);call(0x4a0a80,archive);size=word(archive+16)
 put(0x5ef38c,1-active);put(archive,1,0x1000,data,0,0);call(0x4a0a80,archive)
 return {'result':result,'active':active,'hit':bool(hit),'height':struct.unpack('<f',u.mem_read(out,4))[0] if hit else None,'archiveBytes':size,'restored':word(0x5ef38c)}

def attack(binary,case):
 u,put,word,ret,call=machine(binary);objects=0x30002000
 u.mem_write(0x628c7c,Path('evidence/reference/native-sine-table.bin').read_bytes())
 result=call(0x43eee0,0,case['range'],0)
 u.mem_write(0x578d24,struct.pack('<3f',*case['position']));u.mem_write(0x578d1e,struct.pack('<H',case['yaw']))
 for i,b in enumerate(case['bounds']):u.mem_write(objects+i*512+4,struct.pack('<6f',*b['min'],*b['max']))
 call(0x465970,objects,len(case['bounds']))
 return {'result':result,'range':struct.unpack('<f',u.mem_read(0x578d8c,4))[0],'hits':[bool(word(objects+i*512+0x84)) for i in range(len(case['bounds']))]}

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 continues=[{'difficulty':difficulty,'mask':mask,'delay':delay,'otherwise':otherwise,'gate':gate}
  for difficulty,mask in [(1,15),(2,15),(4,15),(8,15),(2,1)] for delay in [0,1] for otherwise,gate in [(False,0),(True,0),(True,1)]]
 for c in continues:c['native']=continued(binary,c)
 seas=[{'enabled':enabled,'initial':initial,'action':action,'height':50,'y':y,'tick':tick}
  for enabled in [False,True] for initial in [False,True] for action in ['enable','disable'] for y,tick in [(49,0),(50,81),(51,163),(-100,999)]]
 for c in seas:c['native']=sea(binary,c)
 attacks=[]
 for reach in [0,64,-10,16777217]:
  for yaw in [0,12000,32768,65535]:
   c={'range':reach,'yaw':yaw,'position':[120.25,-8.5,-340.75],'bounds':[]}
   for x,y,z in [(120,50,-360),(190,50,-360),(120,150,-360),(120,50,-430),(195,50,-340),(120,150,0),(-1e8,-1e8,-1e8)]:
    c['bounds'].append({'min':[x,y,z],'max':[x+5,y+5,z+5]})
   c['native']=attack(binary,c);attacks.append(c)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','method':__doc__.strip(),'continues':continues,'seas':seas,'attacks':attacks}
 Path('evidence/native/event-controls-emulated.json').write_text(json.dumps(result,indent=2)+'\n')
 print('Captured',len(continues),'continue dispatches,',len(seas),'sea switch/query/archive cases and',len(attacks),'attack-range cases')
