#!/usr/bin/env python3
"""Retain the shipped call surface for two previously unreviewed model gaps.

Read-only source/corpus inspection. This does not run the game or tests, modify
the Ghidra project, or establish exhaustive indirect pointer-flow coverage.
"""
import csv
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / 'evidence/native/full-game-model-runtime-overrides-review.json'
MAIN_SHA = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'


def identity(path):
    return {'path': str(path.relative_to(ROOT)), 'sha256': hashlib.sha256(path.read_bytes()).hexdigest(),
            'bytes': path.stat().st_size}


def main():
    if OUT.exists():
        raise SystemExit('Refusing to replace retained evidence')
    latest_path = ROOT / 'recovered-source/modules/installed-kao.exe/latest.json'
    latest = json.loads(latest_path.read_text())
    if latest['state'] != 'export_verified' or latest['input_sha256'] != MAIN_SHA or latest['verification']['errors']:
        raise ValueError('Canonical main source is not admitted')
    exp = Path(latest['attempt_path']) / 'export'
    expected = {x['path']: x['sha256'] for x in latest['export_files']}
    for name in ['functions.tsv', 'references.tsv', 'assembly.tsv']:
        if identity(exp / name)['sha256'] != expected[name]:
            raise ValueError('Canonical table changed: ' + name)
    functions = {r['address']: r for r in csv.DictReader((exp / 'functions.tsv').open(), delimiter='\t')}
    refs = list(csv.DictReader((exp / 'references.tsv').open(), delimiter='\t'))
    assembly = list(csv.DictReader((exp / 'assembly.tsv').open(), delimiter='\t'))
    by_address = {r['address']: r for r in assembly}
    selected = {}
    for address, meaning in [
        ('00415b10', 'Assign secondary texture at model+0x2c'),
        ('00415b30', 'Read primary texture at model+0x28'),
        ('00415b50', 'Read secondary texture at model+0x2c'),
        ('00415d50', 'Assign interpolation byte at model+0xa8'),
        ('004116a0', 'Assign per-part morph source/target/frame/weight with optional descendants'),
        ('00415b70', 'Add per-part translation with optional descendants'),
        ('00415cc0', 'Read part animation translation')]:
        aliases = {address}
        while True:
            incoming = {r['from_function'] for r in refs if r['to'] in aliases and
                        r['type'] == 'UNCONDITIONAL_JUMP' and
                        functions.get(r['from_function'], {}).get('thunk') == 'true'}
            if incoming <= aliases:
                break
            aliases |= incoming
        external = [r for r in refs if r['to'] in aliases and r['from_function'] not in aliases]
        selected[address] = {'meaning': meaning, 'implementationAndThunkAliases': sorted(aliases),
                             'allExternalReferences': external,
                             'externalSourceInstructions': [by_address[r['from']] for r in external],
                             'implementation': identity(exp / functions[address]['c_file'])}
    original_path = ROOT / 'recovered-source/inputs/installed-kao.exe/kao.exe'
    original = original_path.read_bytes()
    if identity(original_path)['sha256'] != MAIN_SHA:
        raise ValueError('Original main identity changed')
    absolute = {}
    for address in ['00565a10', '00565994']:
        absolute[address] = {'allReferences': [r for r in refs if r['to'] == address],
                             'entireOriginalFileLittleEndianAddressOccurrences':
                             original.count(int(address, 16).to_bytes(4, 'little'))}
    # This exact writer signature is corroboration, not a general alias analysis.
    byte_stores = [r for r in assembly if r['instruction'].startswith('MOV byte ptr [')
                   and '+ 0xa8],' in r['instruction']]
    source_functions = ['0040fb60', '004112c0', '004116a0', '00411970', '00411d70',
                        '00413f60', '00415b10', '00415b30', '00415b50', '00415b70',
                        '00415cc0', '00415d50', '00415d70', '00461220', '0046bfc0', '0046c3b0']
    port_paths = ['src/game/player-bone-presentation.js', 'src/main.js', 'src/animation.js',
                  'src/player-accessories.js', 'src/model-draw.js',
                  'tests/player-bone-presentation.test.js', 'tests/player-bone-integration.test.js',
                  'evidence/native/player-bone-presentation-emulated.json',
                  'evidence/native/player-bone-integration-tests.txt',
                  'docs/native-player-presentation.md', 'docs/native-model-draw.md', 'docs/asset-formats.md']
    result = {
        'schema': 1, 'scope': 'Read-only comparison of the shipped main executable call surface. No product edits, tests, native execution, browser, or campaign traversal.',
        'input': identity(original_path), 'canonicalLatestSnapshot': identity(latest_path),
        'canonicalAttempt': str(Path(latest['attempt_path']).relative_to(ROOT)),
        'canonicalTables': [identity(exp / n) for n in ['functions.tsv', 'references.tsv', 'assembly.tsv']],
        'sourceFunctions': [identity(exp / functions[a]['c_file']) for a in source_functions],
        'callSurface': selected, 'angelAbsoluteFields': absolute,
        'listingByteStoresAtDisplacementA8': byte_stores,
        'secondaryTextureFinding': {
            'classification': 'No active missing secondary-texture blend demonstrated in shipped callers',
            'initializer': '40fb60 clears all0xc0 model bytes, explicitly clears+0xa8, and initializes secondary pointer+0x2c to0.',
            'onlyAssignments': '461220 calls415b10 once with the angel primary texture returned by415b30; calls415d50 once with0. There are no other direct or indexed-data references to these setters/their ILT thunks in the canonical reference table.',
            'consequence': 'The missing generic secondary-texture pass is a dormant engine capability on this evidence, not a demonstrated port defect. No implementation change proposed.',
            'limits': 'Reference closure and the two byte-store signatures do not prove arbitrary indirect aliases can never write a model. No dynamic claim is made.'},
        'perPartFinding': {
            'classification': 'All discovered shipped runtime-override callers have a dedicated port path',
            'nativeCallers': 'Only46c3b0 calls4116a0 twice for Eye1/Eye2 and415b70 once for Head. Both request descendant propagation.4116a0 changes part morph fields+30..40 while the main rigid-key selection remains unchanged;415b70 adds translated part offsets+44..4c.',
            'port': 'NativePlayerBonePresentation and applyPlayerBonePresentation implement these exact player cases. main.js constructs the helper and applies it after ordinary hero pose upload. Existing retained native-kernel evidence covers timers/snapshots and four full source poses; no tests were rerun for this read-only audit.',
            'limits': 'This closes the specific missing-generic-API candidate for discovered callers, not every animation arithmetic or visual-parity question.'},
        'documentationFinding': 'asset-formats.md still describes per-part overrides as not exposed by the whole-model API. That remains literally true of the generic API but is misleading as a current missing shipped feature; native-player-presentation.md documents the implemented dedicated player integration.',
        'portAndRetainedEvidence': [identity(ROOT / p) for p in port_paths],
        'productChangesProposed': [], 'testsRun': [], 'originalBytesModified': False,
    }
    with OUT.open('x') as stream:
        json.dump(result, stream, indent=2)
        stream.write('\n')
    print(json.dumps({'output': identity(OUT), 'externalReferenceCounts':
                      {k: len(v['allExternalReferences']) for k, v in selected.items()},
                      'a8ByteStoreCount': len(byte_stores)}))


if __name__ == '__main__':
    main()
