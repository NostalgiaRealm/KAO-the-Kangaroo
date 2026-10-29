#!/usr/bin/env python3
"""Read-only shipped actor-light selection audit; no inferred missing defaults."""
import csv
import hashlib
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EXPORT = ROOT / 'recovered-source/modules/installed-kao.exe/attempt-0003/export'


def main():
    output = ROOT / 'evidence/native/actor-light-shipped-selection-20261026.json'
    if output.exists():
        raise SystemExit('Refusing to overwrite retained evidence')
    bound = {}

    def read(path):
        path = Path(path)
        if not path.is_absolute():
            path = ROOT / path
        data = path.read_bytes()
        bound[str(path.relative_to(ROOT))] = hashlib.sha256(data).hexdigest()
        return data

    manifest = json.loads(read('public/assets/manifest.json'))
    definitions = []
    for record in manifest['records']:
        name = record['source']
        if not name.startswith('charact/') or not name.endswith('/enemy.def'):
            continue
        raw = read('extracted/' + name)
        assert hashlib.sha256(raw).hexdigest() == record['sha256']
        prepared = 'text/' + name
        data = read('public/assets/' + prepared)
        assert hashlib.sha256(data).hexdigest() == record['outputHashes'][prepared]
        text = data.decode('utf-8')
        match = re.search(r'^\s*Link[ _]+light\s*=\s*([^\r\n;]+)', text, re.I | re.M)
        definitions.append({'name': name.split('/')[1], 'source': name,
                            'linkLight': match.group(1).strip() if match else None})
    assert len(definitions) == 45
    absent = [d['name'] for d in definitions if d['linkLight'] is None]
    assert absent == ['chmurka']
    assert all(d['linkLight'] in ('0', None) for d in definitions)
    placements = []
    for scene in manifest['scenes']:
        data = json.loads(read('public/' + scene['url'].lstrip('/')))
        for actor in data.get('enemies', []):
            placements.append({'scene': scene['id'], 'id': actor['id']})
    missing_placements = [p for p in placements if p['id'].lower() in absent]
    assert missing_placements == []
    calls = list(csv.DictReader(read(EXPORT / 'calls.tsv').decode().splitlines(), delimiter='\t'))
    constructor_calls = [c for c in calls if c['target'] in ('00402d1a', '0043bac0')]
    assert {c['call_site'] for c in constructor_calls} == {'0040dbbe', '0040e997'}
    functions = ['0040d160', '0040e5f0', '0043bac0', '0043cb50', '0043b820',
                 '0043d110', '0043d140', '0043d260', '004352a0', '00472950']
    for address in functions:
        read(EXPORT / 'functions' / (address + '.c'))
        read(EXPORT / 'assembly' / (address + '.asm'))
    boss = read(EXPORT / 'functions/0040e5f0.c').decode()
    assert 'thunk_FUN_0043bac0(uVar4,DAT_00513c30,0,0xffffffff' in boss
    for path in ['src/boss-visuals.js', 'src/game/boss-flying.js',
                 'evidence/native/full-game-dynamic-light-pool-review-20261026.json', __file__]:
        read(path)
    result = {
        'scope': 'Static shipped-definition/placement and recovered direct-constructor selection. No runtime launch or product change.',
        'status': 'No positive shipped actor Link-light selection demonstrated',
        'definitions': definitions,
        'definitionCount': len(definitions), 'explicitZero': 44, 'omitted': absent,
        'sceneCount': len(manifest['scenes']), 'actorPlacementCount': len(placements),
        'omittedDefinitionPlacements': missing_placements, 'constructorCalls': constructor_calls,
        'review': [
            '0040d160 passes configured Link_light to constructor parameter3.',
            '0040e5f0 creates boss cloud chmurka with literal parameter3=0, despite its empty enemy definition.',
            '0043bac0 allocates the light only for nonzero parameter3; update0043cb50 uses that enabled flag and handle.',
            '0043d110/0043d140 and film004352a0 change color/range; the reviewed setters do not allocate or enable a missing light.',
            'No generic actor-light implementation was fabricated from a missing configuration field.'
        ],
        'limits': ['No default is inferred for an omitted parser key.',
                   'This is not exhaustive proof about computed calls, altered content or externally supplied archive state.',
                   'The generic actor-light facility remains unimplemented; the audited shipped selectors demonstrate no required positive use.'],
        'boundFiles': bound,
    }
    output.write_text(json.dumps(result, indent=2) + '\n')
    print(json.dumps({k: result[k] for k in ['status', 'definitionCount', 'explicitZero', 'omitted', 'sceneCount', 'actorPlacementCount']}))


if __name__ == '__main__':
    main()
