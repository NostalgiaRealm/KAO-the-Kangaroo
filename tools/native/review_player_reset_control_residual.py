#!/usr/bin/env python3
"""Account the saved hidden-entry XYZ residual without executing either player."""
import hashlib
import json
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = 'evidence/native/player-reset-control-residual-source-review-20261026.json'
BASE = 'recovered-source/modules/installed-kao.exe/attempt-0003/export'
sha = lambda p: hashlib.sha256((ROOT / p).read_bytes()).hexdigest()
f32 = lambda x: struct.unpack('<f', struct.pack('<f', x))[0]


def main():
    paths = [str(Path(__file__).relative_to(ROOT)),
             'recovered-source/inputs/installed-kao.exe/kao.exe',
             'evidence/native/footprint-vehicle-hidden-entry-native-20261026-b.json',
             'evidence/native/footprint-hidden-entry-controls-20261026.json',
             'evidence/native/footprint-hidden-entry-player-20261026.json',
             'evidence/native/footprint-vehicle-hidden-entry-comparison-20261026.json',
             'evidence/native/pd027-before/src/game/player.js',
             'src/game/player.js', 'src/game/player-control-cache.js', 'src/game/player-direction-delay.js',
             'src/game/player-archive.js', 'src/game/lifecycle.js', 'src/main.js',
             'public/assets/models/charact/denis.win/output.bin.json',
             'public/assets/text/charact/denis.win/anim3.def',
             'docs/native-vehicle-control-cache.md']
    funcs = ['00460600', '00465740', '0046a7b0', '004644c0', '00414910',
             '00461220', '00443340', '0046d2f0']
    for fn in funcs:
        paths += [f'{BASE}/functions/{fn}.c', f'{BASE}/assembly/{fn}.asm']
    raw = (ROOT / paths[1]).read_bytes()
    pe = struct.unpack_from('<I', raw, 60)[0]
    opt = struct.unpack_from('<H', raw, pe + 20)[0]
    base = struct.unpack_from('<I', raw, pe + 52)[0]
    sections = []
    for i in range(struct.unpack_from('<H', raw, pe + 6)[0]):
        _, rva, size, offset = struct.unpack_from('<4I', raw, pe + 24 + opt + 40 * i + 8)
        sections.append((base + rva, size, offset))

    def original(address, size):
        for start, count, offset in sections:
            if start <= address and address + size <= start + count:
                return raw[offset + address - start:offset + address - start + size]
        raise ValueError(hex(address))

    count = byte_count = 0
    for fn in funcs:
        for line in (ROOT / f'{BASE}/assembly/{fn}.asm').read_text().splitlines():
            m = re.match(r'^([0-9a-f]{8})\t([0-9a-f]+)\t', line)
            if not m:
                continue
            data = bytes.fromhex(m[2])
            assert original(int(m[1], 16), len(data)) == data
            count += 1
            byte_count += len(data)
    multiplier_bytes = original(0x4c7660, 4)
    multiplier = struct.unpack('<f', multiplier_bytes)[0]
    assert multiplier == f32(.001)
    definition = (ROOT / 'public/assets/text/charact/denis.win/anim3.def').read_text()
    props = {}
    for line in definition.splitlines():
        line = re.split('//|;', line)[0]
        if '=' in line:
            key, value = line.split('=', 1)
            props[key.strip()] = value.strip()
    forward = f32(float(props['ForwardSpeed']))
    initial_forward = f32(forward * multiplier)
    model = json.loads((ROOT / 'public/assets/models/charact/denis.win/output.bin.json').read_text())
    enter = next(m for m in model['motions'] if m['name'] == 'enter')
    assert enter['frameCount'] == 31 and all(v == [0, 0, 0] for v in enter['rootMotion'])
    n = json.loads((ROOT / 'evidence/native/footprint-vehicle-hidden-entry-native-20261026-b.json').read_text())
    p = json.loads((ROOT / 'evidence/native/footprint-hidden-entry-controls-20261026.json').read_text())
    old = json.loads((ROOT / 'evidence/native/footprint-hidden-entry-player-20261026.json').read_text())
    before_path = 'evidence/native/pd027-before/src/game/player.js'
    assert sha(before_path) == old['sourcesBefore']['src/game/player.js']
    # PD027 changes only body-publication code; these audited blocks must be
    # identical to the actual source whose saved rows are being explained.
    before = (ROOT / before_path).read_text()
    current = (ROOT / 'src/game/player.js').read_text()
    markers = [('    this.multipliers = [0, 0, 0, 1]; this.rootScale = 1;', 2),
               ('this.cachedControls={turn:0,forward:0,strafe:0};', 2)]
    for marker, expected_count in markers:
        assert before.count(marker) == current.count(marker) == expected_count
    for start, end in [('  reset(position,', '  resetIdle('),
                       ('  refreshControlCache()', '  /**46aeb3')]:
        assert before[before.index(start):before.index(end, before.index(start))] == current[current.index(start):current.index(end, current.index(start))]
    cases = []
    for nc, pc in zip(n['cases'], p['cases']):
        initial = pc['initial']['state']['nativePosition']
        predicted = initial[2]
        pre = []
        first = None
        for nr, pr in zip(nc['rows'][:156], pc['rows'][:156]):
            tick = nr['tick']
            actual = nr['native']['positionNative']
            port = pr['after']['nativePosition']
            assert actual[:2] == port[:2]
            if 5 <= tick <= 120:
                predicted = f32(predicted - initial_forward)
            if tick <= 120:
                assert actual[2] == predicted and port == initial
            else:
                assert actual[2] - port[2] == predicted - initial[2]
            delta = actual[2] - port[2]
            if delta and first is None:
                writes = [w for w in nc['protectedNativeWrites']
                          if w['tick'] == tick and w['address'] == '00578d2c']
                assert writes[0]['pc'] == '0046aab5'
                assert struct.unpack('<f', struct.pack('<I', writes[0]['value']))[0] == actual[2]
                first = {'tick': tick, 'nativePosition': actual, 'portPosition': port,
                         'originalFirstPositionWrite': writes[0],
                         'priorSelectors': pr['before']['live'],
                         'portPriorCache': pr['before']['cachedControls']}
            if tick <= 120:
                floor_entry = next(e['state']['positionNative'] for e in nr['events'] if e['event'] == 'floor-entry')
                floor_return = next(e['state']['positionNative'] for e in nr['events'] if e['event'] == 'floor-return')
                assert floor_entry == floor_return == actual
                # The source root store is after the cached displacement; it
                # retains that exact Z throughout this all-zero enter motion.
                roots = [w for w in nc['protectedNativeWrites'] if w['tick'] == tick and w['pc'] == '004648e8']
                assert len(roots) == 1 and struct.unpack('<f', struct.pack('<I', roots[0]['value']))[0] == actual[2]
            pre.append({'tick': tick, 'deltaNativeZ': delta})
        assert first['tick'] == 5
        cases.append({'scene': nc['scene'], 'branch': nc['branch'], 'firstDivergence': first,
                      'all156PreAdmissionPositionsAccounted': True,
                      'smallForwardSteps': 116, 'finalNativeZOffset': predicted - initial[2],
                      'post120OffsetConstantThrough155': True,
                      'allXYEqual': True, 'deltaRows': pre})
    result = {'schema': 1, 'status': 'source-backed-reset-control-initialization-difference',
              'newNativeExecution': False, 'newProductExecution': False, 'productEdits': False,
              'binaryProof': {'listings': len(funcs), 'instructions': count, 'bytes': byte_count,
                              'constant': {'address': '004c7660', 'bytes': multiplier_bytes.hex(), 'float32': multiplier}},
              'shippedConfiguration': {k: props[k] for k in ['ForwardSpeed', 'BackwardSpeed', 'StrafeSpeed', 'TurnSpeed', 'AnimsWithDelay']},
              'initialForwardScalar': {'configuredFloat32': forward, 'sourceProductFloat32': initial_forward},
              'scalarComparison': [
                  {'native': '565fdc', 'role': 'forward scalar', 'reset': 'f32(ForwardSpeed*f32(.001))', 'port': 'multiplier0 => forward scalar0', 'finding': 'Native saved position difference demonstrated under held FORW.'},
                  {'native': '566b48', 'role': 'backward scalar', 'reset': 0, 'port': 'multiplier0', 'finding': 'Agrees.'},
                  {'native': '565c78', 'role': 'strafe scalar', 'reset': 0, 'port': 'multiplier0', 'finding': 'Agrees.'},
                  {'native': '565d48', 'role': 'turn scalar', 'reset': 0, 'port': 'multiplier1 => configured turn base', 'finding': 'Source initializer differs; held-turn outcome not executed in the retained trace.'},
                  {'native': '565950', 'role': 'root scale', 'reset': 1, 'port': 1, 'finding': 'Agrees.'},
                  {'native': '5661a4/5661b4/5669f0', 'role': 'cached forward/strafe/turn', 'reset': 'All zero, explicit460600 stores', 'port': 'All zero in constructor/reset', 'finding': 'Agrees; do not seed cache from the nonzero forward scalar at reset.'}],
              'lifetime': {'coldLoad': 'Original461220 loads config/model then calls460600. Production main creates NativePlayer whose constructor carries the same incorrect initial multiplier defaults.',
                           'retry': 'Original443340 calls460600 after world setup. NativeLifecycle resets before prog_ini and again after checkpoint world restoration; current reset uses the same multipliers as constructor.',
                           'archive': 'Original46d2f0 invokes460600 on load. restoreNativePlayerArchive delegates to player.reset; control cache is not archived.',
                           'quarterOrder': 'Cached controls are initially zero. First held input sample/cache is at tick4; its forward scalar first moves the player on tick5. The enter-end/stop/run rule tail overwrites movement scalars at tick120, so there are exactly116 small forward steps. Released controls would not select the forward scalar; no released native run was made.'},
              'geometryAndRootExclusion': 'All31 enter root rows are zero. First divergence is original0046aab5 cached displacement before4644c0/floor/body queries. Original root/floor/final stores retain exactly that Z. Subtracting the116 float32 reset-forward steps accounts for every pre-admission position row, including constant later offset. No root arithmetic or controlled-floor correction is proposed from this residual.',
              'prospectiveMinimum': {'sourceChange': 'After separate registration/review, initialize constructor and reset multipliers to[.001,0,0,0], keeping cachedControls zero and rootScale1. Existing refreshControlCache already frounds the multiplier and speed; ordinary graph transitions continue to overwrite them.',
                                     'focusedValidation': ['Use the retained original156-row pre-admission streams at both initial coordinates as new component expectations; no original rerun is needed for the demonstrated held-forward path.', 'Check constructor/reset/archive delegation leaves cached controls zero until the quarter tail; held/released forward and other direction scalar controls must stay explicit.', 'Keep held-turn initializer conformance separate from an original executed turn result; do not label it as observed gameplay without the appropriate bounded source fixture.']},
              'limits': ['This is a controlled ordinary-input source/result difference, not an earned-world traversal or visible symptom.', 'No full movement arithmetic, arbitrary script override, joystick/camera-look, disabled/unloaded player or world-collision equivalence claim.', 'Whether the original tiny starting drift is a game defect is not established; no intentional adaptation is inferred and no product correction is applied here.', 'PD027 current body-publication changes are outside this review; frozen pre-PD027 player bytes are bound to the saved source receipt.'],
              'cases': cases, 'inputs': {path: sha(path) for path in paths}}
    with (ROOT / OUT).open('x') as f:
        json.dump(result, f, indent=2, allow_nan=False)
        f.write('\n')
    print(json.dumps({'path': OUT, 'sha256': sha(OUT), 'inputs': len(paths), 'binaryProof': result['binaryProof'],
                      'offsets': [(c['scene'], c['branch'], c['finalNativeZOffset']) for c in cases]}))


if __name__ == '__main__':
    main()
