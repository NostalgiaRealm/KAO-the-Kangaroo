#!/usr/bin/env python3
"""Bounded original32bpp jump trace: read-only memory and scheduled XTest keys.

This tool neither launches nor stops Wine and never writes game memory/files.
The operator must provide an already running owned clone at settled level.01.
All held keys are released in finally; preflight failures send no key presses.
"""
import argparse
import hashlib
import json
import math
import os
from pathlib import Path
import re
import signal
import struct
import time

ROOT = Path(__file__).resolve().parents[2]
PREFIX = ROOT / '.local/reference/prefix'
GAME = PREFIX / 'drive_c/Program Files (x86)/KAO the Kangaroo'
FIELDS = {
    'worldTick': (0x557d3c, 'I'), 'livePhase': (0x566b40, 'I'),
    'drawPhase': (0x566028, 'I'), 'sampledMask': (0x566b44, 'I'),
    'forward': (0x566bb4, 'I'), 'backward': (0x565c70, 'I'),
    'right': (0x566b4c, 'I'), 'left': (0x566b54, 'I'),
    'strafeLeft': (0x566a3c, 'I'), 'strafeRight': (0x566a74, 'I'),
    'jump': (0x565a80, 'I'), 'forwardDelay': (0x578d9c, 'I'),
    'backwardDelay': (0x578d98, 'I'), 'position': (0x578d24, '3f'),
    'yaw': (0x578d1e, 'H'), 'priorQuarterPosition': (0x56688c, '3f'),
    'sourceAnimation': (0x5660a4, 'i'), 'targetAnimation': (0x5660ac, 'i'),
    'sourceFrame': (0x578d08, 'i'), 'targetFrame': (0x578d0c, 'i'),
    'grounded': (0x566198, 'I'), 'floorNormal': (0x566088, '3f'),
    'floorFacePointer': (0x566098, 'I'), 'material': (0x565914, 'I'),
    'groundLow': (0x565d50, 'I'), 'groundHigh': (0x565c6c, 'I'),
    'noGround': (0x565a88, 'I'), 'gravityTicks': (0x566c5c, 'I'),
    'velocityY': (0x565ac4, 'f'), 'stationary': (0x5658e0, 'I'),
    'stationaryCount': (0x565ff0, 'I'), 'stationaryCooldown': (0x566c34, 'I'),
    'stationaryReady': (0x565954, 'I'), 'walkableGrace': (0x578e00, 'I'),
    'stationaryJump': (0x578e04, 'I'), 'previousGrounded': (0x578e08, 'I'),
    'jumpPrevious': (0x566c30, 'I'), 'jumpStart': (0x566004, 'i'),
    'airFrames': (0x566c74, 'I'), 'groundFrames': (0x566b6c, 'I'),
    'forcedGround': (0x578da0, 'I'), 'animationBreak': (0x565fc8, 'I'),
    'health': (0x4daad0, 'i'), 'lives': (0x56600c, 'i'),
    'cameraPosition': (0x57d768, '3f'), 'cameraAngles': (0x57d774, '3H'),
    'width': (0x4d344c, 'I'), 'height': (0x4d3450, 'I'), 'bpp': (0x4d3454, 'I'),
    'forwardSpeed': (0x565fdc, 'f'), 'backwardSpeed': (0x566b48, 'f'),
    'forwardDisplacement': (0x5661a4, 'f'), 'strafeDisplacement': (0x5661b4, 'f'),
    'yawStep': (0x5669f0, 'i'),
}
KEYSYMS = {'jump': 'space', 'forward': 'Up', 'backward': 'Down',
           'turnLeft': 'Left', 'turnRight': 'Right'}
CASES = {
    'tap4': {'durationTicks': 180, 'schedule': [(8, ['jump']), (12, [])]},
    'held50': {'durationTicks': 220, 'schedule': [(8, ['jump']), (58, [])]},
    'forward-repress': {'durationTicks': 260, 'schedule': [
        (8, ['jump']), (20, ['jump', 'forward']), (56, ['jump']),
        (60, ['jump', 'forward']), (76, ['jump']), (100, [])]},
    'forward-reverse': {'durationTicks': 260, 'schedule': [
        (8, ['jump']), (20, ['jump', 'forward']),
        (52, ['jump', 'backward']), (84, ['jump']), (100, [])]},
    'held216': {'durationTicks': 380, 'schedule': [(8, ['jump']), (224, [])]},
}


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def file_identity(path):
    return {'path': str(path), 'exists': path.is_file(),
            **({'bytes': path.stat().st_size, 'sha256': digest(path)} if path.is_file() else {})}


def process_identity(pid):
    p = Path('/proc') / str(pid)
    if p.stat().st_uid != os.getuid():
        raise RuntimeError('Process belongs to a different user')
    command = (p / 'cmdline').read_bytes().split(b'\0')[0].decode()
    if command != str(GAME / 'kao.exe'):
        raise RuntimeError('PID is not the exact copied reference game')
    status = (p / 'status').read_text()
    if int(re.search(r'^TracerPid:\s*(\d+)', status, re.M)[1]):
        raise RuntimeError('Detach debugger/trace before timing capture')
    # The comm field can contain spaces or parentheses; fields after its last
    # closing parenthesis start at3, making starttime index19 in this suffix.
    start_ticks = int((p / 'stat').read_text().rsplit(')', 1)[1].split()[19])
    return {'pid': pid, 'command': command, 'startTicks': start_ticks}


def validate_case(case):
    duration = case['durationTicks']
    if type(duration) is not int or not 32 <= duration <= 750:
        raise ValueError('Duration must be32..750 native ticks')
    previous = -1
    for tick, keys in case['schedule']:
        if type(tick) is not int or not previous < tick < duration:
            raise ValueError('Schedule offsets must increase within duration')
        if len(keys) != len(set(keys)) or any(k not in KEYSYMS for k in keys):
            raise ValueError('Schedule contains invalid or repeated key')
        previous = tick
    if not case['schedule'] or case['schedule'][0][0] < 8 or case['schedule'][-1][1]:
        raise ValueError('Schedule needs8baseline ticks and a final release')


def next_schedule(case, index, elapsed, tolerance=3):
    """Return one due transition; refuse silently catching up missed presses."""
    if index >= len(case['schedule']) or elapsed < case['schedule'][index][0]:
        return None
    tick, keys = case['schedule'][index]
    if elapsed - tick > tolerance:
        raise RuntimeError(f'Missed scheduled transition at offset{tick}: observed{elapsed}')
    return tick, set(keys)


def validate_row(row, baseline=None, previous_tick=None, max_gap=12):
    if [row[k] for k in ('width', 'height', 'bpp')] != [640, 480, 32]:
        raise RuntimeError('Native display mode is not640x480x32')
    if row['scene'] != 'level.01' or row['gameplay'] != 1:
        raise RuntimeError('Expected active level.01 gameplay')
    if row['health'] <= 0:
        raise RuntimeError('Player died')
    if not 0 <= row['livePhase'] <= 4 or not 0 <= row['drawPhase'] <= 3:
        raise RuntimeError('Unexpected local player phase')
    if not all(math.isfinite(v) for v in row['position'] + row['floorNormal']):
        raise RuntimeError('Nonfinite position/normal')
    if previous_tick is not None:
        gap = row['worldTick'] - previous_tick
        if gap < 0 or gap > max_gap:
            raise RuntimeError(f'Clock rewind/excessive observation gap:{gap}')
    if baseline:
        dx, dy, dz = [a - b for a, b in zip(row['position'], baseline['position'])]
        if math.hypot(dx, dz) > 320 or dy < -80 or dy > 350:
            raise RuntimeError('Player left bounded clear-floor capture region')
        if row['health'] != baseline['health'] or row['lives'] != baseline['lives']:
            raise RuntimeError('Unexpected damage/life change')


def verify_sources():
    before = json.loads((ROOT / 'evidence/reference/source-before.json').read_text())
    rows = [{'path': v['path'], 'unchanged': Path(v['path']).is_file()
             and digest(Path(v['path'])) == v['sha256']} for v in before]
    return {'allUnchanged': all(v['unchanged'] for v in rows), 'files': rows}


def color_log_proof(path, start_ticks):
    # A retained historical log is not proof for the current game process.
    path = path.resolve()
    if not path.is_relative_to(ROOT / '.local/reference/logs'):
        raise RuntimeError('Use the current owned launch log under.local/reference/logs')
    boot = int(re.search(r'^btime (\d+)', Path('/proc/stat').read_text(), re.M)[1])
    epoch = boot + start_ticks / os.sysconf('SC_CLK_TCK')
    if path.stat().st_mtime < epoch - 2:
        raise RuntimeError('D7VK log predates this game process')
    text = path.read_text(errors='replace')
    if 'D3D9Format::X8R8G8B8' not in text or 'VK_FORMAT_B8G8R8A8_UNORM' not in text:
        raise RuntimeError('Current log lacks requested/actual32bit format proof')
    return {'path': str(path), 'sha256': digest(path), 'mtime': path.stat().st_mtime,
            'processStartUnixApprox': epoch,
            'requested': 'D3D9Format::X8R8G8B8', 'actual': 'VK_FORMAT_B8G8R8A8_UNORM',
            'lines': [s for s in text.splitlines() if any(x in s for x in
                      ('X8R8G8B8', 'B8G8R8A8', 'Render resolution', 'Raster viewport', 'Buffer size:'))]}


class OwnedWindow:
    def __init__(self, window_id):
        from Xlib import X, XK, display
        from Xlib.ext import xtest
        self.X, self.xtest = X, xtest
        self.d = display.Display()
        self.root = self.d.screen().root
        self.window = self.d.create_resource_object('window', window_id)
        self.held = set()
        self.codes = {k: self.d.keysym_to_keycode(XK.string_to_keysym(v)) for k, v in KEYSYMS.items()}
        if not all(self.codes.values()):
            raise RuntimeError('X server lacks a required keycode')
        try:
            self.initial = self.inspect()
            bitmap = self.d.query_keymap()
            if any(bitmap[code // 8] & (1 << (code % 8)) for code in self.codes.values()):
                raise RuntimeError('A capture key is already physically/logically held')
        except Exception:
            self.d.close()
            raise

    def inspect(self):
        g = self.window.get_geometry()
        name = self.window.get_wm_name() or ''
        if (g.width, g.height) != (640, 480) or not str(name).startswith('KAOReference'):
            raise RuntimeError('Window is not the owned contained KAOReference640x480 desktop')
        active = self.root.get_full_property(self.d.intern_atom('_NET_ACTIVE_WINDOW'), self.X.AnyPropertyType)
        if active is None or int(active.value[0]) != self.window.id:
            raise RuntimeError('Owned reference desktop is not active')
        prop = self.window.get_full_property(self.d.intern_atom('_NET_WM_PID'), self.X.AnyPropertyType)
        if prop is None or len(prop.value) != 1:
            raise RuntimeError('Window lacks a verifiable process owner')
        pid = int(prop.value[0])
        p = Path('/proc') / str(pid)
        if p.stat().st_uid != os.getuid():
            raise RuntimeError('Window owner is a different user')
        env = (p / 'environ').read_bytes().split(b'\0')
        if ('WINEPREFIX=' + str(PREFIX)).encode() not in env:
            raise RuntimeError('Window process is not from the owned Wine prefix')
        return {'id': hex(self.window.id), 'name': name, 'size': [g.width, g.height],
                'ownerPid': pid, 'active': True, 'prefix': str(PREFIX)}

    def keys(self, desired):
        # Every press is guarded. Releases also occur unconditionally in cleanup.
        self.inspect()
        changes = []
        for key in sorted(self.held - desired):
            self.xtest.fake_input(self.d, self.X.KeyRelease, self.codes[key])
            self.held.remove(key)
            changes.append({'key': key, 'action': 'up'})
        for key in sorted(desired - self.held):
            # Record ownership before a potentially failing server round-trip.
            self.held.add(key)
            self.xtest.fake_input(self.d, self.X.KeyPress, self.codes[key])
            changes.append({'key': key, 'action': 'down'})
        self.d.sync()
        return changes

    def release(self):
        released = []
        for key in sorted(self.held):
            self.xtest.fake_input(self.d, self.X.KeyRelease, self.codes[key])
            released.append(key)
        self.d.sync()
        self.held.clear()
        return released


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--pid', type=int, required=True)
    ap.add_argument('--window', type=lambda s: int(s, 0), required=True)
    ap.add_argument('--case', choices=CASES, required=True)
    ap.add_argument('--label', required=True)
    ap.add_argument('--d7vk-log', type=Path, required=True)
    ap.add_argument('--seconds', type=float, default=8)
    ap.add_argument('--wait-idle-seconds', type=float, default=10)
    a = ap.parse_args(argv)
    if (not re.fullmatch(r'[A-Za-z0-9_-]+', a.label) or not 2 <= a.seconds <= 12
            or not 0 <= a.wait_idle_seconds <= 15):
        ap.error('Use a safe unique label,2..12capture seconds and0..15idle-wait seconds')
    out = ROOT / 'evidence/reference' / (a.label + '.json')
    if out.exists():
        ap.error('Evidence already exists; use a new label')
    case = CASES[a.case]
    validate_case(case)
    report = {'status': 'preflight', 'case': a.case, 'requested': case,
              'startedUnix': time.time(), 'nativeMemoryWrites': False,
              'gameFileWrites': False, 'keyboard': 'XTest scheduled ordinary keys',
              'scope': 'Bounded native control observation, not complete controller/campaign/AV parity.',
              'limits': 'Separate process-memory reads are not atomic. Cross-tick rows are retained but excluded from key decisions. Tick-stable rows can still span updates within the same native tick. XTest request time can precede effective sampled input.',
              'fields': {k: {'address': hex(v[0]), 'littleEndianStruct': v[1]} for k, v in FIELDS.items()},
              'events': [], 'samples': [], 'crossTickRows': [], 'cleanup': {}}
    fd = None
    window = None
    baseline = None
    previous = None
    start = time.perf_counter()
    old_handlers = {}
    try:
        identity = process_identity(a.pid)
        report['process'] = identity
        report['sourceBefore'] = verify_sources()
        if not report['sourceBefore']['allUnchanged']:
            raise RuntimeError('Protected original hashes changed before capture')
        report['cloneBefore'] = [file_identity(GAME / p) for p in ('kao.ini', 'kao.set', 'current.sav')]
        if not re.search(r'^\s*BPP\s*=\s*32\s*$', (GAME / 'kao.ini').read_text(), re.M):
            raise RuntimeError('Clone launcher setting is notBPP32')
        report['colorProof'] = color_log_proof(a.d7vk_log, identity['startTicks'])
        window = OwnedWindow(a.window)
        report['windowBefore'] = window.initial
        fd = os.open(f'/proc/{a.pid}/mem', os.O_RDONLY)

        def read(address, fmt):
            values = struct.unpack('<' + fmt, os.pread(fd, struct.calcsize('<' + fmt), address))
            return values[0] if len(values) == 1 else list(values)

        def interrupted(signum, _frame):
            raise RuntimeError(f'Capture interrupted by signal{signum}')

        for sig in (signal.SIGINT, signal.SIGTERM):
            old_handlers[sig] = signal.signal(sig, interrupted)
        index = 0
        start = time.perf_counter()
        idle_wait_start = start
        last_progress = start
        while time.perf_counter() - start < (a.seconds if baseline else a.wait_idle_seconds):
            before = read(0x557d3c, 'I')
            row = {name: read(address, fmt) for name, (address, fmt) in FIELDS.items()}
            row.update(scene=os.pread(fd, 64, 0x55a888).split(b'\0')[0].decode('ascii', errors='replace'),
                       gameplay=read(0x55b07c, 'I'), wallSeconds=time.perf_counter() - start)
            after = read(0x557d3c, 'I')
            row.update(tickBefore=before, tickAfter=after)
            if not before == row['worldTick'] == after:
                report['crossTickRows'].append(row)
                if time.perf_counter() - last_progress > .25:
                    raise RuntimeError('No tick-stable sample for250ms')
                time.sleep(.0005)
                continue
            validate_row(row, baseline, previous)
            window.inspect()
            if process_identity(a.pid) != identity:
                raise RuntimeError('Game PID identity changed')
            if baseline is None:
                report.setdefault('initialObserved', row)
                if not row['grounded']:
                    raise RuntimeError('Start from observed settled ground')
                if any(row[k] for k in ('forward', 'backward', 'right', 'left', 'strafeLeft', 'strafeRight', 'jump')):
                    raise RuntimeError('Start with no effective controls held')
                if row['sourceAnimation'] != 2 or row['targetAnimation'] != 2:
                    # Ordinary idle gestures eventually return to stop. Wait
                    # without input rather than admitting from a different graph.
                    last_progress = time.perf_counter()
                    time.sleep(.001)
                    continue
                report['settledWaitSeconds'] = time.perf_counter() - idle_wait_start
                start = time.perf_counter()
                row['wallSeconds'] = 0
                baseline = dict(row)
                report['baseline'] = baseline
                report['status'] = 'running'
            tick = row['worldTick']
            elapsed = tick - baseline['worldTick']
            if previous != tick:
                report['samples'].append(row)
                previous = tick
                last_progress = time.perf_counter()
            else:
                report['samples'][-1] = row
            if time.perf_counter() - last_progress > .25:
                raise RuntimeError('Game tick stalled for250ms')
            if elapsed >= case['durationTicks']:
                report['status'] = 'completed'
                break
            due = next_schedule(case, index, elapsed)
            if due:
                requested, desired = due
                changes = window.keys(desired)
                report['events'].append({'requestedOffset': requested, 'observedOffset': elapsed,
                                         'tick': tick, 'wallSeconds': time.perf_counter() - start,
                                         'desired': sorted(desired), 'changes': changes})
                index += 1
            time.sleep(.0005)
        else:
            raise RuntimeError('Capture wall-clock deadline reached' if baseline
                               else 'Settled stop animation was not observed before idle-wait deadline')
    except Exception as error:
        report['status'] = 'aborted'
        report['error'] = f'{type(error).__name__}: {error}'
    finally:
        if window is not None:
            try:
                report['cleanup']['releasedKeys'] = window.release()
                report['cleanup']['allOwnedKeysReleased'] = not window.held
            except Exception as error:
                report['cleanup']['releaseError'] = repr(error)
                report['status'] = 'aborted'
            try:
                window.d.close()
            except Exception as error:
                report['cleanup']['displayCloseError'] = repr(error)
        if fd is not None:
            os.close(fd)
        for sig, previous_handler in old_handlers.items():
            signal.signal(sig, previous_handler)
        report['endedUnix'] = time.time()
        report['cleanup']['runtimeLeftRunning'] = True  # Tool did not launch it.
        try:
            report['cloneAfter'] = [file_identity(GAME / p) for p in ('kao.ini', 'kao.set', 'current.sav')]
            report['cleanup']['cloneFilesUnchanged'] = report.get('cloneBefore') == report['cloneAfter']
            report['sourceAfter'] = verify_sources()
            if not report['sourceAfter']['allUnchanged']:
                report['status'] = 'aborted'
                report['cleanup']['sourceChanged'] = True
            if 'cloneBefore' in report and not report['cleanup']['cloneFilesUnchanged']:
                report['status'] = 'aborted'
            if 'colorProof' in report:
                retained_log = out.with_suffix('.d7vk.log')
                retained_log.write_bytes(a.d7vk_log.read_bytes())
                report['colorProof']['retained'] = file_identity(retained_log)
        except Exception as error:
            report['cleanup']['verificationError'] = repr(error)
            report['status'] = 'aborted'
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(json.dumps(report, indent=2, allow_nan=False) + '\n')
    print(json.dumps({'path': str(out), 'status': report['status'],
                      'samples': len(report['samples']), 'crossTickRows': len(report['crossTickRows']),
                      'events': len(report['events']), 'error': report.get('error'), 'cleanup': report['cleanup']}))
    return 0 if report['status'] == 'completed' else 1


if __name__ == '__main__':
    raise SystemExit(main())
