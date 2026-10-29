#!/usr/bin/env python3
"""Analyze one retained native/browser intro capture without rerunning either."""
import argparse,hashlib,json,wave
from pathlib import Path
import numpy as np
from PIL import Image,ImageDraw
from scipy.signal import correlate,resample_poly
ap=argparse.ArgumentParser();ap.add_argument('capture',type=Path);args=ap.parse_args();base=args.capture
p=json.loads((base/'capture.json').read_text());native=Path(p['nativeDir']);sheet=Image.new('RGB',(1280,1040),(25,25,25));draw=ImageDraw.Draw(sheet);images=[]
for i,m in enumerate(p['matches']):
 a=Image.open(native/m['native']['file']).convert('RGB');b=Image.open(base/m['browser']['file']).convert('RGB');assert a.size==b.size==(640,480)
 delta=np.asarray(b,dtype=float)-np.asarray(a,dtype=float)
 images.append({'scene':m['scene'],'nativeSampleTick':m['tick'],'browserSampleTick':m['browser']['sampledState']['tick'],'tickDifference':m['browser']['targetTickDelta'],'meanAbsoluteRGBByteDifference':np.mean(abs(delta),axis=(0,1)).tolist(),'meanSignedRGBByteDifference':np.mean(delta,axis=(0,1)).tolist(),'limit':'Different engines and asynchronous samples; mean error is descriptive, not a parity threshold.'})
 x=(i%4)*320;y=(i//4)*520
 for j,(im,label) in enumerate([(a,'Native'),(b,'Browser')]):
  yy=y+j*260;sheet.paste(im.resize((320,240)),(x,yy));draw.text((x+4,yy+243),f'{label} shot{i+1}, tick{m["tick"] if j==0 else m["browser"]["sampledState"]["tick"]}',fill='white')
 pair=Image.new('RGB',(1280,480));pair.paste(a,(0,0));pair.paste(b,(640,0));pair.save(base/f'comparison-shot-{i+1}.png')
sheet.save(base/'comparison-contact-sheet.png')
def wav(path):
 with wave.open(str(path)) as w:return np.frombuffer(w.readframes(w.getnframes()),'<i2').reshape(-1,w.getnchannels()).astype(float)/32768,w.getframerate()
a,ar=wav(base/'audio.wav');b,br=wav('public/assets/audio/waves.win/stracks/80.adp.wav');assert(ar,br)==(48000,44100)
x=resample_poly(a.mean(axis=1),1,6);y=resample_poly(b.mean(axis=1),80,441);sr=8000
c=correlate(x,y,mode='valid',method='fft');lag=int(np.argmax(c));target=x[lag:lag+len(y)];norm=float(c[lag]/np.sqrt(np.dot(target,target)*np.dot(y,y)));segments=[]
for sec in [1,10,20,30,40,50]:
 ref=y[sec*sr:(sec+2)*sr];lo=max(0,lag+sec*sr-sr);hi=min(len(x),lag+(sec+3)*sr);cc=correlate(x[lo:hi],ref,'valid',method='fft');j=int(np.argmax(cc));t=x[lo+j:lo+j+len(ref)]
 segments.append({'trackSeconds':sec,'captureSeconds':(lo+j)/sr,'offsetSeconds':(lo+j)/sr-sec,'correlation':float(cc[j]/np.sqrt(np.dot(t,t)*np.dot(ref,ref)))})
shots=[];cumulative=0
for i,m in enumerate(p['matches']):
 rows=[r for r in p['rows'] if r['mode']=='intro' and r.get('scene')==m['scene']];data=json.loads(Path(f'public/assets/scenes/{m["scene"]}.json').read_text());ticks=(data['camera']['tracks'][0]['frameCount']-1)*8
 shots.append({'scene':m['scene'],'firstTick':rows[0]['tick'],'lastTick':rows[-1]['tick'],'firstMusicTime':rows[0]['music']['time'],'lastMusicTime':rows[-1]['music']['time'],'firstAuthoredSeconds':cumulative+rows[0]['tick']/125,'lastAuthoredSeconds':cumulative+rows[-1]['tick']/125,'pausedSamples':sum(r['music']['paused'] for r in rows),'loadedFrameCount':len(rows),'firstWallMs':rows[0]['wallMs'],'lastWallMs':rows[-1]['wallMs']});cumulative+=ticks/125
first=next(r for r in p['rows'] if r['mode']=='intro');menu=next(r for r in p['rows'] if r['mode']=='menu')
report={'scope':__doc__,'bundle':p['expectedBundle'],'browserCaptureSuccess':p['success'],'errors':p['errors'],'networkErrors':p['networkErrors'],'imageComparisons':images,'shots':shots,'firstIntroToMenuSeconds':(menu['wallMs']-first['wallMs'])/1000,'authoredSeconds':cumulative,'audio':{'wholeTrackOffsetSeconds':lag/sr,'wholeTrackCorrelation':norm,'segments':segments,'captureSeconds':len(a)/ar,'rmsDbfs':(20*np.log10(np.sqrt(np.mean(a*a,axis=0)))).tolist()},'limitations':['Frames and memory reads are asynchronous; target tick offsets are retained.','Native and browser audio capture starts differ and physical output latency is unmeasured.','Native scene-name buffer is not live-shot identity; native film index is used instead.']}
(base/'analysis.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps({'introSeconds':report['firstIntroToMenuSeconds'],'correlation':norm,'segments':segments,'shots':shots},indent=2))
