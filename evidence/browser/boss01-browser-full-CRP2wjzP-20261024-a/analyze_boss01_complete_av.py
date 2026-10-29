#!/usr/bin/env python3
"""Compare retained complete Boss1 stages, saves and capture formats.

Different ordinary input trajectories and camera poses prohibit pixel-error or
waveform-parity scores. Frame selection has unmeasured presentation latency.
"""
import hashlib
import json
import math
from pathlib import Path
import wave

import numpy as np
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
B = ROOT / 'evidence/browser/boss01-browser-full-CRP2wjzP-20261024-a'
N = ROOT / 'evidence/reference/boss01-full32-20261024-a-analysis'
OUT = B / 'native-comparison'
OUT.mkdir()
browser = json.loads((B / 'capture.json').read_text())
native = json.loads((N / 'analysis.json').read_text())
assert browser['success'] and native['success']
assert not browser['errors'] and not browser['networkErrors']
assert (B / 'result-current.sav').read_bytes() == (ROOT / native['save']['path']).read_bytes()
assert browser['audioCapture']['exit']['code'] == 0
assert browser['defaultSinkBefore'] == browser['defaultSinkAfter']
assert 'Owned temporary sink removed' in browser['cleanup']

hits = [next(row for row in browser['samples'] if row['hits'] == count) for count in (1, 2, 3)]
celebration = next(row for row in browser['tail'] if row['celebrated'])
worldmap = next(row for row in browser['tail'] if row['mode'] == 'worldmap')
observations = browser['samples'] + browser['tail']
playing = [row for row in observations if row['state'] is not None]
assert all(row['state']['health'] == 100 and row['state']['lives'] == 2
           and row['state']['fallTicks'] == row['state']['deathTicks'] == 0 for row in playing)
assert all(row['outputSampleRate'] == 48000 for row in observations)
font = ImageFont.truetype('/usr/share/fonts/dejavu-sans-fonts/DejaVuSans.ttf', 17)
small = ImageFont.truetype('/usr/share/fonts/dejavu-sans-fonts/DejaVuSans.ttf', 14)
sheet = Image.new('RGB', (1280, 3216), '#171b22')
draw = ImageDraw.Draw(sheet)
draw.text((12, 8), 'Native Wine32 / D7VK XP', font=font, fill='white')
draw.text((652, 8), 'Browser CRP2wjzP / full-color WebGL', font=font, fill='white')
draw.text((12, 34), 'Corresponding stages, different input/camera trajectories. Approximate display timing; no pixel-parity metric.', font=small, fill='#c4cfdf')
rows = [browser['samples'][0], *hits, celebration, worldmap]
stages = []
for index, (ns, bs) in enumerate(zip(native['capture']['stages'], rows)):
    target = bs['wallMs'] / 1000 + ns['displayDelaySeconds']
    frame = min(browser['frames'], key=lambda f: abs(f['metadata']['timestamp'] - target))
    y = 64 + index * 524
    draw.text((12, y), f'{ns["name"]}: native {ns["observedTick"]}', font=font, fill='white')
    draw.text((652, y), f'{ns["name"]}: browser {bs["tick"]}', font=font, fill='white')
    for x, path in [(0, ROOT / ns['frame']), (640, B / frame['file'])]:
        with Image.open(path) as im:
            assert im.size == (640, 480)
            sheet.paste(im.convert('RGB'), (x, y + 30))
    stages.append({'name': ns['name'], 'native': ns, 'browser': {
        'observedTick': bs['tick'], 'wallMs': bs['wallMs'], 'hud': bs['hud'],
        'frame': frame, 'frameMinusRequestedTimeSeconds': frame['metadata']['timestamp'] - target,
        'requestedDisplayDelaySeconds': ns['displayDelaySeconds']}})
sheet.save(OUT / 'stages.png')

with wave.open(str(B / 'audio.wav')) as stream:
    assert (stream.getframerate(), stream.getnchannels(), stream.getsampwidth()) == (48000, 2, 2)
    samples = np.frombuffer(stream.readframes(stream.getnframes()), dtype='<i2').reshape(-1, 2)
x = samples.astype(np.float64) / 32768
db = lambda values: [20 * math.log10(float(v)) if v else None for v in values]
times = np.array([f['metadata']['timestamp'] for f in browser['frames']])
gaps = np.diff(times)
report = {'scope': __doc__, 'success': True, 'bundle': browser['bundle'],
    'nativeHitObservedTicks': native['fight']['acceptedHitObservedTicks'],
    'browserHitObservedTicks': [s['tick'] for s in hits],
    'nativeCelebrationTick': native['exit']['celebrationObservedTick'],
    'browserCelebrationTick': celebration['tick'],
    'nativeMapTick': native['exit']['mapObservedTick'], 'browserMapTick': worldmap['tick'],
    'resultSave': browser['resultSave'], 'browserHealth100': True, 'browserFallsAndDeaths': 0,
    'browserObservations': {'fightRows': len(browser['samples']), 'tailRows': len(browser['tail']),
        'maximumGap': max(b['tick'] - a['tick'] for a, b in zip(observations, observations[1:]))},
    'browserFrames': {'count': len(times), 'timeSpanSeconds': float(times[-1] - times[0]),
        'medianGapSeconds': float(np.median(gaps)), 'maxGapSeconds': float(max(gaps))},
    'browserAudio': {'sampleFrames': len(samples), 'seconds': len(samples) / 48000,
        'rmsDbfs': db(np.sqrt(np.mean(x*x, axis=0))), 'peakDbfs': db(np.max(np.abs(x), axis=0)),
        'nonzeroSamples': np.count_nonzero(samples, axis=0).tolist(),
        'fullScaleSamples': np.sum((samples == -32768) | (samples == 32767), axis=0).tolist()},
    'nativeAudio': native['capture']['audioStatistics'], 'stages': stages,
    'limits': ['Independent controllers implement the same strategy but receive and deliver observations/keys at different times.',
               'HUD count and save/outcome agreement do not establish full rendering, sound mix, input timing or physics parity.',
               'Audio captures contain different music phases, camera/listener/emitter positions and post-fight tail lengths.',
               'This is an isolated browser repetition from earned Level6 storage, not additional live campaign progress or physical-device validation.']}
def record(path):
    with path.open('rb') as stream:
        sha = hashlib.file_digest(stream, 'sha256').hexdigest()
    return {'path': str(path.relative_to(ROOT)), 'bytes': path.stat().st_size, 'sha256': sha}
files = [Path(__file__), B / 'capture.json', B / 'audio.wav', B / 'audio-ffmpeg.log',
         B / 'result-current.sav', N / 'analysis.json']
files += [B / stage['browser']['frame']['file'] for stage in stages]
report['sources'] = [record(p) for p in files]
(OUT / 'comparison.json').write_text(json.dumps(report, indent=2) + '\n')
print(json.dumps({k: report[k] for k in ('success', 'browserHitObservedTicks', 'browserCelebrationTick',
                                       'browserMapTick', 'resultSave', 'browserObservations', 'browserFrames', 'browserAudio')}, indent=2))
