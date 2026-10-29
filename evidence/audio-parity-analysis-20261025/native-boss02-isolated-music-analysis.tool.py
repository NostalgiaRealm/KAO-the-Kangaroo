#!/usr/bin/env python3
"""Offline source-referenced audio analysis. Never launches a player or capture.

Inputs are an explicit JSON manifest; all paths are relative to that manifest.
Gain claims require accepted isolated-source windows. Mixed residuals include
unmodelled effects, DSP, resampling and alignment error, not effects alone.
"""
import argparse,hashlib,json,math
from pathlib import Path
import numpy as np
import soundfile as sf
from scipy.signal import correlate,resample_poly,welch

CRITERIA={'gainToleranceDb':.5,'minimumCorrelation':.9,'minimumCompetingLagMargin':.05,
          'coarseRate':8000,'fitRate':48000,'competingLagExclusionSeconds':.5,
          'fineSearchSeconds':.006,'windowSeconds':2.,
          'scope':'Fixed before capture analysis. Only isolated-music/isolated-effect comparisons can satisfy gain parity; mixed-music fits are diagnostic. No unmatched mix RMS parity claim.'}
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def db(v):return float(20*np.log10(v)) if v>0 else None
def rms(x):return float(np.sqrt(np.mean(x*x))) if x.size else 0.
def resample(x,old,new):
 g=math.gcd(old,new);return resample_poly(x,new//g,old//g,axis=0) if old!=new else x
class AudioFiles:
 def __init__(self):self.data={};self.info={}
 def load(self,path):
  path=path.resolve()
  if path not in self.data:
   x,rate=sf.read(path,dtype='float64',always_2d=True)
   if x.shape[1]>2:raise ValueError(f'Only mono/stereo admitted: {path}')
   if not np.isfinite(x).all():raise ValueError(f'Nonfinite audio: {path}')
   self.data[path]=(x,rate);self.info[str(path)]={'sha256':sha(path),'rate':rate,'channels':x.shape[1],'frames':len(x)}
  return self.data[path]
def mono(x):return x.mean(axis=1)
def normalized_match(haystack,needle):
 """All valid zero-mean Pearson correlations; no padding/edge partial matches."""
 n=len(needle)
 if n>len(haystack) or n<16:raise ValueError('Insufficient alignment samples')
 needle=needle-needle.mean();power=float(needle@needle)
 if power<1e-20:raise ValueError('Silent reference/alignment window')
 s=np.r_[0.,np.cumsum(haystack)];q=np.r_[0.,np.cumsum(haystack*haystack)]
 energy=np.maximum(q[n:]-q[:-n]-(s[n:]-s[:-n])**2/n,0)
 return correlate(haystack,needle,mode='valid',method='fft')/np.sqrt(np.maximum(energy*power,1e-30))
def best_peak(corr,rate,period=None):
 idx=int(np.argmax(corr));other=corr.copy();d=round(CRITERIA['competingLagExclusionSeconds']*rate)
 centers=[idx] if period is None else [idx+k*round(period*rate) for k in range(-math.ceil(len(corr)/(period*rate)),math.ceil(len(corr)/(period*rate))+1)]
 for center in centers:
  if center+d>=0 and center-d<len(other):other[max(0,center-d):min(len(other),center+d+1)]=-np.inf
 second=float(np.max(other));second=None if not math.isfinite(second) else second
 return idx,float(corr[idx]),second,None if second is None else float(corr[idx]-second)
def bands(x,rate):
 freq,power=welch(x,fs=rate,nperseg=min(4096,len(x)),axis=0)
 out={}
 for lo,hi in [(0,250),(250,1000),(1000,4000),(4000,12000),(12000,24000)]:
  mask=(freq>=lo)&(freq<min(hi,rate/2+.001));out[f'{lo}-{hi}Hz']=float(np.sum(power[mask],axis=0).mean()*(freq[1]-freq[0])) if np.any(mask) else 0.
 return out
def fit_pair(reference,captured,rate):
 if reference.shape[1]==1 and captured.shape[1]==2:reference=np.repeat(reference,2,axis=1)
 if captured.shape[1]==1 and reference.shape[1]==2:reference=mono(reference)[:,None]
 n=min(len(reference),len(captured));reference=reference[:n];captured=captured[:n]
 x=reference-reference.mean(axis=0);y=captured-captured.mean(axis=0);den=float(np.sum(x*x))
 if den<1e-20:raise ValueError('Silent source fit')
 gain=float(np.sum(x*y)/den);residual=y-gain*x
 corr=float(np.sum(x*y)/math.sqrt(max(den*float(np.sum(y*y)),1e-30)))
 channels=[float(np.sum(a*b)/max(float(a@a),1e-30)) for a,b in zip(x.T,y.T)]
 source_bands,capture_bands,residual_bands=bands(x,rate),bands(y,rate),bands(residual,rate)
 band_delta={key:float(10*np.log10(capture_bands[key]/value)) if value>0 and capture_bands[key]>0 else None for key,value in source_bands.items()}
 return {'gain':gain,'gainDb':db(gain),'channelGains':channels,'correlation':corr,'sourceRms':rms(x),'captureRms':rms(y),'residualRms':rms(residual),'sourceDbfs':db(rms(x)),'captureDbfs':db(rms(y)),'residualDbfs':db(rms(residual)),'residualToCaptureDb':db(rms(residual)/max(rms(y),1e-30)),
         'captureClippedFraction':float(np.mean(np.abs(captured)>=.9999)), 'sourceBandPower':source_bands,'captureBandPower':capture_bands,'residualBandPower':residual_bands,'captureMinusSourceBandDb':band_delta}
def analyze_window(source,srate,capture,crate,start,end,kind,loop=False,source_hint=None):
 if not 0<=start<end<=len(capture)/crate:raise ValueError(f'Capture window out of range: {start}..{end}')
 coarse=CRITERIA['coarseRate'];fine=CRITERIA['fitRate'];phase=capture[round(start*crate):round(end*crate)]
 source_duration=len(source)/srate
 # Long-track path: locate a complete recording window inside the source.
 long=loop or len(source)/srate>=end-start
 if loop:search=np.tile(source,(math.ceil((end-start+.02)/source_duration)+1,1))
 else:search=source
 x=resample(search,srate,coarse);y=resample(phase,crate,coarse)
 search_origin=0.
 if source_hint is not None and long:
  lo=max(0.,float(source_hint)-.25);hi=min(len(x)/coarse,float(source_hint)+.25+end-start)
  search_origin=round(lo*coarse)/coarse;x=x[round(lo*coarse):round(hi*coarse)]
 if long:corr=normalized_match(mono(x),mono(y))
 else:corr=normalized_match(mono(y),mono(x))
 idx,peak,second,margin=best_peak(corr,coarse,source_duration if loop else None)
 if long:source_start=search_origin+idx/coarse;capture_start=start;duration=end-start
 else:source_start=0.;capture_start=start+idx/coarse;duration=source_duration
 # Refine only a few milliseconds around the coarse lag, retaining all source channels.
 if long:
  lo=max(0.,source_start-CRITERIA['fineSearchSeconds']);hi=min(len(search)/srate,source_start+duration+CRITERIA['fineSearchSeconds'])
  # Keep the polyphase origin on the full source's output grid. Cropping
  # at an arbitrary source sample introduces a fractional phase/gain bias.
  quantum=srate//math.gcd(srate,fine);first=(math.floor(lo*srate)//quantum)*quantum
  ref=resample(search[first:round(hi*srate)],srate,fine);cap=resample(phase,crate,fine)
  n=min(len(cap),round(duration*fine));cap=cap[:n]
  score=normalized_match(mono(ref),mono(cap));delta=int(np.argmax(score));ref=ref[delta:delta+n];source_start=first/srate+delta/fine
 else:
  lo=max(start,capture_start-CRITERIA['fineSearchSeconds']);hi=min(end,capture_start+duration+CRITERIA['fineSearchSeconds'])
  cap=resample(capture[round(lo*crate):round(hi*crate)],crate,fine);ref=resample(source,srate,fine)
  score=normalized_match(mono(cap),mono(ref));delta=int(np.argmax(score));cap=cap[delta:delta+len(ref)];capture_start=round(lo*crate)/crate+delta/fine
 fitted=fit_pair(ref,cap,fine)
 unique=margin is None or margin>=CRITERIA['minimumCompetingLagMargin']
 accepted=fitted['correlation']>=CRITERIA['minimumCorrelation'] and unique and fitted['gain']>0 and fitted['captureClippedFraction']==0
 return {'captureStartSeconds':capture_start,'sourceStartSeconds':source_start%source_duration if loop else source_start,'sourceDurationSeconds':source_duration,'fitSeconds':len(ref)/fine,'coarseCorrelation':peak,'strongestCompetingLagCorrelation':second,'peakMargin':margin,'alignmentAccepted':accepted, 'isolatedGainEligible':accepted and kind in ['isolated-music','isolated-effect'],**fitted}
def analyze(manifest,path):
 cache=AudioFiles();observations=[];base=path.parent
 for spec in manifest['observations']:
  capture,crate=cache.load(base/spec['capture']);source,srate=cache.load(base/spec['source']);kind=spec['kind']
  if kind not in ['isolated-music','isolated-effect','mixed-music','mixed-effect']:raise ValueError(kind)
  if not spec.get('sourceIdentityEvidence'):raise ValueError('Explicit source identity provenance required')
  windows=spec.get('windows')
  if windows is None:
   start,end=spec['startSeconds'],spec['endSeconds'];width=min(CRITERIA['windowSeconds'],end-start)
   windows=[[start,end]] if kind.endswith('effect') and not spec.get('loop',False) else [[start,start+width]] if kind=='isolated-effect' else [[float(t),float(t+width)] for t in np.linspace(start,end-width,3)]
  rows=[]
  for start,end in windows:
   try:
    hint=spec.get('sourceStartSeconds');hint=None if hint is None else hint+start-spec.get('startSeconds',windows[0][0])
    rows.append(analyze_window(source,srate,capture,crate,start,end,kind,spec.get('loop',False),hint))
   except ValueError as e:rows.append({'captureStartSeconds':start,'alignmentAccepted':False,'isolatedGainEligible':False,'error':str(e)})
  gains=[r['gainDb'] for r in rows if r.get('isolatedGainEligible')]
  fitted_gains=[r['gainDb'] for r in rows if r.get('alignmentAccepted')]
  observations.append({'id':spec['id'],'kind':kind,'capture':spec['capture'],'source':spec['source'],'sourceIdentityEvidence':spec['sourceIdentityEvidence'],'settings':spec.get('settings'),'windows':rows,'acceptedFitCount':len(fitted_gains),'medianFittedGainDb':float(np.median(fitted_gains)) if fitted_gains else None,'eligibleWindowCount':len(gains),'medianGainDb':float(np.median(gains)) if gains else None,'gainRangeDb':float(max(gains)-min(gains)) if gains else None})
 comparisons=[];lookup={o['id']:o for o in observations}
 for spec in manifest.get('comparisons',[]):
  a,b=lookup[spec['native']],lookup[spec['browser']];expected=spec.get('expectedGainDifferenceDb',0.)
  # Both must fit exactly the same original asset; a name alone is insufficient.
  same=sha((base/a['source']).resolve())==sha((base/b['source']).resolve())
  valid=same and a['medianGainDb'] is not None and b['medianGainDb'] is not None
  fit_valid=same and a['medianFittedGainDb'] is not None and b['medianFittedGainDb'] is not None
  delta=b['medianFittedGainDb']-a['medianFittedGainDb'] if fit_valid else None
  comparisons.append({**spec,'sameSourceSha256':same,'browserMinusNativeGainDb':delta,'expectedGainDifferenceDb':expected,'status':('within-declared-gain-tolerance' if abs(delta-expected)<=CRITERIA['gainToleranceDb'] else 'gain-discrepancy') if valid else ('mixed-source-diagnostic-only' if fit_valid else 'inconclusive'),'scope':'Scalar gain only; spectral residual, timing, effect presence and audibility remain separate.'})
 return {'scope':__doc__,'criteria':CRITERIA,'manifestSha256':sha(path),'toolSha256':sha(Path(__file__)),'inputs':cache.info,'observations':observations,'comparisons':comparisons,'limitations':['Wall-clock capture origin is approximate; waveform alignment does not measure absolute output latency.','Mixed residual includes effects, DSP, source decoding, resampling, drift and alignment error.','No pass can be inferred from unmatched total mix RMS.','Correlation can be ambiguous for repeated music or periodic effects; rejected/ambiguous windows remain reported.','Capture chain gain must be matched or independently calibrated before attributing gain differences to the game.']}
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('manifest',type=Path);p.add_argument('output',type=Path);args=p.parse_args()
 result=analyze(json.loads(args.manifest.read_text()),args.manifest.resolve())
 snapshot=args.output.with_suffix('.tool.py')
 with snapshot.open('xb') as f:f.write(Path(__file__).read_bytes())
 result['executedToolSnapshot']=str(snapshot)
 with args.output.open('x') as f:json.dump(result,f,indent=2,allow_nan=False);f.write('\n')
 print(json.dumps({'output':str(args.output),'observations':len(result['observations']),'comparisons':result['comparisons']},indent=2))
if __name__=='__main__':main()
