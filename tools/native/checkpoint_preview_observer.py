"""Bounded ordinary-input checkpoint observation, without runtime ownership.

The caller owns launch, read-only memory, window, key release and restoration.
This module never opens a process or writes memory. It requests only Return,
and retains screenshots plus model animation fields already written by native
004136d0. Those fields are a last draw request, not a same-tick GPU readback.
"""
import math

ACTIVE_MODEL = 0x5231E0
AVAILABLE_MODEL = 0x5233A0


def read_checkpoint(read):
    """Decode source-proved marker/model fields from the caller's O_RDONLY fd."""
    before = read(0x557D3C, 'I')
    active = read(0x522F4C, 'I')
    available = read(0x522E8C, 'I')
    if active != ACTIVE_MODEL or available != AVAILABLE_MODEL:
        raise RuntimeError('Checkpoint models are not the expected loaded native objects')
    motion_table = read(active + 0x38, 'I')
    if motion_table < 0x10000:
        raise RuntimeError('Active checkpoint motion table is not loaded')
    row = {
        'tickBefore': before,
        'carried': read(0x566B74, 'I'),
        'nextPlacementTick': read(0x566BB0, 'I'),
        'pendingState': read(0x557D38, 'I'),
        'archiveAvailable': read(0x523660, 'I'),
        'archivePointer': read(0x52366C, 'I'),
        'position': read(0x523618, '3f'),
        'type': read(0x523628, 'I'),
        'visible': read(0x523641, 'B'),
        'reflectionEnabled': read(0x523640, 'B'),
        'reflectionHeight': read(0x52363C, 'f'),
        'activeModel': active, 'availableModel': available,
        'activeTexture': read(active + 0x28, 'I'),
        'availableTexture': read(available + 0x28, 'I'),
        'scale': read(0x522F50, 'f'),
        'frameCount': read(motion_table, 'I'),
        'lastDrawAnimation': read(active + 0x8C, '5f'),
    }
    row['tickAfter'] = read(0x557D3C, 'I')
    row['sameTickRead'] = before == row['tickAfter']
    return row


def guard(row, initial, previous_tick=None):
    if row['scene'] != 'level.11' or not row['playing'] or row['menuVisible']:
        raise RuntimeError('Checkpoint observation left active Level11')
    if row['mode'] != [640, 480, 32] or row['maskActive']:
        raise RuntimeError('Checkpoint observation requires settled native32 presentation')
    if row['worldTick'] < 300:
        raise RuntimeError('Entry has not settled')
    if previous_tick is not None and not 0 <= row['worldTick'] - previous_tick <= 12:
        raise RuntimeError('Tick rewind or observation gap exceeds12')
    if any(row[key] != initial[key] for key in ('health', 'lives', 'coins')):
        raise RuntimeError('Inventory changed during stationary checkpoint observation')
    if not row['grounded'] or row['floorNormal'][1] < .8:
        raise RuntimeError('Checkpoint observation lost safe placement support')
    if math.dist(row['position'], initial['position']) > 4:
        raise RuntimeError('Player moved outside stationary checkpoint observation')
    checkpoint = row['checkpointObservation']
    if checkpoint['frameCount'] != 31 or checkpoint['scale'] != .5:
        raise RuntimeError('Unexpected active checkpoint model metadata')
    if not checkpoint['activeTexture'] or checkpoint['activeTexture'] != checkpoint['availableTexture']:
        raise RuntimeError('Native checkpoint texture alias differs from recovered loader')


def run_preview(sample, inspect, set_keys, release_keys, capture, sleep, monotonic, deadline):
    """Place one real carried checkpoint and observe three source animation cycles."""
    initial = sample()
    inspect()
    guard(initial, initial)
    marker = initial['checkpointObservation']
    if marker['carried'] != 1 or marker['visible'] or marker['pendingState']:
        raise RuntimeError('Expected genuine fresh Level11 with one unplaced checkpoint')
    if initial['worldTick'] < marker['nextPlacementTick']:
        raise RuntimeError('Checkpoint placement cooldown has not expired')
    start_tick = initial['worldTick']
    end_time = min(deadline, monotonic() + 12)
    previous_tick = start_tick
    samples = [initial]
    frames = []
    committed = None
    released = False
    next_capture = None
    action = {'key': 'Return', 'startTick': start_tick, 'releaseTick': None}
    try:
        set_keys(['Return'])
        while True:
            if monotonic() >= end_time:
                raise RuntimeError('Checkpoint observation exceeded12seconds')
            inspect()
            row = sample()
            guard(row, initial, previous_tick)
            previous_tick = row['worldTick']
            samples.append(row)
            elapsed = row['worldTick'] - start_tick
            if not released and elapsed >= 8:
                release_keys()
                released = True
                action['releaseTick'] = row['worldTick']
            marker = row['checkpointObservation']
            if committed is None and marker['carried'] == 0:
                expected = [initial['position'][0], initial['position'][1] + 120, initial['position'][2]]
                if marker['visible'] != 1 or marker['type'] != 11 or not marker['archiveAvailable']:
                    raise RuntimeError('Consumed item without expected visible checkpoint')
                if math.dist(marker['position'], expected) > 4:
                    raise RuntimeError('Checkpoint placement position differs from stationary hero+120')
                committed = row
                next_capture = row['worldTick']
            if committed is None and elapsed > 64:
                raise RuntimeError('Ordinary Return did not place a checkpoint within64ticks')
            if committed is not None:
                if marker['carried'] != 0 or marker['visible'] != 1 or marker['type'] != 11:
                    raise RuntimeError('Placed checkpoint state changed unexpectedly')
                if row['worldTick'] >= next_capture:
                    name = f'checkpoint-{len(frames):02}'
                    capture(name, row)
                    frames.append({'file': name + '.png', 'worldTick': row['worldTick'],
                                   'lastDrawAnimation': marker['lastDrawAnimation']})
                    next_capture += 31
                if row['worldTick'] - committed['worldTick'] >= 372 and released:
                    break
            sleep(.004)
    finally:
        release_keys()
    # A newly visible marker may precede its first draw call. Retain those raw
    # observations, but qualify animation from complete native draw requests.
    draw_requests = [row['checkpointObservation']['lastDrawAnimation'] for row in samples
                     if row['checkpointObservation']['visible']]
    coherent_draws = [d for d in draw_requests if d[0] == 0 and d[2] == 0 and d[4] == 0
                      and d[1] == int(d[1]) and 0 <= d[1] < 31
                      and d[3] == (d[1] + 1) % 31]
    observed_frames = sorted({d[1] for d in coherent_draws})
    if len(observed_frames) < 2:
        raise RuntimeError('Checkpoint draw requests did not show advancing original frame pairs')
    return {
        'scope': 'Actual ordinary checkpoint placement and three global-clock cycles; last-draw fields/screenshots are asynchronous, not GPU or pixel equality. No death, retry, movement or campaign completion.',
        'action': action, 'startTick': start_tick, 'firstObservedCommitTick': committed['worldTick'],
        'endTick': samples[-1]['worldTick'], 'sampleCount': len(samples), 'frames': frames,
        'observedSourceFrames': observed_frames,
        'drawRequestCount': len(draw_requests), 'coherentDrawRequestCount': len(coherent_draws),
        'initial': initial['checkpointObservation'],
        'placed': committed['checkpointObservation'], 'final': samples[-1]['checkpointObservation'],
    }
