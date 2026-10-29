#!/usr/bin/env python3
"""Read original launcher dispatch tables; emit evidence-bound entry proposals.

No original, port or Ghidra project mutations. Use only explicit native method
pointers and byte-confirmed direct CALL targets, never prologue scanning.
"""
import csv
import hashlib
import json
from pathlib import Path
import re
import struct

import capstone
import pefile

ROOT = Path(__file__).resolve().parents[3]
SHA = '63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba'
EXPORT = ROOT / 'recovered-source/modules/disc-autorun.exe/attempt-0001/export'
INPUT = ROOT / 'recovered-source/inputs/disc-autorun.exe/autorun.exe'
OUT = ROOT / 'evidence/native/full-game-disc-autorun-reviewed-tables.json'
TSV = ROOT / 'tools/native/full_game/reviewed-entries/disc-autorun.exe-tables.tsv'


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    if OUT.exists() or TSV.exists():
        raise SystemExit('Refusing to overwrite retained review evidence')
    raw = INPUT.read_bytes()
    if hashlib.sha256(raw).hexdigest() != SHA:
        raise SystemExit('Original launcher hash mismatch')
    pe = pefile.PE(data=raw)
    base = pe.OPTIONAL_HEADER.ImageBase
    mapped = pe.get_memory_mapped_image()
    executable = [(base + s.VirtualAddress, base + s.VirtualAddress + min(s.Misc_VirtualSize, s.SizeOfRawData))
                  for s in pe.sections if s.Characteristics & 0x20000000]
    backed = [(base + s.VirtualAddress, base + s.VirtualAddress + min(s.Misc_VirtualSize, s.SizeOfRawData))
              for s in pe.sections if s.SizeOfRawData]

    def available(address, size):
        return any(lo <= address and address + size <= hi for lo, hi in backed)

    def code(address):
        return any(lo <= address < hi for lo, hi in executable)

    def data(address, size):
        if not available(address, size):
            raise ValueError(f'Unbacked range {address:08x}+{size}')
        return mapped[address - base:address - base + size]

    def u32(address):
        return struct.unpack('<I', data(address, 4))[0]

    def u16(address):
        return struct.unpack('<H', data(address, 2))[0]

    functions = list(csv.DictReader((EXPORT / 'functions.tsv').open(), delimiter='\t'))
    entries = {int(f['address'], 16) for f in functions}
    ranges = []
    for f in functions:
        for body in f['body_ranges'].split(';'):
            lo, hi = body.split('-')
            ranges.append((int(lo, 16), int(hi, 16), f['address']))

    def owners(address):
        return [owner for lo, hi, owner in ranges if lo <= address <= hi]

    # These offsets are corroborated by the original readers and exact bytes
    # retained below. A self-pointer alone never admits a method entry.
    vmts = {}
    for lo, hi in backed:
        for header in range((lo + 3) & ~3, hi - 76, 4):
            vmt = header + 76
            if u32(header) != vmt:
                continue
            name_ptr = u32(vmt - 44)
            if not available(name_ptr, 1):
                continue
            size = data(name_ptr, 1)[0]
            if not 1 <= size <= 100 or not available(name_ptr + 1, size):
                continue
            name = data(name_ptr + 1, size).decode('ascii', errors='replace')
            if not re.fullmatch('[A-Za-z_][A-Za-z0-9_]*', name):
                continue
            size_instance, parent = u32(vmt - 40), u32(vmt - 36)
            if not 4 <= size_instance <= 65536:
                continue
            vmts[vmt] = {'vmt': f'{vmt:08x}', 'header': f'{header:08x}', 'name': name,
                         'classNameAddress': f'{name_ptr:08x}', 'instanceBytes': size_instance,
                         'parentHeader': f'{parent:08x}', 'headerHex': data(header, 76).hex(),
                         'tables': [], 'rejections': []}
    for vmt, record in list(vmts.items()):
        parent = int(record['parentHeader'], 16)
        if parent and (not available(parent, 4) or u32(parent) not in vmts):
            raise ValueError('Structured VMT has unresolved parent: ' + record['vmt'])

    candidates = {}

    def add(target, source):
        if not code(target):
            raise ValueError(f'Non-executable explicit method target {target:08x}')
        candidates.setdefault(target, []).append(source)

    for vmt, record in vmts.items():
        # Eight fixed negative method slots, followed by the contiguous positive
        # VMT pointer array. Stop before the first separately described metadata
        # table or non-code pointer; never walk arbitrary neighboring data.
        metadata = [u32(vmt + offset) for offset in (-72, -68, -64, -60, -56, -52, -48, -44)]
        boundary = min([p for p in metadata if p >= vmt] or [vmt])
        slots = []
        for slot in range(vmt - 32, vmt, 4):
            target = u32(slot)
            if not code(target):
                raise ValueError('Non-code fixed VMT slot')
            slots.append((slot, target))
        slot = vmt
        while slot + 4 <= boundary and code(u32(slot)):
            slots.append((slot, u32(slot)))
            slot += 4
        record['virtualSlotsBoundary'] = f'{boundary:08x}'
        record['virtualSlotsEndExclusive'] = f'{slot:08x}'
        for pointer, target in slots:
            source = {'kind': 'vmt-method-pointer', 'class': record['name'], 'vmt': record['vmt'],
                      'slot': f'{pointer:08x}', 'offset': pointer - vmt, 'target': f'{target:08x}'}
            record['tables'].append(source)
            add(target, source)
        dynamic = u32(vmt - 48)
        if dynamic:
            count = u16(dynamic)
            if not 0 < count < 1024 or not available(dynamic, 2 + count * 6):
                raise ValueError('Invalid bounded dynamic table')
            ids = [u16(dynamic + 2 + 2 * n) for n in range(count)]
            if len(ids) != len(set(ids)):
                raise ValueError('Duplicate dynamic method identifier')
            for n, ident in enumerate(ids):
                pointer = dynamic + 2 + 2 * count + n * 4
                target = u32(pointer)
                source = {'kind': 'dynamic-method-pointer', 'class': record['name'], 'vmt': record['vmt'],
                          'table': f'{dynamic:08x}', 'count': count, 'id': ident,
                          'slot': f'{pointer:08x}', 'target': f'{target:08x}', 'nativeReader': '00402ff0'}
                record['tables'].append(source)
                add(target, source)
        published = u32(vmt - 52)
        if published:
            count = u16(published)
            if not 0 < count < 1024:
                raise ValueError('Invalid published method count')
            pointer = published + 2
            for _ in range(count):
                length = u16(pointer)
                if length < 7 or not available(pointer, length):
                    raise ValueError('Invalid published method record')
                target, size = u32(pointer + 2), data(pointer + 6, 1)[0]
                if size + 7 > length:
                    raise ValueError('Published name overruns record')
                name = data(pointer + 7, size).decode('ascii', errors='strict')
                if not re.fullmatch('[A-Za-z_][A-Za-z0-9_]*', name):
                    raise ValueError('Invalid published method identifier')
                source = {'kind': 'published-method-pointer', 'class': record['name'], 'vmt': record['vmt'],
                          'table': f'{published:08x}', 'count': count, 'name': name,
                          'slot': f'{pointer + 2:08x}', 'target': f'{target:08x}', 'nativeReader': '004030a4'}
                record['tables'].append(source)
                add(target, source)
                pointer += length

    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    for ref in csv.DictReader((EXPORT / 'references.tsv').open(), delimiter='\t'):
        if ref['type'] != 'UNCONDITIONAL_CALL' or not ref['from_function']:
            continue
        origin, target = int(ref['from'], 16), int(ref['to'], 16)
        if not code(target) or target in entries or owners(target):
            continue
        instructions = list(decoder.disasm(data(origin, 5), origin, count=1))
        if len(instructions) != 1:
            continue
        inst = instructions[0]
        if inst.mnemonic != 'call' or len(inst.operands) != 1 or inst.operands[0].type != capstone.x86.X86_OP_IMM or inst.operands[0].imm != target:
            continue
        add(target, {'kind': 'byte-confirmed-direct-call', 'from': f'{origin:08x}', 'caller': ref['from_function'],
                     'target': f'{target:08x}', 'instructionHex': bytes(inst.bytes).hex()})

    admitted, existing, conflicts = [], [], []
    for address, sources in sorted(candidates.items()):
        row = {'address': f'{address:08x}', 'first16Bytes': data(address, min(16, next(hi - address for lo, hi in executable if lo <= address < hi))).hex(),
               'sources': sources, 'existingBodyOwners': owners(address)}
        if address in entries:
            existing.append(row)
        elif row['existingBodyOwners']:
            conflicts.append(row)
        else:
            admitted.append(row)

    readers = ['00402d90', '00402dcc', '00402e50', '00402ff0', '004030a4']
    proof = {'schema': 1, 'scope': __doc__, 'module': 'disc-autorun.exe', 'originalSha256': SHA,
             'input': str(INPUT), 'baselineExport': str(EXPORT), 'helperSha256': digest(Path(__file__)),
             'inputArtifacts': {str(p.relative_to(ROOT)): digest(p) for p in [EXPORT / 'functions.tsv', EXPORT / 'references.tsv']},
             'nativeLayoutReaderArtifacts': {str(p.relative_to(ROOT)): digest(p) for address in readers for p in [EXPORT / 'functions' / (address + '.c'), EXPORT / 'assembly' / (address + '.asm')]},
             'summary': {'vmtRecords': len(vmts), 'explicitTargetAddresses': len(candidates),
                         'alreadyExistingEntries': len(existing), 'newNonoverlappingEntries': len(admitted),
                         'existingBodyConflictsNotAdmitted': len(conflicts)},
             'layoutEvidence': ['00402d90 copies the length-prefixed class name from VMT-0x2c.',
                                '00402dcc and00402e50 follow VMT-0x24 through parent self pointer;00402e50 reads instance size VMT-0x28.',
                                '00402ff0 scans count word plus2-byte IDs at VMT-0x30; matching index selects following4-byte method pointer.',
                                '004030a4 resolves VMT-0x34 count/length/name records and returns exact record+2 method pointer.',
                                'Positive virtual slot scan stops at the first named metadata boundary or non-code pointer.'],
             'vmtRecords': list(vmts.values()), 'admittedEntries': admitted, 'existingEntries': existing, 'conflicts': conflicts,
             'limitations': ['Explicit pointer identity supports an entry proposal, not observed execution or semantic parity.',
                             'Existing body interior targets are retained as conflicts, never silently split.',
                             'RTTI property/interface/initialization tables and non-call code gaps remain separately reviewable.',
                             'No Ghidra definitions, binary bytes, port sources or original files modified.']}
    OUT.parent.mkdir(parents=True, exist_ok=True)
    TSV.parent.mkdir(parents=True, exist_ok=True)
    with OUT.open('x') as stream:
        json.dump(proof, stream, indent=2)
        stream.write('\n')
    with TSV.open('x') as stream:
        stream.write('# Original autorun.exe SHA256 ' + SHA + '\n')
        stream.write('# Explicit native dispatch-table/direct-call targets; no guessed prologues.\n')
        stream.write('address\tname\tevidence\n')
        for row in admitted:
            kinds = ','.join(sorted({s['kind'] for s in row['sources']}))
            slots = ','.join(s.get('slot', s.get('from')) for s in row['sources'][:8])
            stream.write(row['address'] + '\treviewed_launcher_' + row['address'] + '\tOriginal ' + kinds + ' at ' + slots + '; exact bytes and full sources retained in full-game-disc-autorun-reviewed-tables.json. No existing function body overlap.\n')
    print(json.dumps({'evidence': str(OUT), 'manifest': str(TSV), **proof['summary']}, indent=2))


if __name__ == '__main__':
    main()
