#!/usr/bin/env python3
"""Extract the supplied InstallShield payload into a fresh evidence directory.

Never launches originals. The raw CAB table parser is deliberately limited to
the v0/v5 layout used by this disc, as documented by pinned Unshield sources.
Every table record, including invalid/deleted entries, remains in the report.
"""
import argparse
import hashlib
import json
import re
import struct
import subprocess
from datetime import datetime, timezone
from pathlib import Path


def sha(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def record(path):
    return {'path': str(path.resolve()), 'bytes': path.stat().st_size, 'sha256': sha(path)}


def u16(data, pos):
    return struct.unpack_from('<H', data, pos)[0]


def u32(data, pos):
    return struct.unpack_from('<I', data, pos)[0]


def cstring(data, pos):
    if not 0 <= pos < len(data):
        raise ValueError(f'string offset out of bounds: {pos}')
    end = data.find(b'\0', pos)
    if end < 0:
        raise ValueError('unterminated archive name')
    return data[pos:end].decode('cp1252')


def safe_name(name):
    # Extraction deliberately flattens CAB paths. Reject ambiguous names first.
    if not name or name in ('.', '..') or any(c in name for c in '/\\:\0'):
        raise ValueError(f'unsafe archive basename: {name!r}')
    return name


def cab_table(path):
    data = path.read_bytes()
    if data[:4] != b'ISc(':
        raise ValueError('not an InstallShield cabinet')
    version = u32(data, 4)
    major = (version >> 12) & 15 if version >> 24 == 1 else 5
    if major not in (0, 5):
        raise ValueError(f'unsupported raw table layout {version:08x}')
    desc = u32(data, 12)
    table = desc + u32(data, desc + 12)
    dirs, count = u32(data, desc + 28), u32(data, desc + 40)
    if dirs + count > 10000 or table + 4 * (dirs + count) > len(data):
        raise ValueError('unreasonable/out-of-bounds table')
    records = []
    for index in range(count):
        pos = table + u32(data, table + 4 * (dirs + index))
        name_offset = u32(data, pos)
        dir_index = u16(data, pos + 4)
        flags = u16(data, pos + 8)
        expanded, compressed = u32(data, pos + 10), u32(data, pos + 14)
        offset = u32(data, pos + 38)
        valid = not flags & 8 and bool(name_offset) and bool(offset)
        # Invalid/deleted slots can retain garbage name pointers. Unshield
        # rejects flag 8 before dereferencing these; preserve the raw pointer.
        name = cstring(data, table + name_offset) if name_offset and (
            valid or table + name_offset < len(data)) else None
        if valid:
            safe_name(name)
            if offset + compressed > len(data):
                raise ValueError('payload exceeds single-volume archive')
        records.append({'index': index, 'descriptorOffset': pos, 'name': name,
                        'rawNameOffset': name_offset,
                        'directoryIndex': dir_index, 'flags': flags,
                        'expandedBytes': expanded, 'compressedBytes': compressed,
                        'payloadOffset': offset, 'valid': valid,
                        'invalidReasons': (["flag8"] if flags & 8 else []) +
                        (["no-name"] if not name_offset else []) +
                        (["no-payload-offset"] if not offset else [])})
    names = [r['name'].casefold() for r in records if r['valid']]
    if len(names) != len(set(names)):
        raise ValueError('flattened member names collide')
    return {'versionWord': f'{version:08x}', 'layoutMajor': major,
            'directoryCount': dirs, 'tableRecordCount': count,
            'validRecordCount': len(names), 'records': records}


def instarch_table(path):
    data = path.read_bytes()
    if data[:6] != b'\x2a\xab\x79\xd8\x00\x01':
        raise ValueError('not the supported installer archive')
    count, pos, members = u16(data, 78), 82, []
    for index in range(count):
        start = pos
        offset, compressed, expanded = struct.unpack_from('<III', data, pos)
        pos += 20
        names = []
        for _ in range(2):
            size = u16(data, pos)
            pos += 2
            names.append(data[pos:pos+size].decode('cp1252'))
            pos += size
        safe_name(names[0])
        if offset + compressed > len(data):
            raise ValueError('installer archive payload out of bounds')
        members.append({'index': index, 'descriptorOffset': start, 'name': names[0],
                        'alternateName': names[1], 'expandedBytes': expanded,
                        'compressedBytes': compressed, 'payloadOffset': offset})
    return {'memberCount': count, 'records': members}


def run(args, logdir, label):
    p = subprocess.run([str(a) for a in args], text=True, capture_output=True)
    stdout, stderr = logdir / (label + '.stdout.txt'), logdir / (label + '.stderr.txt')
    stdout.write_text(p.stdout)
    stderr.write_text(p.stderr)
    return {'argv': [str(a) for a in args], 'exitCode': p.returncode,
            'stdout': record(stdout), 'stderr': record(stderr)}


def inspect_file(path, known):
    item = record(path)
    with path.open('rb') as f:
        head = f.read(4096)
    item['magicHex'] = head[:16].hex()
    item['fileDescription'] = subprocess.check_output(['file', '-b', str(path)], text=True).strip()
    fmt = 'data'
    if head[:2] == b'MZ':
        fmt = 'DOS-MZ'
        off = u32(head, 60) if len(head) >= 64 else 0
        with path.open('rb') as f:
            f.seek(off)
            signature = f.read(4)
        if signature == b'PE\0\0':
            fmt = 'PE'
        elif signature[:2] in (b'NE', b'LE', b'LX'):
            fmt = signature[:2].decode('ascii')
        item['newHeaderOffset'] = off
    elif path.suffix.lower() == '.com':
        fmt = 'DOS-COM-candidate'
    item['format'] = fmt
    item['executableCandidate'] = fmt != 'data' or path.suffix.lower() in ('.exe', '.dll', '.drv')
    item['knownMatches'] = [k for k in known if k.get('sha256') == item['sha256']]
    if fmt == 'PE':
        import pefile
        pe = pefile.PE(str(path))
        item['pe'] = {'machine': f'{pe.FILE_HEADER.Machine:04x}',
                      'imageBase': f'{pe.OPTIONAL_HEADER.ImageBase:08x}',
                      'entryPoint': f'{pe.OPTIONAL_HEADER.ImageBase + pe.OPTIONAL_HEADER.AddressOfEntryPoint:08x}',
                      'sizeOfImage': pe.OPTIONAL_HEADER.SizeOfImage,
                      'sections': [{'name': s.Name.rstrip(b'\0').decode('ascii', 'replace'),
                                    'rva': s.VirtualAddress, 'virtualBytes': s.Misc_VirtualSize,
                                    'rawBytes': s.SizeOfRawData,
                                    'execute': bool(s.Characteristics & 0x20000000)} for s in pe.sections],
                      'imports': [i.dll.decode('ascii', 'replace') for i in getattr(pe, 'DIRECTORY_ENTRY_IMPORT', [])],
                      'exports': [{'ordinal': s.ordinal, 'name': s.name.decode('ascii', 'replace') if s.name else None}
                                  for s in getattr(getattr(pe, 'DIRECTORY_ENTRY_EXPORT', None), 'symbols', [])]}
        pe.close()
    return item


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--installer', type=Path, required=True)
    p.add_argument('--out', type=Path, required=True, help='must not exist')
    p.add_argument('--inventory', type=Path, required=True)
    p.add_argument('--unshield', type=Path, required=True)
    p.add_argument('--deark', type=Path, required=True)
    p.add_argument('--unshield-source', type=Path, required=True)
    p.add_argument('--deark-source', type=Path, required=True)
    args = p.parse_args()
    src, out = args.installer.resolve(), args.out.resolve()
    if out == src or src in out.parents:
        raise ValueError('output must be separate from original installer')
    out.mkdir(parents=True, exist_ok=False)
    logs = out / 'logs'
    logs.mkdir()
    originals = sorted(f for f in src.iterdir() if f.is_file())
    before = [record(f) for f in originals]
    baseline = json.loads(args.inventory.read_text())
    known = [{k: m.get(k) for k in ('path', 'source', 'classification', 'sha256')}
             for m in baseline['modules']]
    result = {'schema': 1, 'createdUtc': datetime.now(timezone.utc).isoformat(),
              'scope': 'Static installer enumeration and extraction only; no original program executed or decompiled.',
              'baselineInventory': record(args.inventory), 'helper': record(Path(__file__)),
              'originalsBefore': before, 'tools': {}, 'archives': [], 'files': []}
    for name, binary, source in [('unshield', args.unshield, args.unshield_source),
                                  ('deark', args.deark, args.deark_source)]:
        result['tools'][name] = {'binary': record(binary), 'sourcePath': str(source.resolve()),
            'commit': subprocess.check_output(['git', '-C', str(source), 'rev-parse', 'HEAD'], text=True).strip(),
            'origin': subprocess.check_output(['git', '-C', str(source), 'remote', 'get-url', 'origin'], text=True).strip()}
    try:
        for name in ('DATA1.CAB', '_SYS1.CAB', '_USER1.CAB'):
            archive = src / name
            table = cab_table(archive)
            entry = {'source': record(archive), 'table': table, 'attempts': []}
            result['archives'].append(entry)
            entry['listing'] = run([args.unshield.resolve(), 'l', archive], logs, name + '-list')
            if entry['listing']['exitCode']:
                raise ValueError('cabinet listing failed')
            expected = {r['name']: r['expandedBytes'] for r in table['records'] if r['valid']}
            listing = Path(entry['listing']['stdout']['path']).read_text()
            listed = {}
            for match in re.finditer(r'^\s*(\d+)\s+(.+)$', listing, re.M):
                if match.group(2).endswith(' files') or match.group(2) == 'files':
                    continue
                parts = match.group(2).split('\\')
                for part in parts:
                    safe_name(part)
                if parts[-1] in listed:
                    raise ValueError('listing basename collision')
                listed[parts[-1]] = int(match.group(1))
            if listed != expected:
                raise ValueError(f'raw table and Unshield listing differ: {name}')
            for mode in ('default', 'old'):
                dest = out / name / mode
                dest.mkdir(parents=True)
                command = [args.unshield.resolve(), '-j', '-d', dest]
                if mode == 'old':
                    command.append('-O')
                attempt = run(command + ['x', archive], logs, name + '-extract-' + mode)
                attempt['outputDirectory'] = str(dest)
                entry['attempts'].append(attempt)
                # -j strips member directories but Unshield still retains its
                # file-group directory (e.g. KAO_group).
                actual_files = [f for f in dest.rglob('*') if f.is_file()]
                actual = {f.name: f.stat().st_size for f in actual_files}
                if len(actual) != len(actual_files) or any(f.is_symlink() for f in actual_files):
                    raise ValueError('duplicate or symlink extraction output')
                attempt['sizesMatchTable'] = actual == expected
                if attempt['exitCode'] == 0 and attempt['sizesMatchTable']:
                    entry['acceptedDirectory'] = str(dest)
                    break
            if 'acceptedDirectory' not in entry:
                raise ValueError('both extraction modes failed')
        archive = src / '_INST32I.EX_'
        table = instarch_table(archive)
        dest = out / '_INST32I.EX_'
        dest.mkdir()
        entry = {'source': record(archive), 'table': table}
        result['archives'].append(entry)
        entry['extraction'] = run([args.deark.resolve(), '-m', 'is_instarch', '-d', '-n', '-od', dest, archive], logs, 'inst32-extract')
        extracted = sorted(dest.iterdir())
        entry['sizesMatchTable'] = len(extracted) == table['memberCount'] and all(
            f.stat().st_size == m['expandedBytes'] for f, m in zip(extracted, table['records']))
        if entry['extraction']['exitCode'] or not entry['sizesMatchTable']:
            raise ValueError('installer runtime extraction failed')
        entry['acceptedDirectory'] = str(dest)
        for entry in result['archives']:
            for f in sorted(Path(entry['acceptedDirectory']).rglob('*')):
                if f.is_file():
                    item = inspect_file(f, known)
                    item['archive'] = entry['source']['path']
                    item['classification'] = 'game-payload' if Path(item['archive']).name == 'DATA1.CAB' else 'installer-runtime-or-support'
                    result['files'].append(item)
        result['looseInstallerModules'] = [inspect_file(f, known) for f in originals
                                           if f.suffix.lower() in ('.exe', '.dll', '.com')]
        result['completed'] = True
    except Exception as error:
        result['completed'] = False
        result['error'] = repr(error)
        raise
    finally:
        result['originalsAfter'] = [record(f) for f in originals]
        result['originalsUnchanged'] = before == result['originalsAfter']
        (out / 'inventory.json').write_text(json.dumps(result, indent=2) + '\n')
    if not result['originalsUnchanged']:
        raise ValueError('original file hashes changed')
    print(json.dumps({'report': str(out / 'inventory.json'), 'files': len(result['files']),
                      'executableCandidates': sum(f['executableCandidate'] for f in result['files']),
                      'originalsUnchanged': result['originalsUnchanged']}))


if __name__ == '__main__':
    main()
