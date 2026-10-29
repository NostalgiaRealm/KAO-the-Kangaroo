#!/usr/bin/env python3
"""Read retained captures; compare observed stages without rerunning either game.

Video selections use recorded wall clocks, not a measured presentation delay.
Different ordinary-control trajectories prohibit pixel-error parity scores.
PCM levels describe the captured output only, not source/mix equivalence.
"""
from pathlib import Path
import hashlib
import json
import math
import re
import subprocess
import wave
import numpy as np
from PIL import Image, ImageDraw, ImageFont

ROOT=Path(__file__).resolve().parents[1]
B=ROOT/'evidence/browser/boss01-browser-radial-C4-20261024-b'
N=ROOT/'evidence/reference'
OUT=B/'stage-comparison'
OUT.mkdir()  # Exclusive output; preserve previous investigations.
browser=json.loads((B/'capture.json').read_text())
native=[json.loads(line) for line in (N/'boss01-radial32-20261024.samples.jsonl').read_text().splitlines()]
native=[s for s in native if s['tickStable']]
native_log=(N/'boss01-radial32-av-ffmpeg.txt').read_text()
native_start=float(re.search(r'Input #0, x11grab.*?start: ([0-9.]+)',native_log,re.S)[1])
audio_start=float(re.search(r'start: ([0-9.]+)',(B/'audio-ffmpeg.log').read_text())[1])

def actor(sample,special):
    return next(a for a in sample['actors'] if a['specialType']==special)

stages=[('Chase',lambda s:actor(s,6)['state']==2),
        ('Anvil armed',lambda s:actor(s,5)['state']==64),
        ('Boss stunned',lambda s:actor(s,6)['state']==65),
        ('First accepted hit',lambda s:s['hits']>=1)]

font=ImageFont.truetype('/usr/share/fonts/dejavu-sans-fonts/DejaVuSans.ttf',17)
small=ImageFont.truetype('/usr/share/fonts/dejavu-sans-fonts/DejaVuSans.ttf',14)
sheet=Image.new('RGB',(1280,4*524+68),'#171b22')
draw=ImageDraw.Draw(sheet)
draw.text((12,8),'Wine:640×480×32 / D7VK XP',font=font,fill='white')
draw.text((652,8),'Browser:C4 /640×480 / device audio48kHz',font=font,fill='white')
draw.text((12,35),'Corresponding observed stages; different poses, camera paths and input timing. No pixel-parity metric.',font=small,fill='#c4cfdf')
rows=[]
for i,(label,predicate) in enumerate(stages):
    ns=next(s for s in native if predicate(s))
    bs=next(s for s in browser['samples'] if predicate(s))
    frame=min(browser['frames'],key=lambda f:abs(f['metadata']['timestamp']-bs['wallMs']/1000))
    video_time=ns['wallUnix']-native_start
    npng=OUT/f'{i}-native.png'
    subprocess.run(['ffmpeg','-v','error','-threads','2','-ss',str(video_time),'-i',str(N/'boss01-radial32-av.mkv'),'-frames:v','1','-threads','2',str(npng)],check=True)
    bp=Image.open(B/frame['file']).convert('RGB')
    if bp.size!=(640,480):raise RuntimeError(f'Unexpected captured frame size{bp.size}')
    bp.save(OUT/f'{i}-browser.png')
    y=68+i*524
    draw.text((12,y),f'{label}:native tick{ns["worldTick"]}',font=font,fill='white')
    draw.text((652,y),f'{label}:browser tick{bs["tick"]}',font=font,fill='white')
    sheet.paste(Image.open(npng).convert('RGB'),(0,y+30));sheet.paste(bp,(640,y+30))
    rows.append(dict(stage=label,native=dict(tick=ns['worldTick'],wallUnix=ns['wallUnix'],videoSeekSeconds=video_time,
                     player=ns['position'],camera=ns['cameraPosition']),
                     browser=dict(tick=bs['tick'],wallUnix=bs['wallMs']/1000,frame=frame,
                     frameMinusObservationSeconds=frame['metadata']['timestamp']-bs['wallMs']/1000,
                     player=bs['state'],camera=bs['camera'])))
sheet.save(OUT/'stages.png')

native_wav=OUT/'native-audio.wav'
subprocess.run(['ffmpeg','-v','error','-threads','2','-i',str(N/'boss01-radial32-av.mkv'),'-map','0:a:0','-c:a','pcm_s16le',str(native_wav)],check=True)

def read_pcm(file):
    with wave.open(str(file)) as w:
        if w.getsampwidth()!=2 or w.getnchannels()!=2 or w.getframerate()!=48000:raise RuntimeError('Unexpected PCM format')
        samples=np.frombuffer(w.readframes(w.getnframes()),dtype='<i2').reshape(-1,2)
    return samples

def pcm_stats(samples):
    x=samples.astype(np.float64)/32768
    rms=np.sqrt(np.mean(x*x,axis=0));peak=np.max(np.abs(x),axis=0)
    db=lambda values:[20*math.log10(float(v)) if v else None for v in values]
    return dict(frames=len(x),durationSeconds=len(x)/48000,rmsDbfs=db(rms),peakDbfs=db(peak),
                fullScaleSamplesPerChannel=np.sum((samples==-32768)|(samples==32767),axis=0).tolist(),
                nonzeroSamplesPerChannel=np.count_nonzero(samples,axis=0).tolist())

ba=read_pcm(B/'audio.wav');na=read_pcm(native_wav)
# Matroska audio starts are relative to its own stream timeline; extracting WAV
# removes those timestamps. Preserve the original first packet offset below.
probe=json.loads(subprocess.check_output(['ffprobe','-v','error','-select_streams','a:0','-show_streams','-of','json',str(N/'boss01-radial32-av.mkv')]))
native_audio_offset=float(probe['streams'][0].get('start_time',0))
segments=[]
for row in rows:
    nt=row['native']['wallUnix']-native_start-native_audio_offset
    bt=row['browser']['wallUnix']-audio_start
    def segment(samples,t):
        lo=max(0,round((t-.1)*48000));hi=min(len(samples),round((t+.2)*48000))
        return dict(startSample=lo,endSample=hi,**pcm_stats(samples[lo:hi]))
    segments.append(dict(stage=row['stage'],native=segment(na,nt),browser=segment(ba,bt)))

frame_times=[f['metadata']['timestamp'] for f in browser['frames']]
gaps=np.diff(frame_times)
result=dict(scope=__doc__,nativeVideoWallOrigin=native_start,browserAudioWallOrigin=audio_start,
            nativeAudioStreamStartSeconds=native_audio_offset,stages=rows,
            browser=dict(success=browser['success'],beforeTick=browser['before']['tick'],afterTick=browser['after']['tick'],
              sampleCount=len(browser['samples']),maxObservationGap=max(b['tick']-a['tick'] for a,b in zip(browser['samples'],browser['samples'][1:])),
              capturedFrameCount=len(frame_times),frameTimeSpan=frame_times[-1]-frame_times[0],
              medianFrameGap=float(np.median(gaps)),maxFrameGap=float(np.max(gaps)),
              errors=browser['errors'],networkErrors=browser['networkErrors']),
            audio=dict(native=pcm_stats(na),browser=pcm_stats(ba),stageWindows=segments),
            limits=['Video seek/frame time selection is approximate and does not correct unknown capture or presentation latency.',
                    'The stage-window audio levels are descriptive. Different music phase, listener, emitter positions, settings and playback paths prevent waveform/mix-parity conclusions.',
                    'No engine, input, audio or timer state is modified; all inputs are retained artifacts.'])
files=[Path(__file__),B/'capture.json',B/'audio.wav',B/'audio-ffmpeg.log',N/'boss01-radial32-av.mkv',N/'boss01-radial32-av-ffmpeg.txt',N/'boss01-radial32-20261024.samples.jsonl']
files.extend(B/f['file'] for f in browser['frames'])
result['sources']=[dict(path=str(p.relative_to(ROOT)),bytes=p.stat().st_size,sha256=hashlib.file_digest(p.open('rb'),'sha256').hexdigest()) for p in files]
(OUT/'comparison.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(dict(output=str(OUT),stages=[dict(stage=r['stage'],native=r['native']['tick'],browser=r['browser']['tick']) for r in rows],audio=result['audio']),indent=2))
