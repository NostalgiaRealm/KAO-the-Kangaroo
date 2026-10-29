#!/usr/bin/env python3
"""Read-only triage of audited Ghidra executable gaps; never invent functions."""
import argparse
import collections
import csv
import hashlib
import json
import math
from pathlib import Path


def rows(path):
    with path.open() as stream:
        return list(csv.DictReader(stream, delimiter='\t'))


def address(value):
    # Overlay/segmented addresses require an explicit separate mapping.
    if ':' in value:
        raise ValueError(f'Unsupported segmented address: {value}')
    return int(value, 16)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--export', type=Path, required=True)
    parser.add_argument('--input', type=Path, required=True)
    parser.add_argument('--format', choices=['pe', 'mapped'], required=True)
    parser.add_argument('--base', type=lambda s: int(s, 0))
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    if args.out.exists():
        raise SystemExit(f'Refusing to overwrite {args.out}')
    raw = args.input.read_bytes()
    if args.format == 'pe':
        import pefile
        pe = pefile.PE(data=raw)
        base = pe.OPTIONAL_HEADER.ImageBase
        read = lambda va, count: pe.get_data(va - base, count)
    else:
        if args.base is None:
            parser.error('--base is required for mapped input')
        base = args.base
        read = lambda va, count: raw[va - base:va - base + count]
    references = rows(args.export / 'references.tsv')
    direct_references = []
    for row in references:
        try:
            target = address(row['to'])
        except ValueError:
            continue
        direct_references.append((target, row))
    direct_references.sort(key=lambda item: item[0])
    from bisect import bisect_left, bisect_right
    targets = [item[0] for item in direct_references]
    gap_rows = []
    for source, kind in [('executable_undefined_ranges.tsv', 'undefined'),
                         ('instructions_outside_functions.tsv', 'decoded-outside-function')]:
        for row in rows(args.export / source):
            start, end = address(row['start']), address(row['end_inclusive'])
            data = read(start, end - start + 1)
            counts = collections.Counter(data)
            entropy = -sum((n / len(data)) * math.log2(n / len(data)) for n in counts.values()) if data else 0
            incoming = [entry for _, entry in direct_references[
                bisect_left(targets, start):bisect_right(targets, end)]]
            padding = bool(data) and len(data) == end - start + 1 and set(data) <= {0, 0x90, 0xcc}
            # These are prioritization signals, not a decoder or a classification
            # of whether bytes execute. Real routines need control-flow evidence.
            prologue = data.startswith((bytes.fromhex('558bec'), bytes.fromhex('8bff558bec'),
                                        bytes.fromhex('56578bf9'), bytes.fromhex('53568bf1')))
            gap_rows.append({
                'kind': kind, 'start': f'{start:08x}', 'end_inclusive': f'{end:08x}',
                'length': end - start + 1, 'bytes_available': len(data),
                'sha256': hashlib.sha256(data).hexdigest(), 'first_64_bytes': data[:64].hex(),
                'distinct_bytes': len(counts), 'entropy': round(entropy, 5),
                'only_zero_nop_int3': padding, 'common_x86_prologue_candidate': prologue,
                'incoming_reference_count': len(incoming), 'incoming_references': incoming,
                'priority': 'inspect-reference-or-prologue' if incoming or prologue else
                            'padding-candidate' if padding else 'unclassified',
                'adjudication': 'unreviewed',
            })
    summary = json.loads((args.export / 'summary.json').read_text())
    report = {
        'schema': 1, 'input': str(args.input), 'input_sha256': hashlib.sha256(raw).hexdigest(),
        'module_id': summary['module_id'], 'export': str(args.export),
        'scope': 'Read-only executable gap triage. Padding-like bytes and prologues are candidates, '
                 'not proof of reachability or exclusion. No bytes, analysis definitions or port code changed.',
        'summary': {kind: {'ranges': sum(r['kind'] == kind for r in gap_rows),
                           'bytes': sum(r['length'] for r in gap_rows if r['kind'] == kind)}
                    for kind in ['undefined', 'decoded-outside-function']},
        'priority_counts': dict(collections.Counter(r['priority'] for r in gap_rows)),
        'ranges': gap_rows,
    }
    if report['input_sha256'] != summary['input_sha256']:
        raise SystemExit('Input differs from audited export identity')
    args.out.parent.mkdir(parents=True, exist_ok=True)
    with args.out.open('x') as stream:
        json.dump(report, stream, indent=2)
        stream.write('\n')
    print(json.dumps({k: report[k] for k in ['module_id', 'summary', 'priority_counts']}))


if __name__ == '__main__':
    main()
