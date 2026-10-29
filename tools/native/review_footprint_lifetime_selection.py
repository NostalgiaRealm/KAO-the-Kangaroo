#!/usr/bin/env python3
"""Read-only shipped footprint lifetime and foreign-producer selection audit.

This does not execute original instructions or product code, run tests, inspect
a live game, or modify game state. It inventories selected source assets and
records the still-missing stale-slot prerequisite separately from coexistence.
"""
import hashlib,json,mmap,re,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from kao_formats import pak_members,decode_text,read_level
def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
inputs={}
def bind(path):inputs[str(path)]=sha(path)
bind(Path(__file__).relative_to(Path.cwd()));bind('tools/kao_formats.py')
scenes=['level.06','level.08','level.09','level.10','level.11','extra']
paths=[f'world/{scene}/{name}'for scene in scenes for name in ['particle.def','prog_ini.def','prog_run.def','map-win.bin']]
pak=Path('/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.pak')
members=[]
with pak.open('rb')as file,mmap.mmap(file.fileno(),0,access=mmap.ACCESS_READ)as data:
    table={name.lower():(name,start,size)for name,start,size in pak_members(data)}
    for relative in paths:
        name,start,size=table[relative];path=Path('extracted')/name
        assert path.read_bytes()==data[start:start+size]
        bind(path);members.append({'member':name,'offset':start,'bytes':size,'sha256':sha(path),'matchesExtracted':True})
texts={};source_data={};selection=[]
for scene in scenes:
    for name in ['particle.def','prog_ini.def','prog_run.def']:
        relative=f'world/{scene}/{name}';path=Path('public/assets/text')/relative;bind(path)
        text=decode_text((Path('extracted')/relative).read_bytes()).decode('cp1252')
        assert text==path.read_text();texts[relative]=text
    original=read_level(Path(f'extracted/world/{scene}/map-win.bin').read_bytes())
    path=Path(f'public/assets/scenes/{scene}.json');bind(path);prepared=json.loads(path.read_text())
    assert original['bonuses']==prepared['bonuses']
    source_data[scene]=original
    feet=[]
    for block in re.split(r'(?=Emiter\s+Class\s*=)',texts[f'world/{scene}/particle.def'],flags=re.I):
        if 'CLASS_DENISFEET' not in block:continue
        fields={m[1].lower():m[2].strip()for line in block.splitlines()if(m:=re.match(r'Emiter\s+(\w+)\s*=\s*(.+)',line,re.I))}
        feet.append(fields)
    assert len(feet)==1 and feet[0]['skill']=='15'
    name=feet[0]['name'].lower();commands=[]
    for filename in ['prog_ini.def','prog_run.def']:
        for i,line in enumerate(texts[f'world/{scene}/{filename}'].splitlines(),1):
            if re.search(r'\bp_'+re.escape(name)+r'\.',line,re.I):commands.append({'file':filename,'line':i,'text':line})
    assert not any(re.search(r'\bvOff\b',r['text'],re.I)for r in commands)
    if scene=='level.06':assert feet[0]['active']=='0' and len(commands)==1 and 'vOn' in commands[0]['text']
    else:assert feet[0]['active']=='1' and not commands
    selection.append({'scene':scene,'controller':feet[0],'controllerCommands':commands,
      'authoredPickupRecords':len(original['bonuses']),'pickupTypes':{str(kind):sum(b['type']==kind for b in original['bonuses'])for kind in sorted({b['type']for b in original['bonuses']})},
      'scriptExplosionCommands':[{'file':'prog_run.def','line':i,'text':line}for i,line in enumerate(texts[f'world/{scene}/prog_run.def'].splitlines(),1)if re.search(r'\.vExplode\s*\(',line,re.I)]})

producer_rows=[]
for scene,objects,zone in [('level.09',['a_tnt1'],'zone_tnt1'),('level.08',['a_tnt1','x_podest_100'],'zone_wybuch'),('extra',[f'x_box_{i:02d}'for i in range(1,8)],'zone_boxy')]:
    original=source_data[scene];prepared=json.loads(Path(f'public/assets/scenes/{scene}.json').read_text())
    owners=[]
    for name in objects:
        owner=next(o for o in original['objectStates']if o['object']==name)
        assert owner==next(o for o in prepared['objectStates']if o['object']==name)
        assert owner['flags']&0x400 and owner['flags']&2 and not(owner['flags']&64)
        owners.append({'object':name,'id':owner['id'],'kind':owner['kind'],'rawFlags':owner['flags'],'normalEnabled':True,'initialVisible':True,'scriptExplodable':True,'producerClass':30 if owner['flags']&0x80000 else 19})
    zone_record=next(z for z in original['zones']if z['name'].lower()==zone)
    assert zone_record==next(z for z in prepared['zones']if z['name'].lower()==zone)
    producer_rows.append({'scene':scene,'zone':zone_record,'owners':owners,
      'relativeDelayTicks':{'level.09':[0],'level.08':[400,400],'extra':[0,20,40,60,80,100,120]}[scene],
      'scope':'Authored zone rule and enabled objects prove this producer is selected after that zone condition. They do not prove an earlier stale retained footprint handle or which shared-pool slot is allocated.'})

original_functions=['0048d6b0','0048d3d0','0048d500','0048ddc0','0048d690','004790a0','00491640','004916c0','004922e0','00477610']
for address in original_functions:
    for folder,ext in [('functions','c'),('assembly','asm')]:bind(f'recovered-source/modules/installed-kao.exe/attempt-0003/export/{folder}/{address}.{ext}')
for path in ['src/game/player-particles.js','src/game/particle-scheduler.js','src/game/particle-emitters.js','src/particle-visibility.js','src/scene-events.js','src/scene.js','src/object-state.js','src/game/object-explosion-particles.js','src/explosion-particle-visuals.js','src/game/pickup-particles.js','src/game/pickups.js','src/game/player.js','src/main.js','tools/native/emulate_player_particles.py','docs/native-player-particles.md','evidence/native/particle-footprint-handle-readonly-review-20261026.json','evidence/native/particle-footprint-earned-handle-observations-20261026.json','evidence/native/footprint-stale-slot-independent-assessment-20261026.json']:
    bind(path)
observations=json.loads(Path('evidence/native/particle-footprint-earned-handle-observations-20261026.json').read_text())
boundaries=[
 {'path':'Ordinary child lifetime','original':'0048d6b0 creates child40 with param1=28 and appends its raw slot, retaining63; emission returns without renewal. Non-emission traverses retained slots and sets descriptor param1=27.0048d3d0 decrements life and removes at0.',
  'conclusion':'A retained child can expire only after enough unrenewed child updates (or another proven remover). Source allows that condition, but this audit does not prove an ordinary-input animation sequence that creates it while its handle remains retained.'},
 {'path':'Visibility','original':'Both0048d500(child40) and0048ddc0(controller41) give the renderer the same[-65553,+65553] global bounds;00477610 uses the shared visibility admission.',
  'conclusion':'Ordinary camera culling does not establish a controller-hidden/children-aging difference for this pair. Different arbitrary corrupted visibility caches are not an authored sequence.'},
 {'path':'Suspension','original':'00477610 exception initializer list excludes both40/41. Native checkpoint/world suspension therefore suppresses both together.',
  'conclusion':'No selective lifetime aging from this common suspension gate.'},
 {'path':'Owner activation, visibility or invalid floor','original':'0048d3d0 tests floor-owner+6c>0 and redraws with alpha0; initial invalid/moving/hidden floor causes collapsed transparent geometry. Neither condition itself frees the child slot.',
  'conclusion':'A nearby TNT/explosion or hidden floor does not by itself create the stale handle. It remains a conditional later foreign producer.'},
 {'path':'Named controller off/on','original':'00491640 removes the named group with immediate1.004790a0 frees its+d0 handle allocation.0048ddc0 allocates a new array and initializes count+90=0. The41 update remover0048d690 itself is a no-op.',
  'conclusion':'Turning the named controller off destroys the handle owner. Re-enabling creates an empty array; no old controller handles survive. All six shipped records have no authored controller vOff; Level6 has one activating vOn.'},
 {'path':'Native checkpoint/bonus world restore and reset','original':'004922e0 mode1 destroys every active pool slot before reading named emitters and reconstructing active groups. Port clearNative plus restoreNative recreates41 with empty handles; replay mode restores manager+pool together.',
  'conclusion':'Neither original native-world restore nor coherent replay restoration establishes a surviving controller with separately cleared children. Partial snapshots/injected restoration are outside the actual path.'},
 {'path':'Overflow fixture and ordinary motion authority','original':'Retained emulate_player_particles.py footstep-ring-overflow writes source run frame0/7 on alternating controller visits. This directly selects emission every visit for140visits, bypassing player animation progression.',
  'conclusion':'The fixture establishes conditional raw-slot/lifetime behavior, not ordinary gameplay reachability. Ordinary source/target advancement and animation transitions must establish a sufficiently long no-renewal sequence before this is promoted to an authored/live defect.'},
 {'path':'Foreign group shape','original':'Current shared scheduler selects the first free slot. Object explosion19/30 use an Array of groups with descriptor; electricity/laser use beams. Pickup15 instead uses Map groups with record.',
  'conclusion':'If a retained stale footprint slot is reused by19/30, current manager.groups.get assumption can throw. Pickup15 does not exhibit that specific collection-shape failure. Foreign-slot mutation behavior remains the separate controlled mechanism audit.'},
]
record={'schema':1,'status':'No authentic selected stale-slot lifetime sequence established in this bounded inventory. Foreign producers are positively selected, but their coexistence is not the missing stale prerequisite.',
 'scope':__doc__,'sourceAssets':{'pak':str(pak),'members':members,'selectedMemberByteMatches':len(members),'preparedTextMatches':18,'rawPreparedPickupRecordMatches':sum(len(d['bonuses'])for d in source_data.values())},
 'controllers':selection,'selectedForeignProducers':producer_rows,'lifetimeBoundaries':boundaries,
 'requiredSequence':['A41 controller still owns a retained raw slot for a40 child.','The child is removed while that controller and its particular retained entry survive; either sufficient unrenewed child updates or a separate proven selective remover is necessary.','A later foreign producer allocates that same now-free slot (first-free placement and other holes matter).','Controller41 next takes its non-emission renewal branch while the foreign group is still active.'],
 'earnedObservationReceipt':{'path':'evidence/native/particle-footprint-earned-handle-observations-20261026.json','sha256':sha('evidence/native/particle-footprint-earned-handle-observations-20261026.json'),'qualification':'Independent existing-context inspection by audio_completion; not rerun here. It reports115 retained contexts and4558 held-slot observations with zero inactive/foreign entries; these sparse snapshots cannot exclude all intervening states.'},
 'limits':['No native execution, product execution, unit/suite tests, live browser/Wine or campaign continuation.','No proof of impossibility: unreviewed ordinary animation/interruption sequences or other removers could still satisfy the prerequisite.','Authored trigger timing is relative to its actual zone condition; no hero traversal or exact shared-pool allocation is claimed.','The initial ad-hoc prepared-object inspection used the wrong meshBlocks key and raised KeyError after printing controller data; it wrote no artifact or state. Final inventory uses original/prepared objectStates and independently matched source records.','Original instruction files are hash-bound references here; their byte-level mechanism is owned by the sibling review/probe, not re-executed or newly certified by this asset inventory.'],
 'inputs':inputs}
for path,digest in inputs.items():assert sha(path)==digest,path
output=Path('evidence/native/footprint-lifetime-selection-20261026.json')
with output.open('x')as handle:json.dump(record,handle,indent=2);handle.write('\n')
print(json.dumps({'path':str(output),'sha256':sha(output),'inputs':len(inputs),'scenes':len(scenes),'sourceMembers':len(members),'foreignObjects':sum(len(r['owners'])for r in producer_rows),'lifetimeBoundaries':len(boundaries)}))
