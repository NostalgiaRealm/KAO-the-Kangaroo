#!/usr/bin/env python3
"""Read-only comparison of decompiler instruction origins and function bodies."""
import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path

from verify_exports import table, body_ranges, within, address_value


def audit(directory):
    functions = {row['address']: row for row in table(directory / 'functions.tsv')}
    bodies = {address: body_ranges(row['body_ranges']) for address, row in functions.items()}
    instructions = {row['address']: row for row in table(directory / 'assembly.tsv')}
    outside = defaultdict(list)
    for row in table(directory / 'pcode_origins.tsv'):
        if within(address_value(row['instruction_origin']), bodies[row['function']]):
            continue
        instruction = instructions.get(row['instruction_origin'])
        outside[row['function']].append({'address': row['instruction_origin'],
                                        'recorded_owner': instruction.get('function') if instruction else None,
                                        'instruction': instruction.get('instruction') if instruction else None,
                                        'bytes': instruction.get('bytes') if instruction else None,
                                        'inside_executable': row['inside_executable'] == 'true'})
    return {'scope': 'Decompiler source instruction origins outside the corresponding database function body. These are not automatically new functions; switch/tail blocks and thunk/callee ownership require source-backed review.',
            'export': str(directory.resolve()),
            'inputs': {name: hashlib.sha256((directory / name).read_bytes()).hexdigest() for name in ['functions.tsv', 'assembly.tsv', 'pcode_origins.tsv', 'summary.json']},
            'functions_with_outside_origins': len(outside),
            'outside_origin_records': sum(map(len, outside.values())),
            'records': [{'function': address, 'name': functions[address]['name'], 'thunk': functions[address]['thunk'] == 'true',
                         'outside_origins': rows} for address, rows in outside.items()]}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--export', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    report = audit(args.export)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    with args.out.open('x') as stream: json.dump(report, stream, indent=2); stream.write('\n')
    print(json.dumps({key: report[key] for key in ['functions_with_outside_origins', 'outside_origin_records']}))


if __name__ == '__main__': main()
