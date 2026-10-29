#!/usr/bin/env python3
"""Hash-only linkage of retained checkpoint evidence; no game or browser access."""
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / 'evidence/native/level11-checkpoint-presentation-continuity-20261026.json'


def record(path):
    path = Path(path)
    data = (ROOT / path).read_bytes()
    return {'path': str(path), 'bytes': len(data), 'sha256': hashlib.sha256(data).hexdigest()}


def indexed(entry):
    actual = record(entry['archive'])
    assert actual['bytes'] == entry['bytes'] and actual['sha256'] == entry['sha256'], entry['archive']
    return actual


def section(text, start, end):
    assert text.count(start) == 1, start
    begin = text.index(start)
    finish = text.index(end, begin) + len(end)
    return text[begin:finish]


def main():
    indexes = {}
    for name in ['D7-wt8RR', 'CcNev4b6']:
        path = f'evidence/browser/{name}-validation-index.json'
        value = json.loads((ROOT / path).read_text())
        indexes[name] = (record(path), {r['source']: r for r in value['files']},
                         {r['source']: r for r in value['runtime']['files']})
    old, new = indexes['D7-wt8RR'], indexes['CcNev4b6']
    source_files = ['src/scene.js', 'src/animation.js', 'src/assets.js', 'src/model-draw.js',
                    'src/model-lighting.js', 'src/native-fog.js', 'src/native-additive.js',
                    'src/render-passes.js', 'src/scene-reflections.js', 'src/game/pickup-popups.js',
                    'src/bonus-visuals.js', 'tools/prepare_assets.py',
                    'tools/validate_checkpoint_presentation.mjs', 'package-lock.json']
    assets = ['dist/assets/models/bonus/3-active/output.bin.json',
              'dist/assets/models/bonus/3-avail/output.bin.json',
              'dist/assets/images/bonus/3-avail/texture.bmp.png', 'dist/assets/manifest.json']
    unchanged = []
    for group, names in [(1, source_files), (2, assets)]:
        for name in names:
            a, b = indexed(old[group][name]), indexed(new[group][name])
            assert a['sha256'] == b['sha256'], name
            unchanged.append({'source': name, 'D7': a, 'Cc': b, 'identical': True})
    selectors = [
        ('src/main.js', 'checkpoint model setup', "    checkpointGraphic = await loaded.model('bonus/3-active/output.bin', signal);", '    loaded.reflections.bindPlayer(player,hero,checkpointGraphic);'),
        ('src/main.js', 'checkpoint render', '  if (checkpointGraphic) {', '\n  }'),
        ('src/main.js', 'checkpoint commit dispatch', "    if(pendingTransition?.kind==='checkpoint'&&pickups.checkpointDue(tick)){", '\n    }'),
        ('src/game/pickups.js', 'checkpoint placement', '  placeCheckpoint(context, capture, { admitted = false, preserveCooldown = false } = {}) {', '\n  }'),
    ]
    slices = []
    for name, label, start, end in selectors:
        a, b = indexed(old[1][name]), indexed(new[1][name])
        left = section((ROOT / a['path']).read_text(), start, end)
        right = section((ROOT / b['path']).read_text(), start, end)
        assert left == right, label
        slices.append({'source': name, 'label': label, 'D7File': a, 'CcFile': b,
                       'sliceSha256': hashlib.sha256(left.encode()).hexdigest(),
                       'sliceBytes': len(left.encode()), 'identical': True, 'text': left})
    fixture_name = 'evidence/browser/checkpoint-model-presentation.json'
    historical_fixture = indexed(old[1][fixture_name])
    fixture = json.loads((ROOT / fixture_name).read_text())
    assert record(fixture_name)['sha256'] == historical_fixture['sha256']
    assert not fixture['errors'] and not fixture['failures']
    native_dir = Path('evidence/reference/level11-earned32-checkpoint-20261026-b')
    native = json.loads((ROOT / native_dir / 'report.json').read_text())
    result = native['checkpointPreviewResult']
    assert result['observedSourceFrames'] == list(range(31))
    assert result['placed']['activeTexture'] == result['placed']['availableTexture'] == 18
    assert all(native['checks'].values()) and not native['cleanupErrors']
    port_path = 'evidence/browser/earned-level11-course3-latest-checkpoint1-snowman-linked-receipt.json'
    port_receipt = json.loads((ROOT / port_path).read_text())
    port_route = 'evidence/browser/earned-level11-course3-latest-snowman-checkpoint1-continuous.json'
    port_before = json.loads((ROOT / port_route).read_text())['before']
    assert port_receipt['bundle'] == 'index-CcNev4b6.js'
    assert port_before['lifecycle']['checkpointTick'] == 2764 and port_before['tick'] == 2795
    extra_files = [fixture_name, 'evidence/browser/checkpoint-model-presentation.png',
                   str(native_dir / 'report.json'), str(native_dir / 'summary.json'),
                   str(native_dir / 'checkpoint-00.png'), str(native_dir / 'checkpoint-01.png'),
                   str(native_dir / 'checkpoint-02.png'), str(native_dir / 'checkpoint-03.png'),
                   str(native_dir / 'checkpoint-04.png'), str(native_dir / 'checkpoint-12.png'),
                   port_path, port_route,
                   'evidence/browser/earned-level11-course3-latest-first-checkpoint-paused.png',
                   'tools/check_checkpoint_presentation_continuity.py']
    output = {
        'scope': 'Offline byte continuity plus retained original and browser observations. No rerun, new game input, image editing or campaign advancement.',
        'indexes': [old[0], new[0]],
        'candidateBundle': indexed(new[1]['dist/assets/index-CcNev4b6.js']),
        'unchangedFiles': unchanged, 'unchangedSlices': slices,
        'historicalFixture': {'archive': historical_fixture, 'rows': [
            {'kind': r['kind'], 'frameCount': r['frameCount'], 'sampleCount': len(r['frames']),
             'dimensions': r['dimensions'], 'sourceFrames': sorted({f['sourceFrame'] for f in r['frames']})}
            for r in fixture['rows']], 'errors': fixture['errors'], 'failures': fixture['failures']},
        'nativeObservation': {key: result[key] for key in ['action', 'firstObservedCommitTick', 'endTick',
            'sampleCount', 'drawRequestCount', 'coherentDrawRequestCount', 'observedSourceFrames', 'placed']},
        'portEarnedPlacement': {'bundle': port_receipt['bundle'], 'before': port_before,
            'screenshot': 'evidence/browser/earned-level11-course3-latest-first-checkpoint-paused.png'},
        'visualReview': {
            'native': 'Checkpoint01,02,03,12 visually inspected here;04 independently inspected by the campaign owner. Blue/white checker flag, brown pole and red boxing glove are visible in changing poses.',
            'firstImageBoundary': 'Checkpoint00 remains the pre-placement presentation despite the nearby318 read already containing the commit. Screenshots and process fields are asynchronous.',
            'port': 'Actual Cc placed marker appears behind the pause menu at a different angle. The menu obscures part of the world artwork; this is not a close native/port pixel comparison.',
        },
        'limits': ['D7 isolated close-view fixture is retained with its original provenance; it was not rerun on Cc.',
                   'The relevant files and exact placement/render slices are byte-identical in both hashed archives. Whole main.js and pickups.js differ elsewhere.',
                   'Native handle18 proves shared texture identity, not decoded pixel identity. Pixel identity is separately supported by the prepared asset audit and retained model presentation.',
                   'All31 original last-draw frames were observed with next-frame modulo31 and zero blend. Their read timestamps are not exact GPU frame clocks.',
                   'No equal camera, scene lighting, filtering, whole-game visual parity, native route traversal, retry or campaign completion claim.'],
        'files': [record(path) for path in extra_files],
        'passed': True,
    }
    with OUTPUT.open('x') as handle:
        json.dump(output, handle, indent=2)
        handle.write('\n')
    print(json.dumps({'output': str(OUTPUT.relative_to(ROOT)), **record(OUTPUT.relative_to(ROOT)),
                      'unchangedFiles': len(unchanged), 'unchangedSlices': len(slices), 'passed': True}))


if __name__ == '__main__':
    main()
