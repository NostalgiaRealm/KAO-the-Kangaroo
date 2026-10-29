#!/usr/bin/env python3
"""Independently check only the new supplement against original bytes and CFG."""
import csv
import hashlib
import json
from pathlib import Path

import capstone
import pefile

ROOT = Path(__file__).resolve().parents[3]
SUP = ROOT/'recovered-source/supplements/installed-kao-startup-exit-20261026'
BASE = ROOT/'recovered-source/modules/installed-kao.exe/attempt-0003/export'
ORIGINAL = ROOT/'recovered-source/inputs/installed-kao.exe/kao.exe'


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def rows(path):
    return list(csv.DictReader(path.open(), delimiter='\t'))


def main():
    out = SUP/'verification.json'
    if out.exists():
        raise FileExistsError(out)
    job = json.loads((SUP/'job.json').read_text())
    assert job['state'] == 'targeted_export_complete_pending_independent_verification'
    assert job['original_files_and_project_unchanged']
    for name, digest in job['baseline_files_before'].items():
        assert sha(ROOT/name) == digest
    project = ROOT/'recovered-source/projects/installed-kao.exe'
    assert {str(p.relative_to(project)):sha(p) for p in project.rglob('*') if p.is_file()} == job['baseline_project_before']
    for name, digest in job['tool_snapshots'].items():
        assert sha(SUP/'scripts'/name) == digest
    proof = json.loads((SUP/'scripts/main-startup-exit-gap-review-20261026.json').read_text())
    assert sha(ORIGINAL) == proof['source']['sha256']
    pe = pefile.PE(str(ORIGINAL))
    base = pe.OPTIONAL_HEADER.ImageBase
    assert base + pe.OPTIONAL_HEADER.AddressOfEntryPoint == 0x4b55a8
    read = lambda address, length: pe.get_data(address-base, length)
    expected = rows(SUP/'scripts/installed-kao.exe-startup-exit-instructions.tsv')
    actual = rows(SUP/'export/assembly.tsv')
    normalized = lambda r: (r['function'], r['address'], r['bytes'])
    assert sorted(map(normalized, expected)) == sorted(map(normalized, actual))
    cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    per_function = {}
    for row in actual:
        address = int(row['address'],16)
        data = bytes.fromhex(row['bytes'])
        assert read(address,len(data)) == data
        decoded = list(cs.disasm(data,address))
        assert len(decoded) == 1 and decoded[0].size == len(data)
        per_function.setdefault(row['function'],set()).update(range(address,address+len(data)))
    functions = rows(SUP/'export/functions.tsv')
    assert len(functions) == len(per_function) == 7
    assert {row['entry'] for row in proof['routines']} == set(per_function)
    for row in functions:
        body = set()
        for item in row['body_ranges'].split(';'):
            start,end = (int(x,16) for x in item.split('-'))
            body.update(range(start,end+1))
        assert body == per_function[row['address']]
        assert len(body) == int(row['body_bytes'])
        assert row['status'] == 'decompiled' and row['message'] == ''
        code = (SUP/'export'/row['c_file']).read_text()
        assert len(code.strip()) > 200 and '{' in code and '}' in code
        assert sha(ORIGINAL) in code
    complete, = rows(SUP/'export/COMPLETE.tsv')
    assert int(complete['prior_functions']) == 3987
    assert int(complete['targeted_functions']) == int(complete['decompiled']) == 7
    assert int(complete['expected_instructions']) == len(actual) == 111
    assert complete['existing_bodies_unchanged'] == complete['memory_unchanged'] == 'true'
    baseline_memory = {(r['start'],r['name']):r for r in rows(BASE/'memory.tsv')}
    memory = rows(SUP/'export/memory-unchanged.tsv')
    for row in memory:
        old = baseline_memory[(row['start'],row['name'])]
        assert row['sha256_before'] == row['sha256_after'] == old['sha256']
        assert row['length'] == old['length']
    assert len(memory) == len(baseline_memory) == 8
    origins = rows(SUP/'export/pcode_origins.tsv')
    tail_origins = []
    allowed = {'004a68e0':'0045c3c0','004b9d0d':'004bf1da'}
    baseline_assembly = {r['address']:r for r in rows(BASE/'assembly.tsv')}
    new_assembly = {r['address']:r for r in actual}
    for row in origins:
        assert row['inside_executable'] == 'true'
        if row['inside_function'] == 'false':
            assert allowed.get(row['function']) == row['recorded_owner']
            source = new_assembly.get(row['address']) or baseline_assembly.get(row['address'])
            assert source and source['function'] == row['recorded_owner']
            tail_origins.append(row)
    assert len(tail_origins) == 24
    # Retain exact startup/exit invocation and shim constructor instructions.
    control = []
    for row in baseline_assembly.values():
        address = int(row['address'],16)
        if (address == 0x4b563b or 0x4b425a <= address <= 0x4b4286 or
                0x4b4327 <= address <= 0x4b4347 or 0x4b4360 <= address <= 0x4b437b or
                0x45c3c0 <= address <= 0x45c3c6 or address == 0x4027a2):
            assert read(address,len(bytes.fromhex(row['bytes']))) == bytes.fromhex(row['bytes'])
            control.append(row)
    assert any(r['address']=='004b4371' and 'CALL EAX' in r['instruction'] for r in control)
    section = next(s for s in pe.sections if s.VirtualAddress <= 0x634d08-base < s.VirtualAddress+s.Misc_VirtualSize)
    zero_filled = 0x634d08-base-section.VirtualAddress >= section.SizeOfRawData
    assert zero_filled
    result = dict(
        schema=1, status='verified_targeted_supplement',
        scope='Seven explicit entries only; no whole-game re-export, heuristic code discovery or gameplay validation.',
        source_sha256=sha(ORIGINAL),
        counts=dict(prior_main_function_records=3987,supplemental_function_records=7,supplemental_c_files=7,new_instruction_records=111,new_instruction_bytes=sum(len(bytes.fromhex(r['bytes'])) for r in actual),checked_memory_blocks=8,pcode_origins=len(origins),explained_tail_expansion_origins=len(tail_origins)),
        unchanged=dict(original_executable=True,canonical_project=True,selected_frozen_export_and_latest_files=True,prior_function_bodies=True,all_initialized_program_memory=True),
        source_control_flow_instructions=control, explained_tail_expansion_origins=tail_origins,
        global_initializer_zero_filled_byte=dict(address='00634d08',section=section.Name.decode().rstrip('\x00'),section_rva=f'{section.VirtualAddress:08x}',raw_size=section.SizeOfRawData,virtual_size=section.Misc_VirtualSize,in_zero_filled_tail=zero_filled),
        limitations=proof['retained_limits'],
        product_changes=False,
    )
    bound = [p for p in (SUP/'export').rglob('*') if p.is_file()]
    bound += [SUP/'job.json',SUP/'README.md',ROOT/'tools/native/full_game/verify_main_startup_supplement.py']
    bound += list((SUP/'scripts').iterdir())
    result['files'] = {str(p.relative_to(ROOT)):sha(p) for p in sorted(bound)}
    out.write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps({'path':str(out.relative_to(ROOT)),'sha256':sha(out),'status':result['status'],**result['counts']}))


if __name__ == '__main__':
    main()
