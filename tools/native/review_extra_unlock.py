#!/usr/bin/env python3
"""Bounded read-only comparison of original campaign completion/EXTRA unlock.

No product import, saved-state access, original instruction execution, test
suite, browser or campaign. Verify cited listing bytes and selected original
assets, then retain a manual semantic comparison with explicit boundaries.
"""
import configparser,csv,hashlib,json,mmap,re,struct,sys
from pathlib import Path
from PIL import Image
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from kao_formats import pak_members,decode_text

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
def cstring(va):
    data=bytearray()
    while read(va,1)!=b'\0':data.extend(read(va,1));va+=1
    return data.decode('cp1252')
inputs={str(exe):sha(exe)}
def bind(path):inputs[str(path)]=sha(path)
bind(Path(__file__).relative_to(Path.cwd()));bind('tools/kao_formats.py')
root=Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')
functions=['004b18e0','004b0cf0','004af8c0','004af9d0','0044aad0','0044cd20','0043f1f0','004b1a70','0044b8f0','00448350','004ad790']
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

# The actual direct caller is the dispatcher through its original ILT entry.
reference_path=root/'references.tsv';bind(reference_path)
references=list(csv.DictReader(reference_path.open(),delimiter='\t'))
to_body=[r for r in references if r['to']=='004b18e0']
assert len(to_body)==1 and to_body[0]['from']=='0040155f' and to_body[0]['type']=='UNCONDITIONAL_JUMP'
to_thunk=[r for r in references if r['to']=='0040155f']
assert len(to_thunk)==1 and to_thunk[0]['from']=='0044ac09' and to_thunk[0]['type']=='UNCONDITIONAL_CALL'
flow=[]
for address,target,opcode in [(0x40155f,0x4b18e0,0xe9),(0x44ac09,0x40155f,0xe8)]:
    data=read(address,5)
    assert data[0]==opcode and address+5+struct.unpack('<i',data[1:])[0]==target
    flow.append({'from':f'{address:08x}','to':f'{target:08x}','bytes':data.hex()})
table_path=Path('evidence/native/script-functions.json');bind(table_path)
registration=next(r for r in json.loads(table_path.read_text())['actions']if r['name']=='vNext')
signature,nameptr,thunk=struct.unpack('<III',read(registration['tableAddress'],12))
assert signature==registration['signature'] and cstring(nameptr)=='vNext' and thunk==registration['thunk']
data=read(thunk,5)
assert data[0]==0xe9 and thunk+5+struct.unpack('<i',data[1:])[0]==registration['handler']==0x43f1f0
registration={**registration,'tableBytes':read(registration['tableAddress'],12).hex(),'thunkBytes':data.hex()}

metadata_path=Path('public/assets/progression.json');bind(metadata_path)
metadata=json.loads(metadata_path.read_text())
manifest_path=Path('public/assets/manifest.json');bind(manifest_path)
manifest=json.loads(manifest_path.read_text())
levels=manifest['progression'];assert len(levels)==31 and levels[-2:]==['boss.05','extra']
assert [r['scene']for r in metadata['levels']]==levels
# Only selected original PAK ranges are read; no original files are written.
pak=Path('/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.pak')
selected=['world/levels.def',*[f'world/{s}/bonus.def'for s in levels],
          'world/level.01/prog_run.def','world/boss.05/prog_run.def','misc/worldmap.win/02.tga']
members=[]
with pak.open('rb')as handle,mmap.mmap(handle.fileno(),0,access=mmap.ACCESS_READ)as data:
    table={name.lower():(name,start,size)for name,start,size in pak_members(data)}
    for relative in selected:
        name,start,size=table[relative];path=Path('extracted')/name
        assert path.read_bytes()==data[start:start+size]
        members.append({'member':name,'offset':start,'bytes':size,'extracted':str(path),'sha256':sha(path),'originalMemberMatches':True});bind(path)
texts={}
for relative in selected:
    if not relative.endswith('.def'):continue
    original=Path('extracted')/relative;prepared=Path('public/assets/text')/relative;bind(prepared)
    text=decode_text(original.read_bytes()).decode('cp1252')
    assert text==prepared.read_text();texts[relative]=text
assert texts['world/levels.def'].lower().split()==levels
totals=[]
for index,scene in enumerate(levels):
    config=configparser.ConfigParser(interpolation=None)
    config.read_string('[root]\n'+texts[f'world/{scene}/bonus.def'])
    by_mask={}
    for mask,name in [(1,'Easy'),(2,'Normal'),(4,'Hard')]:
        section=config['BonusItems/'+name]
        small,big=section.getint('Bonus0',0),section.getint('Bonus6',0)
        assert 0<=small<=256 and 0<=big<=256
        coins=small+10*big
        assert metadata['levels'][index]['required'][str(mask)]['coins']==coins
        by_mask[str(mask)]={'Bonus0':small,'Bonus6':big,'requiredCoins':coins}
    totals.append({'index':index,'scene':scene,'requirements':by_mask})
navigation=read(0x4dfe44,31*4)
for index,row in enumerate(metadata['levels']):
    assert row['index']==index
    assert list(navigation[index*4:index*4+4])==[row['neighbors'][key]for key in ('left','right','up','down')]
assert cstring(0x4e00c4)=='02' # First native map load supplies region labels.
image=Image.open('extracted/misc/worldmap.win/02.tga').convert('RGBA')
assert image.size==(768,576)
alpha=image.getchannel('A');labels=sorted(set(alpha.tobytes()))
assert labels==[0,*range(100,131)]
for index,row in enumerate(metadata['levels']):assert row['map']['alphaRegion']==100+index
script_selectors={scene:[{'line':i,'text':line}for i,line in enumerate(texts[f'world/{scene}/prog_run.def'].splitlines(),1)if 'vNext' in line]for scene in ['level.01','boss.05']}
assert len(script_selectors['level.01'])==len(script_selectors['boss.05'])==1

for path in ['src/game/native-save.js','src/game/campaign.js','src/main.js','src/scene-events.js',
             'tools/prepare_assets.py','tools/native/export_progression_reference.py',
             'docs/campaign-integration.md','evidence/native/progression-reference.json','kao-port-prompt.txt']:
    bind(path)
comparisons=[
 {'behavior':'Ordinary next map selection precedes EXTRA test',
  'original':'004b18fb..004b1917: if unsigned(activeIndex+2)<NumMapPictures, increment active, copy to selected and mark that next record unlocked.',
  'port':'completeNativeLevel checks completedIndex+2<state.levels.length, selects completedIndex+1 and unlocks it before any EXTRA guard.',
  'result':'Agrees for the supplied31-entry campaign. Indices0..28 unlock the ordinary successor;29/30 do not. Port active.index and state.currentLevel separately represent active gameplay and selected map state.'},
 {'behavior':'Difficulty and cheated gates',
  'original':'004b1921..004b193d rejects difficulty1 or nonzero cheated; difficulty2 selects the Normal requirement slot, otherwise the Hard slot.',
  'port':'Rejects state.difficulty===1 or state.cheated. Campaign supplies requirements[1|2|4] from the active difficulty.',
  'result':'Agrees for the three authored difficulty masks. Unsupported/corrupt difficulty values are outside this comparison.'},
 {'behavior':'Per-map eligibility and inclusive coin threshold',
  'original':'004b1948..004b196a checks all indices0..count-2: unlocked nonzero and unsigned(mainCoins+bonusCoins)>=configuredRequirement. Slots are stride0x110; main6452f4,bonus645300,Normal64529c,Hard6452a0.',
  'port':'Checks every record except the final EXTRA record for unlocked and mainCoins+bonusCoins>=the corresponding total.',
  'result':'Agrees for bounded, legitimate authored pickup counts. A surplus in one map cannot compensate another map; boss zero requirements still require unlocked. NativeDWORD wrapping/corrupt oversized records are not certified.'},
 {'behavior':'Requirement producer',
  'original':'004af8c0 loads each world/levels.def entry bonus.def with004af9d0 param4=0. The latter accumulates Bonus0+10*Bonus6 into the Easy/Normal/Hard total slots. Its param4!=0 branch writes separate bonus metadata without adding another total to these slots.',
  'port':'Prepared progression metadata uses Bonus0+10*Bonus6; _commitCompletion chooses the active difficulty total. All93 coin values match the original decoded31configs.',
  'result':'Agrees. Coin count adds main+bonus collections against the ordinary-map configured quota; no extra requirement for every possible bonus pickup was invented.'},
 {'behavior':'Successful EXTRA selection and early eligibility',
  'original':'004b196c..004b197e selects the final index and marks it unlocked. It checks regular maps unlocked, not a separate defeated/completed bit, and runs after any ordinary completion.',
  'port':'Sets currentLevel=levels.length-1 and final unlocked=1 after the same all-record predicate; check is called after every commit.',
  'result':'Agrees. Source permits EXTRA on Level29 completion if all quotas are already met, because that same call first unlocks boss.05 and its quota is0. This is an analytical consequence, not an earned/live unlock claim.'},
 {'behavior':'Actual completion caller and write ordering',
  'original':'The retained reference index identifies one direct call0044ac09 viaILT0040155f. Dispatcher0044aad0 state14 after countdown0 snapshots pickups with004b0880, commits active record004b0cf0, checks unlock004b18e0, then writes current save004af0e0(0), then opens map.',
  'port':'completeTransition calls campaign.finishScene; it snapshots and _commitCompletion copies the active record, computes unlock, writes slot0, commits the state and returns the map result.',
  'result':'Agrees for completion/eligibility ordering. Browser write failures intentionally preserve retryable active state; disk/browser serialization and crash atomicity were not re-tested.'},
 {'behavior':'Bonus and final boss branch',
  'original':'vNext registration→0043f1f0→0044cd20 checks parent bonus archive first (state13 return), then boss.05 (state16 outro), otherwise state14. Outro final scene in0044aad0 state15 stops film and requests14;004b1a70 is a no-op return0.',
  'port':'finishScene returns a bonus archive when active.kind=bonus, sets awaitingOutro for boss.05, otherwise commits. finishFilm(outro) invokes finishOutro and opens the map.',
  'result':'Agrees for the selected completion dispatch. The exact final-boss pickup carry through film and native movie timing are separate existing systems, not established by this helper/caller comparison.'},
]
record={'schema':1,'status':'Bounded selected-path source comparison closed with no demonstrated discrepancy; no correction proposed.',
 'scope':__doc__,'selection':'User prompt section4 explicitly requires final progression/optional unlocking. This audit compares an actual shipped completion consumer rather than file-format roundtrip behavior.',
 'counts':{'functions':len(assembly),'instructions':sum(r['instructions']for r in assembly),'instructionBytes':sum(r['bytes']for r in assembly),'sourcePakMembers':len(members),'mapEntries':len(levels),'regularEntries':30,'coinRequirements':len(totals)*3,'semanticComparisons':len(comparisons)},
 'originalAssembly':assembly,'directCallDiscovery':{'basis':'Canonical attempt0003 references.tsv, with original call/jump bytes independently verified. This does not claim discovery of arbitrary computed indirect calls.','edges':flow},
 'vNextRegistration':registration,'shippedSelectors':script_selectors,
 'originalPak':{'path':str(pak),'verification':'Only35 selected PAK member ranges compared with retained extracted files; no new whole-PAK or full extraction audit.','members':members},
 'metadata':{'originalLevelsOrderMatches':True,'preparedLevelsOrderMatches':True,'navigation':{'address':'004dfe44','bytes':navigation.hex(),'all31PreparedRowsMatch':True},'map':{'nativeLoader':'004ad790 reads02.tga alpha regions, allocates labels1..255 in order and requires exactly31;004af8c0 requires equal levels.def count.','source':'extracted/misc/worldmap.win/02.tga','size':[768,576],'labels':labels,'nonzeroRegionCount':31},'requirements':totals,'regularConfiguredCoinSumByDifficulty':{str(mask):sum(r['requirements'][str(mask)]['requiredCoins']for r in totals[:-1])for mask in (1,2,4)}},
 'comparisons':comparisons,
 'limits':['No native or product execution, helper unit tests, browser or campaign traversal was performed. No saved state was opened or modified.','This is source/data agreement for valid shipped31-record campaigns and difficulties1/2/4, not complete save, pickup counting, final-boss/outro or earned EXTRA runtime validation.','UnsignedDWORD sum wrapping, malformed saves, modified level configurations, other difficulty values and arbitrary indirect caller discovery are outside this bounded conclusion.','All93 configured coin totals happen to agree between the three shipped difficulties; difficulty branch identity is established from original instructions and port source, not a distinguishable live data outcome.','Full campaign continuation remains stopped by current user scope.'],
 'inputs':inputs}
for path,wanted in inputs.items():assert sha(path)==wanted,path
output=Path('evidence/native/extra-unlock-source-review-20261026.json')
with output.open('x')as handle:json.dump(record,handle,indent=2);handle.write('\n')
print(json.dumps({'output':str(output),'sha256':sha(output),'counts':record['counts'],'inputs':len(inputs),'coinSums':record['metadata']['regularConfiguredCoinSumByDifficulty']}))
