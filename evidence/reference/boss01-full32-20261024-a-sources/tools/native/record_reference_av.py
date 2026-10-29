#!/usr/bin/env python3
"""Record one bounded, owned reference window and its isolated output monitor.

No input, memory writes, focus changes, launches, or desktop audio changes.
The caller owns the Wine lifecycle and temporary sink. Capture timestamps do
not measure presentation/monitor latency or establish exact AV synchronization.
"""
import argparse
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import time

from capture_player_controls import ROOT, OwnedWindow, process_identity, digest


def pulse(kind):
    return json.loads(subprocess.check_output(['pactl', '-f', 'json', 'list', kind], text=True))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--pid', type=int, required=True)
    ap.add_argument('--window', type=lambda x: int(x, 0), required=True)
    ap.add_argument('--routing', type=Path, required=True)
    ap.add_argument('--label', required=True)
    ap.add_argument('--seconds', type=int, default=30)
    a = ap.parse_args()
    if not re.fullmatch(r'[A-Za-z0-9_-]+', a.label) or not 5 <= a.seconds <= 65:
        ap.error('Use a unique safe label and5..65seconds')
    base = ROOT / 'evidence/reference' / a.label
    output, log, ledger = [base.with_name(base.name + suffix) for suffix in ('.mkv', '-ffmpeg.txt', '-recording.json')]
    if any(p.exists() for p in (output, log, ledger)):
        ap.error('Capture evidence already exists')
    identity = process_identity(a.pid)
    window = OwnedWindow(a.window)
    try:
        window_info = window.inspect()
    finally:
        window.d.close()
    fd = os.open(f'/proc/{a.pid}/mem', os.O_RDONLY)
    try:
        mode = list(struct.unpack('<3I', os.pread(fd, 12, 0x4d344c)))
    finally:
        os.close(fd)
    if mode != [640, 480, 32]:
        raise RuntimeError(f'Reference mode changed: {mode}')
    routing = json.loads(a.routing.read_text())
    sinks = [s for s in pulse('sinks') if s['name'] == routing['sinkName']]
    if len(sinks) != 1 or str(sinks[0]['owner_module']) != str(routing['moduleId']):
        raise RuntimeError('Owned capture sink/module not found')
    sink = sinks[0]
    streams = [s for s in pulse('sink-inputs') if s['sink'] == sink['index']]
    if len(streams) != 1 or str(streams[0]['properties'].get('application.process.id')) != str(a.pid):
        raise RuntimeError('Capture sink must contain only the exact owned Wine stream')
    stream = streams[0]
    monitors = [s for s in pulse('sources') if s['name'] == routing['monitorName']]
    if len(monitors) != 1 or monitors[0].get('monitor_source') != sink['name'] or str(monitors[0]['owner_module']) != str(routing['moduleId']):
        raise RuntimeError('Owned output monitor not found')
    default = subprocess.check_output(['pactl', 'get-default-sink'], text=True).strip()
    if default != routing['defaultSinkBefore']:
        raise RuntimeError('Desktop default output changed since sink creation')
    routing.update(status='verified-owned-Wine-stream', sinkIndex=sink['index'],
        monitorIndex=monitors[0]['index'], sampleSpecification=sink['sample_specification'],
        wineInput=dict(index=stream['index'], sink=stream['sink'],
            sampleSpecification=stream['sample_specification'], process=identity))
    a.routing.write_text(json.dumps(routing, indent=2) + '\n')
    command = ['ffmpeg', '-hide_banner', '-n', '-thread_queue_size', '512',
        '-f', 'x11grab', '-window_id', hex(a.window), '-video_size', '640x480',
        '-framerate', '30', '-draw_mouse', '0', '-i', os.environ['DISPLAY'],
        '-thread_queue_size', '512', '-f', 'pulse', '-sample_rate', '48000',
        '-channels', '2', '-i', routing['monitorName'], '-t', str(a.seconds),
        '-c:v', 'ffv1', '-level', '3', '-c:a', 'pcm_s16le', str(output)]
    report = dict(scope=__doc__, command=command, ownedGame=identity,
        window=window_info, displayMode=mode, audioRouting=str(a.routing),
        tool=dict(path=str(Path(__file__).resolve()), sha256=digest(Path(__file__))),
        startUnix=time.time(), startMonotonic=time.monotonic())
    with log.open('x') as stream_log:
        proc = subprocess.Popen(command, stdout=stream_log, stderr=subprocess.STDOUT)
        report['ffmpegPid'] = proc.pid
        ledger.write_text(json.dumps(report, indent=2) + '\n')
        print(json.dumps(dict(status='started', pid=proc.pid, ledger=str(ledger))), flush=True)
        report['exitCode'] = proc.wait()
    report.update(endUnix=time.time(), endMonotonic=time.monotonic())
    if output.exists():
        report['recording'] = dict(path=str(output), bytes=output.stat().st_size, sha256=digest(output))
    ledger.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps(dict(status='finished', exitCode=report['exitCode'], ledger=str(ledger))), flush=True)
    return report['exitCode']


if __name__ == '__main__':
    raise SystemExit(main())
