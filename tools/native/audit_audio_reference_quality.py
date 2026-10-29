"""Offline-only audit of retained native audio references; no runtime access."""
import argparse,hashlib,json,math,re,struct,wave
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
ap=argparse.ArgumentParser();ap.add_argument('output',type=Path);args=ap.parse_args()
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(p):return json.loads(p.read_text())
indexes=[ROOT/'evidence/native/audio-sample32-index-20261025.json',ROOT/'evidence/native/audio-music-only-followup-20261025.json']
verified=[];mismatches=[]
for index in indexes:
 for name,expected in load(index)['files'].items():
  p=ROOT/name;actual=digest(p) if p.is_file() else None
  row={'path':name,'expectedSha256':expected['sha256'],'actualSha256':actual,'index':str(index.relative_to(ROOT))}
  (verified if actual==expected['sha256'] else mismatches).append(row)
# The shared capture source legitimately changed for --music-only. Every
# successful capture retains its own exact executed capture-source.py.
expected_mutations={'tools/native/capture_audio_sample32.py'}
assert all(x['path']in expected_mutations for x in mismatches),mismatches
selection=load(ROOT/'evidence/audio-parity-sample-20261025.json')
fixtures=load(ROOT/'evidence/native/audio-parity-fixtures-20261025/manifest.json')['records']
fixture_by_scene={r['scene']:r for r in fixtures}
for r in fixtures:
 b=(ROOT/r['path']).read_bytes();assert digest(ROOT/r['path'])==r['sha256'] and len(b)==r['bytes']
 assert b[:16]==b'[kao] Save Game\n' and sum(struct.unpack('<'+'I'*(len(b)//4),b))&0xffffffff==0
 assert struct.unpack_from('<H',b,22)[0]==r['index'] and struct.unpack_from('<HBB',b,28)==(0,1,3)
labels=['audio-sample32-menu-20261025-a','audio-sample32-level17-20261025-b']+[f'audio-sample32-{s.replace(".","")}-20261025-a'for s in [*selection['levels'][1:],*selection['bosses']]]+[f'audio-sample32-{s}-music-20261025-a'for s in ['level29','boss02']]
records=[];sources={}
for label in labels:
 base=ROOT/'evidence/reference'/label;rp=base/'report.json';r=load(rp)
 assert r['completed'] and all(r['checks'].values()) and not r['cleanupErrors']
 assert r['protectedBefore']['allUnchanged'] and r['protectedAfter']['allUnchanged'] and len(r['protectedAfter']['files'])==21
 assert all(r['restored'].values()) and all(r[k]for k in ['driveLinksRestored','sinkRemoved','defaultSinkUnchanged'])
 assert r['gameMemory']=='O_RDONLY only'
 cp=r['colorProof'];assert cp['requested']=='D3D9Format::X8R8G8B8' and cp['actual']=='VK_FORMAT_B8G8R8A8_UNORM' and digest(base/'d7vk.log')==cp['sha256']
 cfg=ROOT/'.local/reference'/f'{label}-backup'/'kao.ini';text=cfg.read_text();settings={key:re.search(r'^\s*'+key+r'\s*=\s*(\S+)',text,re.M).group(1)for key in ['Width','Height','BPP','Rate','Stereo','BPS']}
 assert settings=={'Width':'640','Height':'480','BPP':'32','Rate':'22050','Stereo':'1','BPS':'16'}
 scene=r['scene'];fixture=r.get('fixture')
 if fixture:
  assert fixture==fixture_by_scene[scene]
  frame=next(x for x in r['frames']if x['file']=='fixture-map.png');assert frame['selectedMapLevel']==fixture['index']
  entry=next(x for x in r['frames']if x['file']=='scene-entry.png');assert entry['scene']==scene and entry['coins']==0 and entry['lives']==3
 else:assert scene=='menu'
 phase_rows=[]
 for p in r['audioPhases']:
  rows=[x for x in r['samples']if p['start']['wall']<=x['wall']<=p['end']['wall']]
  assert rows and all(x['scene']==scene and x['mode']==[640,480,32]for x in rows)
  if scene!='menu':assert all(x['playing'] and not x['menuVisible'] and x['health']>0 and x['lives']==3 for x in rows)
  phase_rows.append({'name':p['name'],'ticks':[p['start']['worldTick'],p['end']['worldTick']],'healthRange':[min(x['health']for x in rows),max(x['health']for x in rows)],'mixerReads':len(rows),'crossTickMixerReads':sum(not x['mixerSameTick']for x in rows),'volumes':sorted({(x['musicVolume'],x['effectsVolume'])for x in rows}),'effectFormat':sorted({(x['mixer']['effectRate'],x['mixer']['effectBits'])for x in rows})})
 def unity(x):return not x['mute'] and all(v['value']==65536 for v in x['volume'].values())
 g=r.get('routingGainAtCapture');stream_unity=all(unity(x)for x in (g['streams']if g else [x for group in r['routingSamples']for x in group]));assert stream_unity
 if g:assert unity(g['sink'])
 with wave.open(str(base/'submenu-audio.wav'))as w:
  assert (w.getframerate(),w.getnchannels(),w.getsampwidth())==(48000,2,2)
  wav={'rate':w.getframerate(),'channels':w.getnchannels(),'bits':16,'frames':w.getnframes()}
 track=load(ROOT/f'public/assets/scenes/{scene}.json')['config']['sound_track'];sp=ROOT/f'public/assets/audio/waves.win/stracks/{track}.adp.wav'
 with wave.open(str(sp))as w:source_format={'rate':w.getframerate(),'channels':w.getnchannels(),'bits':w.getsampwidth()*8,'frames':w.getnframes()}
 sources[str(sp.relative_to(ROOT))]={'sha256':digest(sp),**source_format}
 records.append({'label':label,'reportSha256':digest(rp),'waveSha256':digest(base/'submenu-audio.wav'),'scene':scene,'syntheticFixture':bool(fixture),'fixtureSha256':fixture['sha256']if fixture else None,'sourceTrack':track,'nativeLauncherSettings':settings,'launcherBackupSha256':digest(cfg),'logicalDisplay':[640,480,32],'wrapperOutput':[2560,1440],'privateStreamUnityProven':stream_unity,'privateSinkUnityProven':bool(g),'ownedStreamPidsMatch':all(str(x['properties'].get('application.process.id'))==str(r['process']['pid'])for x in (g['streams']if g else [x for group in r['routingSamples']for x in group])),'wav':wav,'phases':phase_rows,'cleanupAnd21OriginalChecksPass':True,'captureSourceSha256':digest(base/'capture-source.py'),'observerSourceStatus':'reconstructed, pre-run hash unavailable'if scene=='menu'else'captured before launch','observerSourceSha256':digest(base/('audio-mixer-observer-reconstructed.py'if scene=='menu'else'audio-mixer-observer.py'))})
failed=ROOT/'evidence/reference/audio-sample32-level17-20261025-a/report.json';fr=load(failed);assert not fr.get('completed') and fr['failure']=='AssertionError()' and not fr['cleanupErrors'] and all(fr['restored'].values()) and fr['protectedAfter']['allUnchanged']
result={'scope':__doc__,'completeSuccessfulCaptures':len(records),'selectionDefinitionSha256':digest(ROOT/'evidence/audio-parity-sample-20261025.json'),'retainedFileHashesVerified':len(verified),'unexpectedHashMismatches':[],'expectedMutableToolMismatches':mismatches,'records':records,'sourceMusic':sources,'failedAttempt':{'report':str(failed.relative_to(ROOT)),'sha256':digest(failed),'cause':'Expected player lives before gameplay initialization; selected map16 was correct. Fixed guard only, unchanged fixture.','restorationPassed':True},'qualityCaveats':[
'Menu fresh private sink gain was not captured; owned Wine stream unity was. Do not upgrade this to two-boundary unity proof.',
'Menu nominal zero is6.705522537231445e-7, half0.5000004768371582; scene endpoints are exact0/1.',
'Unity50bdd0 float0xffc00000 is indefiniteNaN, not observed DirectSound output gain. Raw menu JSON retainsNaN; sanitized derived view usesnull.',
'Menu imported observer source reconstructed afterrun, not independently pre-run hashed; later eight captures retain exact observer bytes.',
'Boss2 andBoss3 naturally take damage; no death/retry/lifeloss. Boss3 punch key has noobserved fist physicalbuffer, so cannot be called anaccepted punch.',
'Mixer observations are asynchronous; cross-tick counts retained perphase.',
'Waveform origins use recorder-launch walltime, not measured display/speaker latency.',
'Nine captures use same frozen six-scene selection; additionalLevel29/Boss2 windows isolate music only because mixedfits were ambiguous/clipped.',
'Different original/browser seeds,timing andunrestrictedbrowser source/outputrates preclude universal sample-identical fullmix claims.',
'All starts are syntheticfixtures orordinarymainmenu; no earnedcampaign/bossvictory/wholegame/devicecoverage inferred.'], 'pendingReferenceGaps':['Menu private-sink volume lacks independent recordedproof; relativefull/half fits remainusable.', 'No physicalspeaker latency or matchedseed fullfightaudio comparison; those are outside this boundedcapture task.'], 'auditScriptSha256':digest(Path(__file__).resolve())}
with args.output.open('x')as f:json.dump(result,f,indent=2,allow_nan=False);f.write('\n')
print(json.dumps({'successes':len(records),'verifiedHashEntries':len(verified),'expectedMutableToolMismatches':mismatches,'output':str(args.output)},indent=2))
