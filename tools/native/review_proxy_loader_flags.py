#!/usr/bin/env python3
"""Static PD018 evidence only: PE bytes, original map words and source hashes.

Does not run the game, emulate instructions, modify assets, or run tests.
"""
import argparse
import collections
import hashlib
import json
from pathlib import Path
import re
import struct

ROOT = Path(__file__).resolve().parents[2]
EXPORT = Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')
EXPECTED_PE = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'


def sha(path):
    return hashlib.sha256((ROOT / path).read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out', required=True)
    args = parser.parse_args()
    output = ROOT / args.out
    if output.exists():
        raise SystemExit('Refusing to replace retained evidence')
    files = {}

    def bind(path):
        path = Path(path)
        files[path.as_posix()] = sha(path)

    pe_path = Path('recovered-source/inputs/installed-kao.exe/kao.exe')
    bind(pe_path)
    if files[pe_path.as_posix()] != EXPECTED_PE:
        raise ValueError('Original input hash changed')
    pe = (ROOT / pe_path).read_bytes()
    header = struct.unpack_from('<I', pe, 0x3c)[0]
    assert pe[header:header + 4] == b'PE\0\0'
    sections, opt_size = struct.unpack_from('<H', pe, header + 6)[0], struct.unpack_from('<H', pe, header + 20)[0]
    optional = header + 24
    assert struct.unpack_from('<H', pe, optional)[0] == 0x10b
    base = struct.unpack_from('<I', pe, optional + 28)[0]

    def raw_offset(address):
        rva = address - base
        for i in range(sections):
            entry = optional + opt_size + 40 * i
            _, start, size, offset = struct.unpack_from('<IIII', pe, entry + 8)
            if start <= rva < start + size:
                return offset + rva - start
        raise ValueError(f'Unmapped instruction {address:x}')

    instructions = []
    for address, expected, meaning in [
        (0x456556, '894b34', 'raw flags stored at owner+0x34'),
        (0x456565, '81ca00001000', 'OR EDX,0x100000'),
        (0x456570, '895334', 'loaded flags stored at owner+0x34'),
        (0x466f9a, 'f7c100001000', 'support selector tests interpolation flag'),
        (0x4ac971, 'be00001000', 'ordinary callback loads interpolation bit'),
        (0x4ac976, '85c6', 'ordinary callback tests interpolation bit'),
    ]:
        offset = raw_offset(address)
        actual = pe[offset:offset + len(expected) // 2].hex()
        assert actual == expected, (hex(address), actual, expected)
        instructions.append({'address': f'{address:08x}', 'rawOffset': offset,
                             'bytes': actual, 'meaning': meaning})

    counts = collections.Counter()
    rows = []
    models = {}
    for path in sorted((ROOT / 'public/assets/scenes').rglob('*.json')):
        rel = path.relative_to(ROOT)
        bind(rel)
        scene = json.loads(path.read_text())
        counts['scenes'] += 1
        counts['scenesWithProxies'] += bool(scene.get('proxies'))
        scripts = scene.get('scripts', {})
        script_text = '\n'.join(v for v in scripts.values() if isinstance(v, str))
        raw_path = Path('extracted') / scene['source']
        raw = b''
        if scene.get('proxies'):
            bind(raw_path)
            raw = (ROOT / raw_path).read_bytes()
        for actor in scene.get('proxies', []):
            model_path = Path('public/assets/models/objects') / actor['model'].lower() / 'output.bin.json'
            if model_path not in models:
                bind(model_path)
                models[model_path] = json.loads((ROOT / model_path).read_text())
            frames = [motion['frameCount'] for motion in models[model_path].get('motions', [])]
            offset = actor['sourceOffset'] + 0x3c
            original = struct.unpack_from('<I', raw, offset)[0]
            assert original == actor['flags'], (str(rel), actor['name'])
            clear, animated, nonvehicle = not original & 0x100000, bool(frames), not original & 0x2000
            pattern = r'(?i)\ba_' + re.escape(actor['name']) + r'\s*\.\s*vPlay\s*\('
            lines = [line.strip() for line in script_text.splitlines() if re.search(pattern, line)]
            counts['proxies'] += 1
            counts['rawClear'] += clear
            counts['withMotionTable'] += animated
            counts['rawClearWithMotionTable'] += clear and animated
            counts['rawClearAnimatedNonvehicle'] += clear and animated and nonvehicle
            counts['rawClearAnimatedWithPlayText'] += clear and animated and bool(lines)
            counts['rawClearAnimatedNonvehicleWithPlayText'] += clear and animated and nonvehicle and bool(lines)
            rows.append({'scene': scene['id'], 'scenePath': rel.as_posix(), 'name': actor['name'],
                         'sourceOffset': actor['sourceOffset'], 'rawMap': raw_path.as_posix(),
                         'rawFlagOffset': offset, 'rawFlags': original,
                         'nativeLoadedFlags': original | 0x100000, 'rawWordMatches': True,
                         'vehicle': not nonvehicle, 'model': model_path.as_posix(),
                         'motionFrameCounts': frames, 'explicitPlayText': lines})

    addresses = ['004564b0', '00455a60', '0043fcf0', '0043fca0', '0043ff40',
                 '004a8310', '004a85b0', '004ac6e0', '00466f50', '00413360', '004136d0']
    for address in addresses:
        bind(EXPORT / 'functions' / f'{address}.c')
        bind(EXPORT / 'assembly' / f'{address}.asm')
    for path in ['src/scene.js', 'src/scene-events.js', 'src/object-state.js',
                 'src/proxy-animation.js', 'src/proxy-collision.js', 'src/proxy-world-pose.js',
                 'src/proxy-sound.js', 'src/vehicle-visuals.js', 'src/game/player-support.js',
                 'tools/kao_formats.py', 'tools/native/review_proxy_loader_flags.py',
                 'docs/native-proxy-loader-flags.md',
                 'evidence/native/proxy-pose-arithmetic-boundaries-original-20261026.json',
                 'evidence/native/proxy-pose-arithmetic-boundaries-inputs-20261026.json',
                 'evidence/native/proxy-pose-selection-original-20261026.json']:
        bind(path)
    # Retain the literal search scope, including unrelated occurrences. This
    # cannot establish absence of indirect/arithmetic flag writes.
    mask_hits = []
    for path in sorted((ROOT / EXPORT / 'functions').glob('*.c')):
        for number, line in enumerate(path.read_text().splitlines(), 1):
            if re.search(r'0x(?:100000|ffefffff)\b', line, re.I):
                bind(path.relative_to(ROOT))
                mask_hits.append({'path': path.relative_to(ROOT).as_posix(), 'line': number, 'text': line.strip()})
    record = {
        'schema': 1, 'proposal': 'PD018', 'status': 'prospective; no product edits or tests',
        'date': '2026-10-26',
        'scope': 'Static original instruction bytes, raw placement flags, prepared inventory and reviewed consumer boundaries; no runtime execution.',
        'nativeLoader': {'input': pe_path.as_posix(), 'sha256': EXPECTED_PE,
                         'function': '004564b0', 'field': 'owner+0x34',
                         'operation': 'raw flags OR 0x100000', 'instructions': instructions},
        'counts': dict(counts), 'distinctReferencedModels': len(models),
        'allPreparedProxyFlagsMatchOriginalMapWords': True,
        'scopeLimits': ['vPlay text presence is not parsed execution/reachability.',
                        'Animated record counts do not establish changed keys, visible pixels, traversal or campaign completion.',
                        'Direct callback flag-clear fixtures bypass native loader initialization and remain valid controlled cases.',
                        'Mask literal search is not proof against arbitrary indirect source-flag writes.'],
        'proposedProductChange': {'path': 'src/scene.js', 'boundary': 'new proxy actor creation',
                                 'before': 'flags: p.flags', 'after': 'flags: p.flags | 0x100000'},
        'preserve': ['raw prepared metadata and placement flags', 'NativeObjectStates raw/native/runtime distinction',
                     'generic explicit flag-clear selector branch', 'vehicle ownership and 0x2000 exclusion',
                     'static motion absence', 'script pause/reverse/clock/loop semantics',
                     'archive format', 'sound-bounds policy', 'moving-world behavior'],
        'reviewedOriginalMutations': {'vPlay': '0043fcf0: motion/frame/pause/completion only',
                                     'vPause': '0043fca0: pause/completion only',
                                     'vReverse': '0043ff40: owner+0x8c only',
                                     'reset': '004a8310: proxy owner+0x34 AND 0x7fffffff preserves interpolation bit'},
        'literalMaskSearch': {'directory': (EXPORT / 'functions').as_posix(),
                              'patterns': ['0x100000', '0xffefffff'], 'hits': mask_hits},
        'records': rows, 'files': dict(sorted(files.items())),
    }
    output.write_text(json.dumps(record, indent=2) + '\n')
    print(json.dumps({'output': str(output.relative_to(ROOT)), 'sha256': sha(output.relative_to(ROOT)),
                      'counts': record['counts'], 'distinctReferencedModels': len(models),
                      'boundFiles': len(files)}, indent=2))


if __name__ == '__main__':
    main()
