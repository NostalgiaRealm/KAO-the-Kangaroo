#!/usr/bin/env python3
"""Original vehicle consumers of already-filtered input and566c74.

Full467ce0,4681e0 (including42c3f0/42bf60), and468e00 execute with
shipped snowboard animation tables. Keyboard admission is separately covered
by player-jump-input-emulated.json. No floor, native window or level replay.
"""
import argparse,hashlib,json,re,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_FPCW
from emulate_particle_scheduler import machine

ROOT=Path(__file__).resolve().parents[2]
GLOBALS={'FORW':0x566bb4,'BACK':0x565c70,'TRNL':0x566b54,'TRNR':0x566b4c,
         'STRL':0x566a3c,'STRR':0x566a74,'JUMP':0x565a80,'FIRE1':0x566bc0,'FIRE2':0x566bc8}
STATES=['wait','enter','leave','normal.gnd','normal.fly','speedup','slowdown']

def fixture(binary):
 u,put,word,ret,call=machine(binary);obj,vehicle=0x30001000,0x30002000
 floats=lambda a,*v:u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 number=lambda a:struct.unpack('<f',u.mem_read(a,4))[0]
 definition={}
 for line in (ROOT/'decoded/objects/decha/control.def').read_text().splitlines():
  line=re.split(r'//|;',line)[0];m=re.match(r'\s*([^=]+)=\s*(.*?)\s*$',line)
  if m:definition[m[1].strip().lower()]=m[2]
 models={k:json.loads((ROOT/f'public/assets/models/{path}/output.bin.json').read_text())
         for k,path in [('denis','charact/denis.win'),('object','objects/decha')]}
 tables={}
 for kind,model in models.items():
  ids={m['name'].lower():i for i,m in enumerate(model['motions'])};table=[]
  for i in range(15):
   name=f'{1 if i<7 else 2}.{kind}.{STATES[i%7]}' if i<14 else f'{kind}.fire'
   parts=definition.get(name,'').split(',');motion=parts[0].strip().lower()
   index=ids.get(motion,-1)
   table.append({'name':motion or None,'motion':index,'count':model['motions'][index]['frameCount'] if index>=0 else 1,
    'interpolation':int(parts[1]) if len(parts)>1 else 0,'once':bool(int(definition.get(name+'.once','0'))) if i<14 else True,
    'fire':i<14 and STATES[i%7] in definition['fire.anims'].replace(' ','').split(',')})
  tables[kind]=table
 calls=[]
 def hook(uc,address,size,data):
  if address==0x42c3f0:
   sp=uc.reg_read(UC_X86_REG_ESP)
   calls.append(dict(zip(['strafeRight','strafeLeft','forward','backward','grounded','water','fire'],[bool(word(sp+n)) for n in range(8,36,4)])))
 u.hook_add(UC_HOOK_CODE,hook)
 u.reg_write(UC_X86_REG_FPCW,0x27f);call(0x4a56a0);u.reg_write(UC_X86_REG_FPCW,0x7f)
 def run(c):
  u.mem_write(obj,b'\0'*0x800);u.mem_write(vehicle,b'\0'*0x800);put(obj+0x19c,vehicle);put(vehicle,obj)
  for kind,base in [('object',vehicle+0x18),('denis',vehicle+0x180)]:
   for i,row in enumerate(tables[kind]):put(base+i*24,row['motion'],row['interpolation'],row['count'],int(row['once']),0,int(row['fire']))
  for i,m in enumerate(models['denis']['motions']):put(0x565d5c+i*4,m['frameCount'])
  # Both actors begin in the unlocked ground slot. Only the controlled
  # native input globals differ; no raw-device substitute is called here.
  for a,v in [(0x578de0,obj),(0x5661c0,2),(0x4daad0,100),(0x5669ec,int(c.get('initial',False))),
   (0x566a1c,3),(0x566b70,0),(0x578d18,0),(0x578ddc,0),(0x578d08,0),(0x578d0c,1),
   (0x5660a4,tables['denis'][3]['motion']),(0x5660ac,tables['denis'][3]['motion']),
   (0x565aa8,0),(0x5669cc,0),(0x635758,0),(0x566c74,c['airFrames']),
   (0x566c7c,int(c.get('floorFound',True))),(0x566234,int(c.get('previousFloorFound',True))),
   (0x565914,3),(0x557d3c,100)]:put(a,v)
  put(vehicle+0x2ec,3,0,3,1,0,0,0);put(vehicle+0x3dc,3)
  for key,address in GLOBALS.items():put(address,int(key in c.get('flags',[])))
  for address,value in [(0x566bc4,c.get('slopeRise',7.25)),(0x566b64,c.get('floorHeight',120)),(0x578d00,c.get('previousFloor',100)),
   (0x4daae8,1.5),(0x4daaec,3.5),(0x4daaf0,1),(0x4daaf4,1),(0x4daaf8,1),(0x4daafc,.025),
   (vehicle+0x30c,5),(vehicle+0x33c,1.25),(vehicle+0x340,0),(vehicle+0x344,.5),(vehicle+0x348,0)]:floats(address,value)
  put(vehicle+0x31c,int(30*65536/360));put(vehicle+0x314,int(20*65536/360))
  put(0x578d1c,0,0);floats(0x578dc4,0,0,-1);floats(0x578dd0,0,0);floats(0x578d24,0,0,0)
  call(0x468e00);movementY=number(0x578d28)
  calls.clear();call(0x4681e0)
  return {'movementY':movementY,'slopeRise':number(0x566bc4),'heroState':word(0x566a1c),
   'heroSourceFrame':word(0x578d08),'heroTargetFrame':word(0x578d0c),
   'objectState':word(vehicle+0x3dc),'objectSourceFrame':word(vehicle+0x2f0),'objectTargetFrame':word(vehicle+0x2f8),
   'objectInputs':calls.copy()}
 return run,tables

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();run,tables=fixture(binary)
 cases=[]
 for air in [0,1,3,4,8]:
  for flags in [[],['FORW'],['BACK'],['TRNL','STRR'],['JUMP'],['FIRE1'],['FIRE2']]:
   cases.append({'name':f'air{air}-'+('-'.join(flags) or 'none'),'airFrames':air,'flags':flags})
 for initial,found,previous,delta in [(True,True,True,20),(False,False,True,20),(False,True,False,20),(False,True,True,-20)]:
  for air in [0,1,4]:cases.append({'name':f'floor-{initial}-{found}-{previous}-{delta}-air{air}','airFrames':air,'initial':initial,'floorFound':found,'previousFloorFound':previous,'floorHeight':100+delta})
 for c in cases:c['native']=run(c)
 report={'binarySha256':hashlib.sha256(binary).hexdigest(),'fpuControlWord':'0x007f','trigInitializationControlWord':'0x027f',
  'scope':__doc__,'tables':tables,'cases':cases}
 path=ROOT/'evidence/native/vehicle-input-boundary-emulated.json';path.write_text(json.dumps(report,indent=2)+'\n');print(f'Captured {len(cases)} complete original vehicle control/animation/displacement boundary cases')
if __name__=='__main__':main()
