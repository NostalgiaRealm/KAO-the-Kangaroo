#!/usr/bin/env python3
"""Offline native/browser mixer observations; samples are not an atomic audio trace."""
import argparse,hashlib,json,math
from collections import defaultdict
from pathlib import Path
import numpy as np
ALIASES={'stationary-baseline':'baseline','baseline-music1-effects1':'baseline','menu-baseline-1-1':'baseline','stationary-effects-only':'effects-only','effects-only-stationary':'effects-only','after-jump':'jump','effects-only-after-jump':'jump','after-punch':'punch','effects-only-after-punch':'punch','stationary-music-only':'music-only','music-only-stationary':'music-only'}
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def stats(values):
 values=[float(v) for v in values if v is not None and math.isfinite(v)]
 return {'min':min(values),'median':float(np.median(values)),'max':max(values)} if values else None
def summarize(report,native):
 result={};phases=report['audioPhases'] if native else report['phases'];stamp=lambda r:r['wall'] if native else r['wallMs']/1000
 for phase in phases:
  key=ALIASES.get(phase['name'],phase['name']);start,end=stamp(phase['start']),stamp(phase['end']);rows=[r for r in report['samples'] if start+.8<=stamp(r)<=end-.4]
  sounds=defaultdict(lambda:{'seenRows':0,'physicalObservations':0,'outputRows':0,'pausedObservations':0,'loopValues':set(),'rawVolumes':[],'pans':[],'rates':[],'pitches':[]})
  for row in rows:
   seen=set();output=set()
   if native:
    mixer=row.get('mixer',{});names={s['id']:s for s in mixer.get('samples',[])}
    physical=[{'name':names[v['sampleId']]['name'].lower(),'loop':bool(names[v['sampleId']]['loop']),'rawVolume':v.get('rawVolume'),'pan':v.get('pan'),'rate':None,'pitch':v.get('frequencyRatio'),'paused':bool(v.get('paused')),'output':None} for v in mixer.get('physical',[]) if v['sampleId'] in names]
   else:
    physical=[{'name':v.get('sample') or v['url'].split('/waves.win/')[-1].removesuffix('.wav'),'loop':v.get('loop'),'rawVolume':v.get('rawVolume'),'pan':v.get('pan'),'rate':v.get('rate'),'pitch':v.get('poolPitch'),'paused':bool(v.get('paused')),'output':v.get('output')} for v in row.get('voices',[])]
   for v in physical:
    name=v['name'].lower();s=sounds[name];seen.add(name);s['physicalObservations']+=1;s['pausedObservations']+=int(v['paused']);s['loopValues'].add(v['loop'])
    for field,array in [('rawVolume','rawVolumes'),('pan','pans'),('rate','rates'),('pitch','pitches')]:s[array].append(v[field])
    if v['output']:output.add(name)
   for name in seen:sounds[name]['seenRows']+=1
   for name in output:sounds[name]['outputRows']+=1
  for name,s in sounds.items():
   s['samplePresenceFraction']=s['seenRows']/len(rows) if rows else None;s['loopValues']=sorted(s['loopValues'],key=str)
   for array in ['rawVolumes','pans','rates','pitches']:s[array]=stats(s[array])
   if native:s['outputRows']=None # Allocation/paused state is observed, not COM playback status.
  health=lambda row:row.get('health') if native else (row.get('state')or{}).get('health')
  ticks=[r.get('worldTick' if native else 'tick') for r in rows]
  result[key]={'phaseName':phase['name'],'sampleCount':len(rows),'trimSeconds':[.8,.4],'healthStart':health(phase['start']),'healthEnd':health(phase['end']),'sampleTimeSpanSeconds':stamp(rows[-1])-stamp(rows[0]) if rows else 0,'maxSamplingGapSeconds':max((stamp(b)-stamp(a) for a,b in zip(rows,rows[1:])),default=None),'tickSpan':[ticks[0],ticks[-1]] if ticks else None,'nonAtomicNativeRows':sum(not r.get('mixerSameTick',False) for r in rows) if native else None,'sounds':dict(sounds)}
 return result
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('native',type=Path);p.add_argument('browser',type=Path);p.add_argument('output',type=Path);p.add_argument('--ambient',required=True);a=p.parse_args();native=json.loads(a.native.read_text());browser=json.loads(a.browser.read_text());assert native['scene'].lower()==browser['target'].lower()
 ns,bs=summarize(native,True),summarize(browser,False);ambient=a.ambient.lower();pairs=[]
 for key in ns.keys()&bs.keys():
  n,b=ns[key],bs[key];na,ba=n['sounds'].get(ambient),b['sounds'].get(ambient)
  pairs.append({'phase':key,'native':n,'browser':b,'sourceIdentityOnly':{'nativeOnly':sorted(n['sounds'].keys()-b['sounds'].keys()),'browserOnly':sorted(b['sounds'].keys()-n['sounds'].keys())},'primaryAmbient':{'source':ambient,'nativeObserved':na is not None,'browserObserved':ba is not None,'nativeSampleFraction':na['samplePresenceFraction'] if na else 0,'browserSampleFraction':ba['samplePresenceFraction'] if ba else 0,'nativeRawVolume':na['rawVolumes'] if na else None,'browserRawVolume':ba['rawVolumes'] if ba else None}})
 result={'scope':__doc__,'scene':native['scene'],'pairs':sorted(pairs,key=lambda x:x['phase']),'sources':{str(x):sha(x)for x in [a.native,a.browser,Path(__file__)]},'limitations':['Different sample cadence, source clock/loop phase and gameplay contact can change observed transient membership; absence in samples does not prove a short cue never played.','Native memory reads are non-atomic; mixerSameTick flags and gaps are retained. Allocated native buffers are not COM playback observations.','Raw volume is before effects-slider mapping and output chain gain; it is not recorded amplitude.','Source identity/raw parameter agreement does not establish audible gain, spectral parity, timing or phase. Waveform analysis remains separate.','Native frequencyRatio field is retained as pitch, not assumed to equal actual device output frequency.']}
 with a.output.open('x') as f:json.dump(result,f,indent=2,allow_nan=False);f.write('\n')
 print(json.dumps({'output':str(a.output),'scene':result['scene'],'ambient':[{k:v for k,v in row.items()if k in ['phase','primaryAmbient']}for row in result['pairs']]},indent=2))
if __name__=='__main__':main()
