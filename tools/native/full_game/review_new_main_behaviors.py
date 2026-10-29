#!/usr/bin/env python3
"""Inventory newly exported main-game entry points and retain focused closures.

The graph is discovered direct/data references, not a dynamic reachability
proof. Missing lexical anchors and new decompiler exports are not omissions.
No game, test, emulator, browser, or original-file write is performed here.
"""
import csv
import hashlib
import json
from collections import defaultdict, Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / 'evidence/native/full-game-new-main-behavior-triage-20261026.json'
COR = ROOT / 'evidence/native/full-game-port-correspondence-final-corpus-20261026.json'


def ident(path):
    return {'path': str(path.relative_to(ROOT)), 'sha256': hashlib.sha256(path.read_bytes()).hexdigest()}


def main():
    if OUT.exists():
        raise SystemExit('Refusing to overwrite retained evidence')
    cor = json.loads(COR.read_text())
    lp = ROOT / 'recovered-source/modules/installed-kao.exe/latest.json'
    latest = json.loads(lp.read_text())
    if latest['state'] != 'export_verified' or latest['verification']['errors']:
        raise ValueError('Canonical main export is not admitted')
    exp = Path(latest['attempt_path']) / 'export'
    expected = {x['path']: x['sha256'] for x in latest['export_files']}
    for name in ['functions.tsv', 'references.tsv', 'assembly.tsv']:
        if ident(exp / name)['sha256'] != expected[name]:
            raise ValueError('Canonical table changed: ' + name)
    functions = {r['address']: r for r in csv.DictReader((exp / 'functions.tsv').open(), delimiter='\t')}
    refs = list(csv.DictReader((exp / 'references.tsv').open(), delimiter='\t'))
    incoming = defaultdict(list)
    for ref in refs:
        incoming[ref['to']].append(ref)
    old = set(cor['retainedCFunctionIndex'])
    port_anchors = {a for p in cor['portModules'] for a in p['candidateAddresses']}
    all_mentions = set(cor['addressCatalog'])
    cache = {}

    def surface(address):
        if address in cache:
            return cache[address]
        aliases = {address}
        while True:
            new = {r['from_function'] for a in aliases for r in incoming[a]
                   if r['type'] == 'UNCONDITIONAL_JUMP' and
                   functions.get(r['from_function'], {}).get('thunk') == 'true'}
            if new <= aliases:
                break
            aliases |= new
        external = [r for a in sorted(aliases) for r in incoming[a] if r['from_function'] not in aliases]
        cache[address] = {'aliases': sorted(aliases), 'externalReferences': external}
        return cache[address]

    # Manual review below is tied to exact canonical source and current port.
    # Each row closes only the candidate of an omitted behavior, not parity.
    closed = {
        '00406d70': ('covered-platform-backend', 'Music refill thread registered by 4065d0. Waits on buffer notification, decodes 20000 samples/channel through 4068b0, uploads the inactive DirectSound half. Browser uses the same decoded original music via HTMLAudio; the native streaming/thread implementation is replaced by the browser backend.',
                     ['src/audio.js', 'tools/adp_decode.c', 'docs/asset-formats.md'], ['004065d0', '004068b0']),
        '00429780': ('covered-gameplay', 'vCameraDist handler43ec60 passes smooth=1; updates desired distance without replacing the current smoothed value. NativeFollowCamera.resolve changes config.distance, preserving its current distance.', ['src/game/camera.js'], ['0043ec60']),
        '004297b0': ('covered-gameplay', 'vCameraOrigin handler43ece0 passes smooth=1; port changes config.origin, preserving current originHeight.', ['src/game/camera.js'], ['0043ece0']),
        '004297e0': ('covered-gameplay', 'vCameraTarget handler43eca0 passes smooth=1; port changes config.target, preserving current targetHeight.', ['src/game/camera.js'], ['0043eca0']),
        '0044bbb0': ('covered-frontend', '44c1e0 registers this startup bitmap/fade tick callback. Its timer-gated bitmap/fade/present loop corresponds to showSplash/splashOpacity and retained original timing evidence.', ['src/main.js', 'src/startup-ui.js', 'docs/startup-menu-loading.md'], ['0044c1e0']),
        '0044bc40': ('covered-frontend', '44c1e0 registers strict deadline<timer completion. Existing startup timing retains the extra tick through its authored hold duration; source/native evidence explicitly records strict greater-than120.', ['src/main.js', 'src/startup-ui.js', 'public/assets/startup-ui.json', 'docs/startup-menu-loading.md'], ['0044c1e0']),
        '0044c120': ('covered-frontend-with-user-adaptation', '44c1e0 registers AVI polling:418810 returns active until time/frame end, then418740 releases resources. playVideo owns natural end/error cleanup. The requested1.5s hold-skip is an intentional later adaptation, not an omission.', ['src/main.js', 'src/platform/movie-skip.js', 'docs/native-intro-complete32.md'], ['0044c1e0', '00418810', '00418740']),
        '0044ea20': ('covered-platform-backend', 'DirectInput enumeration callback registered by44df60 copies accepted device names/GUIDs into a16-device list. Browser ActionInput owns keyboard/gamepad/touch devices and disconnect/focus clearing; legacy DirectInput enumeration is replaced.', ['src/platform/input.js'], ['0044df60']),
        '00479e40': ('covered-gameplay', 'Rain child initializer supplied by47a180: two random X/Z velocity draws, Y velocity1, accelerationY-.01, growth scale*4; first particle becomes fixed ring atY+4, others use two endpoint colors. WeatherParticles.spawnRainSplash implements these fields and preserves the two random draws even for the ring.', ['src/game/weather.js', 'docs/asset-formats.md'], ['0047a180', '00479f70']),
        '0049ce80': ('covered-platform-backend', 'DirectSound device enumeration callback supplied by49d260 copies GUID/name entries. Web Audio selects the browser output device; no legacy sample-rate/color restriction is reinstated.', ['src/audio.js'], ['0049d260']),
        '004a6bf0': ('covered-platform-backend', 'WndProc registered by4a6f20 handles focus/minimize, paint, close, cursor and system-menu dispatch. main/input/clock handle browser focus/pause, resize/render and control clearing. No claim of identical Win32 message timing is made.', ['src/main.js', 'src/platform/input.js', 'src/platform/clock.js'], ['004a6f20']),
        '004ac6e0': ('covered-geometry-integration', '4ad5c0 installs posed-model collision callback+20 on proxy records. It obtains current/blended posed model vertices, rebuilds face planes, and invalidates bounds when pose/transform changes. NativeProxyCollision and OriginalScene.updateCollisionWorld likewise update unsplit model vertices, world transforms, planes and bounds in separate dynamic buckets. Exact lazy-cache cadence/arithmetic remains outside this omission review.', ['src/proxy-collision.js', 'src/scene.js', 'src/game/collision.js', 'docs/asset-formats.md'], ['004ad5c0', '004554c0']),
    }
    noop = {'00486930', '0048d690', '00494d50', '00494db0', '004acd50'}
    orphan_chains = {
        '00414b80': ['0043bf40'], '004298b0': ['00405b40'], '004298d0': ['00405ff0'],
        '004298f0': ['004a44f0', '00405880'], '0042cc90': ['004512c0'],
        '0043a6c0': ['00493c70'], '0043b460': ['0043b2d0'],
        '004484b0': ['00405a80'], '004484f0': ['00405a80'],
        '004539d0': ['0044bb40'], '00495120': ['00444460'],
        '0049daa0': ['0049e550'], '0049e400': ['0049fcd0'], '004a44f0': ['00405880'],
    }
    inventory, reviews = [], []
    for a, row in sorted(functions.items()):
        if a in old:
            continue
        item = {'address': a, 'bodyBytes': int(row['body_bytes']), 'thunk': row['thunk'] == 'true',
                'below004b0000': int(a, 16) < 0x4b0000, 'portEntryAnchor': a in port_anchors,
                'sourceOrAnyDocumentEntryMention': a in all_mentions,
                'generatedC': ident(exp / row['c_file']), 'status': 'not-semantically-reviewed'}
        inventory.append(item)
        if not item['below004b0000'] or item['thunk'] or item['portEntryAnchor']:
            continue
        info = surface(a)
        item['externalReferenceCount'] = len(info['externalReferences'])
        if not info['externalReferences']:
            item['status'] = 'no-discovered-incoming-reference-after-thunk-collapse'
            continue
        review = {'address': a, **info, 'source': item['generatedC']}
        if a in closed:
            status, finding, ports, natives = closed[a]
            review.update({'status': status, 'finding': finding,
                           'portAndEvidence': [ident(ROOT / p) for p in ports],
                           'nativePathFunctions': [ident(exp / functions[n]['c_file']) for n in natives]})
        elif a in noop:
            if row['body_bytes'] != '1':
                raise ValueError('No-op body changed')
            asm = (exp / row['asm_file']).read_text()
            if 'RET' not in asm:
                raise ValueError('No-op is not RET')
            review.update({'status': 'native-no-op', 'finding': 'The complete function is a single RET. There is no omitted function body behavior.', 'assembly': ident(exp / row['asm_file'])})
        elif a in orphan_chains:
            chain = orphan_chains[a]
            if surface(chain[-1])['externalReferences']:
                raise ValueError('Previously unreferenced chain root now has a caller: ' + chain[-1])
            review.update({'status': 'caller-chain-without-demonstrated-active-entry',
                           'callerChainTowardRoot': chain,
                           'chainSurfaces': {n: surface(n) for n in chain},
                           'finding': 'Incoming references terminate at a newly recovered entry with no discovered caller/data reference after thunk collapse. Preserve as an unproven reachable utility; do not call it dead or a port omission.'})
        else:
            raise ValueError('New referenced candidate needs review: ' + a)
        item['status'] = review['status']
        reviews.append(review)
    below = [r for r in inventory if r['below004b0000']]
    substantive = [r for r in below if not r['thunk']]
    unanchored = [r for r in substantive if not r['portEntryAnchor']]
    output = {
        'schema': 1, 'scope': __doc__, 'correspondenceInventory': ident(COR),
        'canonicalLatestSnapshot': ident(lp), 'canonicalMainFunctions': len(functions),
        'canonicalMainInputSha256': latest['input_sha256'],
        'sourceTables': [ident(exp / n) for n in ['functions.tsv', 'references.tsv', 'assembly.tsv']],
        'summary': {'legacyRetainedFunctions': len(old), 'newCanonicalEntries': len(inventory),
                    'newBelow004b0000': len(below), 'newThunksBelow004b0000': sum(r['thunk'] for r in below),
                    'newSubstantiveBelow004b0000': len(substantive),
                    'newSubstantiveWithoutPortEntryAnchor': len(unanchored),
                    'unanchoredWithExternalReferencesReviewed': len(reviews),
                    'unanchoredWithoutDiscoveredExternalReference': sum(r['externalReferenceCount'] == 0 for r in unanchored),
                    'reviewClassifications': dict(Counter(r['status'] for r in reviews)),
                    'concreteProductOmissionsDemonstrated': 0, 'testsOrRuntimesRun': 0, 'productEdits': 0},
        'closures': reviews, 'newEntryInventory': inventory,
        'limits': ['Anchor matching here is exact entry-address matching. Interior instruction mentions and indirect pointer arithmetic can escape lexical/reference classification.',
                   'All185 source files are enumerated in the separate correspondence inventory; that is not185 semantically verified systems.',
                   'No incoming reference in the recovered graph is not proof a function is impossible to invoke.',
                   'Covered means an equivalent responsible port path exists for the inspected behavior. It does not certify complete arithmetic, scheduler, GPU or audio parity.',
                   'Current port/reference files are hash-bound at this review; concurrently implemented post-decompilation fixes are separate register entries.',
                   'No newly recovered gameplay/progression omission was established by this focused pass. Unreviewed code remains unreviewed.']}
    with OUT.open('x') as stream:
        json.dump(output, stream, indent=2)
        stream.write('\n')
    print(json.dumps({'output': ident(OUT), **output['summary']}, indent=2))


if __name__ == '__main__':
    main()
