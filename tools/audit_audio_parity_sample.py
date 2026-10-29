"""Read-only shipped/prepared asset audit; writes only its evidence manifest."""
import hashlib,json,math,re,struct,wave
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def read(p):return json.loads((ROOT/p).read_text())
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
selection=read('evidence/audio-parity-sample-20261025.json')
manifest=read('public/assets/manifest.json')
assets={a['source'][10:-4].lower():a for a in manifest['audio'] if a['source'].startswith('waves.win/') and a['source'].endswith('.wav')}
rows={};issues=[]
def asset(sample):
 if sample in rows:return sample
 a=assets.get(sample)
 if not a:issues.append({'kind':'missing manifest sample','sample':sample});return sample
 row=dict(a);p=ROOT/('public'+a['url']);q=ROOT/('dist'+a['url'])
 row.update(exists=p.is_file(),distExists=q.is_file())
 if p.is_file():
  row['sha256']=digest(p);row['distMatches']=q.is_file() and row['sha256']==digest(q)
  try:
   with wave.open(str(p))as w:row['actualPCM']={'rate':w.getframerate(),'channels':w.getnchannels(),'frames':w.getnframes(),'bits':w.getsampwidth()*8}
   expected=(a['sampleRate'],a['channels'],a['samples']);actual=(row['actualPCM']['rate'],row['actualPCM']['channels'],row['actualPCM']['frames'])
   if actual!=expected:issues.append({'kind':'PCM metadata mismatch','sample':sample,'expected':expected,'actual':actual})
  except Exception as e:issues.append({'kind':'invalid WAV','sample':sample,'error':str(e)})
 if not row['exists']or not row.get('distMatches'):issues.append({'kind':'missing or divergent built audio','sample':sample})
 rows[sample]=row;return sample
scenes=[]
for name in selection['levels']+selection['bosses']:
 p=ROOT/f'public/assets/scenes/{name}.json';d=json.loads(p.read_text());spawn=d['spawn']['position'];listener=[v+(100 if i==1 else 0)for i,v in enumerate(spawn)]
 track=next(a for a in manifest['audio']if a['source'].endswith('/'+d['config']['sound_track']+'.adp'))
 # Music is ADP-decoded PCM, unlike byte-preserved effect WAVs.
 music=dict(track);mp=ROOT/('public'+track['url']);music['sha256']=digest(mp);music['distMatches']=music['sha256']==digest(ROOT/('dist'+track['url']))
 with wave.open(str(mp))as w:music['actualPCM']={'rate':w.getframerate(),'channels':w.getnchannels(),'frames':w.getnframes(),'bits':w.getsampwidth()*8}
 if not music['distMatches']:issues.append({'kind':'built music divergence','scene':name})
 zones=[]
 for i,z in enumerate(d['zones']):
  if z['sample']<0:continue
  sample=asset(d['ambientSamples'][z['sample']]['name'].lower());distance=math.sqrt(sum(max(z['min'][k]-v,0,v-z['max'][k])**2 for k,v in enumerate(listener)))
  zones.append({'index':i,'object':'z_'+z['name'].lower(),'sampleIndex':z['sample'],'sample':sample,'type':z['type'],'nativeAutoPlay':bool(z['type']&16),'min':z['min'],'max':z['max'],'spawnListenerDistanceToBounds':distance,'nominalSpawnVolume':max(0,1-distance/700),'nominalRangeCaveat':'Zone constructor retains previous emitter near/far residue; distance<=700 estimate assumes fresh zero-range slot. Inside zone volume is1 independent of residue.'})
 soundObjects=[]
 for sound in d['soundObjects']:
  soundObjects.append({**sound,'sample':asset(sound['sample'])})
 objnames={s['object']for s in soundObjects}|{z['object']for z in zones}
 triggers=[]
 for script,text in d['scripts'].items():
  lines=text.splitlines()
  for i,line in enumerate(lines):
   for match in re.finditer(r'([aozx]_[\w.$-]+)\.(vPlaySound|vStopSound)\s*\(([^)]*)\)',line,re.I):
    obj=match[1].lower();triggers.append({'script':script,'line':i+1,'object':obj,'method':match[2],'ignoredLegacyArgument':match[3],'text':line.strip(),'precedingContext':lines[max(0,i-3):i]})
    if obj not in objnames:issues.append({'kind':'unresolved script sound object','scene':name,'object':obj})
 modelSources={'charact/denis.win/output.bin'}|{'objects/'+x['model'].lower()+'/output.bin'for x in d['proxies']}|{'charact/'+e['id']+'/output.bin'for e in d['enemies']if e.get('enabledWin')and e['id']!='none'}
 models=[]
 for source in sorted(modelSources):
  info=manifest['models'].get(source)
  if not info:issues.append({'kind':'missing model','scene':name,'model':source});continue
  modelp=ROOT/('public'+info['url']);model=json.loads(modelp.read_text());cues=model.get('soundEvents',[])
  for c in cues:asset(c['sample'])
  if cues or model.get('soundWarnings'):models.append({'source':source,'url':info['url'],'sha256':digest(modelp),'soundEvents':cues,'nativeSkippedWarnings':model.get('soundWarnings',[])})
 nearest=[]
 for e in d['enemies']:
  if not e.get('enabledWin')or not(e['difficultyMask']&2):continue
  initial=e['path'][0]if e['path']else e['position'];nearest.append({'id':e['id'],'name':e['enemyname'],'pathStart':initial,'pathStartDistance':math.dist(initial,spawn),'placementCenterDistance':math.dist(e['position'],spawn)})
 nearest.sort(key=lambda e:e['pathStartDistance'])
 scenes.append({'scene':name,'source':d['source'],'sceneSha256':digest(p),'distSceneMatches':digest(p)==digest(ROOT/f'dist/assets/scenes/{name}.json'),'spawn':d['spawn'],'music':music,'authoredDsp':d['config'].get('dsp_effect'),'dspEvidence':'43ebc0 ->49ff80;49ff80 returns immediately in the shipped Windows executable','ambientZones':zones,'soundObjects':soundObjects,'scriptSoundTriggers':triggers,'modelSoundEvents':models,'nearestEnabledNormalEnemies':nearest[:4],'boundedActions':['After opening settles, remain stationary5–10s for music/ambient baseline.','On a confirmed stable spawn floor, tap punch(ControlLeft), tail(AltLeft), jump(Space) with time to settle; no traversal required.','Optional one checkpoint(Enter) produces nonpositional engine/flaga; consumes only isolated fixture checkpoint.'],'actionCaveat':'These are source-grounded candidate actions, not tested routes. Observe health/death/fall and stop if unsafe. Boss movement can alter source mix without player input.'})
for sample in ['engine/flaga','engine/impact','engine/push','engine/prad','charact/capatack','charact/100tonz','engine/enter','engine/punch']:asset(sample)
result={'scope':'Six preselected scenes, source/converted asset audit only. No browser/Wine or sound playback. Does not claim audible parity or safe route execution.','selection':'evidence/audio-parity-sample-20261025.json','nativeExeSha256':'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754','scenes':scenes,'effectAssets':rows,'assetIssues':issues,'mixRules':{'listener':'Gameplay hero position+100Y and original yaw; coordinate reflection applied once.44bd30/44bdd0.','music':'4070e0: master *10**(trunc(-10000*(1-musicSlider)**2.5)/2000); explicit zero slider mutes; supplied ADP decoded44100Hz stereo.','effects':'49fe20 g=0 below slider.1 else.2+.8*slider;49df90 hundredthdB=trunc(-10000*(1-g*rawSpatialVolume)**2.5), then master gain.','pointSpatial':'Linear near/far; rear multiplier minimum.9; allocated duplicate copies attenuate2% each; angular/distance pan attenuates one channel, not equal-power panner.','zoneSpatial':'No pan. Inside volume1 before user volume; outside falls over far+700. Reused native zone slot retains prior ranges.','pitch':'49de80 trunc(float32(float32(pitch)*22050))/22050 playback ratio.22050 is pitch reference only; preserve suppliedWAV/device output rates. No per-scene pitch override in these six scripts.','looping':'Original smpl flag selects whole-buffer loop; each newly allocated zone uses process offsetBytes=((counter&3)*512+counter%20)*4, counter increments. Comparison must account for process/reset history.','animation':'45ada0 target animation during blend, source otherwise; floor/wrap frame; one active one-shot per actor replaces predecessor. Proxy360/1200; hero0/100000.','genericProducerSamples':{'jump':'charact/jump4; jmp1 frame0','punch':'charact/fist; fire1m frames0/7','tail':'charact/attack2 frame1 and charact/den_land frame15','checkpoint':'engine/flaga nonpositional','landing':'engine/impact positional near512/far1024; NoGndX exit volume min(noGndFrames*.1,1)','boss2':'walk kapstep frames20/40; attack1 kapmach25; attack2b hak1,heyho53,kapmach62; contact capatack nonpositional','boss3':'fly/takeoff charact/fly frame5; dive electrical engine/prad through sharedclass10 producer; Normal attackDelay2000ticks (~16s) before dive'}} ,'nativeProof':{'zoneAutoplay':'evidence/native/pseudocode/004a8810.c (sample>=0,type bit0x10); called by00443340.c after49e9d0 and objectreset','proxyDistances':'004564b0.c line118 calls45b020 with43b40000/44960000 (360/1200);45b020 writes+0c/+10','dspNoop':'0043ebc0.c calls0049ff80.c, which returns immediately'},'sourceCorrections':{'before':'evidence/audio-parity-source-before-20261025.json','files':{p:digest(ROOT/p)for p in ['src/game/sound-events.js','src/main.js']},'details':['Zone descriptors now set autoPlay iff type&0x10; existing one-time activate and native full-reset startAutoPlay hooks remain. Active id prevents script/autoplay duplicates; checkpoint replay path does not newly start zones.','Main proxy-actor animation path calls proxyAnimation with360/1200; hero, enemy, film and authored named-object sound ranges remain unchanged.']},'focusedChecks':{'command':'node --test tests/audio-parity-scene-start.test.js tests/sound-events.test.js','passed':16,'failed':0},'runtimeStatus':'Source-only pending parent build and native/browser capture; immutable xkOLjxtO unchanged.'}
out=ROOT/'evidence/audio-parity-inventory-20261025.json';out.write_text(json.dumps(result,indent=2)+'\n');print(json.dumps({'output':str(out),'scenes':len(scenes),'effectSamples':len(rows),'issues':issues,'zoneCounts':{s['scene']:len(s['ambientZones'])for s in scenes}}))
