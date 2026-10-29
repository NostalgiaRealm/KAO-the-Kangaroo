"""Bounded ordinary-input route and read-only Level12 platform observation.

No process launch, process-memory writes, teleport, signals, save manipulation,
or audio routing. The lifecycle owner supplies its guarded sampler/key callbacks
and remains responsible for exact clone ownership and unconditional cleanup.
"""
import hashlib
import json
import math
from pathlib import Path

PLATFORMS = {*(f'szalupa_{n}' for n in range(1, 7)), 'szalupa_end1', 'szalupa_end2',
             'podest_1', 'podest_2', 'podest_3'}
ORDINARY_KEYS = {'Up', 'Down', 'Left', 'Right', 'space', 'Control_L', 'Alt_L', 'c', 'x', 'z'}


def finite(value):
    return type(value) in (int, float) and math.isfinite(value)


def xyz(value):
    return isinstance(value, (list, tuple)) and len(value) == 3 and all(finite(x) for x in value)


def distance(a, b):
    return math.dist(a, b)


def sample_platforms(read, names):
    """read(address, little-endian struct) returns a scalar or list.

    Field layout reuses capture_reference_view.py and the retained original
    carry disassembly. Do not infer authoring IDs from native heap pointers.
    Tick brackets expose non-atomic samples; there is no process suspension.
    """
    if not names or not set(names) <= PLATFORMS:
        raise ValueError('Only named authored Level12 boats/lifts are supported')
    start = read(0x557d3c, 'I')
    count, base = read(0x635750, 'I'), read(0x635754, 'I')
    if not 0 < count < 4096 or not 0x10000 <= base < 0x80000000 - count * 512:
        raise RuntimeError('Invalid native map-object table')
    support = read(0x565964, 'I')
    objects, support_name = {}, None
    for index in range(count):
        address = base + index * 512
        raw = read(address + 0x98, '32s')
        name = raw.split(b'\0')[0].decode('ascii', errors='replace')
        if address == support:
            support_name = name
        if name not in names:
            continue
        if name in objects:
            raise RuntimeError('Ambiguous native platform name ' + name)
        objects[name] = {
            'address': address, 'index': index,
            'frame': read(address + 0x100, 'I'), 'motion': read(address + 0x104, 'I'),
            'frozen': read(address + 0x10c, 'I'), 'ended': read(address + 0x110, 'I'),
            'reverse': read(address + 0x8c, 'I'), 'flags': read(address + 0x34, 'I'),
            'position': read(address + 0x178, '3f'), 'rotation': read(address + 0x148, '3H'),
            'matrix4x4': read(address + 0xb8, '16f'),
        }
        if not xyz(objects[name]['position']) or not all(map(finite, objects[name]['matrix4x4'])):
            raise RuntimeError('Nonfinite native platform pose')
    if set(objects) != set(names):
        raise RuntimeError('Expected authored platform is missing from native table')
    result = {
        'tickStart': start, 'supportPointer': support, 'supportName': support_name,
        'floorFacePointer': read(0x566098, 'I'),
        'supportLocalPosition': read(0x5669f4, '3f'),
        'supportHeadingAnchors': read(0x5660c4, '3f'),
        'priorSupportNormal': read(0x56699c, '3f'),
        'platforms': objects,
    }
    result['tickEnd'] = read(0x557d3c, 'I')
    result['sameTick'] = result['tickStart'] == result['tickEnd']
    return result


def load_route(root, path, profile_save_sha):
    """Admit only a route tied to retained, ordinarily reached native evidence.

    This validates identity and bounds, not geometric reachability. Routes are
    prepared incrementally after native entry; no executable Level12 route is
    shipped before an actual native start exists.
    """
    root = Path(root).resolve()
    route = json.loads(Path(path).read_text())
    if route.get('schema') != 1 or route.get('scene') != 'level.12':
        raise ValueError('Expected schema1 Level12 platform route')
    if route.get('earnedSaveSha256') != profile_save_sha:
        raise ValueError('Route belongs to a different earned boundary')
    evidence = route.get('nativeStart', {})
    source = (root / evidence.get('path', '')).resolve()
    if not source.is_relative_to(root / 'evidence/reference'):
        raise ValueError('Native start must be retained reference evidence')
    raw = source.read_bytes()
    if hashlib.sha256(raw).hexdigest() != evidence.get('sha256'):
        raise ValueError('Native start evidence changed')
    report = json.loads(raw)
    if report.get('saveSha256') != profile_save_sha or report.get('scene') != 'level.12':
        raise ValueError('Native start does not bind the earned Level12 save')
    if not report.get('colorProof') or not report.get('protectedBefore', {}).get('allUnchanged'):
        raise ValueError('Native start lacks original-source / 32-bit proof')
    index = evidence.get('sampleIndex')
    if type(index) is not int or index < 0 or index >= len(report.get('samples', [])):
        raise ValueError('Missing actual native start sample')
    anchor = report['samples'][index]
    if anchor.get('scene') != 'level.12' or anchor.get('mode') != [640, 480, 32] or not anchor.get('grounded'):
        raise ValueError('Native route requires a grounded observed Level12 start')
    steps = route.get('steps', [])
    if not 1 <= len(steps) <= 80:
        raise ValueError('Require1..80 bounded ordinary segments')
    total = 0
    for step in steps:
        if type(step.get('ticks')) is not int or not 1 <= step['ticks'] <= 250:
            raise ValueError('Segment requires1..250 ticks')
        total += step['ticks']
        if not isinstance(step.get('keys'), list) or len(set(step['keys'])) != len(step['keys']) or not set(step['keys']) <= ORDINARY_KEYS:
            raise ValueError('Invalid ordinary controls')
        if not xyz(step.get('startPosition')) or not xyz(step.get('endPosition')):
            raise ValueError('Segments require native XYZ start and endpoint')
        if any(not finite(step.get(k)) or not 0 < step[k] <= 40 for k in ('startRadius', 'endRadius')):
            raise ValueError('Segment pose radii must be0..40')
        if not finite(step.get('minimumY')) or type(step.get('health')) is not int or not 1 <= step['health'] <= 100:
            raise ValueError('Segment requires explicit floor and health guards')
        if type(step.get('groundedEnd')) is not bool:
            raise ValueError('Each segment must state its grounded endpoint expectation')
        if step.get('supportEnd') is not None and (step['supportEnd'] not in PLATFORMS or not step['groundedEnd']):
            raise ValueError('Unsupported named landing support')
    if total > 3000:
        raise ValueError('Route exceeds3000 ticks; split at actual observed waypoints')
    first = steps[0]
    if distance(first['startPosition'], anchor['position']) > first['startRadius'] or first['health'] != anchor['health']:
        raise ValueError('Route first pose/health differs from retained native sample')
    observe = route.get('observe', {})
    if observe.get('platform') not in PLATFORMS or type(observe.get('ticks')) is not int or not 1 <= observe['ticks'] <= 800:
        raise ValueError('Require a named platform and1..800 passive observation ticks')
    if not anchor.get('platformObservation', {}).get('sameTick') or observe['platform'] not in anchor.get('platformObservation', {}).get('platforms', {}):
        raise ValueError('Native start lacks measured target-platform phase')
    # Bind actual phase as well as pose; a repeatable entry pose alone does not
    # establish an equivalent moving-platform/script clock.
    route['_observedStartPlatform'] = anchor['platformObservation']['platforms'][observe['platform']]
    return route


def run_route(route, sample, inspect, set_keys, release, sleep, monotonic, deadline):
    """Callbacks belong to the exact owned native lifecycle, not an arbitrary UI.

    sample includes the base native fields and `platformObservation` above.
    Guards stop on any damage (including heal-then-hit), tick rewind/gap, scene
    exit, focus loss, pose mismatch or wrong landing support. No retries occur.
    """
    records, last_tick, last_health = [], None, None

    def capture():
        nonlocal last_tick, last_health
        if monotonic() >= deadline:
            raise RuntimeError('Native route deadline exceeded')
        inspect()
        row = sample()
        if row.get('scene') != 'level.12' or not row.get('playing') or row.get('menuVisible') or row.get('mode') != [640, 480, 32]:
            raise RuntimeError('Native scene/play/display guard')
        tick, health = row['worldTick'], row['health']
        if last_tick is not None and not 0 <= tick - last_tick <= 12:
            raise RuntimeError('Native tick rewind or observation gap')
        if last_health is not None and health < last_health:
            raise RuntimeError('Native damage guard')
        last_tick, last_health = tick, health
        records.append(row)
        return row

    try:
        for index, step in enumerate(route['steps']):
            row = capture()
            if distance(row['position'], step['startPosition']) > step['startRadius'] or row['health'] != step['health'] or row['position'][1] < step['minimumY']:
                raise RuntimeError('Native segment start mismatch at' + str(index))
            if index == 0 and '_observedStartPlatform' in route:
                if not row['platformObservation']['sameTick']:
                    raise RuntimeError('Native start phase spans simulation ticks')
                expected = route['_observedStartPlatform']
                current = row['platformObservation']['platforms'][route['observe']['platform']]
                if any(current[k] != expected[k] for k in ('frame', 'motion', 'frozen', 'reverse')) or distance(current['position'], expected['position']) > .01:
                    raise RuntimeError('Native starting platform phase differs from retained observation')
            start = row['worldTick']
            until = min(deadline, monotonic() + 15)
            set_keys(set(step['keys']))
            while row['worldTick'] - start < step['ticks']:
                if monotonic() >= until:
                    raise RuntimeError('Native segment made insufficient progress')
                row = capture()
                if row['position'][1] < step['minimumY']:
                    raise RuntimeError('Native fall guard')
                sleep(.004)
            release()
            if distance(row['position'], step['endPosition']) > step['endRadius']:
                raise RuntimeError('Native segment endpoint mismatch at' + str(index))
            if bool(row['grounded']) != step['groundedEnd']:
                raise RuntimeError('Native segment grounded state mismatch')
            if step.get('supportEnd') is not None and row['platformObservation']['supportName'] != step['supportEnd']:
                raise RuntimeError('Native segment landed on wrong owner')
        target, ticks = route['observe']['platform'], route['observe']['ticks']
        row = capture()
        if not row['grounded'] or row['platformObservation']['supportName'] != target:
            raise RuntimeError('Passive carry requires actual target-platform support')
        start = row['worldTick']
        until = min(deadline, monotonic() + 15)
        while row['worldTick'] - start < ticks:
            if monotonic() >= until:
                raise RuntimeError('Native carry observation made insufficient progress')
            row = capture()
            if not row['grounded'] or row['platformObservation']['supportName'] != target:
                raise RuntimeError('Native passive support changed; retain partial observation')
            sleep(.004)
        return {'completed': True, 'samples': records,
                'scope': 'Ordinary-input native observation only. Tick-bracketed reads are not an atomic physics trace; compare sameTick rows and record gaps.'}
    finally:
        release()
