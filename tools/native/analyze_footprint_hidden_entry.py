#!/usr/bin/env python3
"""Read-only consolidation of the two frozen controlled hidden-entry replays."""
import hashlib
import json
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
NATIVE = 'evidence/native/footprint-vehicle-hidden-entry-native-20261026-b.json'
PORT = 'evidence/native/footprint-hidden-entry-controls-20261026.json'
ADMISSION = 'evidence/native/footprint-vehicle-hidden-entry-native-admission-b-20261026.json'
OUTPUT = 'evidence/native/footprint-vehicle-hidden-entry-comparison-20261026.json'
SHA = lambda p: hashlib.sha256((ROOT / p).read_bytes()).hexdigest()


def main():
    n = json.loads((ROOT / NATIVE).read_text())
    p = json.loads((ROOT / PORT).read_text())
    a = json.loads((ROOT / ADMISSION).read_text())
    assert n['status'] == p['status'] == 'complete'
    assert len(n['cases']) == len(p['cases']) == 4 and not n['failures']
    inputs = dict(a['inputs'])
    for path in [NATIVE, PORT, ADMISSION, str(Path(__file__).relative_to(ROOT)),
                 n['helper']['path'],
                 'evidence/native/footprint-vehicle-hidden-entry-native-independent-prerun-review-20261026.json',
                 'evidence/native/footprint-vehicle-hidden-entry-native-cnt-independent-review-20261026.json']:
        inputs[path] = SHA(path)
    port_receipt = json.loads((ROOT / 'evidence/native/footprint-hidden-entry-player-20261026.json').read_text())
    for path, digest in port_receipt['inputs'].items():
        assert SHA(path) == digest, path
        inputs[path] = digest
    for path, digest in inputs.items():
        assert SHA(path) == digest, path

    raw = (ROOT / 'recovered-source/inputs/installed-kao.exe/kao.exe').read_bytes()
    pe = struct.unpack_from('<I', raw, 60)[0]
    opt = struct.unpack_from('<H', raw, pe + 20)[0]
    base = struct.unpack_from('<I', raw, pe + 52)[0]
    sections = []
    for i in range(struct.unpack_from('<H', raw, pe + 6)[0]):
        _, rva, size, offset = struct.unpack_from('<4I', raw, pe + 24 + opt + i * 40 + 8)
        sections.append((base + rva, size, offset))
    code = {}
    cases = []
    keys = ['sourceAnimation', 'sourceFrame', 'animation', 'targetFrame', 'blendFrames', 'blendProgress']
    protected_count = 0
    for nc, pc in zip(n['cases'], p['cases']):
        assert (nc['scene'], nc['branch']) == (pc['scene'], pc['branch'])
        local_code = {int(r['address'], 16): bytes.fromhex(r['bytes']) for r in nc['executedOriginalInstructions']}
        for address, content in local_code.items():
            matches = [(offset + address - start) for start, size, offset in sections
                       if start <= address and address + len(content) <= start + size]
            assert len(matches) == 1 and raw[matches[0]:matches[0] + len(content)] == content
            assert address not in code or code[address] == content
            code[address] = content
        for write in nc['protectedNativeWrites']:
            assert int(write['pc'], 16) in local_code
        protected_count += len(nc['protectedNativeWrites'])
        assert len(nc['rows']) == len(pc['rows']) == 189
        differences = []
        position_differences = []
        for nr, pr in zip(nc['rows'], pc['rows']):
            assert nr['tick'] == pr['tick'] and sorted(nr['held']) == sorted(pr['held'])
            ns, ps = nr['native'], pr['after']
            row_diff = {}
            for key in keys:
                if ns[key] != ps['live'][key]:
                    row_diff['live.' + key] = [ns[key], ps['live'][key]]
                if ns['completedDraw'][key] != ps['completedDraw'][key]:
                    row_diff['retained.' + key] = [ns['completedDraw'][key], ps['completedDraw'][key]]
            for key in ['phase', 'drawPhase', 'health', 'deathMode']:
                if ns[key] != ps[key]:
                    row_diff[key] = [ns[key], ps[key]]
            if ns['attached'] != (ps['activeOwner'] is not None):
                row_diff['attached'] = [ns['attached'], ps['activeOwner']]
            if row_diff:
                differences.append({'tick': nr['tick'], 'differences': row_diff})
            if nr['tick'] < p['admissionTick']:
                assert nr['preAdmissionSelectorDifferences'] == {}
            delta = [abs(x - y) for x, y in zip(ns['positionNative'], ps['nativePosition'])]
            if any(delta):
                position_differences.append({'tick': nr['tick'], 'absoluteDelta': delta,
                                             'native': ns['positionNative'], 'port': ps['nativePosition']})
        assert not differences
        admission = nc['rows'][p['admissionTick']]
        event_order = [e['event'] for e in admission['events']]
        assert event_order.index('attach-entry') < event_order.index('attach-return') < event_order.index('obstacle-entry')
        assert event_order.index('obstacle-return') < event_order.index('draw-entry')
        assert nc['callCounts']['attach'] == 1
        before = next(e['state'] for e in admission['events'] if e['event'] == 'dispatcher-entry')
        assert before['phase'] == 4
        if nc['branch'] == 'hit':
            assert event_order.index('obstacle-return') < event_order.index('graph-entry') < event_order.index('draw-entry')
            for row in nc['rows'][p['admissionTick']:]:
                assert row['native']['completedDraw'] == before['completedDraw']
                assert row['native']['retainedBodyPlacement'] == before['retainedBodyPlacement']
                assert row['native']['deathMode'] == 2 and row['native']['health'] == 0 and not row['native']['attached']
            retained_writes = [w for w in nc['protectedNativeWrites']
                               if w['tick'] >= p['admissionTick'] and int(w['address'], 16) < 0x566058
                               and 0x56602c < int(w['address'], 16) + w['size']]
            assert not retained_writes
        else:
            assert admission['native']['completedDraw']['animation'] == 'decha.enter'
        max_before = max((max(d['absoluteDelta']) for d in position_differences if d['tick'] < p['admissionTick']), default=0)
        cases.append({'scene': nc['scene'], 'branch': nc['branch'], 'selectedOwner': nc['selectedOwner'],
                      'rowsCompared': len(nc['rows']), 'preAdmissionRowsCompared': p['admissionTick'],
                      'selectorPhaseHealthAttachmentDifferences': differences,
                      'admissionBefore': before, 'admissionAfter': admission['native'],
                      'admissionEventOrder': event_order, 'final': nc['lastState'],
                      'positionDiagnostic': {'differingRows': len(position_differences),
                                             'maximumPreAdmissionComponentDelta': max_before,
                                             'largestRow': max(position_differences, key=lambda d: max(d['absoluteDelta']), default=None),
                                             'scope': 'Outside selector acceptance. Original controlled floor/body query leaves differ from the port finite TriangleWorld. No diagnosed position defect or numeric position-parity claim.'}})
    packet = {'schema': 1, 'status': 'complete-controlled-hidden-entry-comparison',
              'nativeExecutionInThisTool': False, 'productExecutionInThisTool': False,
              'summary': {'cases': len(cases), 'fullDispatcherUpdates': sum(c['rowsCompared'] for c in cases),
                          'preAdmissionSelectorRows': sum(c['preAdmissionRowsCompared'] for c in cases),
                          'allLiveRetainedSelectorsPhaseHealthAttachmentRowsAgree': True,
                          'uniqueOriginalInstructionsByteVerified': len(code),
                          'uniqueOriginalInstructionBytes': sum(map(len, code.values())),
                          'protectedWriterRecordsVerified': protected_count},
              'finding': 'A legal unchanged-player control trace also reaches the dual run7/back0 body snapshot through original sampler/graph/dispatcher instructions. A controlled selected-owner floor admission followed by one obstacle contact earns hidden mode2 before the first vehicle body publication. Original live death selectors advance while retained body keys and position remain frozen; the port player snapshot itself agrees. This supplies the controlled hidden-entry prerequisite for a later, separate particle-consumer comparison.',
              'limits': ['Floor/obstacle winners are explicit controlled geometry leaves using actual authored vehicle metadata. No supplied-world route, collision occupancy or earned-gameplay claim.',
                         'No footprint/ready-particle controller, scheduler, stale handle, child expiry or cross-class slot reuse was executed.',
                         'No whole-player numeric position or audiovisual equivalence claim; descriptive position residuals remain separate.',
                         'World tick is supplied externally; native local phase and protected selector/death/attachment writes remain original.'],
              'retainedFailedAttempt': {'path': 'evidence/native/footprint-vehicle-hidden-entry-native-20261026-a.json',
                                        'sha256': SHA('evidence/native/footprint-vehicle-hidden-entry-native-20261026-a.json'),
                                        'scope': 'Host setup rejected missing cnt token; zero original instructions/rows. One original-parser-backed dictionary spelling correction is separately reviewed.'},
              'cases': cases, 'inputs': inputs}
    with (ROOT / OUTPUT).open('x') as file:
        json.dump(packet, file, indent=2, allow_nan=False)
        file.write('\n')
    print(json.dumps({'path': OUTPUT, 'sha256': SHA(OUTPUT), 'inputs': len(inputs), 'summary': packet['summary']}))


if __name__ == '__main__':
    main()
