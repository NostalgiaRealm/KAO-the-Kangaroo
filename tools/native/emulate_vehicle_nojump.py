#!/usr/bin/env python3
"""Original456be0 loader and full4681e0/467ce0/42c3f0/42bf60 zone admission.
Only file reads/allocation are supplied for the loader. Vehicle control uses
shipped animation tables, actual inclusive4a61d0, and already-filtered inputs.
No native window, floor, device, or complete course is emulated.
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

def fixture(binary,model_id="decha"):
 u,put,word,ret,call=machine(binary);obj,vehicle=0x30001000,0x30002000
 floats=lambda a,*v:u.mem_write(a,struct.pack('<'+'f'*len(v),*v))
 number=lambda a:struct.unpack('<f',u.mem_read(a,4))[0]
 definition={}
 for line in (ROOT/f'decoded/objects/{model_id}/control.def').read_text().splitlines():
  line=re.split(r'//|;',line)[0];m=re.match(r'\s*([^=]+)=\s*(.*?)\s*$',line)
  if m:definition[m[1].strip().lower()]=m[2]
 models={k:json.loads((ROOT/f'public/assets/models/{path}/output.bin.json').read_text())
         for k,path in [('denis','charact/denis.win'),('object',f'objects/{model_id}')]}
 tables={}
 for kind,model in models.items():
  ids={m['name'].lower():i for i,m in enumerate(model['motions'])};table=[]
  for i in range(15):
   name=f'{1 if i<7 else 2}.{kind}.{STATES[i%7]}' if i<14 else f'{kind}.fire'
   parts=definition.get(name,'').split(',');motion=parts[0].strip().lower()
   index=ids.get(motion,-1)
   table.append({'name':motion or None,'motion':index,'count':model['motions'][index]['frameCount'] if index>=0 else 1,
    'interpolation':int(parts[1]) if len(parts)>1 else 0,'once':bool(int(definition.get(name+'.once','0'))) if i<14 else True,
    'fire':i<14 and STATES[i%7] in definition.get('fire.anims','').replace(' ','').split(',')})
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
  # The default is the unlocked ground slot. Explicit cases vary each old
  # slot independently; no raw-device substitute is called here.
  for a,v in [(0x578de0,obj),(0x5661c0,c.get('mode',2)),(0x4daad0,100),(0x5669ec,int(c.get('initial',False))),
   (0x566a1c,c.get('heroSlot',3)),(0x566b70,0),(0x578d18,0),(0x578ddc,0),(0x578d08,0),(0x578d0c,1),
   (0x5660a4,tables['denis'][c.get('heroSlot',3)]['motion']),(0x5660ac,tables['denis'][c.get('heroSlot',3)]['motion']),
   (0x565aa8,0),(0x5669cc,0),(0x635758,0),(0x566c74,c['airFrames']),
   (0x566c7c,int(c.get('floorFound',True))),(0x566234,int(c.get('previousFloorFound',True))),
   (0x565914,3),(0x557d3c,100)]:put(a,v)
  slot=c.get('objectSlot',3);put(vehicle+0x2ec,slot,0,slot,1,0,0,0);put(vehicle+0x3dc,slot)
  zonebase=0x30004000;put(0x635758,len(c['zones']));put(0x63575c,zonebase)
  for i,z in enumerate(c['zones']):
   address=zonebase+i*0x4c;u.mem_write(address,b'\0'*0x4c);floats(address+0x20,*z['min']);floats(address+0x2c,*z['max']);put(address+0x40,z.get('type',0x20));u.mem_write(address+0x48,bytes([int(z.get('enabled',True))]))
  for key,address in GLOBALS.items():put(address,int(key in c.get('flags',[])))
  for address,value in [(0x566bc4,c.get('slopeRise',7.25)),(0x566b64,c.get('floorHeight',120)),(0x578d00,c.get('previousFloor',100)),
   (0x4daae8,1.5),(0x4daaec,3.5),(0x4daaf0,1),(0x4daaf4,1),(0x4daaf8,1),(0x4daafc,.025),
   (vehicle+0x30c,5),(vehicle+0x33c,1.25),(vehicle+0x340,0),(vehicle+0x344,.5),(vehicle+0x348,0)]:floats(address,value)
  put(vehicle+0x31c,int(30*65536/360));put(vehicle+0x314,int(20*65536/360))
  put(0x578d1c,0,0);floats(0x578dc4,0,0,-1);floats(0x578dd0,0,0);floats(0x578d24,*c['position'])
  # Modes1/3 keep a valid sliding motion so the native entry branch is inert.
  put(0x5661d0,tables['denis'][c.get('heroSlot',3)]['motion']);floats(0x566088,0,1,0)
  movementY=number(0x578d28)
  calls.clear();call(0x4681e0)
  return {'movementY':movementY,'slopeRise':number(0x566bc4),'heroState':word(0x566a1c),
   'heroSourceFrame':word(0x578d08),'heroTargetFrame':word(0x578d0c),
   'objectState':word(vehicle+0x3dc),'objectSourceFrame':word(vehicle+0x2f0),'objectTargetFrame':word(vehicle+0x2f8),
   'objectInputs':calls.copy()}
 return run,tables

def loader(binary,records):
 u,put,word,ret,call=machine(binary);destination=0x30010000
 blob=bytearray(u.mem_read(0x4d5cdc,4))+struct.pack('<I',len(records))
 for r in records:
  blob+=r['name'].encode('ascii').ljust(32,b'\0')+struct.pack('<6fII',-10,-20,-30,10,20,30,17,r['rawType'])
 cursor=0;reads=[];allocations=[]
 def hook(uc,address,size,data):
  nonlocal cursor
  sp=uc.reg_read(UC_X86_REG_ESP)
  if address==0x49a830:
   dest,count=word(sp+4),word(sp+8);u.mem_write(dest,bytes(blob[cursor:cursor+count]));cursor+=count;reads.append(count);ret(count)
  elif address==0x49a540:
   count=word(sp+4);allocations.append(count);u.mem_write(destination,b'\0'*count);ret(destination)
  elif address==0x42ec60:raise RuntimeError('Original loader rejected fixture')
 u.hook_add(UC_HOOK_CODE,hook);call(0x456be0,1,0)
 assert cursor==len(blob)
 return {'count':word(0x635758),'allocationBytes':allocations,'readSizes':reads,'records':[
  {**r,'nativeType':word(destination+i*0x4c+0x40),'nativeEnabled':u.mem_read(destination+i*0x4c+0x48,1)[0],
   'nativeMin':list(struct.unpack('<3f',u.mem_read(destination+i*0x4c+0x20,12))),
   'nativeMax':list(struct.unpack('<3f',u.mem_read(destination+i*0x4c+0x2c,12)))} for i,r in enumerate(records)]}

def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes()
 names=['ordinary','zone_nojump','ZoNe_NoJuMp_suffix','zone_nojum','xzone_nojump','zone_kill','ZONE_KILL2_end','zone_nochkpnt0','zone_hole0','zone_hol']
 records=[{'name':name,'rawType':raw} for name in names for raw in [0,0x3e0,0x800003ff]]
 loaded=loader(binary,records)
 zone={'min':[-10,-20,-30],'max':[10,20,30],'type':32,'enabled':True}
 cases=[]
 def add(name,**kw):cases.append({'name':name,'airFrames':0,'flags':['JUMP'],'position':[0,0,0],'zones':[zone.copy()],**kw})
 add('interior');add('disabled-zone',zones=[{**zone,'enabled':False}]);add('no-type-bit',zones=[{**zone,'type':0}]);add('empty',zones=[])
 for axis in range(3):
  for sign in [-1,1]:
   bound=zone['min' if sign<0 else 'max'][axis]
   pos=[0,0,0];pos[axis]=bound;add(f'axis{axis}-{sign}-boundary',position=pos)
   bits=struct.unpack('<I',struct.pack('<f',bound))[0];outside=struct.unpack('<f',struct.pack('<I',bits+1))[0]
   pos=[0,0,0];pos[axis]=outside;add(f'axis{axis}-{sign}-outside-f32',position=pos)
 for flags in [[],['FORW'],['FIRE1'],['FIRE2'],['FIRE3'],['JUMP','FIRE1','FIRE2']]:
  for blocked in [False,True]:add(f'actions-{flags}-{blocked}',flags=flags,zones=[zone] if blocked else [])
 for obj,hero in [(3,4),(4,3),(5,6),(6,5),(4,14)]:
  for blocked in [False,True]:add(f'states-{obj}-{hero}-{blocked}',objectSlot=obj,heroSlot=hero,zones=[zone] if blocked else [])
 for mode in [1,3]:
  for blocked in [False,True]:add(f'sliding-{mode}-{blocked}',mode=mode,zones=[zone] if blocked else [])
 other={**zone,'min':[50,50,50],'max':[60,60,60]}
 add('later-zone-matches',zones=[other,zone]);add('earlier-zone-matches',zones=[zone,other]);add('all-outside',zones=[other,{**other,'type':0}])
 profiles=['decha','decha_ex','skuter','slizgacz','lotnia','aligator'];tables={};results=[]
 for model in profiles:
  run,table=fixture(binary,model);tables[model]=table
  selected=cases if model=='decha' else [dict(c,name=model+'/'+c['name']) for c in cases if c['name'] in ['interior','empty','disabled-zone']]
  for c in selected:
   c={**c,'model':model};c['native']=run(c);results.append(c)
 inventory=[]
 for source in sorted((ROOT/'public/assets/scenes').glob('*.json')):
  data=json.loads(source.read_text());rows=[z for z in data['zones'] if z['name'].lower().startswith(('zone_nojump','zone_kill','zone_nochkpnt','zone_hole'))]
  if rows:inventory.append({'scene':source.stem,'sourceSha256':hashlib.sha256(source.read_bytes()).hexdigest(),'zones':rows})
 report={'binarySha256':hashlib.sha256(binary).hexdigest(),'scope':__doc__,'fpuControlWord':'0x007f','trigInitializationControlWord':'0x027f','loader':loaded,'tables':tables,'cases':results,'inventory':inventory}
 out=ROOT/'evidence/native/vehicle-nojump-emulated.json';out.write_text(json.dumps(report,indent=2)+'\n');print(f"Captured {len(records)} original loader records and {len(results)} original vehicle control cases")
if __name__=='__main__':main()
