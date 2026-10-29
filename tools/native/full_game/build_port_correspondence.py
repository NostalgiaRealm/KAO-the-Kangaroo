#!/usr/bin/env python3
"""Inventory retained port/native links, not verify semantic equivalence.

Read-only inputs; writes only the requested preparation JSON. Does not run any
game, decompiler, browser, model, test or original executable. Numeric mentions
are candidates, not proof of native module identity or implemented coverage.
"""
import argparse
from collections import Counter, defaultdict
import csv
import hashlib
import io
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[3]
ADDRESS = re.compile(r"0[xX]([0-9a-fA-F]{6,8})(?![0-9a-fA-F])|(?<![0-9])((?:00[4-6][0-9a-fA-F]{5}|10[0-9a-fA-F]{6}|[4-6][0-9a-fA-F]{5}))(?![0-9a-fA-F])")
SHA = re.compile(r"Binary SHA256 ([0-9a-f]{64})")
MAIN_SHA = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
INPUTS = {}


def read(path):
    path = Path(path)
    if not path.is_absolute():
        path = ROOT / path
    data = path.read_bytes()
    INPUTS[str(path.relative_to(ROOT))] = hashlib.sha256(data).hexdigest()
    return data.decode('utf8', errors='replace')


def scan_addresses(text):
    rows = []
    for line, content in enumerate(text.splitlines(), 1):
        for match in ADDRESS.finditer(content):
            # Historical comments sometimes concatenate a symbol and address
            # (e.g. constructor0048b550). Retain those, but never treat a tail
            # inside a long hexadecimal hash as a source address.
            if match.group(2):
                lo, hi = match.start(), match.end()
                while lo and content[lo - 1].isalnum():
                    lo -= 1
                while hi < len(content) and content[hi].isalnum():
                    hi += 1
                token = content[lo:hi]
                if len(token) >= 16 and re.fullmatch(r'[0-9a-fA-F]+', token):
                    continue
            rows.append({'address': f'{int(match.group(1) or match.group(2), 16):08x}',
                         'line': line, 'text': content.strip()[:280]})
    return rows


def system(path):
    name = Path(path).stem
    if name in {'native-save', 'campaign', 'lifecycle', 'player-archive', 'checkpoint-suspension', 'scene-transition', 'player-leave', 'transition-presentation'}:
        return 'progression-save-checkpoint-transition'
    if 'sound' in name or name in {'audio', 'player-action-audio', 'particle-ambient-audio', 'player-fall-voice'}:
        return 'audio'
    if 'camera' in name or name == 'projection':
        return 'camera-projection'
    if name in {'native-float', 'native-trig', 'actor-anchors'}:
        return 'shared-native-arithmetic'
    if any(term in name for term in ['collision', 'ledge', 'pushable', 'floor-boarding', 'player-contacts', 'player-ice']):
        return 'collision-contact-pushing'
    if 'boss' in name or name in {'enemies', 'enemy-color', 'enemy-floor', 'enemy-geometry'}:
        return 'enemy-boss'
    if name in {'vehicles', 'sliding', 'vehicle-visuals'}:
        return 'vehicle-traversal'
    if 'particle' in name or any(term in name for term in ['teleport', 'electricity', 'electric-hurt', 'flame', 'weather', 'water-entry', 'impact-smoke', 'denis-smoke', 'lasers', 'laser-visuals', 'ballistic', 'quake']):
        return 'particles-hazards-effects'
    if name.startswith('player') or name in {'combat', 'projectiles', 'fall-recovery', 'disabled-player', 'death-angel', 'death-angel-visuals'}:
        return 'player-combat-presentation'
    if path.startswith('src/platform/') or path.endswith('.css') or name in {'main', 'frontend-menus', 'startup-ui', 'world-map', 'hud', 'credits', 'film-collection'} or name.startswith('film-'):
        return 'frontend-platform-film-hud'
    if name in {'events', 'zone-types', 'scene-events', 'object-state', 'object-motion', 'object-predicates'}:
        return 'scene-script-object-state'
    if 'pickup' in name or name in {'pickups', 'bonus-visuals'}:
        return 'pickups'
    return 'asset-world-model-rendering'


def anchor(path, needle):
    text = read(path)
    return {'path': path, 'line': next((n for n, line in enumerate(text.splitlines(), 1) if needle in line), None), 'needle': needle}


def candidate(identifier, priority, title, ports, docs, addresses, question, limitation):
    return {'id': identifier, 'priority': priority, 'title': title,
            'status': 'comparison-candidate-not-a-proposed-or-proven-correction',
            'portAnchors': [anchor(*item) for item in ports], 'documentationAnchors': [anchor(*item) for item in docs],
            'nativeAddressesToReview': addresses, 'question': question, 'limitation': limitation,
            'gate': 'After complete decompilation, root must record evidence and proposed correction in docs/post-decompilation-changes.md before any product edit.'}


def canonical_corpus():
    path = ROOT / 'recovered-source/corpus.json'
    result = {'path': str(path.relative_to(ROOT)), 'existsAtInventory': path.exists(),
              'selectionRule': 'Use corpus module records and each modules/<id>/latest.json; never choose a successful-looking attempt by glob.',
              'semanticReview': 'not-performed', 'modules': [], 'ingestionStatus': 'pipeline-manifest-pending'}
    if not path.exists():
        return result, defaultdict(list)
    corpus = json.loads(read(path))
    result.update({'sha256': INPUTS[str(path.relative_to(ROOT))], 'ingestionStatus': 'authoritative-latest-pointers-read'})
    by_address = defaultdict(list)
    for module in corpus['modules']:
        module_root = ROOT / 'recovered-source/modules' / module['id']
        latest_path = module_root / 'latest.json'
        item = {'id': module['id'], 'kind': module['kind'], 'sourceSha256': module['source_sha256'],
                'inputSha256': module['input_sha256'], 'classification': module.get('classification'),
                'latestPath': str(latest_path.relative_to(ROOT)), 'ingestionErrors': []}
        result['modules'].append(item)
        if not latest_path.exists():
            item['state'] = 'latest-pointer-missing'
            continue
        latest = json.loads(read(latest_path))
        item.update({'latestSha256': INPUTS[str(latest_path.relative_to(ROOT))], 'state': latest.get('state')})
        if latest.get('state') != 'export_verified':
            continue
        verification = latest.get('verification', {})
        summary = verification.get('summary', {})
        item['exportIntegritySummary'] = summary
        item['integrityMeaning'] = 'Pipeline output/index/byte checks only; generated functions, undefined ranges and indirect paths still require review.'
        errors = item['ingestionErrors']
        if verification.get('errors') != [] or summary.get('export_complete') is not True:
            errors.append('Latest export is not complete/error-free by pipeline integrity contract')
        if latest.get('module_id') != module['id'] or summary.get('module_id') != module['id']:
            errors.append('Module identity mismatch')
        if any(sha != module['input_sha256'] for sha in [latest.get('input_sha256'), summary.get('input_sha256')]):
            errors.append('Input hash mismatch')
        attempt = Path(latest.get('attempt_path', '')).resolve()
        if not attempt.is_relative_to(module_root.resolve()) or attempt.parent != module_root.resolve():
            errors.append('Attempt is outside exact module directory')
        if errors:
            continue
        export = attempt / 'export'
        tsv = export / 'functions.tsv'
        declared = {row['path']: row for row in latest.get('export_files', [])}
        if not tsv.is_file() or 'functions.tsv' not in declared:
            errors.append('Missing indexed function table')
            continue
        table_text = read(tsv)
        if INPUTS[str(tsv.relative_to(ROOT))] != declared['functions.tsv']['sha256']:
            errors.append('Function table hash differs from latest export manifest')
            continue
        functions = list(csv.DictReader(io.StringIO(table_text), delimiter='\t'))
        if len(functions) != summary.get('functions') or len({f['address'] for f in functions}) != len(functions):
            errors.append('Function count or unique address mismatch')
            continue
        prepared = []
        for function in functions:
            address = function['address'].lower().removeprefix('0x').zfill(8)
            files = {}
            for key in ('c_file', 'asm_file'):
                value = function[key]
                if not value:
                    continue
                resolved = (export / value).resolve()
                if not resolved.is_relative_to(export.resolve()) or value not in declared or not resolved.is_file():
                    errors.append('Missing or escaping indexed ' + key + ': ' + value)
                    continue
                files[key] = {'path': str(resolved.relative_to(ROOT)), 'sha256': declared[value]['sha256'],
                              'hashStatus': 'hash-declared-by-pipeline-verified-export; not-rehashed-by-correspondence-inventory'}
            prepared.append({'moduleId': module['id'], 'moduleKind': module['kind'], 'inputSha256': module['input_sha256'],
                             'address': address, 'name': function['name'], 'signature': function['signature'],
                             'status': function['status'], 'bodyRanges': function['body_ranges'],
                             'bodyBytes': int(function['body_bytes']), 'message': function['message'], 'thunk': function['thunk'],
                             'pcodeOriginsOutsideExecutable': function['pcode_origins_outside_executable'], **files})
        if errors:
            continue
        item.update({'attemptPath': str(attempt.relative_to(ROOT)), 'functionsTsv': str(tsv.relative_to(ROOT)),
                     'functionsTsvSha256': INPUTS[str(tsv.relative_to(ROOT))], 'functions': prepared,
                     'functionsIngested': len(prepared)})
        for function in prepared:
            by_address[function['address']].append(function)
    result['ingestedModules'] = sum('functionsIngested' in m for m in result['modules'])
    result['ingestedFunctions'] = sum(m.get('functionsIngested', 0) for m in result['modules'])
    result['moduleSemanticComparisons'] = 0
    return result, by_address


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', default='evidence/native/full-game-port-correspondence-preparation.json')
    args = parser.parse_args()
    output = (ROOT / args.output).resolve()
    if not output.is_relative_to(ROOT / 'evidence/native'):
        raise SystemExit('Output must remain inside workspace evidence/native')
    inventory_path = 'evidence/native/full-game-decompilation-inventory-20261026.json'
    inventory = json.loads(read(inventory_path))
    read('docs/post-decompilation-changes.md')
    read('docs/intentional-differences.md')
    modules = []
    for module in inventory['modules']:
        if module.get('format') != 'PE' or module['classification'] == 'external-reference-wrapper':
            continue
        modules.append({'path': module['path'], 'sha256': module['sha256'], 'classification': module['classification'],
                        'source': module['source'], 'sections': module['sections']})

    def module_candidates(address):
        value = int(address, 16)
        found = []
        for module in modules:
            for section in module['sections']:
                start = int(section['virtualAddress'], 16)
                if start <= value < start + max(section['virtualBytes'], section['rawBytes']):
                    found.append({'modulePath': module['path'], 'moduleSha256': module['sha256'],
                                  'section': section['name'], 'executable': section['execute']})
        return found

    sources = {str(p.relative_to(ROOT)): read(p) for p in sorted((ROOT / 'src').rglob('*')) if p.is_file()}
    basename_counts = Counter(Path(p).name for p in sources)
    source_patterns = {p: re.compile(r'(?<![\w./-])' + re.escape(Path(p).name) + r'(?![\w.-])') for p in sources if basename_counts[Path(p).name] == 1}
    docs = {}
    associations = defaultdict(list)
    address_mentions = defaultdict(list)
    for path in sorted((ROOT / 'docs').glob('*.md')):
        relative = str(path.relative_to(ROOT))
        text = read(path)
        lines = text.splitlines()
        refs = [r for r in scan_addresses(text) if module_candidates(r['address'])]
        docs[relative] = {'sha256': INPUTS[relative], 'addresses': sorted({r['address'] for r in refs}), 'addressMentions': refs}
        for row in refs:
            address_mentions[row['address']].append({'kind': 'retained-document-mention', 'path': relative, 'line': row['line']})
        for port in sources:
            matched = [n for n, line in enumerate(lines, 1) if port in line or (port in source_patterns and source_patterns[port].search(line))]
            if not matched:
                continue
            paragraph_lines, section_lines = set(), set()
            for number in matched:
                index = number - 1
                lo, hi = index, index
                while lo > 0 and lines[lo - 1].strip():
                    lo -= 1
                while hi + 1 < len(lines) and lines[hi + 1].strip():
                    hi += 1
                paragraph_lines.update(range(lo + 1, hi + 2))
                lo, hi = index, index
                while lo > 0 and not lines[lo].startswith('#'):
                    lo -= 1
                while hi + 1 < len(lines) and not lines[hi + 1].startswith('#'):
                    hi += 1
                section_lines.update(range(lo + 1, hi + 2))
            associations[port].append({'document': relative, 'mentionLines': matched,
                                      'sameParagraphAddresses': sorted({r['address'] for r in refs if r['line'] in paragraph_lines}),
                                      'sameSectionAddresses': sorted({r['address'] for r in refs if r['line'] in section_lines}),
                                      'confidence': 'lexical-document-association-not-reviewed-equivalence'})

    old_index = {line.split('\t')[0] for line in read('evidence/native/pseudocode/index.tsv').splitlines() if line.strip()}
    c_files = {}
    for path in sorted((ROOT / 'evidence/native/pseudocode').glob('*.c')):
        text = read(path)
        match = SHA.search(text)
        address = path.stem.lower()
        c_files[address] = {'path': str(path.relative_to(ROOT)), 'sha256': INPUTS[str(path.relative_to(ROOT))],
                            'headerModuleSha256': match.group(1) if match else None, 'inLegacyIndex': address in old_index,
                            'diagnostics': {token: text.count(token) for token in ['WARNING:', 'Could not recover', 'extraout_', 'unaff_'] if token in text},
                            'status': 'retained-generated-pseudocode-not-semantic-verification'}

    complete_corpus, canonical_by_address = canonical_corpus()
    rows = []
    strong_addresses, direct_addresses = set(), set()
    intentional = {'src/platform/movie-skip.js', 'src/platform/settings.js', 'src/platform/storage.js', 'src/platform/input.js', 'src/platform/menu-input.js', 'src/style.css', 'src/frontend-menus.css'}
    for path, text in sources.items():
        refs = [r for r in scan_addresses(text) if module_candidates(r['address'])]
        direct = sorted({r['address'] for r in refs})
        near = sorted({a for doc in associations[path] for a in doc['sameParagraphAddresses']})
        strong = sorted(set(direct) | set(near))
        direct_addresses.update(direct)
        strong_addresses.update(strong)
        for row in refs:
            address_mentions[row['address']].append({'kind': 'port-source-mention', 'path': path, 'line': row['line']})
        imports = []
        for value in re.findall(r'(?:from\s*|import\s*)[\'\"]([^\'\"]+)[\'\"]', text):
            if value.startswith('.'):
                resolved = (ROOT / Path(path).parent / value).resolve()
                if resolved.is_relative_to(ROOT):
                    imports.append(str(resolved.relative_to(ROOT)))
        rows.append({'path': path, 'sha256': INPUTS[path], 'lines': len(text.splitlines()), 'system': system(path),
                     'role': 'requested-platform-adaptation-or-persistence-boundary' if path in intentional else 'native-or-mixed-adapter',
                     'directNativeAddressMentions': refs, 'directAddresses': direct, 'documentation': associations[path],
                     'sameParagraphDocumentAddresses': near, 'candidateAddresses': strong, 'imports': sorted(set(imports)),
                     'retainedMainExecutableCMatches': [a for a in strong if a in c_files and c_files[a]['headerModuleSha256'] == MAIN_SHA],
                     'canonicalFunctionCandidates': [{'address': a, 'moduleId': f['moduleId'], 'inputSha256': f['inputSha256'],
                                                       'status': f['status'], 'scope': 'same-entry-address-only; contextual module and semantic review required'}
                                                      for a in strong for f in canonical_by_address[a]],
                     'coverageStatus': 'unreviewed-reference-links' if strong else 'no-direct-or-same-paragraph-native-anchor',
                     'semanticComparison': 'not-performed-by-this-inventory'})

    catalog = {}
    for address, mentions in sorted(address_mentions.items()):
        catalog[address] = {'moduleCandidates': module_candidates(address), 'mentions': mentions,
                            'canonicalFunctionCandidates': [{'moduleId': f['moduleId'], 'inputSha256': f['inputSha256'],
                                                            'status': f['status']} for f in canonical_by_address[address]],
                            'retainedC': c_files.get(address), 'identityStatus': 'address-and-range-only; module identity requires contextual review'}
    main_canonical = {a for a, functions in canonical_by_address.items() if any(f['inputSha256'] == MAIN_SHA for f in functions)}
    complete_corpus['retainedMainEntryReconciliation'] = {
        'canonicalEntryAddresses': len(main_canonical), 'retainedEntryAddresses': len(c_files),
        'retainedOnly': sorted(set(c_files) - main_canonical), 'canonicalOnly': sorted(main_canonical - set(c_files)),
        'scope': 'Entry-address reconciliation only. Absent entry may be a changed function boundary; no omitted code or defect is inferred.'}

    priorities = [
        candidate('C01', 1, 'Keyed texture alpha/reference behavior',
                  [('src/scene.js', 'alphaTest: data.nativeTextureMode===1?0.5:0'), ('src/authored-billboards.js', 'alphaTest:')],
                  [('docs/native-model-draw.md', 'retained cutoff')], ['0040fb60', '10005760'],
                  'Trace installed rdx6f1.18.6 texture creation, color-key fallback and ALPHAREF/ALPHAFUNC state; compare filtered key edges and actor opacity with the port threshold0.5.',
                  'The existing documentation explicitly calls this an approximation. Complete installed renderer export is required; launcher renderer1.18.4 cannot substitute.'),
        candidate('C02', 1, 'Inherited filtering and encoded texture interpolation',
                  [('src/scene.js', 't.colorSpace = THREE.SRGBColorSpace'), ('src/model-lighting.js', 'filtering still occurs')],
                  [('docs/asset-formats.md', 'GPU still filters')], ['10005760', '10005792'],
                  'Trace original filter initialization, inherited changes, mip handling and texture upload before deciding whether an effect-scoped encoded sampling correction is appropriate.',
                  'Portal BMP pixels and additive modulation are already correct. Local ring interpolation excess was small; no filtering change or screenshot-parity claim follows.'),
        candidate('C03', 1, 'Secondary model texture and runtime draw selectors',
                  [('src/model-draw.js', 'createNativeModelDrawViews'), ('src/scene.js', 'textureOverride || data.texture')],
                  [('docs/native-model-draw.md', 'secondary-texture interpolation'), ('docs/native-particle-render-order.md', 'secondary texture pass')],
                  ['00413f60', '00414840', '00414bd0', '00415d70'],
                  'Enumerate all writes to native secondary-texture/UV/runtime draw fields and their shipped call sites; compare per-owner command/pass behavior before declaring any missing path.',
                  'The retained notes leave this boundary separate. Current wrapper paths do not alone establish that every native secondary path is exercised by supplied content.'),
        candidate('C04', 2, 'Shared dynamic-light allocation and admission',
                  [('src/dynamic-lights.js', 'lights=[...lights].filter'), ('src/scene.js', 'this.dynamicLights.update')],
                  [('docs/asset-formats.md', 'shared128-light allocation limit')], ['00499e10', '00499720', '00499a60', '00499be0'],
                  'Compare original128-slot light allocation/reuse/failure and visibility admission with independently collected manager light records; identify authored simultaneous pressure.',
                  'Existing arithmetic fixtures prove selected contributions, not allocator equivalence. No reproduced visible discrepancy is asserted.'),
        candidate('C05', 2, 'Per-part animation overrides and native arithmetic boundaries',
                  [('src/animation.js', 'poseBlendedModel'), ('src/animation.js', 'for (let oi')],
                  [('docs/asset-formats.md', 'separate per-part morph motions')], ['00411d70', '00410590', '00498400'],
                  'Inventory original part-motion/offset writers and compare only reachable override paths and PC24 rounding decisions with the current whole-model API.',
                  'Whole-model source arithmetic exists; current note about unexposed overrides is not proof they are required by shipped content. Preserve intentional presentation interpolation.'),
        candidate('C06', 3, 'Dormant procedural mode0 resources',
                  [('src/procedural-texture.js', 'p.mode !== 1')],
                  [('docs/asset-formats.md', 'four mode 0 resources')], ['00494050', '004946d0', '00494c00'],
                  'Recover mode0 emitter/diffusion and enumerate original runtime resource loads before deciding whether static prepared resources affect game presentation.',
                  'Current static scan found no mode0 references in prepared scene texture descriptors; this is a potential dormant capability, not an observed live bug.'),
    ]
    systems = {}
    for category in sorted({r['system'] for r in rows}):
        selected = [r for r in rows if r['system'] == category]
        systems[category] = {'files': len(selected), 'filesWithDirectAddresses': sum(bool(r['directAddresses']) for r in selected),
                             'filesWithReferenceCandidates': sum(bool(r['candidateAddresses']) for r in selected),
                             'filesWithoutAnchors': [r['path'] for r in selected if not r['candidateAddresses']]}
    report = {'schema': 1, 'scope': __doc__,
              'campaignPolicy': 'Full campaign traversal stopped. Latest durable save is completed Level10; no live Level11 restoration or earned-state action is authorized by this preparation.',
              'changePolicy': 'No post-decompilation correction is proposed or implemented here. Candidate review follows complete export, then root-owned pre-edit change-register entry.',
              'confidenceRules': ['Every src file is enumerated; file inventory completeness does not mean native feature coverage.',
                                  'Source/doc hexadecimal mentions and proximity links are candidates, not semantic verification.',
                                  'Executable and data addresses are separated by retained PE sections; equal image bases can yield several module candidates.',
                                  'Matching a C filename only establishes an available generated export with its own module hash.',
                                  'Documentation may be historical; candidate anchors must be checked against current source and complete canonical exports.',
                                  'Startup skip, full-color rendering, device-rate audio, additional input, responsive layout and normalized presentation are intentional adaptations, not automatic defects.'],
              'summary': {'portFiles': len(rows), 'documents': len(docs), 'retainedCFiles': len(c_files),
                          'legacyIndexRows': len(old_index), 'retainedCAbsentFromLegacyIndex': sum(not r['inLegacyIndex'] for r in c_files.values()),
                          'filesWithDirectAddresses': sum(bool(r['directAddresses']) for r in rows),
                          'filesWithCandidateAddresses': sum(bool(r['candidateAddresses']) for r in rows),
                          'filesWithoutAnchors': sum(not r['candidateAddresses'] for r in rows),
                          'uniqueDirectSourceAddresses': len(direct_addresses), 'uniqueDirectOrParagraphAddresses': len(strong_addresses),
                          'retainedMainCReferencedByDirectOrParagraph': len(strong_addresses & set(c_files)),
                          'retainedCNotLinkedByDirectOrParagraph': len(set(c_files) - strong_addresses),
                          'canonicalModulesIngested': complete_corpus.get('ingestedModules', 0),
                          'canonicalFunctionsIngested': complete_corpus.get('ingestedFunctions', 0),
                          'semanticComparisonsPerformed': 0, 'productEdits': 0, 'testsOrRuntimesRun': 0},
              'systems': systems, 'portModules': rows, 'addressCatalog': catalog, 'documents': docs,
              'retainedCFunctionIndex': c_files, 'unlinkedRetainedCAddresses': sorted(set(c_files) - strong_addresses),
              'completeDecompilationPipeline': complete_corpus, 'comparisonCandidates': priorities,
              'knownCoverageGaps': ['Legacy C corpus is main kao.exe only; complete installed renderer, launcher and helper exports are not represented by those C files.',
                                    '181 later legacy C exports lack entries in the old index; function completeness cannot use that index alone.',
                                    'No native instruction-byte coverage, branch/path coverage or absence of omitted behavior is inferred from this correspondence inventory.',
                                    'No claimed kernel/browser/native-runtime pass is revalidated by this read-only preparation.',
                                    'Exact contextual module qualification and semantic review of every ambiguous address remain required despite export hash binding.',
                                    'The canonical pipeline is a point-in-time snapshot. Later immutable attempts or newly inventoried installer modules require a new correspondence output.'],
              'inputSha256': dict(sorted(INPUTS.items()))}
    output.parent.mkdir(parents=True, exist_ok=True)
    with output.open('x') as handle:
        json.dump(report, handle, indent=2)
        handle.write('\n')
    print(json.dumps({'output': str(output), **report['summary'], 'priorities': [{'id': c['id'], 'priority': c['priority'], 'title': c['title']} for c in priorities]}, indent=2))


if __name__ == '__main__':
    main()
