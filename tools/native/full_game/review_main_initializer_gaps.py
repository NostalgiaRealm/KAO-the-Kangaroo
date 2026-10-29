#!/usr/bin/env python3
"""Bounded source proof for explicit CRT initializer/terminator table entries.

This reads the original PE and frozen attempt-0003 indices. It never edits a
binary/project, scans for prologues, or reruns the decompiler/whole-image audit.
"""
import csv
import hashlib
import json
from pathlib import Path
import struct

import capstone
import pefile

ROOT = Path(__file__).resolve().parents[3]
SOURCE = ROOT / 'recovered-source/inputs/installed-kao.exe/kao.exe'
EXPORT = ROOT / 'recovered-source/modules/installed-kao.exe/attempt-0003/export'
EXPECTED = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
OUT = ROOT / 'evidence/native/main-startup-exit-gap-review-20261026.json'
MANIFEST = ROOT / 'tools/native/full_game/reviewed-entries/installed-kao.exe-startup-exit.tsv'
INSTRUCTIONS = ROOT / 'tools/native/full_game/reviewed-entries/installed-kao.exe-startup-exit-instructions.tsv'


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    assert sha(SOURCE) == EXPECTED
    for path in [OUT, MANIFEST, INSTRUCTIONS]:
        if path.exists():
            raise FileExistsError(path)
    pe = pefile.PE(str(SOURCE))
    base = pe.OPTIONAL_HEADER.ImageBase
    read = lambda address, length: pe.get_data(address - base, length)
    bodies = list(csv.DictReader((EXPORT / 'function_bodies.tsv').open(), delimiter='\t'))
    body_ranges = [(int(r['start'], 16), int(r['end_inclusive'], 16), r['function']) for r in bodies]

    def owner(address):
        return next((f for start, end, f in body_ranges if start <= address <= end), None)

    # Tail/called helpers are deliberately admitted first, before their caller.
    seeds = [
        (0x4bf1da, 'reviewed_crt_close_all_streams', 'Tail JMP004b9d1b from table-selected004b9d0d; self-contained register save/restore and RET004bf231.'),
        (0x4b9070, 'reviewed_crt_flush_all_wrapper', 'Direct CALL004b9d0d from table-selected shutdown004b9d0d; calls existing004b9079(1).'),
        (0x4a68e0, 'reviewed_global_audio_shim_initializer', 'Initializer slot004cc104 ->004a68e0; startup004b425a -> iterator004b4360 CALL EAX004b4371; MOV ECX00634cf8 then JMP004027a2 ->0045c3c0.'),
        (0x4b9c68, 'reviewed_crt_stream_table_initializer', 'Initializer slot004cc410 ->004b9c68; startup004b425a passes[004cc30c,004cc620) to iterator004b4360.'),
        (0x4b9d0d, 'reviewed_crt_stream_table_terminator', 'Terminator slot004cc828 ->004b9d0d; exit004b42c7 passes[004cc724,004cc92c) to iterator004b4360.'),
        (0x4be1cb, 'reviewed_crt_install_exception_filter', 'Initializer slot004cc51c ->004be1cb; protected callsite004be1d0 resolves to SetUnhandledExceptionFilter; stores previous handler00647e04.'),
        (0x4be1dc, 'reviewed_crt_restore_exception_filter', 'Terminator slot004ccb34 ->004be1dc; protected callsite004be1e2 resolves to SetUnhandledExceptionFilter; restores handler00647e04.'),
    ]
    seed_addresses = {row[0] for row in seeds}
    assert len(seeds) == len(seed_addresses) == 7
    assert all(owner(a) is None for a in seed_addresses)
    tables = []
    for kind, start, end, dispatcher in [
        ('C++ initializer', 0x4cc000, 0x4cc208, 0x4b425a),
        ('C initializer', 0x4cc30c, 0x4cc620, 0x4b425a),
        ('pre-terminator', 0x4cc724, 0x4cc92c, 0x4b42c7),
        ('terminator', 0x4cca30, 0x4ccc38, 0x4b42c7),
    ]:
        nonzero = []
        for slot in range(start, end, 4):
            target, = struct.unpack('<I', read(slot, 4))
            if target:
                assert owner(target) is not None or target in seed_addresses
                nonzero.append(dict(slot=f'{slot:08x}', target=f'{target:08x}', bytes=read(slot, 4).hex(), previous_owner=owner(target)))
        tables.append(dict(kind=kind, start=f'{start:08x}', end_exclusive=f'{end:08x}', dispatcher=f'{dispatcher:08x}', iterator='004b4360', call_site='004b4371', slot_count=(end-start)//4, nonzero=nonzero, sha256=hashlib.sha256(read(start, end-start)).hexdigest()))
    cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    cs.detail = True
    routines = []
    for entry, name, proof in seeds:
        seen, pending, edges = {}, [entry], []
        while pending:
            at = pending.pop()
            if at in seen:
                continue
            if at != entry and (at in seed_addresses or owner(at)):
                edges.append(dict(kind='tail_target', target=f'{at:08x}', previous_owner=owner(at)))
                continue
            assert entry - 4096 <= at <= entry + 4096, (entry, at)
            instruction = next(cs.disasm(read(at, 15), at, count=1), None)
            assert instruction and instruction.size
            assert all(owner(at + offset) is None for offset in range(instruction.size))
            row = dict(address=f'{at:08x}', bytes=instruction.bytes.hex(), instruction=f'{instruction.mnemonic} {instruction.op_str}'.strip())
            seen[at] = row
            immediate = instruction.operands and instruction.operands[0].type == capstone.x86.X86_OP_IMM
            is_call, is_jump = instruction.group(capstone.CS_GRP_CALL), instruction.group(capstone.CS_GRP_JUMP)
            if is_call or is_jump:
                target = instruction.operands[0].imm & 0xffffffff if immediate else None
                edges.append(dict(source=f'{at:08x}', kind='call' if is_call else 'jump', target=f'{target:08x}' if target is not None else None, previous_owner=owner(target) if target is not None else None))
                if is_call and immediate:
                    assert owner(target) or target in seed_addresses, f'Unreviewed direct callee {target:08x}'
                if is_jump:
                    assert immediate, 'No guessed indirect jump closure'
                    pending.append(target)
            if instruction.group(capstone.CS_GRP_RET) or instruction.mnemonic == 'jmp':
                continue
            assert instruction.mnemonic not in ['int3', 'ud2', 'hlt']
            pending.append(at + instruction.size)
            assert len(seen) < 256
        instructions = [seen[at] for at in sorted(seen)]
        routines.append(dict(entry=f'{entry:08x}', name=name, evidence=proof, previous_owner=None, instructions=instructions, instruction_count=len(instructions), instruction_bytes=sum(len(bytes.fromhex(row['bytes'])) for row in instructions), flow_edges=edges))

    outside = list(csv.DictReader((EXPORT / 'instructions_outside_functions.tsv').open(), delimiter='\t'))
    classifications = []
    for row in outside:
        start = int(row['start'], 16)
        if start in [0x401000, 0x4b1c99]:
            kind = 'single INT3 padding byte'
        elif start == 0x47f850:
            kind = 'last byte of already exported instruction0047f84d, owner0047f7c0; function body byte-boundary short'
        elif start == 0x48d190:
            kind = 'interior byte of already exported instruction0048d18b, owner0048cde0; function body byte-boundary hole'
        else:
            assert start in [0x4b3154, 0x4b5ca4, 0x4b5cad, 0x4bc611, 0x4bc704, 0x4bc751]
            kind = 'known CRT fmod/exp table-dispatched shared frame/tail; retain original mathDispatch proof, do not invent ordinary function'
        classifications.append(dict(**row, classification=kind))
    assert sum(int(row['length']) for row in outside) == 305
    records = {
        'schema': 1,
        'scope': 'Bounded explicit initializer/terminator table and direct callee/tail closure only. No generic pointer scan or undefined-byte completeness claim.',
        'source': {'path': str(SOURCE.relative_to(ROOT)), 'sha256': EXPECTED},
        'frozen_export': str(EXPORT.relative_to(ROOT)),
        'inputs': {str(p.relative_to(ROOT)): sha(p) for p in [EXPORT/'function_bodies.tsv', EXPORT/'assembly.tsv', EXPORT/'summary.json', EXPORT/'instructions_outside_functions.tsv', EXPORT/'executable_undefined_ranges.tsv', ROOT/'evidence/native/main-math-seh-reviewed-entries-20261026.json', ROOT/'evidence/native/full-game-kaodll-protected-import-bindings.tsv']},
        'startup_path': ['PE entry004b55a8', 'CALL004b563b ->004b425a', 'iterator004b4360', 'nonzero indirect CALL004b4371'],
        'tables': tables,
        'routines': routines,
        'counts': {'table_nonzero_slots': sum(len(t['nonzero']) for t in tables), 'previously_owned_table_targets': 1, 'missing_table_targets': 5, 'new_direct_callee': 1, 'new_self_contained_tail_target': 1, 'targeted_entries': 7, 'targeted_instructions': sum(r['instruction_count'] for r in routines), 'targeted_instruction_bytes': sum(r['instruction_bytes'] for r in routines)},
        'existing_unowned_instruction_ranges': classifications,
        'retained_limits': [
            '305 decoded unowned bytes classify as 2 INT3 bytes, 2 bytes from already exported instructions, and 301 bytes of known CRT shared tails; none establishes a missing game routine.',
            '202854 undefined executable bytes are a database inventory, not an uncovered-code total. Most prior triage ranges are padding/data candidates; the proven startup wrapper supersedes the old unresolved label for004a68e0..004a68e9.',
            'Protected CallDLL/overlapping resolver paths, CRT shared-frame/SEH boundaries and other unresolved code-or-data ranges retain their existing explicit limits. This bounded pass does not close all indirect callbacks or runtime-managed onexit targets.',
        ],
        'port_comparison': {
            'game_wrapper': '004a68e0 selects00634cf8, then004027a2->0045c3c0 writes zero to object+0x10. Existing object methods are a Windows audio shim; this byte starts in zero-initialized .data tail. No concrete missing port state or gameplay behavior established.',
            'crt': 'Stream tables/flush/close and Windows exception-filter install/restore are platform runtime infrastructure. Their missing C export does not imply a missing browser gameplay feature.',
            'product_changes': False,
        },
    }
    MANIFEST.parent.mkdir(parents=True, exist_ok=True)
    with MANIFEST.open('x') as f:
        f.write('address\tname\tevidence\n')
        for entry, name, proof in seeds:
            f.write(f'{entry:08x}\t{name}\t{proof}\n')
    with INSTRUCTIONS.open('x') as f:
        f.write('function\taddress\tbytes\tinstruction\n')
        for routine in routines:
            for row in routine['instructions']:
                f.write(f"{routine['entry']}\t{row['address']}\t{row['bytes']}\t{row['instruction']}\n")
    records['prepared_manifests'] = {str(p.relative_to(ROOT)): sha(p) for p in [MANIFEST, INSTRUCTIONS]}
    with OUT.open('x') as f:
        json.dump(records, f, indent=2)
        f.write('\n')
    print(json.dumps({'evidence': str(OUT.relative_to(ROOT)), 'sha256': sha(OUT), **records['counts']}))


if __name__ == '__main__':
    main()
