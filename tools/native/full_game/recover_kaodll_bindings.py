#!/usr/bin/env python3
"""Recover all protected main-game import bindings from retained live data.

Static arithmetic only. No process execution, original-byte patch, decryption
guess, or changes to the original executable or captured DLL are performed.
"""
import csv
import hashlib
import json
from pathlib import Path
import struct

import capstone
import pefile

ROOT = Path(__file__).resolve().parents[3]
INPUT = ROOT / 'recovered-source/inputs/derived-kaodll32-live/Kaodll32-live-reconstructed.dll'
MAIN = ROOT / 'recovered-source/inputs/installed-kao.exe/kao.exe'
CAPTURE = ROOT / 'evidence/reference/Kaodll32-live.bin'
OUT = ROOT / 'evidence/native/full-game-kaodll-protected-import-bindings.json'
TSV = OUT.with_suffix('.tsv')
ASM = ROOT / 'evidence/native/full-game-kaodll-live-resolver-cfg.asm'
LIVE_SHA = '92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece'
MAIN_SHA = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
CAPTURE_SHA = '0b479b6f2e4cd218c2882808a1c8063535c4378eac027e0fcce563f4a0adbd6a'


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    if any(p.exists() for p in [OUT, TSV, ASM]):
        raise SystemExit('Refusing to overwrite retained evidence')
    for path, expected in [(INPUT, LIVE_SHA), (MAIN, MAIN_SHA), (CAPTURE, CAPTURE_SHA)]:
        if sha(path) != expected:
            raise SystemExit('Input identity mismatch: ' + str(path))
    dll, exe = pefile.PE(str(INPUT)), pefile.PE(str(MAIN))
    base = dll.OPTIONAL_HEADER.ImageBase

    def read(address, count):
        value = dll.get_data(address - base, count)
        if len(value) != count:
            raise ValueError('Truncated mapped input')
        return value

    def u32(address):
        return struct.unpack('<I', read(address, 4))[0]

    def u16(address):
        return struct.unpack('<H', read(address, 2))[0]

    # Source1000a16f builds and1000a078 sorts offsets to4-byte relocated
    # fields. Source1000a2ab sums only other bytes, modulo2^16.
    groups = []
    for group in range(1, 20):
        descriptor = 0x10016585 + group * 36
        start, end = u32(descriptor), u32(descriptor + 4)
        if start + end == 0:
            continue
        if u16(descriptor + 8) != 0:
            raise ValueError('Capture group is encrypted; no speculative decode allowed')
        start_rva, end_rva = u32(0x10016569) + start, u32(0x10016569) + end
        offsets, block_offset = [], 0
        while block_offset < u32(0x10016575):
            block = u32(0x1001657d) + block_offset
            page, size = u32(block), u32(block + 4)
            if size < 8 or block_offset + size > u32(0x10016575):
                raise ValueError('Invalid original relocation block')
            for n in range((size - 8) // 2):
                location = page + (u16(block + 8 + 2 * n) & 0xfff)
                if location > end_rva:
                    break
                if start_rva - 3 <= location:
                    offsets.append(max(0, location - start_rva))
            block_offset += size
        offsets.sort()
        skips = offsets + [65535]
        index, position, checksum = 0, 0, 0
        if skips[0] == 0:
            index, position = 1, 4
        group_bytes = read(u32(0x10016579) + start, end - start + 1)
        while position < len(group_bytes):
            if position < skips[index]:
                checksum = (checksum + group_bytes[position]) & 65535
                position += 1
            else:
                position = skips[index] + 4
                index += 1
        groups.append({'index': group, 'descriptor': f'{descriptor:08x}', 'start': f'{u32(0x10016579) + start:08x}',
                       'endInclusive': f'{u32(0x10016579) + end:08x}', 'captureEncryptionFlag': 0,
                       'bytesSha256': hashlib.sha256(group_bytes).hexdigest(), 'relocationOffsetsSkipped': offsets,
                       'checksum16': checksum})
    phase = u32(0x100155f0) + u32(0x100155ec)
    if phase < 50:
        raise ValueError('Capture is before retained stable-key phase; not supported')
    state = {f'{a:08x}': u32(a) for a in [0x10017b70, 0x100155f4, 0x10017a58, 0x100155f0, 0x100155ec]}
    fixed_key = u32(0x10017b70) ^ u32(0x100155f4)
    for address in [0x10017a40, 0x10017b80, 0x10017a5c, 0x10017a44, 0x10017b7c]:
        state[f'{address:08x}'] = u16(address)
        fixed_key ^= u16(address)
    iat = {symbol.address: {'dll': item.dll.decode(), 'name': symbol.name.decode() if symbol.name else None,
                            'ordinal': symbol.ordinal, 'iat': f'{symbol.address:08x}'}
           for item in exe.DIRECTORY_ENTRY_IMPORT for symbol in item.imports}
    imports, count = [], u32(0x10012114)
    if count != 331 or u32(0x10017a58) != exe.OPTIONAL_HEADER.ImageBase:
        raise ValueError('Capture count or executable base differs from reviewed data')
    for n in range(count):
        record = 0x10012118 + n * 9
        return_rva, encoded, flag = struct.unpack('<IIB', read(record, 9))
        group = groups[n % len(groups)]
        resolved = (u32(0x10017a58) + (encoded ^ fixed_key ^ group['checksum16'])) & 0xffffffff
        callsite = exe.OPTIONAL_HEADER.ImageBase + return_rva - 6
        original = exe.get_data(return_rva - 6, 6)
        if original != bytes.fromhex('ff1588b06400') or resolved not in iat or flag not in (0, 1):
            raise ValueError('Binding does not match original protected call/IAT: ' + str(n))
        imports.append({'index': n, 'record': f'{record:08x}', 'recordBytes': read(record, 9).hex(),
                        'callerReturnRva': f'{return_rva:08x}', 'callsite': f'{callsite:08x}',
                        'originalInstructionBytes': original.hex(), 'encodedIatValue': f'{encoded:08x}',
                        'checksumGroup': group['index'], 'resolvedImport': iat[resolved],
                        'substitutionFlag': flag, 'nativeFinalInstructionKind': 'jmp-indirect' if flag else 'call-indirect',
                        'evidenceStatus': 'exact-static-recovery-from-captured-state-and-original-import-table'})
    if len({i['callsite'] for i in imports}) != len(imports):
        raise ValueError('Duplicate caller binding')

    # Follow only actual relative branch edges plus call fallthrough in the
    # existing resolver. Overlapping obfuscation instructions are retained.
    # RET-mediated imported calls stop; their continuations remain explicit gaps.
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    pending, instructions, outside = [0x10001dad], {}, []
    while pending:
        address = pending.pop()
        if address in instructions:
            continue
        if not 0x10001dad <= address <= 0x1000253b:
            outside.append(f'{address:08x}')
            continue
        decoded = list(decoder.disasm(read(address, 15), address, count=1))
        if not decoded:
            raise ValueError('Invalid reachable instruction in retained resolver')
        ins = decoded[0]
        instructions[address] = ins
        if ins.group(capstone.CS_GRP_RET):
            continue
        if ins.group(capstone.CS_GRP_JUMP):
            if ins.operands[0].type == capstone.x86.X86_OP_IMM:
                pending.append(ins.operands[0].imm)
            if ins.mnemonic != 'jmp':
                pending.append(address + ins.size)
        else:
            pending.append(address + ins.size)
    with ASM.open('x') as stream:
        stream.write('; Read-only source CFG listing from retained live resolver. Overlapping obfuscation instructions retained; no emulation.\n')
        stream.write('; Input SHA256 ' + LIVE_SHA + '\n')
        for address, ins in sorted(instructions.items()):
            stream.write(f'{address:08x}\t{ins.bytes.hex()}\t{ins.mnemonic} {ins.op_str}\n')
    with TSV.open('x') as stream:
        writer = csv.writer(stream, delimiter='\t', lineterminator='\n')
        writer.writerow(['index', 'callsite', 'return_rva', 'iat', 'dll', 'name', 'ordinal', 'flag', 'instruction'])
        for row in imports:
            target = row['resolvedImport']
            writer.writerow([row['index'], row['callsite'], row['callerReturnRva'], target['iat'], target['dll'], target['name'], target['ordinal'], row['substitutionFlag'], row['nativeFinalInstructionKind']])
    helpers = ['1000a16f', '1000a078', '1000a2ab', '1000a37a', '1000a4b6']
    source = ROOT / 'recovered-source/modules/derived-kaodll32-live/attempt-0002/export'
    report = {'schema': 1, 'scope': __doc__, 'inputHashes': {str(p.relative_to(ROOT)): sha(p) for p in [INPUT, MAIN, CAPTURE, Path(__file__)]},
              'nativeHelperArtifacts': {str(p.relative_to(ROOT)): sha(p) for address in helpers for p in [source / 'functions' / (address + '.c'), source / 'assembly' / (address + '.asm')]},
              'summary': {'rows': count, 'exactOriginalProtectedCallsites': len(imports), 'exactOriginalIatMatches': len(imports),
                          'callBindings': sum(r['substitutionFlag'] == 0 for r in imports), 'jumpBindings': sum(r['substitutionFlag'] == 1 for r in imports),
                          'uniqueIatSlots': len({r['resolvedImport']['iat'] for r in imports}), 'resolverCfgInstructions': len(instructions)},
              'nativeResolverLocations': {'rowComparison': '10002168-10002198', 'rowFlag': '10002214-10002223',
                                          'encodedIatLoad': '10002228-10002237', 'cyclicNonemptyGroupSelection': '10002246-100023e7',
                                          'capturedKeysAndBase': '100023fa-1000247c', 'lateCallsiteRewrite': '10002493-100024d5'},
              'formula': 'resolvedIat = capturedExeBase + (row.encodedValue XOR state[17b70] XOR state[155f4] XOR groupChecksum16 XOR fiveCapturedKeyWords), modulo2^32; group cycles through nonempty descriptors1..19. Stable phase>=50 is required.',
              'state': state, 'stablePhase': phase, 'combinedFixedXorKey': f'{fixed_key:08x}', 'checksumGroups': groups, 'bindings': imports,
              'artifacts': {str(p.relative_to(ROOT)): sha(p) for p in [TSV, ASM]},
              'independentRetainedCheck': {'callsite': '00499190', 'resolved': '0064a808 WINMM.dll!timeGetTime',
                                          'path': 'evidence/reference/rng-live-callsite.json', 'sha256': sha(ROOT / 'evidence/reference/rng-live-callsite.json')},
              'limitations': ['These are static recovered bindings from one retained capture, not331 observed runtime calls.',
                             'Unobserved protection phases and encrypted disk-only paths remain separate boundaries.',
                             'The CFG listing retains reachable overlapping obfuscation and stops at RET-based indirect calls; it is not complete original-source recovery.',
                             'No original code bytes are rewritten. Consumers may use bindings for readable comments or analysis-only call-reference overlays.']}
    with OUT.open('x') as stream:
        json.dump(report, stream, indent=2)
        stream.write('\n')
    print(json.dumps({'report': str(OUT), 'sha256': sha(OUT), **report['summary']}, indent=2))


if __name__ == '__main__':
    main()
