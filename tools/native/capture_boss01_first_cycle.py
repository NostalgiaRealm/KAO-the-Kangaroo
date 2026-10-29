#!/usr/bin/env python3
"""Prepare/run one bounded Boss1 attempt in an already running owned clone.

No launch, save installation, memory writes, process stopping or focus changes.
Runtime use requires a separate GPU/runtime handoff; importing/testing is inert.
Native observations remain XYZ. Only the external steering adapter reflects Z.
"""
import argparse
from contextlib import contextmanager
import json
import math
import os
from pathlib import Path
import re
import signal
import struct
import time

try:
    from .boss01_radial_controller import ObservedBoss01Radial
    from .capture_player_controls import (ROOT, GAME, FIELDS, OwnedWindow,
        process_identity, file_identity, digest, verify_sources, color_log_proof)
except ImportError:  # Direct script invocation.
    from boss01_radial_controller import ObservedBoss01Radial
    from capture_player_controls import (ROOT, GAME, FIELDS, OwnedWindow,
        process_identity, file_identity, digest, verify_sources, color_log_proof)

ACTOR_BASE, ACTOR_STRIDE = 0x513c40, 0x2e0
ACTOR_FIELDS = {
    'position': (0x08, '3f'), 'yawIndex': (0x18, 'I'), 'yawDegrees': (0x24, 'f'),
    'motion': (0x30, 'I'), 'frame': (0x34, 'I'),
    'sourceMotion': (0x3c, 'I'), 'sourceFrame': (0x40, 'I'),
    'pendingSlot': (0x44, 'I'), 'pendingFrame': (0x48, 'I'),
    'blendFrames': (0x4c, 'I'), 'blendProgress': (0x50, 'I'),
    'cooldown': (0x58, 'i'), 'contactCooldown': (0x5c, 'i'), 'state': (0x60, 'B'),
    'speed': (0x74, 'f'), 'speedDelta': (0x78, 'f'),
    'pathIndex': (0x7c, 'i'), 'pathFraction': (0x80, 'f'),
    'attackPower': (0x118, 'i'), 'clock': (0x128, 'I'),
    'flags': (0x140, 'I'), 'alpha': (0x144, 'I'),
    'specialType': (0x210, 'i'), 'slot': (0x228, 'I'), 'sourceSlot': (0x22c, 'I'),
    'fade': (0x24c, 'i'), 'fadeStart': (0x250, 'i'), 'chaseTicks': (0x254, 'i'),
    'wait': (0x258, 'i'), 'floor': (0x260, 'f'), 'velocity': (0x264, 'f'),
    'push': (0x268, 'f'), 'direction': (0x270, '3f'), 'pendingFlag': (0x2c0, 'I'),
}
EXTRA_FIELDS = {
    'gameplay': (0x55b07c, 'I'), 'pendingSceneState': (0x557d38, 'i'),
    'fallTicks': (0x578d84, 'I'), 'deathTicks': (0x565c64, 'I'),
    'hits': (0x523860, 'i'), 'requiredHits': (0x4cf1a0, 'i'),
    'bossIndex': (0x523868, 'i'), 'anvilOrigin': (0x523870, '3f'),
    'anvilHitLock': (0x5238b8, 'i'), 'winLock': (0x5238ac, 'i'),
    'celebration': (0x52389c, 'i'), 'cameraSmoothPosition': (0x524920, '3f'),
    'rngState': (0x4cd5b8, 'I'), 'contactCounter': (0x566998, 'i'),
    'cullingEnabled': (0x55acf8, 'I'), 'farClip': (0x55b1c8, 'i'),
}
ALLOWED_KEYS = frozenset(('forward', 'turnLeft', 'turnRight', 'punch'))
STRATEGIES = ('direct', 'radial')


def unpack(raw, offset, fmt):
    value = struct.unpack_from('<' + fmt, raw, offset)
    return value[0] if len(value) == 1 else list(value)


def sample_native(pread):
    """pread(size,address) must be read-only. Preserve full actor bytes as well."""
    def read(address, fmt):
        return unpack(pread(struct.calcsize('<' + fmt), address), 0, fmt)
    before = read(0x557d3c, 'I')
    count = read(0x513c30, 'I')
    if count != 2:
        raise RuntimeError(f'Expected two Boss1 actors, observed {count}')
    raw = pread(count * ACTOR_STRIDE, ACTOR_BASE)
    if len(raw) != count * ACTOR_STRIDE:
        raise RuntimeError('Short actor-array read')
    row = {name: read(address, fmt) for name, (address, fmt) in {**FIELDS, **EXTRA_FIELDS}.items()}
    row['scene'] = pread(64, 0x55a888).split(b'\0')[0].decode('ascii', errors='replace')
    row['actors'] = [{'index': i, **{name: unpack(raw, i * ACTOR_STRIDE + offset, fmt)
        for name, (offset, fmt) in ACTOR_FIELDS.items()}} for i in range(count)]
    row['actorBytesHex'] = raw.hex()
    row.update(tickBefore=before, tickAfter=read(0x557d3c, 'I'))
    return row


def prepared_observation(row):
    """Same coordinate convention and compact shape as the observed JS driver."""
    def vector(p):
        return {'x': p[0], 'y': p[1], 'z': -p[2]}
    return {'tick': row['worldTick'], 'hits': row['hits'],
        'state': {**vector(row['position']), 'yawUnits': row['yaw'], 'health': row['health']},
        'actors': [{**a, 'position': vector(a['position']),
                    'origin': vector(row['anvilOrigin']) if a['specialType'] == 5 else None}
                   for a in row['actors']]}


class ObservedBoss01:
    """Python translation of ObservedBoss01Controller, not native gameplay code.

    Strategy constants are browser-tested route choices. They are not engine
    rules and are not asserted successful for native XTest until a live run.
    """
    def __init__(self, target_hits=1, max_ticks=1500):
        self.target_hits, self.max_ticks = target_hits, max_ticks
        self.phase, self.target, self.dodge = 'lure', None, None
        self.start_tick, self.last_tick = None, None

    def stop(self, reason, success=False):
        return dict(done=True, success=success, reason=reason, phase=self.phase,
                    keys=[], target=self.target)

    def update(self, row):
        o = prepared_observation(row)
        tick, state = o['tick'], o['state']
        anvil = next(a for a in o['actors'] if a['specialType'] == 5)
        boss = next(a for a in o['actors'] if a['specialType'] == 6)
        if self.last_tick is not None and tick < self.last_tick:
            return self.stop('clock rewind')
        if self.last_tick is not None and tick - self.last_tick > 32:
            return self.stop('observation gap')
        if self.start_tick is None:
            self.start_tick = tick
        self.last_tick = tick
        if state['health'] <= 0:
            return self.stop('player dead')
        if state['y'] < -450:
            return self.stop('left central arena floor')
        if o['hits'] >= self.target_hits:
            return self.stop('accepted hit observed', True)
        if tick - self.start_tick > self.max_ticks:
            return self.stop('bounded trial expired')
        origin = anvil['origin']
        bx, bz = boss['position']['x'] - origin['x'], boss['position']['z'] - origin['z']
        length = math.hypot(bx, bz) or 1
        if self.phase == 'lure':
            self.target = [origin['x'] + bx / length * 140, origin['z'] + bz / length * 140]
            if boss['state'] in (2, 4):
                self.phase, self.target = 'trap', [origin['x'], origin['z']]
        if self.phase == 'trap' and anvil['state'] == 0x40 and anvil['wait'] < 150:
            self.phase = 'dodge'
            self.dodge = [origin['x'] - bx / length * 120, origin['z'] - bz / length * 120]
        if self.phase == 'dodge':
            self.target = self.dodge
            if anvil['state'] == 8:
                self.phase = 'lure'
        attacking = boss['state'] == 0x41 and boss['slot'] != 4
        if attacking:
            self.target = [boss['position']['x'], boss['position']['z']]
        dx, dz = self.target[0] - state['x'], self.target[1] - state['z']
        distance = math.hypot(dx, dz)
        # Math.round(x) is floor(x+.5), unlike Python's ties-to-even round().
        desired = math.floor(math.atan2(-dx, dz) * 32768 / math.pi + .5) & 65535
        delta = (desired - state['yawUnits'] + 32768) % 65536 - 32768
        keys = []
        if abs(delta) > 650 and distance > 10:
            keys.append('turnLeft' if delta < 0 else 'turnRight')
        if distance > (55 if attacking else 18) and abs(delta) < 4096:
            keys.append('forward')
        if attacking and distance < 100 and abs(delta) < 4096:
            keys.append('punch')
        return dict(done=False, success=False, phase=self.phase, target=list(self.target),
                    attacking=attacking, distance=distance, delta=delta, keys=keys)


def validate_observation(row, baseline=None, previous_tick=None, *, target_hits=1):
    if [row[k] for k in ('width', 'height', 'bpp')] != [640, 480, 32]:
        raise RuntimeError('Native display mode is not 640x480x32')
    if row['scene'] != 'boss.01' or row['gameplay'] != 1 or row['pendingSceneState'] != 0:
        raise RuntimeError('Boss1 gameplay/scene transition guard')
    if row['health'] <= 0 or row['deathTicks'] or row['fallTicks']:
        raise RuntimeError('Death or fall guard')
    if not 0 <= row['livePhase'] <= 4 or not 0 <= row['drawPhase'] <= 3:
        raise RuntimeError('Unexpected player phase')
    actors = row['actors']
    if sorted(a['specialType'] for a in actors) != [5, 6]:
        raise RuntimeError('Boss1 actor types changed')
    boss = next(a for a in actors if a['specialType'] == 6)
    if row['bossIndex'] != boss['index']:
        raise RuntimeError('Native boss index disagrees with actor type')
    values = row['position'] + row['anvilOrigin'] + row['floorNormal']
    values += [v for a in actors for v in a['position']]
    if not all(math.isfinite(v) for v in values):
        raise RuntimeError('Nonfinite pose')
    x, y, z = row['position']; ox, _, oz = row['anvilOrigin']
    if y < -450 or y > -200 or math.hypot(x - ox, z - oz) > 650:
        raise RuntimeError('Player left bounded central arena')
    if previous_tick is not None and not 0 <= row['worldTick'] - previous_tick <= 32:
        raise RuntimeError('Clock rewind/excessive observation gap')
    if baseline:
        if row['health'] != baseline['health'] or row['lives'] != baseline['lives']:
            raise RuntimeError('Damage/life change guard')
        if row['anvilOrigin'] != baseline['anvilOrigin'] or row['requiredHits'] != baseline['requiredHits']:
            raise RuntimeError('Arena/boss reset guard')
        if not baseline['hits'] <= row['hits'] <= baseline['hits'] + target_hits:
            raise RuntimeError('Unexpected hit-counter change')


class BossOwnedWindow(OwnedWindow):
    def __init__(self, window_id):
        super().__init__(window_id)
        try:
            from Xlib import XK
            code = self.d.keysym_to_keycode(XK.string_to_keysym('Control_L'))
            bitmap = self.d.query_keymap()
            if not code or bitmap[code // 8] & (1 << (code % 8)):
                raise RuntimeError('Punch key absent or already held')
            self.codes['punch'] = code
        except Exception:
            self.d.close()
            raise

    def keys(self, desired):
        if not set(desired) <= ALLOWED_KEYS:
            raise RuntimeError('Controller requested an unsupported key')
        return super().keys(set(desired))


@contextmanager
def released_keys(window, report):
    try:
        yield
    finally:
        report['cleanup']['releasedKeys'] = window.release()
        report['cleanup']['allOwnedKeysReleased'] = not window.held


def capture_session(sample, window, check_identity, emit, report, *, seconds=20,
                    idle_seconds=10, max_ticks=1500, strategy='direct', monotonic=time.monotonic,
                    wall=time.time, sleep=time.sleep, target_hits=1):
    """Injectable loop for offline guard tests. emit persists each raw row first."""
    if strategy not in STRATEGIES:
        raise ValueError('Unknown Boss1 capture strategy')
    if type(target_hits) is not int or not 1 <= target_hits <= 3:
        raise ValueError('Requested hit count must be1..3')
    report['strategy'] = strategy
    report['targetHits'] = target_hits
    start = last_progress = monotonic()
    baseline, previous_tick, first_observed, controller = None, None, None, None
    capture_start, previous_hits = None, None
    while True:
        now = monotonic()
        if now - (capture_start if baseline else start) >= (seconds if baseline else idle_seconds):
            raise RuntimeError('Capture/idle wall-clock deadline reached')
        if now - last_progress > .25:
            raise RuntimeError('No advancing tick-stable observation for 250ms')
        window.inspect()
        check_identity()
        row = sample()
        row.update(wallUnix=wall(), monotonicSeconds=monotonic(), elapsedSeconds=monotonic() - start)
        row['tickStable'] = row['tickBefore'] == row['worldTick'] == row['tickAfter']
        sequence = emit(row)  # Retain even invalid/cross-tick/death rows before checking.
        report['sampleCount'] = sequence + 1
        report['lastObservation'] = row
        if not row['tickStable']:
            report['crossTickRows'] += 1
            sleep(.004)
            continue
        validate_observation(row, baseline or first_observed, previous_tick, target_hits=target_hits)
        if previous_hits is not None and not previous_hits <= row['hits'] <= previous_hits + 1:
            raise RuntimeError('Hit-counter rewind/skipped hit')
        previous_hits = row['hits']
        if first_observed is None:
            first_observed = row
            report['initialObserved'] = row
            if row['hits'] != 0 or not row['grounded']:
                raise RuntimeError('Start a fresh first cycle on settled ground with zero hits')
            if target_hits > row['requiredHits']:
                raise RuntimeError('Requested hits exceed original difficulty requirement')
        changed_tick = previous_tick != row['worldTick']
        if changed_tick:
            previous_tick, last_progress = row['worldTick'], monotonic()
        if baseline is None:
            if any(row[k] for k in ('forward', 'backward', 'left', 'right', 'jump', 'strafeLeft', 'strafeRight')):
                raise RuntimeError('Start with no effective player controls')
            if row['sourceAnimation'] != 2 or row['targetAnimation'] != 2:
                sleep(.004)
                continue
            if any(a['state'] not in (1, 8) for a in row['actors']):
                raise RuntimeError('Start before anvil/boss attack activation')
            baseline = row
            capture_start = monotonic()
            report.update(baseline=row, status='running', settledWaitSeconds=capture_start - start)
            controller_type = ObservedBoss01Radial if strategy == 'radial' else ObservedBoss01
            controller = controller_type(target_hits=row['hits'] + target_hits, max_ticks=max_ticks)
            changed_tick = True
        # A changed hit/health is checked even in a repeated tick. Steering is
        # sampled once per observed native tick; missed ticks are never invented.
        if not changed_tick and row['hits'] == baseline['hits']:
            sleep(.004)
            continue
        decision = controller.update(prepared_observation(row) if strategy == 'radial' else row)
        entry = {'sequence': sequence, 'tick': row['worldTick'], 'wallUnix': wall(),
                 'monotonicSeconds': monotonic(), **decision}
        report['decisions'].append(entry)
        if decision['done']:
            report.update(status='completed' if decision['success'] else 'aborted',
                          reason=decision['reason'])
            return
        desired = set(decision['keys'])
        if desired != window.held:
            event = dict(sequence=sequence, tick=row['worldTick'], wallUnix=wall(),
                         monotonicSeconds=monotonic(), desired=sorted(desired))
            report['events'].append(event)  # Preserve intent even if X fails.
            event['changes'] = window.keys(desired)
            event['completedMonotonicSeconds'] = monotonic()
        sleep(.004)


def json_safe(value):
    # Preserve invalid observations without a JSON serialization failure hiding
    # the guard. ActorBytesHex additionally retains original float bit patterns.
    if isinstance(value, float) and not math.isfinite(value):
        return {'nonfiniteFloat': repr(value)}
    if isinstance(value, dict):
        return {k: json_safe(v) for k, v in value.items()}
    if isinstance(value, (list, tuple)):
        return [json_safe(v) for v in value]
    return value


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--pid', type=int, required=True)
    ap.add_argument('--window', type=lambda v: int(v, 0), required=True)
    ap.add_argument('--label', required=True)
    ap.add_argument('--d7vk-log', type=Path, required=True)
    ap.add_argument('--seconds', type=float, default=20)
    ap.add_argument('--wait-idle-seconds', type=float, default=10)
    ap.add_argument('--max-ticks', type=int, default=1500)
    ap.add_argument('--target-hits', type=int, default=1,
                    help='Stop immediately after1..3 accepted hits; defeat/exit needs separate observation')
    ap.add_argument('--strategy', choices=STRATEGIES, default='direct',
                    help='direct preserves the first attempt; radial is an explicit unvalidated native route')
    a = ap.parse_args(argv)
    max_seconds, max_ticks = (60, 6000) if a.target_hits > 1 else (30, 1500)
    if not re.fullmatch(r'[A-Za-z0-9_-]+', a.label) or not 1 <= a.target_hits <= 3 or not 2 <= a.seconds <= max_seconds or not 1 <= a.wait_idle_seconds <= 15 or not 125 <= a.max_ticks <= max_ticks:
        ap.error('Use a safe unique label,1..3hits,1..15idle seconds; onehit allows2..30seconds/125..1500ticks, multiplehits2..60seconds/125..6000ticks')
    out = ROOT / 'evidence/reference' / (a.label + '.json')
    raw_path, log_path = out.with_suffix('.samples.jsonl'), out.with_suffix('.d7vk.log')
    if any(p.exists() for p in (out, raw_path, log_path)):
        ap.error('Evidence already exists; use a new label')
    report = dict(status='preflight', startedUnix=time.time(), nativeMemoryWrites=False,
        gameFileWrites=False, keyboard='Owned XTest arrows/left Control only',
        strategy=a.strategy,
        requested=dict(seconds=a.seconds, idleWaitSeconds=a.wait_idle_seconds, maxTicks=a.max_ticks, strategy=a.strategy, targetHits=a.target_hits),
        coordinateConvention='Raw native XYZ; controller target/distance use prepared [X,Y,-Z], native yaw unchanged.',
        scope=f'Up to{a.target_hits} accepted Boss1 hits or bounded abort; stops on final requested punch, not defeat/celebration/exit or AV capture. Not a complete native fight by itself.',
        limits='Separate reads are not atomic, including within one tick. Cross-tick rows are retained but never used for input. XTest requests can precede effective sampled input. No interpolation. Runtime is left alive without an injected pause.',
        fields={k: dict(address=hex(a), littleEndianStruct=f) for k, (a, f) in {**FIELDS, **EXTRA_FIELDS}.items()},
        actorLayout=dict(base=hex(ACTOR_BASE), countAddress='0x513c30', stride=ACTOR_STRIDE,
            fields={k: dict(offset=hex(a), littleEndianStruct=f) for k, (a, f) in ACTOR_FIELDS.items()}),
        sampleCount=0, crossTickRows=0, events=[], decisions=[], cleanup={})
    fd, window, journal = None, None, None
    handlers = {}
    try:
        identity = process_identity(a.pid)
        report['process'] = identity
        report['sourceBefore'] = verify_sources()
        if not report['sourceBefore']['allUnchanged']:
            raise RuntimeError('Protected source hashes changed before capture')
        report['cloneBefore'] = [file_identity(GAME / p) for p in ('kao.ini', 'kao.set', 'current.sav')]
        if not re.search(r'^\s*BPP\s*=\s*32\s*$', (GAME / 'kao.ini').read_text(), re.M):
            raise RuntimeError('Clone launcher setting is not BPP32')
        report['colorProof'] = color_log_proof(a.d7vk_log, identity['startTicks'])
        window = BossOwnedWindow(a.window)
        report['windowBefore'] = window.initial
        fd = os.open(f'/proc/{a.pid}/mem', os.O_RDONLY)
        journal = raw_path.open('x', buffering=1)

        def emit(row):
            sequence = report['sampleCount']
            journal.write(json.dumps(json_safe(dict(sequence=sequence, **row)), allow_nan=False) + '\n')
            return sequence

        def check_identity():
            if process_identity(a.pid) != identity:
                raise RuntimeError('Game PID identity changed')

        def interrupted(signum, _frame):
            raise RuntimeError(f'Capture interrupted by signal {signum}')

        for sig in (signal.SIGINT, signal.SIGTERM):
            handlers[sig] = signal.signal(sig, interrupted)
        with released_keys(window, report):
            capture_session(lambda: sample_native(lambda size, addr: os.pread(fd, size, addr)),
                window, check_identity, emit, report, seconds=a.seconds,
                idle_seconds=a.wait_idle_seconds, max_ticks=a.max_ticks, strategy=a.strategy, target_hits=a.target_hits)
    except Exception as error:
        report.update(status='aborted', error=f'{type(error).__name__}: {error}')
    finally:
        if window is not None:
            try:
                if window.held:
                    report['cleanup']['releasedKeysAfterError'] = window.release()
                report['cleanup']['allOwnedKeysReleased'] = not window.held
            except Exception as error:
                report['cleanup']['releaseError'] = repr(error)
                report['status'] = 'aborted'
            try:
                window.d.close()
            except Exception as error:
                report['cleanup']['displayCloseError'] = repr(error)
                report['status'] = 'aborted'
        if fd is not None:
            os.close(fd)
        if journal is not None:
            journal.close()
            report['rawObservations'] = file_identity(raw_path)
        for sig, handler in handlers.items():
            signal.signal(sig, handler)
        report['endedUnix'] = time.time()
        report['cleanup']['runtimeLeftRunning'] = True
        try:
            report['cloneAfter'] = [file_identity(GAME / p) for p in ('kao.ini', 'kao.set', 'current.sav')]
            report['cleanup']['cloneFilesUnchanged'] = report.get('cloneBefore') == report['cloneAfter']
            report['sourceAfter'] = verify_sources()
            if not report['sourceAfter']['allUnchanged'] or ('cloneBefore' in report and not report['cleanup']['cloneFilesUnchanged']):
                report['status'] = 'aborted'
            if 'colorProof' in report:
                with log_path.open('xb') as retained:
                    retained.write(a.d7vk_log.read_bytes())
                report['colorProof']['retained'] = file_identity(log_path)
            report['toolSources'] = {p: digest(ROOT / p) for p in (
                'tools/native/capture_boss01_first_cycle.py', 'tools/native/capture_player_controls.py',
                'tools/observed_boss01_controller.mjs', 'tools/native/boss01_radial_controller.py',
                'tools/observed_boss01_repeat_controller.mjs')}
        except Exception as error:
            report['cleanup']['verificationError'] = repr(error)
            report['status'] = 'aborted'
        with out.open('x') as target:
            target.write(json.dumps(json_safe(report), indent=2, allow_nan=False) + '\n')
    print(json.dumps(dict(path=str(out), status=report['status'], samples=report['sampleCount'],
        crossTickRows=report['crossTickRows'], events=len(report['events']), error=report.get('error'))))
    return 0 if report['status'] == 'completed' else 1


if __name__ == '__main__':
    raise SystemExit(main())
