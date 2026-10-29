"""Analyze retained native ordinary-pause audio; never launch/control the game."""
import argparse,hashlib,json,math,wave
from pathlib import Path
import numpy as np
from scipy.signal import correlate,resample_poly
ap=argparse.ArgumentParser();ap.add_argument('capture',type=Path);a=ap.parse_args();base=a.capture
report_path=base/'report.json';report=json.loads(report_path.read_text());audio_path=base/'submenu-audio.wav';source_path=Path('public/assets/audio/waves.win/stracks/1.adp.wav')
def read(path):
 with wave.open(str(path)) as w:
  assert w.getsampwidth()==2
  return np.frombuffer(w.readframes(w.getnframes()),'<i2').reshape(-1,w.getnchannels()).astype(np.float64)/32768,w.getframerate()
capture,rate=read(audio_path);source,srate=read(source_path);sr=8000
x=resample_poly(capture.mean(axis=1),sr//math.gcd(rate,sr),rate//math.gcd(rate,sr));y=resample_poly(source.mean(axis=1),sr//math.gcd(srate,sr),srate//math.gcd(srate,sr))
windows=[]
for phase in report['pauseAudioPhases']:
 # The capture launch wall time is approximate, so interior windows avoid all
 # transition boundaries; relative waveform offsets are separately measured.
 origin=phase['start']['wall']-report['audio']['startWall']
 for relative in ([.75,2.5] if phase['name']!='ordinary-pause' else [1.,3.,5.]):
  start=round((origin+relative)*sr);clip=x[start:start+2*sr];assert len(clip)==2*sr
  nonzero=int(np.count_nonzero(clip));rms=float(np.sqrt(np.mean(clip*clip)))
  if nonzero==0:
   windows.append({'phase':phase['name'],'captureSeconds':start/sr,'sourceSeconds':None,'sourceToCaptureOffsetSeconds':None,'correlation':None,'strongestOtherLagCorrelation':None,'peakMargin':None,'meetsDeclaredPeakCriterion':False,'nonzeroAnalysisSamples':0,'rms':0.,'classification':'exact digital silence; correlation undefined'})
   continue
  clip=clip-clip.mean();n=len(clip);prefix=np.concatenate(([0],np.cumsum(y)));power=np.concatenate(([0],np.cumsum(y*y)));energy=power[n:]-power[:-n]-(prefix[n:]-prefix[:-n])**2/n
  norms=np.sqrt(np.maximum(energy,1e-30)*np.dot(clip,clip));corr=correlate(y,clip,'valid',method='fft')/norms
  best=int(np.argmax(corr));other=corr.copy();other[max(0,best-sr):min(len(other),best+sr+1)]=-1;second=float(other.max());peak=float(corr[best]);
  windows.append({'phase':phase['name'],'captureSeconds':start/sr,'sourceSeconds':best/sr,'sourceToCaptureOffsetSeconds':(start-best)/sr,'correlation':peak,'strongestOtherLagCorrelation':second,'peakMargin':peak-second,'meetsDeclaredPeakCriterion':peak>=.9 and peak-second>=.1,'nonzeroAnalysisSamples':nonzero,'rms':rms})
phases=[]
for phase in report['pauseAudioPhases']:
 start,end=phase['start'],phase['end'];rows=[r for r in report['samples'] if start['monotonic']<=r['monotonic']<=end['monotonic']];phases.append({'name':phase['name'],'wallSeconds':end['wall']-start['wall'],'startTick':start['worldTick'],'endTick':end['worldTick'],'sampleRows':len(rows),'distinctTicks':len(set(r['worldTick']for r in rows)),'crossTickRows':sum(not r.get('sameTick',False)for r in rows),'maxObservationGapTicks':max([b['worldTick']-a['worldTick']for a,b in zip(rows,rows[1:])],default=0)})
offsets=[w['sourceToCaptureOffsetSeconds']for w in windows if w['sourceToCaptureOffsetSeconds'] is not None];spread=max(offsets)-min(offsets)
strong_before=[w for w in windows if w['phase']=='active-before' and w['meetsDeclaredPeakCriterion']]
strong_after=[w for w in windows if w['phase']=='active-resumed' and w['meetsDeclaredPeakCriterion']]
zeros=np.all(capture==0,axis=1);edges=np.diff(np.concatenate(([False],zeros,[False])).astype(int));silent=[{'startSeconds':int(b)/rate,'endSeconds':int(e)/rate,'durationSeconds':int(e-b)/rate}for b,e in zip(np.flatnonzero(edges==1),np.flatnonzero(edges==-1))if e-b>=rate/10]
phase=report['pauseAudioPhases'][1];lo=round((phase['start']['wall']-report['audio']['startWall']+1)*rate);hi=round((phase['end']['wall']-report['audio']['startWall']-1)*rate);interior=capture[lo:hi];pause_nonzero=int(np.count_nonzero(interior))
offset_shift=(strong_after[0]['sourceToCaptureOffsetSeconds']-strong_before[0]['sourceToCaptureOffsetSeconds'])if strong_before and strong_after else None
control_interval=report['keys'][-1]['before']['wall']-report['keys'][-2]['before']['wall']
classification='music suspension across ordinary pause; resumes prior source position' if offset_shift is not None and abs(offset_shift-control_interval)<.05 and pause_nonzero==0 else 'inconclusive; inspect retained window measurements'
result={'scope':__doc__,'capture':str(base),'sampleRates':{'capture':rate,'source':srate,'analysis':sr},'captureDurationSeconds':len(capture)/rate,'phases':phases,'windows':windows,'offsetSpreadSeconds':spread,'classification':classification,'sourceOffsetShiftSeconds':offset_shift,'requestedPauseToResumeSeconds':control_interval,'pauseInterior':{'startCaptureSeconds':lo/rate,'endCaptureSeconds':hi/rate,'sampleFrames':len(interior),'nonzeroChannelSamples':pause_nonzero},'exactSilentRuns':silent,'decisionBoundary':'Uses only independently accepted pre/post windows under the unchanged0.9correlation/0.1competing-lag margin criterion; ambiguous windows remain reported, not accepted. Digital silence has undefined correlation.50ms control-offset comparison accounts for command delivery/capture latency, not sample-exact timing.','physicalLatencyMeasured':False,'limits':['No browser audio comparison performed.','Window origins use approximate recording launch wall time; interior waveform matching measures relative music continuity, not absolute screen/speaker delay.','Same-tick process reads are not an atomic physics trace.','Music result does not establish continuity of each environmental/character effect.'],'sources':{str(p):hashlib.sha256(p.read_bytes()).hexdigest()for p in [report_path,audio_path,source_path,Path(__file__)]}}
out=base/'pause-audio-analysis.json'
with out.open('x') as f:json.dump(result,f,indent=2,allow_nan=False);f.write('\n')
print(json.dumps({'classification':result['classification'],'offsetSpreadSeconds':spread,'windows':windows,'phases':phases},indent=2))
