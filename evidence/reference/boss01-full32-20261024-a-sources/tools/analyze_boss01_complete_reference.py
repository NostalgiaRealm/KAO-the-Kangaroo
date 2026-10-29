#!/usr/bin/env python3
"""Analyze the retained complete native Boss1 run; never launch or control a game.

Trace events are observed boundaries, not exact internal transition ticks. Video
selections use wall clocks plus explicit display delays; latency is unmeasured.
"""
import argparse
import hashlib
import json
import math
from pathlib import Path
import re
import subprocess

import numpy as np
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]


def record(path):
    with path.open('rb') as stream:
        sha = hashlib.file_digest(stream, 'sha256').hexdigest()
    return {'path': str(path.relative_to(ROOT)), 'bytes': path.stat().st_size, 'sha256': sha}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--label', default='boss01-full32-20261024-a')
    args = parser.parse_args()
    if not re.fullmatch(r'[A-Za-z0-9_-]+', args.label):
        parser.error('Unsafe label')
    base = ROOT / 'evidence/reference'
    file = lambda suffix: base / (args.label + suffix)
    out = file('-analysis')
    out.mkdir()  # Preserve earlier analyses, including any incomplete output.
    load = lambda suffix: json.loads(file(suffix).read_text())
    capture, wrapper, recording, cleanup = [load(s) for s in (
        '.json', '-wrapper.json', '-av-recording.json', '-cleanup.json')]
    raw = [json.loads(line) for line in file('.samples.jsonl').read_text().splitlines()]
    stable = [row for row in raw if row['tickStable']]
    tail_raw = [json.loads(line) for line in file('-exit-tail.jsonl').read_text().splitlines()]
    tail = [row for row in tail_raw if row['worldTick'] == row['tickAfter']]
    actor = lambda row: next(a for a in row['actors'] if a['specialType'] == 6)
    hits = [next(row for row in stable if row['hits'] == hit) for hit in (1, 2, 3)]
    celebration = next(row for row in tail if row['celebration'])
    worldmap = next(row for row in tail if row['mapMode'] == 2 and row['selectedMapLevel'] == 7)
    nested_tail = [row['actors'] for row in tail if 'actors' in row
                   and row['actors']['tickBefore'] == row['actors']['tickAfter'] == row['worldTick']]
    assert capture['status'] == 'completed' and wrapper['success']
    assert recording['exitCode'] == 0 and cleanup['allRestored']
    assert len(raw) == capture['sampleCount'] and len(raw) - len(stable) == capture['crossTickRows']
    assert all(row['health'] == 100 and row['lives'] == 2
               and row['fallTicks'] == row['deathTicks'] == 0 for row in stable + nested_tail)
    assert all(row['health'] == 100 for row in tail)
    assert all([row[k] for k in ('width', 'height', 'bpp')] == [640, 480, 32] for row in stable + tail)
    assert actor(hits[-1])['state'] == 72
    assert worldmap['unlocked'] == [1] * 8 + [0] * 23
    assert capture['cleanup']['allOwnedKeysReleased']

    storage_path = ROOT / 'evidence/browser/earned-boss01-completed-storage.json'
    storage = json.loads(storage_path.read_text())
    earned_save = bytes(json.loads(storage['kao-port-v1:campaign:0'])['data']['bytes'])
    native_save = file('-result-current.sav').read_bytes()
    assert native_save == earned_save
    video = file('-av.mkv')
    assert record(video)['sha256'] == recording['recording']['sha256']
    probe = json.loads(subprocess.check_output([
        'ffprobe', '-v', 'error', '-show_streams', '-show_format', '-of', 'json', str(video)]))
    (out / 'ffprobe.json').write_text(json.dumps(probe, indent=2) + '\n')
    vs = next(s for s in probe['streams'] if s['codec_type'] == 'video')
    aus = next(s for s in probe['streams'] if s['codec_type'] == 'audio')
    assert (vs['codec_name'], vs['width'], vs['height'], vs['pix_fmt']) == ('ffv1', 640, 480, 'bgr0')
    assert (aus['codec_name'], int(aus['sample_rate']), aus['channels']) == ('pcm_s16le', 48000, 2)
    log = file('-av-ffmpeg.txt').read_text()
    video_epoch = float(re.search(r'Input #0, x11grab.*?start: ([0-9.]+)', log, re.S)[1])
    audio_epoch = float(re.search(r'Input #1, pulse.*?start: ([0-9.]+)', log, re.S)[1])
    frames = int(re.findall(r'frame=\s*(\d+)', log)[-1])
    frame_adjustment = re.findall(r'dup=(\d+) drop=(\d+)', log)[-1]

    font = ImageFont.truetype('/usr/share/fonts/dejavu-sans-fonts/DejaVuSans.ttf', 17)
    small = ImageFont.truetype('/usr/share/fonts/dejavu-sans-fonts/DejaVuSans.ttf', 14)
    sheet = Image.new('RGB', (1280, 1640), '#171b22')
    draw = ImageDraw.Draw(sheet)
    draw.text((12, 8), 'Original Boss1: complete 32-bit Wine / D7VK XP reference', font=font, fill='white')
    draw.text((12, 34), '640 x 480 logical view; approximate wall-clock selections, unmeasured presentation latency.', font=small, fill='#c4cfdf')
    stages = []
    selections = [('Entry', stable[0], 0), ('First hit / two heads', hits[0], .1),
                  ('Second hit / one head', hits[1], .1), ('Third hit / defeat', hits[2], .1),
                  ('Celebration', celebration, .15), ('Normal world map', worldmap, .2)]
    for index, (name, row, delay) in enumerate(selections):
        seek = row['wallUnix'] - video_epoch + delay
        png = out / f'{index:02d}.png'
        subprocess.run(['ffmpeg', '-v', 'error', '-threads', '1', '-ss', str(seek), '-i', str(video),
                        '-frames:v', '1', '-threads', '1', str(png)], check=True)
        with Image.open(png) as frame:
            assert frame.size == (640, 480)
            x, y = (index % 2) * 640, 64 + (index // 2) * 524
            draw.text((x + 12, y), f'{name}: observed tick {row["worldTick"]}', font=font, fill='white')
            sheet.paste(frame.convert('RGB'), (x, y + 30))
        stages.append({'name': name, 'observedTick': row['worldTick'], 'wallUnix': row['wallUnix'],
                       'displayDelaySeconds': delay, 'videoSeekSeconds': seek, 'frame': str(png.relative_to(ROOT))})
    sheet.save(out / 'stages.png')

    pcm = subprocess.check_output(['ffmpeg', '-v', 'error', '-threads', '1', '-i', str(video),
                                   '-map', '0:a:0', '-f', 's16le', '-c:a', 'pcm_s16le', 'pipe:1'])
    samples = np.frombuffer(pcm, dtype='<i2').reshape(-1, 2)
    normalized = samples.astype(np.float64) / 32768
    db = lambda values: [20 * math.log10(float(v)) if v else None for v in values]
    audio_stats = {'sampleFrames': len(samples), 'seconds': len(samples) / 48000,
                   'rmsDbfs': db(np.sqrt(np.mean(normalized * normalized, axis=0))),
                   'peakDbfs': db(np.max(np.abs(normalized), axis=0)),
                   'nonzeroSamples': np.count_nonzero(samples, axis=0).tolist(),
                   'fullScaleSamples': np.sum((samples == -32768) | (samples == 32767), axis=0).tolist()}
    summary = {
        'scope': __doc__, 'success': True, 'label': args.label,
        'fight': {'baselineTick': stable[0]['worldTick'], 'acceptedHitObservedTicks': [s['worldTick'] for s in hits],
                  'rawRows': len(raw), 'stableRows': len(stable), 'crossedRows': len(raw) - len(stable),
                  'distinctStableTicks': len({s['worldTick'] for s in stable}),
                  'maxStableObservationGap': max(b['worldTick'] - a['worldTick'] for a, b in zip(stable, stable[1:])),
                  'keyChangeEvents': len(capture['events']), 'allObservedHealth100': True,
                  'allObservedLives2': True, 'observedFallsAndDeaths': 0},
        'exit': {'rawRows': len(tail_raw), 'stableOuterRows': len(tail), 'stableNestedRows': len(nested_tail),
                 'observationHandoffGapTicks': tail[0]['worldTick'] - stable[-1]['worldTick'],
                 'maxStableOuterGap': max(b['worldTick'] - a['worldTick'] for a, b in zip(tail, tail[1:])),
                 'celebrationObservedTick': celebration['worldTick'], 'mapObservedTick': worldmap['worldTick'],
                 'selectedIndex': worldmap['selectedMapLevel'], 'unlocked': worldmap['unlocked'],
                 'inputFreeTail': True},
        'save': {**record(file('-result-current.sav')), 'exactBrowserCurrentBytes': True,
                 'browserCurrentSource': str(storage_path.relative_to(ROOT))},
        'capture': {'video': record(video), 'videoWallOrigin': video_epoch, 'audioWallOrigin': audio_epoch,
                    'containerDuration': probe['format']['duration'], 'videoFramesFromRecorder': frames,
                    'recorderDuplicatedFrames': int(frame_adjustment[0]), 'recorderDroppedFrames': int(frame_adjustment[1]),
                    'audioStatistics': audio_stats, 'stages': stages},
        'preservation': {'originalFilesUnchanged': len(cleanup['protectedSources']['files']),
                         'cloneFilesRestored': len(cleanup['files']), 'privateAudioSinkRemoved': cleanup['sinkRemoved'],
                         'desktopDefaultUnchanged': cleanup['defaultSinkUnchanged'],
                         'ownedProcessesBeforeRestore': cleanup['ownedProcessesBeforeRestore']},
        'limits': ['Native run begins from a browser-earned Level6 save installed in the writable clone; native-earned Levels1-6 are not claimed.',
                   'Reads are non-atomic. Crossed rows are retained and excluded; observations do not identify every internal transition tick.',
                   'The input-free observer handoff has a recorded gap after hit3; the death state, later celebration and map are separately observed.',
                   'Video timing and audio levels do not establish pixel, waveform, mix or exact synchronization parity with the browser.',
                   'This captures Boss1 only. Other native bosses, ending, complete optional content and target-device validation remain outstanding.'],
    }
    inputs = [Path(__file__), storage_path] + [file(s) for s in (
        '.json', '.samples.jsonl', '-wrapper.json', '-exit-tail.jsonl', '-av-recording.json', '-av-ffmpeg.txt', '-cleanup.json')]
    summary['sources'] = [record(p) for p in inputs]
    (out / 'analysis.json').write_text(json.dumps(summary, indent=2) + '\n')
    print(json.dumps({k: summary[k] for k in ('success', 'fight', 'exit', 'save', 'preservation')}, indent=2))


if __name__ == '__main__':
    main()
