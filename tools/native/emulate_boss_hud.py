#!/usr/bin/env python3
"""Bounded original Boss HUD init/draw endpoints, no Wine/GPU or product writes."""
import hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
from emulate_particle_scheduler import machine
ROOT=Path(__file__).resolve().parents[2]
EXE=Path('/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe')
OUTPUT=ROOT/'evidence/native/boss-hud-emulated.json'
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
signed=lambda v:v if v<0x80000000 else v-0x100000000

def context(binary):
 u,put,word,ret,call=machine(binary);states=[];draws=[];loads=[];other=[]
 put(0x5ccda8,0x30001000)
 def string(p):
  raw=bytes(u.mem_read(p,256));return raw.split(b'\0',1)[0].decode('ascii')
 def hook(uc,a,size,data):
  sp=uc.reg_read(UC_X86_REG_ESP)
  if a==0x30001000:states.append([word(sp+4),word(sp+8)]);ret()
  elif a==0x401447:
   args=[word(sp+4+i*4)for i in range(10)]
   draws.append({'x':signed(args[0]),'y':signed(args[1]),'width':signed(args[2]),'height':signed(args[3]),'color':args[4],'texture':signed(args[5]),'uv':list(struct.unpack('<4f',struct.pack('<4I',*args[6:])))})
   ret()
  elif a==0x4018d9:
   name=string(word(sp+4));loads.append({'name':name,'mode':word(sp+8)});ret(100+int(name.rsplit('/',1)[-1]))
  elif a==0x4029e6:other.append({'kind':'sound-load','name':string(word(sp+4))});ret(200)
  elif a==0x4016e0:ret(201)
  elif a in [0x401654,0x401924,0x401bb3,0x4010fa]:other.append({'kind':'controlled-leaf','address':hex(a)});ret()
  elif a==0x402bb2:ret(300)
  elif a==0x401811:ret(2)
  elif a==0x401ad2:ret(0x30008000)
  elif a==0x4021e4:raise RuntimeError(string(word(sp+4)))
 u.hook_add(UC_HOOK_CODE,hook)
 return u,put,word,call,states,draws,loads,other

def initialized(binary,name,types,difficulty):
 u,put,word,call,states,draws,loads,other=context(binary)
 put(0x4d2d48,difficulty);put(0x4cd5bc,-1);put(0x4cf1a0,1);put(0x523860,99)
 put(0x4cf1c0,-1);put(0x4dc85c,-1);put(0x513c30,len(types))
 for i,kind in enumerate(types):
  base=0x513c48+i*0x2e0;put(base+0x208,kind)
  if kind==7:u.mem_write(base+0x128,str(i).encode()+b'\0')
 call(0x41d470)
 count=word(0x4cf1a0);hits=word(0x523860);texture=signed(word(0x4cd5bc));call(0x40f2e0)
 return {'name':name,'types':types,'difficulty':difficulty,'requiredHits':count,'hits':hits,'texture':texture,'loads':loads,'nativeDraws':draws,'states':states,'controlledLeaves':other}

def render(binary,case):
 u,put,word,call,states,draws,loads,other=context(binary)
 for address,value in [(0x4cf1a0,case['requiredHits']),(0x523860,case['hits']),(0x4cd5bc,case['texture']),(0x557d3c,case['tick']),(0x55b07c,case['heroEnabled'])]:put(address,value)
 before=[word(a)for a in [0x4cf1a0,0x523860,0x4cd5bc]];call(0x40f2e0)
 return {'draws':draws,'states':states,'unchanged':before==[word(a)for a in [0x4cf1a0,0x523860,0x4cd5bc]]}

def main():
 if OUTPUT.exists():raise SystemExit(f'Refusing to overwrite {OUTPUT}')
 binary=EXE.read_bytes();initial=[]
 actors=[('ordinary',[]),('anvil-only',[5]),('boss1',[5,6]),('boss2',[1]),('boss3',[3]),('boss4',[4]),('boss5',[7]*6)]
 for difficulty in [1,2,4]:
  for name,types in actors:initial.append(initialized(binary,name,types,difficulty))
 for types in [[6,3],[3,6]]:initial.append(initialized(binary,'controlled-order',types,2))
 cases=[]
 for texture in [101,102,103,104]:
  for required in [2,3,4]:
   for hits in range(required+2):cases.append({'name':f'{texture}/{required}/{hits}','texture':texture,'requiredHits':required,'hits':hits,'tick':1024,'heroEnabled':1})
 for tick in [0,812,1024,0xffffffff]:cases.append({'name':f'no-animation-clock/{tick}','texture':101,'requiredHits':3,'hits':1,'tick':tick,'heroEnabled':0})
 for texture in [-1,0]:cases.append({'name':f'handle-gate/{texture}','texture':texture,'requiredHits':3,'hits':0,'tick':1024,'heroEnabled':1})
 for case in cases:case['native']=render(binary,case)
 assets=[];manifest=json.loads((ROOT/'public/assets/manifest.json').read_text())
 for i in range(1,5):
  image=ROOT/f'public/assets/images/misc/bosses/{i}.tga.png';header=image.read_bytes();width,height=struct.unpack_from('>II',header,16)
  records=[r for r in manifest['records'] if r['source'].lower()==f'misc/bosses/{i}.tga']
  assets.append({'texture':i,'png':str(image.relative_to(ROOT)),'sha256':sha(image),'width':width,'height':height,'sourceRecords':records})
 report={'binary':str(EXE),'binarySha256':hashlib.sha256(binary).hexdigest(),'fpcw':'0x007f','scope':'Original41d470 initializer actor/difficulty loop and40f2e0 HUD draw/count/PC24 x arithmetic/4b3040 integer conversion. Texture/sound/model/held-cork allocation leaves are intercepted; actual sprite/device calls are captured. No renderer pixels, full actor initialization, live hit transition, Wine or GPU. Synthetic mixed actor orders only establish last matching texture overwrite.','inputs':{'toolSha256':sha(Path(__file__)),'machineSha256':sha(ROOT/'tools/native/emulate_particle_scheduler.py'),'manifestSha256':sha(ROOT/'public/assets/manifest.json')},'initialization':initial,'renderCases':cases,'assets':assets}
 OUTPUT.write_text(json.dumps(report,indent=2)+'\n')
 print(json.dumps({'output':str(OUTPUT.relative_to(ROOT)),'initializationCases':len(initial),'drawCases':len(cases),'spriteSubmissions':sum(len(c['native']['draws'])for c in cases),'allDrawStateUnchanged':all(c['native']['unchanged']for c in cases)}))
if __name__=='__main__':main()
