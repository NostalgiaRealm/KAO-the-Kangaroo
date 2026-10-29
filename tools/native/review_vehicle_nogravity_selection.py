#!/usr/bin/env python3
"""Read-only supplied vehicle/NoGravity selection and hidden-mode lifetime inventory.
No product module, original instruction, tests, runtime or native emulator runs.
"""
from pathlib import Path
import hashlib,json,mmap,re,struct,sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from kao_formats import pak_members,decode_text,read_level
sha=lambda p:hashlib.sha256(Path(p).read_bytes()).hexdigest()
inputs={}
def bind(p):inputs[str(p)]=sha(p);return Path(p)
bind(Path(__file__).relative_to(Path.cwd()));bind('tools/kao_formats.py')
exe=bind('recovered-source/inputs/installed-kao.exe/kao.exe');binary=exe.read_bytes();assert sha(exe)=='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
pe=struct.unpack_from('<I',binary,60)[0];base=struct.unpack_from('<I',binary,pe+52)[0];opt=struct.unpack_from('<H',binary,pe+20)[0];sections=[]
for i in range(struct.unpack_from('<H',binary,pe+6)[0]):
 h=pe+24+opt+i*40;_,rva,n,raw=struct.unpack_from('<4I',binary,h+8);sections.append((base+rva,n,raw))
def original(at,n):
 for start,size,raw in sections:
  if start<=at and at+n<=start+size:return binary[raw+at-start:raw+at-start+n]
 raise AssertionError(hex(at))
functions=['004564b0','0042a950','0045f4b0','0046a7b0','0045f320','004681e0','00467ce0','00460600','004695f0','00443340','0044aad0','0041bc60','0046d2f0','00475b10','004922e0','004790a0','0048ddc0','0048d6b0','0044a730','004058b0']
proof=[];folder=Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')
for a in functions:
 asm=bind(folder/'assembly'/f'{a}.asm');bind(folder/'functions'/f'{a}.c');count=size=0
 for line in asm.read_text().splitlines():
  fields=line.split('\t')
  if len(fields)<3:continue
  at=int(fields[0],16);b=bytes.fromhex(fields[1]);assert original(at,len(b))==b,(a,fields[0]);count+=1;size+=len(b)
 proof.append({'function':a,'instructions':count,'bytes':size})
source=['src/game/vehicles.js','src/vehicle-visuals.js','src/game/player.js','src/game/player-particles.js','src/game/particle-scheduler.js','src/game/particle-emitters.js','src/game/lifecycle.js','src/scene-events.js','src/game/death-angel.js','src/main.js']
snapshots={}
for p in source:
 target=Path('evidence/native/vehicle-nogravity-selection-source-20261026')/p;target.parent.mkdir(parents=True,exist_ok=True)
 with target.open('xb')as out:out.write(Path(p).read_bytes())
 bind(target);snapshots[p]=str(target)
pak=Path('/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.pak');members=[];scenes=[];owners=[];controlRows=[]
with pak.open('rb')as f,mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ)as data:
 table={name.lower():(name,start,size)for name,start,size in pak_members(data)}
 def member(name):
  name,start,n=table[name.lower()];raw=data[start:start+n];path=bind(Path('extracted')/name);assert path.read_bytes()==raw
  members.append({'member':name,'offset':start,'bytes':n,'sha256':sha(path)});return raw
 configRaw=member('charact/denis.win/anim3.def');configText=decode_text(configRaw).decode('cp1252');prepared=bind('public/assets/text/charact/denis.win/anim3.def');assert prepared.read_text()==configText
 config={m[1].lower():m[2].strip()for line in configText.splitlines()if(m:=re.match(r'\s*(NoGravityAnims|NoCollisionAnims)\s*=\s*(.*)',line,re.I))}
 noGravity={s.strip().lower()for s in config['nogravityanims'].split(',')};noCollision={s.strip().lower()for s in config['nocollisionanims'].split(',')};assert noGravity==noCollision=={'catch','hang','edgeup'}
 model=json.loads(bind('public/assets/models/charact/denis.win/output.bin.json').read_text());motionNames={m['name'].lower()for m in model['motions']}
 for path in sorted(Path('public/assets/scenes').glob('*.json')):
  bind(path);prepared=json.loads(path.read_text());raw=read_level(member(f'world/{path.stem}/map-win.bin'))
  selected=[o for o in raw['objectStates']if o['kind']=='proxy' and o['flags']&0x2000]
  preparedSelected=[p for p in prepared.get('proxies',[])if p['flags']&0x2000]
  assert {o['id']for o in selected}=={p['sourceOffset']for p in preparedSelected}
  for o in selected:
   assert o==next(p for p in prepared['objectStates']if p['id']==o['id'])
   p=next(p for p in preparedSelected if p['sourceOffset']==o['id']);owners.append({'scene':path.stem,'owner':o['id'],'name':o['object'],'model':p['model'].lower(),'rawFlags':o['flags']})
  scenes.append({'scene':path.stem,'rawVehicleOwners':len(selected),'preparedVehicleOwners':len(preparedSelected)})
 for id in sorted({r['model']for r in owners}):
  relative=f'objects/{id}/control.def';text=decode_text(member(relative)).decode('cp1252');path=bind(Path('public/assets/text')/relative);assert path.read_text()==text
  fields={}
  for line in text.splitlines():
   line=line.split('//')[0].split(';')[0]
   if m:=re.match(r'\s*([^=]+?)\s*=\s*(.*?)\s*$',line):fields[m[1].strip().lower()]=m[2].strip()
  selected={k:v.split(',')[0].strip().lower()for k,v in fields.items()if re.fullmatch(r'(?:[12]\.denis\.(?:wait|enter|leave|normal\.gnd|normal\.fly|speedup|slowdown)|denis\.fire)',k)}
  assert all(n in motionNames for n in selected.values());overlap=sorted(set(selected.values())&noGravity)
  controlRows.append({'model':id,'selectedMember':relative,'heroRows':selected,'noGravityIntersection':overlap,'missingWaitingRows':'Original2a950 skips Denis rows0/7; no named waiting motion is selected there.'})
 assert not any(r['noGravityIntersection']for r in controlRows)
for p in ['evidence/native/footprint-lifetime-selection-20261026.json','evidence/native/footprint-vehicle-hidden-entry-native-20261026-b.json','evidence/native/footprint-retained-consumer-original-before-20261026.json','evidence/native/footprint-retained-consumer-independent-before-result-review-20261026.json','evidence/native/footprint-jump-attack-history-independent-final-review-20261026.json']:
 bind(p)
report={'schema':1,'status':'No selected shipped active-vehicle NoGravity target; dormant branch discrepancy, no product fix proposed. Hidden dual-trigger reset path is bounded, not a global stale-slot impossibility proof.','scope':__doc__,'inputs':dict(sorted(inputs.items())),'productSourceSnapshots':snapshots,'sourceUnchangedDuringInventory':all(sha(p)==sha(s)for p,s in snapshots.items()),'originalBytes':{'functions':proof,'instructions':sum(r['instructions']for r in proof),'bytes':sum(r['bytes']for r in proof),'allExact':True},
 'sourceAssets':{'pak':str(pak),'members':members,'allMemberBytesMatchExtracted':True,'sceneCount':len(scenes),'scenes':scenes},'vehicleSelectors':{'noGravity':sorted(noGravity),'noCollision':sorted(noCollision),'owners':owners,'controls':controlRows,'heroRowCount':sum(len(r['heroRows'])for r in controlRows),'intersection':[]},
 'vehicleDecision':{'finding':'The source returns before floor query for NoGravity, while current active-vehicle adapter executes its floor query. No actual shipped active-ride target selects the NoGravity set.','attachmentBoundary':['45f4b0 checks target animation flag1 and returns before its floor-owner boarding call45f320.','46a7b0 permits body collision/callback boarding only if no activevehicle and targetflag2clear. The shipped NoGravity set equals NoCollision, so catch/hang/edgeup cannot be the carried incoming target through either ordinary native acquisition route.','After attachment,4681e0 calls467ce0 to select the shipped vehicle Denis table; healthy mode2 skips ordinary graph/ledge selection. Source records use control.def, also selected by currentvehicle-visuals. control2.def siblings are not selected by these callers.','Fatal detached death chooses falldie; nonfatal detach leaves active-vehicle branch. This is not arbitrary edited config, injected attachment, or generic API equivalence.'], 'decision':'Do not broaden PD033 to vehicle control/physics based on this dormant query distinction. Preserve source-qualified generic boundary.'},
 'hiddenFootprintLifetime':{'selectedTrace':'Existing four controlled Level10/EXTRA hit/miss traces and original41/44 reads establish hidden mode2 retained run7/back0, with live pose/yaw, through188 only. No new original/player/controller execution here.',
 'sourceContinuation':['4695f0 skips body selectors while578d7c!=0; ordinary actor graph advancement does not replace the retained source/target. With fixed run7/back0 and ordinary shared-latch updates,48d6b0 alternates emissions and returns before renewal on each admitted visit. This is branch reasoning, not an extended runtime trace.','In the ordinary death/retry flow,44aad0 state7 invokes443340 before restoring a checkpoint.443340 invokes475b10 (destroy every active particle group),475bd0 (recreate initial emitters), then460600 (player reset).','Checkpoint1bc60 invokes4922e0 pool teardown/recreation before46d2f0 invokes460600. Destruction4790a0 frees controller+d0 handle allocation;48ddc0 initializes count+90=0 for a replacement controller.','Global previousAnimation57fdcc and previousFootFrame5a95ac are NOT reset by48ddc0,475b10 or4922e0. Port clearNative deliberately retains manager history while replacing groups/handles; do not call it a history reset.','The class41 selected records in Level10/EXTRA have no authored vOff in the prior bound lifetime inventory. Menu/scene disposal ends the old scheduler.'],
 'limits':['Do not infer that emitted children cannot expire or that another producer cannot reuse their slots during hidden mode; the original before-controller fixture deliberately did not age children or execute the full scheduler.','A fixed dual-trigger snapshot cannot itself reach the renewal branch, but general shared-history interference, standalone player-reset/demo/debug calls and other body-cache replacement paths are not exhaustively excluded.4a730 explicitly resets player on demo finish without itself clearing particles.','No claim that all reset callers clear the particle pool, or that stale-slot mutation/Array-manager failure is unreachable. A surviving-old-controller plus changed retained draw and next renewal remains the missing sequence to resolve.','The graph negative-screen bound applies to advancing visible graph snapshots, not this indefinitely frozen dual-trigger hypothesis.']},
 'executionBoundary':'Asset parsing/hash/byte equality only; no test suite, product module, native emulator, Wine, browser, saved state or campaign run.'}
for p,digest in inputs.items():assert sha(p)==digest,p
out=Path('evidence/native/vehicle-nogravity-and-hidden-lifetime-selection-20261026.json')
with out.open('x')as f:json.dump(report,f,indent=2);f.write('\n')
print(json.dumps({'path':str(out),'sha256':sha(out),'inputs':len(inputs),'scenes':len(scenes),'vehicleOwners':len(owners),'controlModels':len(controlRows),'heroRows':report['vehicleSelectors']['heroRowCount'],'overlaps':0,'originalInstructions':report['originalBytes']['instructions'],'sourceUnchanged':report['sourceUnchangedDuringInventory']}))
