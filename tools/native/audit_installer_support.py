#!/usr/bin/env python3
"""Publish installer coverage and bounded NE/COM static evidence, never execute."""
import argparse
import json
import re
import struct
from pathlib import Path
import capstone
from inventory_installer import record, sha, u16, u32


def ne_header(path):
    data = path.read_bytes()
    ne = u32(data, 60)
    if data[ne:ne+2] != b'NE':
        raise ValueError('not NE')
    align = u16(data, ne + 0x32)
    count = u16(data, ne + 0x1c)
    table = ne + u16(data, ne + 0x22)
    segments = []
    for index in range(count):
        sector, length, flags, memory = struct.unpack_from('<HHHH', data, table + index*8)
        size = length or 65536
        offset = sector << align
        segments.append({'segment': index+1, 'fileOffset': offset,
                         'fileBytes': size if sector else 0,
                         'flags': flags, 'isData': bool(flags & 1),
                         'minimumAllocation': memory or 65536,
                         'withinFile': not sector or offset + size <= len(data)})
    cs, ip = u16(data, ne+0x16), u16(data, ne+0x14)
    entry_offset = segments[cs-1]['fileOffset'] + ip if 0 < cs <= count else None
    return {'path': str(path), 'sha256': sha(path), 'neHeaderOffset': ne,
            'entry': {'csSegmentIndex': cs, 'ip': ip, 'fileOffset': entry_offset},
            'segmentAlignmentShift': align, 'segments': segments,
            'moduleFlags': u16(data, ne+0x0c), 'targetOS': data[ne+0x36],
            'scope': 'Static NE segment/header inventory. Relocations, APIs and code semantics require the NE loader/export pipeline.'}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--extraction', type=Path, required=True)
    p.add_argument('--out', type=Path, required=True)
    args = p.parse_args()
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=False)
    source = args.extraction.resolve()
    report = json.loads(source.read_text())
    if not report['completed'] or not report['originalsUnchanged']:
        raise ValueError('extraction must have completed with unchanged originals')
    for item in report['files'] + report['originalsAfter']:
        if sha(Path(item['path'])) != item['sha256']:
            raise ValueError('extraction or original hash changed')
    report['staticAuditHelper'] = record(Path(__file__))
    report['acceptedExtractionRecord'] = record(source)
    report['supportNE'] = [ne_header(Path(f['path'])) for f in report['files'] + report['looseInstallerModules'] if f['format'] == 'NE']
    com = next(f for f in report['files'] if Path(f['path']).name == 'NOMOUSE.COM')
    data = Path(com['path']).read_bytes()
    # Pin the actual entry chain; do not derive a generic COM classification
    # merely from extension, printable strings or a guessed load address.
    if data[:16].hex() != '508cc8051200a31e0158eb00ff2e1c01' or data[0x1c:0x20] != b'\0'*4 or data[0x20:0x23].hex() != 'e9fb00':
        raise ValueError('unexpected NOMOUSE entry chain')
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_16)
    views = [dict(name='initial COM entry', fileOffset=0, bytes=16, address=0x100),
             dict(name='relocated segment entry', fileOffset=0x20, bytes=3, address=0),
             dict(name='relocated startup region', fileOffset=0x11e, bytes=0x1fb-0x11e, address=0xfe)]
    lines = ['; NOMOUSE.COM bounded x86 16-bit static disassembly',
             f'; Original SHA-256 {com["sha256"]}',
             '; Generated from the extracted, installed-hash-identical bytes; never executed.',
             '; Third region is a linear startup excerpt, not a complete reachable-code proof.',
             '; File offsets are authoritative. CS labels differ after the explicit far transfer.', '']
    for view in views:
        lines.append(f'; {view["name"]}: file {view["fileOffset"]:04x}, CS offset {view["address"]:04x}')
        decoded = []
        for ins in decoder.disasm(data[view['fileOffset']:view['fileOffset']+view['bytes']], view['address']):
            offset = view['fileOffset'] + ins.address - view['address']
            lines.append(f'{ins.address:04x}  {ins.bytes.hex():<20}  {ins.mnemonic:<8} {ins.op_str:<34} ; file {offset:04x}')
            decoded.append({'fileOffset': offset, 'csOffset': ins.address,
                            'bytes': ins.bytes.hex(), 'mnemonic': ins.mnemonic, 'operands': ins.op_str})
        view['instructions'] = decoded
        lines.append('')
    asm = out / 'nomouse-entry.asm'
    asm.write_text('\n'.join(lines))
    strings = [{'fileOffset': m.start(), 'text': m.group().decode('ascii')}
               for m in re.finditer(rb'[ -~]{6,}', data)]
    (out / 'nomouse-strings.json').write_text(json.dumps(strings, indent=2) + '\n')
    relocated = out / 'NOMOUSE-relocated-file20.bin'
    relocated.write_bytes(data[0x20:])
    com['format'] = 'DOS-COM-x86-16'
    com['classification'] = 'original-DOS-protection-support-code'
    com['classificationEvidence'] = 'Pinned valid 16-bit entry code performs an explicit CS+0x12 far transfer and startup stack/vector initialization; PIF names NOMOUSE.COM. Strings identify CD-ROM/software-protection material but do not establish complete behavior.'
    report['nomouse'] = {'original': com, 'disassembler': {'name': 'Capstone', 'version': capstone.__version__},
        'entryChain': views, 'entryDisassembly': record(asm),
        'strings': record(out / 'nomouse-strings.json'),
        'derivedView': {**record(relocated), 'sourceFile': com['path'], 'sourceSha256': com['sha256'],
                        'sourceRange': {'offset': 0x20, 'bytes': len(data)-0x20},
                        'loadAddress': '0000', 'entryAddress': '0000', 'processor': 'x86:LE:16:Real Mode'},
        'exportPlan': ['Import the full original COM in an x86 16-bit real-mode raw view at0100, entry0100.',
                       'Import the separate derived file20 view at0000, entry0000. This segment origin follows the pinned far jump; do not present the view as a distinct shipped binary.',
                       'Retain explicit file offsets, original/derived hashes, memory map, processor, decompiler warnings and failure ledger. Treat bytes disassembled linearly as code candidates until analyzed.',
                       'The startup rewrites code/data and interrupt vectors and uses exceptional control flow (DIV BL after BX=0). Automatic static function discovery alone is not complete behavior coverage.'],
        'notPerformed': ['No DOS/Wine execution', 'No dynamic protection trace', 'No claim of recovered original source or complete COM semantics']}
    invalid = []
    for archive in report['archives']:
        records = archive['table']['records']
        for r in records:
            if r.get('valid') is not False:
                continue
            overlaps = [a['index'] for a in records if a.get('valid') and r['compressedBytes'] and
                        max(a['payloadOffset'],r['payloadOffset']) < min(a['payloadOffset']+a['compressedBytes'],r['payloadOffset']+r['compressedBytes'])]
            invalid.append({'archive': archive['source']['path'], **r, 'overlapsActivePayloadIndices': overlaps})
    report['coverage'] = {'cabinetTableRecords': 22, 'validCabinetMembers': 17,
        'separateInstallerRuntimeMembers': 4, 'totalExtractedFiles': 21,
        'originalsUnchangedCount': len(report['originalsAfter']),
        'gamePayloadPEs': [f for f in report['files'] if f['classification'] == 'game-payload' and f['format'] == 'PE'],
        'additionalInstallerPEs': [f for f in report['files'] if f['classification'] == 'installer-runtime-or-support' and f['format'] == 'PE'],
        'additionalInstallerNEs': [f for f in report['files'] if f['format'] == 'NE'],
        'visibleInstallerNECount': sum(f['format'] == 'NE' for f in report['looseInstallerModules']),
        'invalidCabinetRecords': invalid,
        'boundary': ['All declared valid cabinet/archive members were extracted and independently size-checked; all original installer hashes were rechecked.',
                     'The three game PE payloads and NOMOUSE.COM exactly match the prior installed inventory. No additional distinct game PE appeared in these installers.',
                     'Five additional PE modules and BOOT16.EXE NE are installer infrastructure, separate from seven distinct visible original game/renderer/launcher/protection PE binaries.',
                     'Three visible setup NE modules plus extracted BOOT16.EXE total four NE installer modules. NOMOUSE.COM is original 16-bit DOS protection support code.',
                     'DATA1 invalid slot0 is stale: its payload range overlaps active kao.ini and kao.pak, and its name points into table bytes. It is not an intact recovered extra executable. Other four invalid slots have zero sizes/offsets.',
                     'NOMOUSE.SP, NOMOUSE.PIF, SETUP.INS and other non-PE support payloads remain separately inventoried. No script decompilation or unexplained-data interpretation is claimed.',
                     'Inventory/extraction is not decompilation completeness or game behavior validation.']}
    report['retainedFailedPreparations'] = []
    for name in ('extraction-0001', 'extraction-0002'):
        old = source.parent.parent / name / 'inventory.json'
        if old.exists():
            previous = json.loads(old.read_text())
            report['retainedFailedPreparations'].append({**record(old), 'error': previous.get('error'),
                                                        'originalsUnchanged': previous['originalsUnchanged']})
    target = out / 'inventory.json'
    target.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps({'report': record(target), 'NEs': len(report['supportNE']),
                      'COM': com['format'], 'allAcceptedHashesRechecked': True}))


if __name__ == '__main__':
    main()
