"""Read retained pause-cue audio and clocks; no game access or state changes."""
import argparse, hashlib, json, wave
from pathlib import Path
import numpy as np
ap=argparse.ArgumentParser();ap.add_argument('capture',type=Path);args=ap.parse_args();base=args.capture
rp=base/'report.json';r=json.loads(rp.read_text());wp=base/'submenu-audio.wav'
with wave.open(str(wp)) as w:
 assert w.getsampwidth()==2
 rate=w.getframerate();a=np.frombuffer(w.readframes(w.getnframes()),'<i2').reshape(-1,w.getnchannels())
phases=[]
for p in r['pauseAudioPhases']:
 origin=p['start']['wall']-r['audio']['startWall'];end=p['end']['wall']-r['audio']['startWall']
 rows=[x for x in r['samples'] if p['start']['wall']<=x['wall']<=p['end']['wall']]
 def measure(lo,hi):
  z=a[round(lo*rate):round(hi*rate)]
  return {'startSeconds':lo,'endSeconds':hi,'frames':len(z),'nonzeroChannelSamples':int(np.count_nonzero(z)),'peakPCM':int(np.max(np.abs(z.astype(np.int32)),initial=0)),'rms':float(np.sqrt(np.mean((z.astype(np.float64)/32768)**2)))}
 phases.append({'name':p['name'],'startTick':p['start']['worldTick'],'endTick':p['end']['worldTick'],'distinctTicks':len(set(x['worldTick'] for x in rows)),'sampleRows':len(rows),'whole':measure(origin,end),'interior':measure(origin+.65,end-.25)})
result={'scope':__doc__,'captureCompleted':r.get('completed',False),'failure':r.get('failure'),'sampleRate':rate,'phases':phases,'cleanup':{k:r.get(k) for k in ['cleanupErrors','restored','driveLinksRestored','sinkRemoved','defaultSinkUnchanged','protectedAfter']},'limitations':['Phase origins use recorder-launch wall time; this is not an absolute audio latency measurement.','Nonzero PCM proves sound output, not source identity or perceptual mix parity; original function/asset references supply identity.','The capture holds the hero stationary and does not establish continuity of every environmental effect.'],'sources':{str(p):hashlib.sha256(p.read_bytes()).hexdigest() for p in [rp,wp,Path(__file__)]}}
with (base/'pause-cue-analysis.json').open('x') as f:json.dump(result,f,indent=2,allow_nan=False);f.write('\n')
print(json.dumps({'completed':result['captureCompleted'],'phases':phases},indent=2))
