#!/usr/bin/env python3
"""Original4695f0 matched-input replay of unchanged-player late-death states.

This executes presentation only. Input clocks/pose are intentionally restored
from the separate component trace; it is not a full native death simulation.
"""
import hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE,UC_HOOK_MEM_WRITE
from unicorn.x86_const import UC_X86_REG_EIP,UC_X86_REG_ESI
from emulate_death_angel import context

def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def main():
 source='evidence/native/player-body-publication-player-before-20261026.json'
 destination=Path('evidence/native/player-body-publication-original-before-20261026.json')
 helper=Path(__file__).relative_to(Path.cwd())
 snapshot=Path('evidence/native/player-body-publication-original-helper-before-20261026.py')
 for p in [destination,snapshot]:
  if p.exists():raise RuntimeError(f'Immutable output exists: {p}')
 evidence=json.loads(Path(source).read_text())
 if evidence['status']!='complete':raise RuntimeError('Player prerequisite incomplete')
 for p,h in evidence['inputs'].items():
  if sha(p)!=h:raise RuntimeError(f'Changed player prerequisite input: {p}')
 exe='recovered-source/inputs/installed-kao.exe/kao.exe'
 paths=[str(helper),source,exe,'tools/native/emulate_death_angel.py','tools/native/emulate_particle_scheduler.py',
  'recovered-source/modules/installed-kao.exe/attempt-0003/export/assembly/004695f0.asm',
  'public/assets/models/charact/denis.win/output.bin.json','public/assets/models/charact/angel/output.bin.json']
 inputs={p:sha(p)for p in paths}
 if inputs[exe]!='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754':raise RuntimeError('Unexpected original')
 snapshot.write_bytes(helper.read_bytes())
 binary=Path(exe).read_bytes();hero=json.loads(Path(paths[-2]).read_text());angel=json.loads(Path(paths[-1]).read_text())
 ids={m['name'].lower():i for i,m in enumerate(hero['motions'])}
 report={'schema':1,'inputs':inputs,'scope':'Original4695f0 presentation only, matched to states earned by unchanged player on controlled finite floor. No native death/floor/graph route, game, campaign or GPU execution.',
  'boundary':'Reuses the unchanged death-angel context: loaded original model metadata, actual45ada0 observer; a09f0 returns0, audio I/O captured, unused GPU/draw interfaces captured. Clocks/pose/animation are fixture inputs restored before each4695f0 call, not claimed native-earned states.',
  'fpcw':'007f; trigonometric startup027f','bounds':{'callsPerCase':486,'cases':2,'automaticRetries':0,'callTimeoutSeconds':3,'instructionCapPerCall':1000000},'cases':[],'failures':[]}
 for c in evidence['cases']:
  out={'name':c['name'],'rows':[],'failure':None};report['cases'].append(out)
  try:
   u,put,word,call,fp,values,*_=context(binary,angel,hero)
   byte_count=0;instruction_count=0
   for line in Path(paths[5]).read_text().splitlines():
    fields=line.split('\t')
    if len(fields)<3:continue
    address=int(fields[0],16);data=bytes.fromhex(fields[1]);assert bytes(u.mem_read(address,len(data)))==data
    byte_count+=len(data);instruction_count+=1
   out['publicationCodeIdentity']={'instructions':instruction_count,'bytes':byte_count,'allExact':True}
   writes=[];raw=[];executing=False
   def code(uc,address,size,user):
    if executing and address==0x4696f6:raw.append(uc.reg_read(UC_X86_REG_ESI))
   def write(uc,access,address,size,value,user):
    if executing and address<0x566058 and address+size>0x56602c:writes.append({'pc':f'{uc.reg_read(UC_X86_REG_EIP):08x}','address':f'{address:08x}','size':size,'value':value})
   u.hook_add(UC_HOOK_CODE,code);u.hook_add(UC_HOOK_MEM_WRITE,write)
   for r in c['rows']:
    live=r['live'];a=r['angel']
    for address,value in [(0x557d3c,r['tick']),(0x566b40,r['phase']),(0x565a84,r['lastDamageTick']),
     (0x56621c,r['noHurtTime']),(0x565c64,r['deathTicks']),(0x578d7c,r['deathMode']),
     (0x5660a4,ids[live['sourceAnimation']]),(0x5660ac,ids[live['animation']]),
     (0x578d08,live['sourceFrame']),(0x578d0c,live['targetFrame']),(0x566b70,live['blendFrames']),(0x578d18,live['blendProgress']),
     (0x578d78,int(a['active'])),(0x578d68,a['frame'])]:put(address,value)
    fp(0x578d24,*[r['position'][k]for k in ['x','y','z']]);u.mem_write(0x578d1c,struct.pack('<3H',r['pitch'],r['yaw'],r['roll']))
    fp(0x578d38,*[a['position'][k]for k in ['x','y','z']]);u.mem_write(0x578d30,struct.pack('<3H',0,a['yawUnits'],0))
    writes.clear();raw.clear();executing=True
    try:call(0x4695f0)
    finally:executing=False
    body={'position':dict(zip(['x','y','z'],values(0x56602c,3))),
     'sourceAnimation':hero['motions'][word(0x566044)]['name'].lower(),'sourceFrame':word(0x566040),
     'animation':hero['motions'][word(0x56604c)]['name'].lower(),'targetFrame':word(0x566048),
     'blendProgress':word(0x566050),'blendFrames':word(0x566054)}
    original_alpha=u.mem_read(0x566058,1)[0];published=bool(writes)
    row={'tick':r['tick'],'deathTicks':r['deathTicks'],'lastDamageTick':r['lastDamageTick'],'mode':r['deathMode'],
     'rawBodyFade':raw[0]if raw else None,'originalAlpha':original_alpha,'portAlpha':a['heroAlpha'],
     'originalPublished':published,'portPublished':r['bodyPublished'],'publicationDiffers':published!=r['bodyPublished'],
     'nativeBody':body,'bodyValueDifferences':[k for k,v in body.items()if r['completedDraw'][k]!=v],'writes':writes.copy()}
    out['rows'].append(row)
    assert original_alpha==a['heroAlpha'],'Rendered opacity mismatch is outside this isolated gate proposal'
   out['status']='complete'
   out['publicationDifferences']=[r for r in out['rows']if r['publicationDiffers']]
   out['bodyValueDifferenceRows']=sum(bool(r['bodyValueDifferences'])for r in out['rows'])
  except Exception as e:
   out['status']='failed';out['failure']={'type':type(e).__name__,'message':str(e)};report['failures'].append({'case':c['name'],**out['failure']})
 report['inputsUnchanged']=all(sha(p)==h for p,h in inputs.items());report['status']='complete'if not report['failures']and report['inputsUnchanged']else'failed'
 destination.write_text(json.dumps(report,indent=2)+'\n')
 print(json.dumps({'status':report['status'],'path':str(destination),'sha256':sha(destination),'cases':[{'name':c['name'],'status':c['status'],'rows':len(c['rows']),'differences':len(c.get('publicationDifferences',[])),'bodyValueDifferenceRows':c.get('bodyValueDifferenceRows'),'failure':c['failure']}for c in report['cases']]}))
 if report['status']!='complete':raise SystemExit(1)
if __name__=='__main__':main()
