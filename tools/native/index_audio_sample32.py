"""Summarize retained native audio captures without accessing live processes."""
import argparse,hashlib,json,wave
from pathlib import Path
ap=argparse.ArgumentParser();ap.add_argument('output',type=Path);args=ap.parse_args()
root=Path(__file__).resolve().parents[2];sample=json.loads((root/'evidence/audio-parity-sample-20261025.json').read_text())
labels=['audio-sample32-menu-20261025-a','audio-sample32-level17-20261025-b']+[f'audio-sample32-{s.replace(".","")}-20261025-a' for s in [*sample['levels'][1:],*sample['bosses']]]
records=[];files={}
for label in labels:
 base=root/'evidence/reference'/label;rp=base/('report-standard-json.json' if 'menu' in label else 'report.json');r=json.loads(rp.read_text());assert r.get('completed') and not r['cleanupErrors']
 phases=[]
 for p in r['audioPhases']:
  rows=[v for v in r['samples'] if p['start']['wall']<=v['wall']<=p['end']['wall']]
  names={s['id']:s['name']for v in rows for s in v['mixer']['samples']}
  physical={s['sampleId']for v in rows for s in v['mixer']['physical']}
  phases.append({'name':p['name'],'startTick':p['start']['worldTick'],'endTick':p['end']['worldTick'],'startSecondsApprox':p['start']['wall']-r['audio']['startWall'],'endSecondsApprox':p['end']['wall']-r['audio']['startWall'],'startPosition':p['start']['position'],'endPosition':p['end']['position'],'healthRange':[min(v['health']for v in rows),max(v['health']for v in rows)],'musicSlider':p['start']['musicVolume'],'effectsSlider':p['start']['effectsVolume'],'physicalSamples':sorted(names[i]for i in physical),'observations':len(rows),'crossTickMixerReads':sum(not v['mixerSameTick']for v in rows)})
 wavepath=base/'submenu-audio.wav'
 with wave.open(str(wavepath)) as w:audio={'sampleRate':w.getframerate(),'channels':w.getnchannels(),'sampleWidthBytes':w.getsampwidth(),'frames':w.getnframes(),'durationSeconds':w.getnframes()/w.getframerate()}
 scene=r['scene'];config=json.loads((root/f'public/assets/scenes/{scene}.json').read_text())['config']
 records.append({'label':label,'scene':scene,'fixture':r.get('fixture'),'track':config.get('sound_track'),'report':str(rp.relative_to(root)),'wave':str(wavepath.relative_to(root)),'audio':audio,'phases':phases,'routingGainExplicit':bool(r.get('routingGainAtCapture')),'cleanup':{k:r[k]for k in ['restored','driveLinksRestored','sinkRemoved','defaultSinkUnchanged','cleanupErrors']},'protectedOriginalsUnchanged':r['protectedAfter']['allUnchanged']})
 for p in base.iterdir():
  if p.is_file():files[str(p.relative_to(root))]={'bytes':p.stat().st_size,'sha256':hashlib.sha256(p.read_bytes()).hexdigest()}
for p in [root/'evidence/audio-parity-sample-20261025.json',*sorted((root/'evidence/native/audio-parity-fixtures-20261025').glob('*')),root/'tools/native/prepare_audio_sample_fixtures.mjs',root/'tools/native/capture_audio_sample32.py',root/'tools/native/audio_mixer_observer.py',Path(__file__).resolve()]:
 if p.is_file():files[str(p.relative_to(root))]={'bytes':p.stat().st_size,'sha256':hashlib.sha256(p.read_bytes()).hexdigest()}
result={'scope':'Frozen random sample native32 menu +4normal levels+2bosses. Synthetic starts, no earned progression; read-only mixer samples and ordinary keys. No browser comparison pass claim.','sampleDefinition':'evidence/audio-parity-sample-20261025.json','records':records,'failedAttempts':[{'path':'evidence/reference/audio-sample32-level17-20261025-a/report.json','reason':'Map selected16 correctly; harness prematurely expected initialized player lives3 while still on map. Corrected guard verifies inventory after actual gameplay entry. No fixture/product change.'}],'limits':['48kHz stereo private-monitor capture is not physical speaker latency.','Phase origins use recorder launch wall time; waveform alignment must estimate capture latency.','RNG seeds and native menu time differ across launches; compare source identities/phases rather than inventing exact sample alignment.','Mixer read brackets can cross ticks; cross-tick rows are counted.','First menu nominal0 is6.705522537231445e-7; half is0.5000004768371582.','First menu raw report retains NaN float and sanitized view uses null; physical output cannot be inferred from that value.','Menu owned stream unity is recorded, but its newly-created null sink gain was not explicitly recorded. All six scene captures enforce and record own sink/stream unity.','Original configured effects22,050Hz interpretation differs intentionally from unrestricted browser/device output.','Simple jump/punch keys do not prove an attack accepted or heard; mixer sample identity is retained for that determination.'],'files':files}
with args.output.open('x')as f:json.dump(result,f,indent=2,allow_nan=False);f.write('\n')
print(json.dumps({'records':len(records),'hashedFiles':len(files),'output':str(args.output)}))
