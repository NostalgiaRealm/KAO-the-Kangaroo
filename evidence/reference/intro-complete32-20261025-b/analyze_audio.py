import json,wave,numpy as np
from pathlib import Path
from scipy.signal import resample_poly,correlate
base=Path(__file__).parent

def wav(path):
 with wave.open(str(path)) as w:return np.frombuffer(w.readframes(w.getnframes()),'<i2').reshape(-1,w.getnchannels()).astype(float)/32768,w.getframerate()
a,ar=wav(base/'audio.wav');b,br=wav('public/assets/audio/waves.win/stracks/80.adp.wav')
x=resample_poly(a.mean(axis=1),1,6);y=resample_poly(b.mean(axis=1),80,441);sr=8000
c=correlate(x,y,mode='valid',method='fft');lag=int(np.argmax(c));candidate=x[lag:lag+len(y)];norm=float(c[lag]/np.sqrt(np.dot(candidate,candidate)*np.dot(y,y)))
rows=[]
for sec in [1,10,20,30,40,50]:
 ref=y[sec*sr:(sec+2)*sr];lo=max(0,lag+sec*sr-sr);hi=min(len(x),lag+(sec+3)*sr)
 cc=correlate(x[lo:hi],ref,'valid',method='fft');j=int(np.argmax(cc));target=x[lo+j:lo+j+len(ref)]
 rows.append({'trackSeconds':sec,'captureSeconds':(lo+j)/sr,'offsetSeconds':(lo+j)/sr-sec,'correlation':float(cc[j]/np.sqrt(np.dot(target,target)*np.dot(ref,ref)))})
out={'scope':'Cross-correlation of owned original Wine output with original ADP decoded track80; not a browser synchronization or perceptual parity claim. Capture clock/latency and window presentation are distinct.','sampleRates':{'capture':ar,'decodedSource':br,'analysis':sr},'wholeTrackOffsetSeconds':lag/sr,'wholeTrackCorrelation':norm,'segments':rows,'rmsDbfs':(20*np.log10(np.sqrt(np.mean(a*a,axis=0)))).tolist(),'peakDbfs':(20*np.log10(np.max(np.abs(a),axis=0))).tolist(),'nonzeroSamples':np.count_nonzero(a,axis=0).tolist()}
(base/'audio-analysis.json').write_text(json.dumps(out,indent=2)+'\n');print(json.dumps(out,indent=2))
