#!/usr/bin/env python3
"""Original45d6f0 jump admission, timeout, ground flags and45f4b0 producers.

Key queries and floor/sea geometry are controlled leaves. Sampler, floor math,
named-mask construction and complete460600 reset execute original instructions.
No Wine, original-file writes or complete level/controller claim.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine

FIELDS={'stationaryCount':0x565ff0,'stationaryCooldown':0x566c34,'stationaryReady':0x565954,
 'walkableGrace':0x578e00,'stationaryJump':0x578e04,'previousGrounded':0x578e08,
 'jumpPrevious':0x566c30,'jumpStart':0x566004,'airFrames':0x566c74,'groundFrames':0x566b6c,
 'groundLow':0x565d50,'groundHigh':0x565c6c,'noGround':0x565a88,'gravityTicks':0x566c5c,'forcedGround':0x578da0}
FLAGS={'JUMP':0x800,'GNDLO':0x1000,'GNDHI':0x2000,'GNDXX':0x4000,'NOGND':0x8000,'ONGND':0x20000000}

def run(binary,case):
 u,put,word,ret,call=machine(binary);current={};triangle=0x30001000
 floats=lambda a,*v:u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 for a,v in [(0x55b07c,1),(0x578d44,1),(0x557d44,1),(0x566c70,0),(0x565d5c,40),(0x578d04,100),(0x569c84,20),(0x4daad4,100),(0x4daad0,100),(0x5ccd24,12345),(0x5660b0,-1),(0x569c80,160),(0x56619c,1000),(0x565aa0,1000),(0x578cfc,15),(0x565c7c,20),(0x565ad0,4)]:put(a,v)
 floats(0x566a30,.2);floats(0x569c90,10)
 for key,value in case.get('initial',{}).items():put(FIELDS[key],value)
 def hook(uc,a,size,data):
  if a==0x4a5600:ret(int(word(uc.reg_read(UC_X86_REG_ESP)+4)==12 and current.get('held',False)))
  elif a==0x444d60:
   if not current.get('found',True):ret();return
   sp=uc.reg_read(UC_X86_REG_ESP);p,n=word(sp+4),word(sp+8);h=current.get('floorHeight',0)
   floats(p+4,h);floats(n,0,current.get('normalY',1),0,-h);put(n+16,triangle,0,0);ret(1)
  elif a in[0x4a09f0,0x42ebd0,0x45b090]:ret()
 u.hook_add(UC_HOOK_CODE,hook);rows=[]
 for index,step in enumerate(case['steps']):
  current=step;put(0x557d3c,step.get('tick',case.get('tick',100)+index*4))
  if step.get('reset'):call(0x460600);mask=None
  else:
   if step.get('floor'):
    put(0x566230,int(step.get('descending',True)));floats(0x565ac4,step.get('velocity',0));floats(0x578d24,0,step.get('height',0),0)
    u.mem_write(0x578c98,bytes([int(step.get('noGravity',False))]));put(0x5660ac,0);put(0x5661d0,1)
    u.mem_write(triangle+0x18,struct.pack('<H',step.get('surfaceFlags',0)));call(0x45f4b0)
   else:
    put(0x566198,int(step.get('grounded',False)));floats(0x56608c,step.get('normalY',1));put(0x566098,triangle)
    u.mem_write(triangle+0x18,struct.pack('<H',step.get('surfaceFlags',0)))
   put(0x5658e0,int(step.get('stationary',False)));mask=call(0x45d6f0) if step.get('sample',True) else None
  rows.append({**step,'native':{'state':{key:word(address)for key,address in FIELDS.items()},'grounded':bool(word(0x566198)),
   'flags':None if mask is None else[name for name,bit in FLAGS.items()if mask&bit],
   'positionY':struct.unpack('<f',u.mem_read(0x578d28,4))[0]}})
 return rows

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();cases=[]
 for ground in [False,True]:
  for normal in [0,.8,.800001,1]:
   for air in [0,7,8,9,10]:
    for grace in [0,1]:
     cases.append({'name':f'ground{ground}-normal{normal}-air{air}-grace{grace}','initial':{'airFrames':air,'walkableGrace':grace,'previousGrounded':int(ground)},'steps':[{'grounded':ground,'normalY':normal,'held':True}]})
 for delay in [0,1,6,7,8,9,12]:
  cases.append({'name':f'walk-off-jump-delay{delay}','steps':[{'grounded':True},*[{'held':i>=delay}for i in range(15)]]})
 cases += [
  {'name':'timeout-hold-release-land','initial':{'jumpPrevious':1,'jumpStart':100,'airFrames':20},'steps':[{'tick':tick,'held':held,'grounded':ground}for tick,held,ground in[(259,True,False),(260,True,False),(264,True,False),(268,False,False),(272,True,False),(276,True,True),(280,True,False)]]},
  {'name':'steep-stationary-admission-and-decay','steps':[{'held':True,'normalY':.5,'stationary':i<13}for i in range(26)]},
  {'name':'marked-steep-ground','steps':[{'held':True,'grounded':True,'normalY':.5,'surfaceFlags':0x8000}]},
  {'name':'full-reset-retention','initial':{key:31 for key in FIELDS},'steps':[{'reset':True}]},
 ]
 for low in[0,1]:
  for high in[0,1]:
   for away in[0,1]:cases.append({'name':f'latched-ground-{low}{high}{away}','initial':{'groundLow':low,'groundHigh':high,'noGround':away},'steps':[{},{}]})
 floors=[]
 for height in [0,1,1.000001,5,10,10.000001,20]:
  for velocity in[0,-5,-30]:
   for count in[3,4,19,20]:floors.append({'name':f'floor-y{height}-v{velocity}-n{count}','initial':{'gravityTicks':count,'jumpPrevious':1,'jumpStart':100},'steps':[{'floor':True,'height':height,'velocity':velocity,'sample':False}]})
 floors += [{'name':name,'initial':{'gravityTicks':12,'groundLow':1,'groundHigh':1,'noGround':1,'jumpPrevious':1,'jumpStart':100,'forcedGround':force},'steps':[{'floor':True,'height':20,'velocity':-1,'sample':False,**options}]}for name,force,options in[
  ('forced-ground',1,{}),('no-floor',0,{'found':False}),('no-gravity',1,{'noGravity':True}),('ascending-root',0,{'descending':False})]]
 for c in cases+floors:c['native']=run(binary,c)
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'007f','scope':__doc__,'addresses':{key:f'{v:08x}'for key,v in FIELDS.items()},'cases':cases,'floors':floors}
 Path('evidence/native/player-jump-input-emulated.json').write_text(json.dumps(result,indent=2)+'\n')
 print('Captured',sum(len(c['native'])for c in cases),'sampler/reset steps and',sum(len(c['native'])for c in floors),'floor steps')
