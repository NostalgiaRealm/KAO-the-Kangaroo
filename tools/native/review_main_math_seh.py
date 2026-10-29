#!/usr/bin/env python3
"""Materialize manually reviewed entry/body evidence for fixed main attempt0002."""
from pathlib import Path
import collections
import csv
import hashlib
import json
import struct
import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = Path(__file__).resolve().parents[2]
EX = ROOT / 'recovered-source/modules/installed-kao.exe/attempt-0002/export'
SRC = ROOT / 'recovered-source/inputs/installed-kao.exe/kao.exe'
TRIAGE = ROOT / 'recovered-source/verification/gap-triage/installed-kao.exe-attempt-0002.json'
digest = lambda path: hashlib.sha256(Path(path).read_bytes()).hexdigest()
assert digest(SRC) == 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
pe = pefile.PE(str(SRC))
base = pe.OPTIONAL_HEADER.ImageBase
decoder = Cs(CS_ARCH_X86, CS_MODE_32)
rows = lambda name: list(csv.DictReader((EX / name).open(), delimiter='\t'))
functions = {int(r['address'], 16) for r in rows('functions.tsv')}
assert len(functions) == 3938
assembly = {int(r['address'], 16): r for r in rows('assembly.tsv')}
references = rows('references.tsv')
entries, scopes, continuations, assigned_filters = {}, [], [], []


def code(start, stop):
    raw = pe.get_data(start-base, stop-start)
    instructions = [{'address': f'{i.address:08x}', 'bytes': i.bytes.hex(),
                     'instruction': i.mnemonic + ' ' + i.op_str}
                    for i in decoder.disasm(raw, start)]
    assert sum(len(bytes.fromhex(i['bytes'])) for i in instructions) == len(raw)
    return {'start': f'{start:08x}', 'endInclusive': f'{stop-1:08x}',
            'bytes': raw.hex(), 'sha256': hashlib.sha256(raw).hexdigest(),
            'instructions': instructions}


def original_instruction(address):
    row = assembly[address]
    assert bytes.fromhex(row['bytes']) == pe.get_data(address-base, len(bytes.fromhex(row['bytes'])))
    return row


def add(start, stop, kind, evidence, proof):
    assert start not in functions
    assert not assembly.get(start, {}).get('function'), 'Do not seed inside an existing body'
    assert start not in entries
    entries[start] = {'address': f'{start:08x}', 'name': kind + '_' + f'{start:08x}',
                      'evidence': evidence, 'proof': proof, 'code': code(start, stop)}


# Each site was read in the source-specific attempt0002 assembly/reference tables.
for start, stop, site, kind, why in [
    (0x4b39c8, 0x4b39ea, 0x4b39f4, 'seh_registered_handler',
     '__local_unwind2 pushes this handler at004b39f4 and installs FS:[0] at004b3a00; decoded entry ends in RET.'),
    (0x4b6fec, 0x4b70a9, 0x4b3530, 'seh_registered_dispatcher',
     'Thirteen prologues push this dispatcher and install FS:[0]. It CALLs scope filters at004b7033 and handlers at004b706f; returns at004b70a8.'),
    (0x4b57ba, 0x4b5808, 0x4b2ffd, 'crt_assigned_callback',
     'Initialization004b2ff8 writes this entry to callback slot004e0744 at004b2ffd. Independent string-processing routine ends in RET004b5807.'),
    (0x4b5808, 0x4b5820, 0x4b3020, 'crt_assigned_callback',
     'Initialization004b2ff8 writes this independent floating comparison entry to callback slot004e0750 at004b3020; it has separate conditional returns.'),
    (0x4c02c5, 0x4c02fd, 0x4c0244, 'explicit_registered_callback',
     'Function004c01b9 pushes this entry at004c0244 before its registration call. Callback reads the event argument, dispatches a stored handler and returns RET4; unresolved API identity is not assumed.')]:
    assert any(r['from'] == f'{site:08x}' and r['to'] == f'{start:08x}' and r['type'] == 'DATA' for r in references)
    add(start, stop, kind, why, {'sourceInstruction': original_instruction(site)})

# Fixed scope counts reviewed against each owner's state assignments and the
# actual table records. No scanning until a vaguely code-looking value appears.
SCOPE_RECORDS = [
    (0x4b3526, 0x4b352b, 0x4c9798, 1), (0x4b35a6, 0x4b35ab, 0x4c97a8, 1),
    (0x4b3a96, 0x4b3a9b, 0x4c97b8, 1), (0x4b55a8, 0x4b55ad, 0x4c97c8, 1),
    (0x4b70c4, 0x4b70c9, 0x4c98a0, 2), (0x4b712a, 0x4b712f, 0x4c98b8, 2),
    (0x4b8921, 0x4b8926, 0x4c9948, 1), (0x4b8a50, 0x4b8a55, 0x4c9958, 2),
    (0x4b8b86, 0x4b8b8b, 0x4c9970, 1), (0x4b8d4a, 0x4b8d4f, 0x4c9980, 1),
    (0x4b9db2, 0x4b9db7, 0x4c9cc8, 2), (0x4bdd11, 0x4bdd16, 0x4ca0b8, 1),
    (0x4be84b, 0x4be850, 0x4ca0c8, 2)]
for owner, site, table, count in SCOPE_RECORDS:
    ins = original_instruction(site)
    assert ins['instruction'] == f'PUSH 0x{table:x}'
    for index in range(count):
        slot = table + 12*index
        raw = pe.get_data(slot-base, 12)
        previous, flt, handler = struct.unpack('<III', raw)
        assert previous == 0xffffffff or previous < index
        proof = {'ownerFunction': f'{owner:08x}', 'scopeTable': f'{table:08x}',
                 'registrationInstruction': ins, 'entryIndex': index,
                 'slot': f'{slot:08x}', 'entryBytes': raw.hex(), 'previous': previous,
                 'filter': f'{flt:08x}', 'handler': f'{handler:08x}',
                 'filterDispatcher': original_instruction(0x4b7033),
                 'handlerDispatcher': original_instruction(0x4b706f)}
        scopes.append(proof)
        if flt and flt not in functions:
            if assembly.get(flt, {}).get('function'):
                assigned_filters.append({**proof, 'currentBodyOwner': assembly[flt]['function'],
                    'decision': 'Already assigned to an existing body; no new entry seed. Review splitting only with explicit ownership handling.'})
            else:
                assert 0 < handler-flt < 64
                assert code(flt, handler)['instructions'][-1]['instruction'].strip() == 'ret'
                add(flt, handler, 'seh_scope_filter',
                    f'Prologue{site:08x} pushes scope table{table:08x}; entry{index} at{slot:08x} stores this filter in+4. Dispatcher004b7033 explicitly CALLs+4. Filter RET precedes separate continuation{handler:08x}.', proof)
        if handler not in functions:
            continuations.append({'ownerFunction': f'{owner:08x}', 'entry': f'{handler:08x}',
                'reason': 'Scope+8 handler/finally entry; review parent-frame continuation and existing ownership before creating an ordinary function.', 'scope': proof})

for start, stop, site in [(0x4b3604, 0x4b361a, 0x4b35e5),
                          (0x4b89bf, 0x4b89d5, 0x4b898b),
                          (0x4b8b5c, 0x4b8b86, 0x4b8aef)]:
    call = next(decoder.disasm(pe.get_data(site-base, 5), site))
    assert call.mnemonic == 'call' and int(call.op_str, 16) == start
    add(start, stop, 'direct_filter_callee',
        f'Source-verified CALL at{site:08x} in a registered scope filter targets this exception-check helper; its return/tail-jump paths decode from original bytes.',
        {'callSite': f'{site:08x}', 'callBytes': call.bytes.hex(), 'target': f'{start:08x}'})
assert len(entries) == 20

switch = []
for index in range(12):
    slot = 0x4bf6d3 + 4*index
    raw = pe.get_data(slot-base, 4)
    switch.append({'index': index, 'slot': f'{slot:08x}', 'pointerBytes': raw.hex(),
                   'target': f'{struct.unpack("<I", raw)[0]:08x}'})
math = []
for table, count, name in [(0x4e06a0, 16, 'fmod'), (0x4e3014, 4, 'exp')]:
    targets = []
    for index in range(count):
        slot = table + 16 + 4*index
        raw = pe.get_data(slot-base, 4)
        targets.append({'slot': f'{slot:08x}', 'pointerBytes': raw.hex(),
                        'target': f'{struct.unpack("<I", raw)[0]:08x}'})
    math.append({'nameInDescriptor': name, 'descriptorAddress': f'{table:08x}',
                 'descriptorBytes': pe.get_data(table-base, 16).hex(), 'tableEntries': targets,
                 'interpretation': 'Math classification dispatch/tail bodies, not ordinary callback seeds. Fmod descriptor is supplied by004b314a to004b5f60 then004b5c07. The exp descriptor has stored targets but no proven direct table-base use in current decoded references.'})

triage = json.loads(TRIAGE.read_text())
ledger = []
for row in triage['ranges']:
    start, stop = int(row['start'], 16), int(row['end_inclusive'], 16)+1
    if row['kind'] != 'undefined' or start >= 0x4c5000:
        continue
    selected = [v['address'] for key, v in entries.items() if start <= key < stop]
    if selected: status = 'contains-explicit-reviewed-entry'
    elif row['only_zero_nop_int3']: status = 'padding-byte-candidate-no-entry-proof'
    elif row['first_64_bytes'] in ('8bff', '8d4900'): status = 'self-move-or-lea-noop-no-entry-proof'
    elif (start < 0x4b2f98 and stop > 0x4b1aaa) or 0x49d184 <= start < 0x49d260: status = 'root-owned-data-or-thunk-review'
    elif 0x4bf29c <= start < 0x4bf703: status = 'parser-switch-code-or-table-owned-by-004bf232'
    elif 0x4b5c93 <= start < 0x4b6f3b or 0x4bc5f4 <= start < 0x4bc807: status = 'math-dispatch-or-helper-gap-requires-body-review'
    elif any(start <= int(v['entry'], 16) < stop for v in continuations): status = 'contains-SEH-parent-frame-continuation'
    else: status = 'unresolved-code-or-data-no-explicit-entry-proof'
    ledger.append({'start': row['start'], 'endInclusive': row['end_inclusive'],
                   'bytes': row['length'], 'sha256': row['sha256'],
                   'adjudication': status, 'newEntries': selected})

manifest = ROOT / 'tools/native/full_game/reviewed-entries/installed-kao.exe-math-seh.tsv'
with manifest.open('x') as stream:
    stream.write('# Original kao.exe SHA256 ' + digest(SRC) + '\n# Baseline attempt0002:3938 functions. Analyst labels are not original names.\n# Explicit SEH/code-pointer proofs only; math dispatch/switch targets excluded.\naddress\tname\tevidence\n')
    for _, item in sorted(entries.items()):
        stream.write('\t'.join(item[key] for key in ('address', 'name', 'evidence')) + '\n')
report = {'schema': 1, 'scope': 'Read-only assigned main math/SEH gap review; no project, original or port mutation.',
    'input': {'path': str(SRC), 'sha256': digest(SRC)}, 'baselineExport': str(EX),
    'summarySha256': digest(EX / 'summary.json'), 'helper': {'path': str(Path(__file__)), 'sha256': digest(__file__)},
    'triage': {'path': str(TRIAGE), 'sha256': digest(TRIAGE)},
    'manifest': {'path': str(manifest), 'sha256': digest(manifest), 'entries': len(entries)},
    'reviewedEntries': [v for _, v in sorted(entries.items())], 'SEHScopes': scopes,
    'SEHFiltersAlreadyAssignedToExistingBody': assigned_filters,
    'SEHParentFrameContinuationProposals': continuations,
    'parserSwitch': {'owner': '004bf232', 'boundInstruction': original_instruction(0x4bf28c),
        'dispatchInstruction': original_instruction(0x4bf295), 'table': switch,
        'missingCodeBlocks': [code(0x4bf3c7, 0x4bf427), code(0x4bf4d8, 0x4bf4f4), code(0x4bf508, 0x4bf50c)],
        'policy': 'All12 targets and fallthroughs use the existing EBP frame and return to004bf289/004bf5aa; expand existing body after review, never twelve case functions.'},
    'mathDispatch': {'singleArgDispatch': original_instruction(0x4b5c05),
        'twoArgDispatch': original_instruction(0x4b5c91), 'tableSetupFmod': original_instruction(0x4b314a),
        'descriptors': math, 'policy': 'Preserve shared tail/frame semantics; not seeded as ordinary functions.'},
    'undefinedRangeReview': {'rangeCount': len(ledger), 'byteCount': sum(r['bytes'] for r in ledger),
        'categoryCounts': dict(collections.Counter(r['adjudication'] for r in ledger)), 'ranges': ledger},
    'excludedOwnedElsewhere': ['0043b460/004b461e direct calls', '004c50b7 and later exception thunks', '004b1c80 embedded input metadata'],
    'notClaimed': ['All undefined bytes are code', 'All table targets are functions', 'Complete static/dynamic code coverage', 'Port parity']}
target = ROOT / 'evidence/native/main-math-seh-reviewed-entries-20261026.json'
with target.open('x') as stream:
    json.dump(report, stream, indent=2)
    stream.write('\n')
print(json.dumps({'manifest': str(manifest), 'manifestSha256': digest(manifest), 'entries': len(entries),
                  'evidence': str(target), 'evidenceSha256': digest(target),
                  'scopeRows': len(scopes), 'continuationProposals': len(continuations),
                  'undefinedRangesReviewed': len(ledger), 'categories': report['undefinedRangeReview']['categoryCounts']}))
