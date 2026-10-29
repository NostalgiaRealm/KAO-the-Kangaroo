#!/usr/bin/env python3
"""Execute original portal selector, graph override and movement/scale slices.

No renderer, collision or animation body is replaced by a guessed equivalent.
464b90 runs whole with controlled frame/config globals. The position and scale
slices run unchanged, bounded immediately before unrelated downstream calls.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP
from emulate_particle_scheduler import machine

def make(binary):
 u,put,word,ret,call=machine(binary)
 def floats(a,*v):u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 def read(a,n=1):
  values=list(struct.unpack('<'+'f'*n,u.mem_read(a,4*n)));return values[0]if n==1 else values
 return u,put,word,call,floats,read

def selection(binary,case):
 u,put,word,call,floats,read=make(binary)
 floats(0x578d24,*case['position']);put(0x5660c0,case.get('state',0));put(0x566a2c,88);put(0x565a7c,7)
 floats(0x565eec,1,2,3);floats(0x5669b0,4,5,6)
 put(0x5a95a8,len(case['records']))
 for i,r in enumerate(case['records']):
  a=0x57fe80+i*140;put(a,r['classId']);floats(a-100,*r['min'])
  # Source selector does not read these fields; initialize them only to
  # distinguish excluded/inactive records in the JS comparison contract.
 call(0x46d750,case.get('frames',31))
 return {'state':word(0x5660c0),'elapsed':word(0x565a7c),'duration':word(0x566a2c),'origin':read(0x565eec,3),'target':read(0x5669b0,3)}

def animation(binary,case):
 u,put,word,call,floats,read=make(binary)
 for a in [0x565c64,0x5669d0,0x565aac,0x566a04,0x578dfc,0x566014,0x565a68,0x565ab0,0x565a98,0x566a20]:put(a,0)
 put(0x56592c,-1);put(0x565ffc,19);put(0x566244,18);put(0x565fe0,17)
 put(0x5660a4,2);put(0x5660ac,3);put(0x578d08,3);put(0x578d0c,4)
 put(0x566b70,case['initialBlend']);put(0x578d18,case['initialProgress'])
 put(0x5660c0,case['state']);put(0x566a14,case['leaveBlend']);put(0x5658fc,5);put(0x565924,1)
 for i in range(20):put(0x565d5c+i*4,20)
 floats(0x565950,.625);floats(0x565d48,1.5);floats(0x566b48,2.5);floats(0x565fdc,3.5);floats(0x565c78,4.5)
 call(0x464b90,0)
 return {'state':word(0x5660c0),'source':word(0x5660a4),'target':word(0x5660ac),'sourceFrame':word(0x578d08),'targetFrame':word(0x578d0c),
  'blendFrames':word(0x566b70),'blendProgress':word(0x578d18),'rootScale':read(0x565950),
  'multipliers':[read(a)for a in [0x565fdc,0x566b48,0x565c78,0x565d48]],'edgeCatchAllowed':bool(word(0x565924))}

def movement(binary,case):
 u,put,word,call,floats,read=make(binary)
 put(0x5660c0,case['state']);put(0x566a2c,case['duration']);put(0x565a7c,case['elapsed'])
 floats(0x565eec,*case['origin']);floats(0x5669b0,*case['target']);floats(0x578d24,*case['position'])
 u.reg_write(UC_X86_REG_ESP,0x100ff000)
 u.emu_start(0x46b569,0x46b5e3,count=1000)
 if u.reg_read(UC_X86_REG_EIP)!=0x46b5e3:raise RuntimeError('movement boundary not reached')
 result={'elapsed':word(0x565a7c),'position':read(0x578d24,3)}
 u.emu_start(0x46c3dc,0x46c40f,count=1000)
 if u.reg_read(UC_X86_REG_EIP)!=0x46c40f:raise RuntimeError('scale boundary not reached')
 result['scale']=read(0x566010);return result

def main():
 ap=argparse.ArgumentParser();ap.add_argument('exe',type=Path);a=ap.parse_args();binary=a.exe.read_bytes()
 p=[123.25,-80.5,909.75]
 records=[{'classId':13,'min':[173.25,-70.5,909.75],'active':False,'skill':0}, {'classId':38,'min':[123.25,-80.5,1009.75]}, {'classId':12,'min':p}]
 cases=[{'name':'no-records','position':p,'records':[]},{'name':'inactive-nearest-is-still-selected','position':p,'records':records},
  {'name':'tie-first','position':[0,0,0],'records':[{'classId':13,'min':[100,0,0]},{'classId':38,'min':[-100,0,0]}]},
  {'name':'tie-reversed','position':[0,0,0],'records':[{'classId':38,'min':[-100,0,0]},{'classId':13,'min':[100,0,0]}]},
  {'name':'vertical-distance','position':[0,0,0],'records':[{'classId':13,'min':[0,301,0]},{'classId':38,'min':[200,100,100]}]}]
 for d in [299.9999694824219,300,300.0000305175781]:
  for axis in range(3):
   pos=[0,0,0];pos[axis]=d;cases.append({'name':f'boundary-{axis}-{d}','position':[0,0,0],'records':[{'classId':13,'min':pos}]})
 for state in [1,2]:cases.append({'name':f'already-started-{state}','state':state,'position':p,'records':records})
 for c in cases:c['native']=selection(binary,c)
 animations=[{'state':s,'leaveBlend':b,'initialBlend':ib,'initialProgress':ip}for s in [0,1,2]for b in [0,3]for ib,ip in [(0,2),(5,2),(5,4)]]
 for c in animations:c['native']=animation(binary,c)
 moves=[{'state':s,'duration':d,'elapsed':e,'origin':[123.25,-80.5,909.75],'target':[333.3333435058594,4.125,777.7000122070312],'position':[1,2,3]}
  for s in [0,1,2]for d in [4,124]for e in (range(d+2) if s==2 and d==124 else sorted(set([0,1,d//2,d-1,d,d+1])))]
 for c in moves:c['native']=movement(binary,c)
 out={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'0x007f','scope':'Whole46d750 selector and464b90 graph with controlled globals; unmodified46b569..46b5e3 position and46c3dc..46c40f scale slices. Does not execute collision, render geometry, scene reload or an end-to-end departure.', 'selection':cases,'animation':animations,'movement':moves}
 Path('evidence/native/player-leave-emulated.json').write_text(json.dumps(out,indent=2)+'\n');print({k:len(out[k])for k in ['selection','animation','movement']})
if __name__=='__main__':main()
