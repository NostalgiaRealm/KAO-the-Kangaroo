#!/usr/bin/env python3
"""Read-only source/data comparison of Level12 barrel completion/rearming.

No product import, original execution, test suite, browser or campaign. Verify
the cited original instruction bytes and selected source assets, then retain
the bounded manual semantic comparison and its explicit timing assumptions.
"""
import hashlib,json,mmap,re,struct,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from kao_formats import pak_members,read_level,decode_text

def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe')
assert sha(exe)=='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
binary=exe.read_bytes();pe=struct.unpack_from('<I',binary,60)[0];opt=pe+24
base=struct.unpack_from('<I',binary,opt+28)[0]
section_table=opt+struct.unpack_from('<H',binary,pe+20)[0]
def read(va,size):
    for i in range(struct.unpack_from('<H',binary,pe+6)[0]):
        _,start,length,offset=struct.unpack_from('<4I',binary,section_table+i*40+8)
        rva=va-base
        if start<=rva and rva+size<=start+length:return binary[offset+rva-start:offset+rva-start+size]
    raise ValueError(hex(va))

inputs={str(exe):sha(exe)}
def bind(path):inputs[str(path)]=sha(path)
bind(Path(__file__).relative_to(Path.cwd()));bind('tools/kao_formats.py')
root=Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')
functions=['0043f9c0','0043f9f0','0043fa30','0043fc30','0043fcf0','0043fdd0','004ab700','004aac30','004aab00','004429a0','00443080','00443150','004485b0']
assembly=[]
for name in functions:
    path=root/'assembly'/f'{name}.asm';rows=[]
    for line in path.read_text().splitlines():
        match=re.fullmatch(r'([0-9a-f]{8})\t([0-9a-f]+)\t(.+)',line)
        if match:
            data=bytes.fromhex(match[2]);assert read(int(match[1],16),len(data))==data
            rows.append((match[1],len(data)))
    assert rows
    assembly.append({'function':name,'instructions':len(rows),'bytes':sum(r[1]for r in rows),'sourceBytesMatch':True})
    bind(path);bind(root/'functions'/f'{name}.c')

# Independently validate the actual a_ predicate/action registrations and ILT.
registration_path=Path('evidence/native/script-functions.json');bind(registration_path)
tables=json.loads(registration_path.read_text());registrations=[]
for row in tables['conditions']+tables['actions']:
    if row['targetPrefix']!='a_' or row['name'] not in ['bExploded','bExplodedOnce','bExplode','vVisible','vPlay','vExplode']:continue
    signature,name_pointer,thunk=struct.unpack('<III',read(row['tableAddress'],12))
    assert signature==row['signature'] and thunk==row['thunk']
    name=bytearray();cursor=name_pointer
    while read(cursor,1)!=b'\0':name.extend(read(cursor,1));cursor+=1
    assert name.decode('ascii')==row['name']
    jump=read(thunk,5);assert jump[0]==0xe9
    target=thunk+5+struct.unpack('<i',jump[1:])[0];assert target==row['handler']
    registrations.append({'name':row['name'],'tableAddress':f"{row['tableAddress']:08x}",'tableBytes':read(row['tableAddress'],12).hex(),'thunk':f'{thunk:08x}','thunkBytes':jump.hex(),'handler':f'{target:08x}'})
assert len(registrations)==6

# Read only three selected members, without extracting or editing originals.
pak=Path('/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.pak')
members=[]
with pak.open('rb')as handle,mmap.mmap(handle.fileno(),0,access=mmap.ACCESS_READ)as data:
    table={name.lower():(name,start,size)for name,start,size in pak_members(data)}
    for relative in ['world/level.12/map-win.bin','world/level.12/prog_ini.def','world/level.12/prog_run.def']:
        name,start,size=table[relative];path=Path('extracted')/name
        assert path.read_bytes()==data[start:start+size]
        members.append({'member':name,'offset':start,'bytes':size,'extracted':str(path),'sha256':sha(path),'originalMemberMatches':True});bind(path)

scripts={}
for filename in ['prog_ini.def','prog_run.def']:
    original=Path('extracted/world/level.12')/filename
    prepared=Path('public/assets/text/world/level.12')/filename;bind(prepared)
    text=decode_text(original.read_bytes()).decode('cp1252');assert text==prepared.read_text()
    scripts[filename]={'decodedOriginalMatchesPrepared':True,'selectedLines':[{'line':i,'text':line}for i,line in enumerate(text.splitlines(),1)if 'beczka_' in line or 'b_blokada' in line]}
raw=read_level(Path('extracted/world/level.12/map-win.bin').read_bytes())
prepared_path=Path('public/assets/scenes/level.12.json');bind(prepared_path)
prepared=json.loads(prepared_path.read_text());owners=[]
for source in raw['proxies']:
    if not source['name'].startswith('beczka_'):continue
    browser=next(p for p in prepared['proxies']if p['sourceOffset']==source['sourceOffset'])
    for key in ['name','model','position','scale','flags','damage','sourceOffset']:assert browser[key]==source[key]
    assert tuple(browser['rotationRaw'])==source['rotationRaw']
    assert source['flags']&0x400 and not(source['flags']&0x2000)
    model_path=Path('public/assets/models/objects')/source['model'].lower()/'output.bin.json';bind(model_path)
    model=json.loads(model_path.read_text());assert len(model['motions'])==1
    owners.append({key:source[key]for key in ['name','model','flags','sourceOffset']}|{'normalEnabled':bool(source['flags']&2),'motion0Frames':model['motions'][0]['frameCount']})
assert len(owners)==6

for path in ['src/object-state.js','src/scene-events.js','src/game/events.js','src/scene.js','docs/native-script-coverage.md','docs/checkpoint-suspension.md','tests/object-state.test.js','evidence/native/full-game-port-correspondence-first-pass.json']:
    bind(path)
comparisons=[
 {'behavior':'Activation eligibility and completion reset','original':'0043fdd0 passes0x400 to004ab700. Source flag0x400, owner-visible, difficulty and negative+6c permit activation; it clears+68, sets+6c=currenttick, collisionbit0 and paused+10c, and clears stand+88.','port':'NativeObjectStates.activate applies these gates and fields; OriginalScene.onActivate pauses the associated proxy actor.','result':'Agrees for the six selected ordinary barrel owners.'},
 {'behavior':'Scaled completion boundary','original':'004aac30 and004aab00 complete only when trunc((clock-activation)*float(+7c))>500 at quarter0; clear visible+60, set completed+68, activation=-1 and pause+10c.','port':'NativeObjectStates.update is quarter0, uses the same strict500 threshold and completion fields. Actor is already paused by activation and explicitly vPause(T) in these scripts.','result':'No discrepancy for authored rate0.5 and bounded ordinary clock values. Other rate arithmetic/unpause-during-explosion paths are not certified.'},
 {'behavior':'Destructive once predicate','original':'0043f9f0 reads owner+68; nonzero clears it before returning1, otherwise returns0. It does not revive visibility or reset animation.','port':'resolve(bexplodedonce) returns s.exploded and clears only that field.','result':'Matches repeated-read and nonrevival semantics.'},
 {'behavior':'Condition side effects before later false terms','original':'004429a0 evaluates conditions in stored order and stops on the first false/negated result; it does not roll back earlier predicate side effects.','port':'NativeEvents.execute invokes conditions left-to-right before testing their result.','result':'The shipped bExplodedOnce first term consumes completion even if later !b_blokada or b_beczka terms reject the action.'},
 {'behavior':'Rearm delay and rule order','original':'004429a0 queues positive delays at tick+4*delay;00443080 calls00443150 before evaluating running rules.','port':'NativeEvents.update drains due entries before execute(running.rules); positive delay uses tick+4*delay.','result':'Roll-barrel vSet(F):60 permits restart in the same later quarter; bounce vSet(F) after the preceding start rule permits restart in the next eligible dispatch.'},
 {'behavior':'Animation restart','original':'0043fcf0 sets selected motion, frame modulo count, pause=0 and completion=0;0043fc30 only sets visible+60.','port':'SceneEvents vPlay sets motion/frame, playing=true and complete=false; object-state vVisible changes visible without consuming explosion latch.','result':'The explicit vVisible/vCollide/vPlay sequence restores the barrel and starts its existing motion0 without an invented reset.'},
 {'behavior':'Checkpoint suspension','original':'004485b0 omits004aac30/scripts while suspended, but still calls004aab00. The latter completes activated objects across the common object table on quarter0.','port':'SceneEvents.update keeps objectStates.update active but suppresses actor advance/running scripts when suspended.','result':'The apparent early-expiry concern is ruled out by the separate native004aab00 pass. Script consumption waits until scripts resume.'},
]
record={'schema':1,'status':'Bounded selected-path source comparison closed with no demonstrated discrepancy; no correction proposed.','scope':__doc__,
 'selectionRationale':'The lexical correspondence inventory explicitly performs zero semantic comparisons; script corpus audits establish registration and target resolution, not handler side effects. This review follows one actual recurring-barrel producer/consumer chain beyond those inventories. Existing component tests were read for scope and not rerun.',
 'originalAssembly':assembly,'counts':{'functions':len(assembly),'instructions':sum(r['instructions']for r in assembly),'instructionBytes':sum(r['bytes']for r in assembly),'sourceMembers':len(members),'barrelOwners':len(owners),'normalEnabledOwners':sum(o['normalEnabled']for o in owners),'semanticComparisons':len(comparisons)},
 'registrations':registrations,'originalPak':{'path':str(pak),'verification':'Selected three PAK member bytes match retained extracted sources; no new whole-PAK hash or complete extraction audit claimed.','members':members},'owners':owners,'scripts':scripts,'comparisons':comparisons,
 'derivedScheduleExample':{'kind':'Analytical source deduction, not a runtime trace or executed simulation.','conditions':'Normal difficulty, initial integer clock0, b_blokada remains false, no checkpoint suspension, death/reset/bonus or external command intervention.','owner':'beczka_roll_2','steps':['Initial vSet(F):184 is due736. The due command precedes running rules, so motion0 starts at736.','The authored vExplode and vPause delay140 are due1296. Activation pauses and clears completion.','Rate0.5 reaches500 at2296 and does not finish. First quarter with strict>500 is2300; bExplodedOnce clears completion and queues vSet(F):60 for2540.','At2540 the queued Boolean clear precedes running rules, which restores visibility/collision and restarts frame0 in that same dispatch.'],'sameDerivedPortSchedule':True},
 'limits':['No original/game code execution, automated product test, browser or live Level12 traversal was performed.','This is source-semantic agreement for the selected lifecycle, not runtime sound, collision, explosion geometry, damage, full barrel-course or save parity.','Explosion spread/speed/gravity numeric fidelity and arbitrary rate/clock-wrap behavior remain outside this review.','Actor re-unpause during an active explosion is not selected by these rules and is not certified; native expiry writes pause again, whereas the reviewed port relies on the selected activation/script pause.','General delayed handlers that themselves mutate the event queue are outside this vSet-only rearm comparison.','Prepared assets and original source establish selection, not a live hero crossing or real-time symptom.'],
 'inputs':inputs}
for path,wanted in inputs.items():assert sha(path)==wanted,path
output=Path('evidence/native/barrel-completion-latch-source-review-20261026.json')
with output.open('x')as handle:json.dump(record,handle,indent=2);handle.write('\n')
print(json.dumps({'output':str(output),'sha256':sha(output),'counts':record['counts'],'inputs':len(inputs)}))
