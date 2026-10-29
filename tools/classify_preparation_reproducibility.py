#!/usr/bin/env python3
"""Classify the retained ooNM isolated rebuild; never rewrites prepared assets."""
import copy
import hashlib
import json
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
def read(p): return json.loads(p.read_text())
def sha(p): return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
    report_path = ROOT / 'evidence/assets-reproducibility-oonm.json'
    report = read(report_path)
    old = ROOT / 'public/assets'
    new = ROOT / report['workspace'] / 'public/assets'
    categories = {}
    parent_fields = 0
    for row in report['different']:
        name = row['path']
        # Bind classification to the exact inventories captured during conversion.
        assert sha(old/name) == row['current']['sha256'], name
        assert sha(new/name) == row['generated']['sha256'], name
        if name.endswith('.json') and name != 'manifest.json':
            a, b = read(old/name), read(new/name)
            if a == b:
                categories[name] = 'JSON key order only'
            elif name.startswith('models/'):
                for ao, bo in zip(a['objects'], b['objects'], strict=True):
                    if 'parentIndex' not in ao:
                        assert isinstance(bo.pop('parentIndex'), int)
                        parent_fields += 1
                assert a == b, name
                categories[name] = 'Original parentIndex metadata added only'
            else:
                raise AssertionError(name)
        elif name.startswith('video/'):
            categories[name] = 'Automatic x264 thread count; explicit seven-thread output byte-identical'
    a, b = read(old/'manifest.json'), read(new/'manifest.json')
    stripped = copy.deepcopy(b)
    image_additions = hash_records = 0
    for ar, br in zip(a['records'], stripped['records'], strict=True):
        if 'image' not in ar and 'image' in br:
            br.pop('image'); image_additions += 1
        if ar.get('outputHashes') != br.get('outputHashes'):
            br['outputHashes'] = ar['outputHashes']; hash_records += 1
    for av, bv in zip(a['videos'], stripped['videos'], strict=True):
        bv['outputSha256'] = av['outputSha256']
    assert a == stripped
    categories['manifest.json'] = 'Image annotations and corresponding changed output hashes only'
    assert set(categories) == {r['path'] for r in report['different']}
    aliases = {}
    for source in ['bonus/3-active/output.bin', 'charact/denis.win/bottle/output.bin', 'charact/denis.win/cosmos/output.bin']:
        name = 'models/'+source+'.json'
        texture = read(old/name)['texture']
        assert texture == read(new/name)['texture'] == a['models'][source]['texture'] == b['models'][source]['texture']
        aliases[source] = texture
    videos_path = ROOT/'evidence/assets-reproducibility-oonm-video-threads7.json'
    videos = read(videos_path)
    assert all(row['byteIdentical'] for row in videos['results'])
    driver = ROOT/'evidence/assets-reproducibility-oonm-driver.py'
    assert sha(driver) == report['toolSha256']
    result = {
        'scope': 'Classification of captured isolated preparation differences; no asset replacement or runtime parity claim.',
        'preparationReport': str(report_path.relative_to(ROOT)), 'preparationReportSha256': sha(report_path),
        'executedDriver': str(driver.relative_to(ROOT)), 'executedDriverSha256': sha(driver),
        'currentDriverNote': 'Only final stdout formatting was shortened after the executed snapshot; conversion/report logic is unchanged.',
        'classifiedFiles': len(categories), 'categoryCounts': dict(Counter(categories.values())),
        'addedParentIndexFields': parent_fields, 'manifestImageAnnotationsAdded': image_additions,
        'manifestRecordsWithChangedOutputHashes': hash_records, 'sharedTextureAliasesMatch': aliases,
        'parentIndexConsumer': {'path':'src/game/player-bone-presentation.js', 'sha256':sha(ROOT/'src/game/player-bone-presentation.js'),
            'finding':'Only source consumer is nativeBoneDescendants, used for hero eye/head presentation. Current hero model already has parentIndex and is semantically identical to clean regeneration; other models gain unused metadata.'},
        'videoThreadsReport': str(videos_path.relative_to(ROOT)), 'videoThreadsReportSha256':sha(videos_path),
        'allDifferencesClassified': True, 'exactFullTreeByteMatch': False,
        'unclassifiedRuntimeValueDifferences': [], 'categories': categories,
        'toolSha256':sha(Path(__file__))}
    out = ROOT/'evidence/assets-reproducibility-oonm-classification.json'
    with out.open('x') as f: json.dump(result,f,indent=2); f.write('\n')
    print(json.dumps({k:v for k,v in result.items() if k not in ['categories','parentIndexConsumer']},indent=2))
if __name__ == '__main__': main()
