#!/usr/bin/env python3
"""Independently reconcile module exports with immutable PE bytes and indexes."""
from __future__ import annotations
import csv
from bisect import bisect_left
import hashlib
import json
from pathlib import Path

import pefile

REQUIRED = ['STARTED.json', 'summary.json', 'functions.tsv', 'function_bodies.tsv',
            'assembly.tsv', 'calls.tsv', 'references.tsv', 'symbols.tsv', 'imports.tsv',
            'exports.tsv', 'strings.tsv', 'defined_data.tsv', 'memory.tsv', 'bookmarks.tsv',
            'executable_instruction_ranges.tsv', 'executable_defined_data_ranges.tsv',
            'executable_undefined_ranges.tsv', 'instructions_outside_functions.tsv',
            'unresolved_control_flow.tsv', 'pcode_origins.tsv', 'decompile_attempts.jsonl',
            'failures.tsv', 'full_decompilation.c']


def table(path):
    with path.open() as stream:
        return list(csv.DictReader(stream, delimiter='\t'))


def reviewed_table(path):
    with path.open() as stream:
        return list(csv.DictReader((line for line in stream if line.strip() and not line.startswith('#')), delimiter='\t'))


def verify_requested_edits(job, item):
    """Ghidra can exit zero after a post-script exception: require full audits."""
    errors = []
    attempt = Path(job['attempt_path'])
    console = attempt / 'console.log'
    if console.exists() and 'ERROR REPORT SCRIPT ERROR' in console.read_text(errors='replace'):
        errors.append({'ghidra_reported_script_error': True})
    for key, audit_name in [('reviewed_entries', 'reviewed-recovery.tsv'), ('reviewed_data', 'reviewed-data-audit.tsv'),
                            ('reviewed_boundaries', 'reviewed-boundaries-audit.tsv'), ('reviewed_switches', 'reviewed-switches-audit.tsv'),
                            ('reviewed_continuations', 'reviewed-continuations-audit.tsv')]:
        if key not in job: continue
        request = job[key]
        manifest = Path(request['snapshot'])
        audit_path = attempt / audit_name
        if not manifest.is_file() or digest(manifest) != request['sha256'] or not audit_path.is_file():
            errors.append({'missing_or_changed_reviewed_manifest_or_audit': key}); continue
        expected = reviewed_table(manifest)
        observed = table(audit_path)
        address_keys = ['owner', 'previous', 'continuation', 'required_target'] if key == 'reviewed_continuations' else ['owner', 'branch', 'target'] if key == 'reviewed_switches' else ['entry' if key == 'reviewed_boundaries' else 'address']
        row_key = lambda row: '/'.join(row[column].lower() for column in address_keys)
        expected_addresses = {row_key(row) for row in expected}
        observed_addresses = {row_key(row) for row in observed}
        if expected_addresses != observed_addresses or len(expected) != len(observed) or len(observed_addresses) != len(observed):
            errors.append({'incomplete_reviewed_audit': key, 'expected_count': len(expected), 'observed_count': len(observed),
                           'missing': sorted(expected_addresses - observed_addresses), 'unexpected': sorted(observed_addresses - expected_addresses)})
        allowed = {'reviewed_entries': {'created', 'existing'}, 'reviewed_data': {'defined_dword_array'},
                   'reviewed_boundaries': {'repaired'}, 'reviewed_switches': {'included'}, 'reviewed_continuations': {'continued'}}[key]
        for row in observed:
            if row['status'] not in allowed or row['input_sha256'] != item['input_sha256'] or row['manifest_sha256'] != request['sha256']:
                errors.append({'reviewed_audit_status_or_identity': row})
        if key in {'reviewed_entries', 'reviewed_boundaries'} and (attempt / 'export/functions.tsv').exists():
            exported = {row['address'].lower() for row in table(attempt / 'export/functions.tsv')}
            if not expected_addresses <= exported:
                errors.append({'reviewed_entries_not_exported': sorted(expected_addresses - exported)})
        if key == 'reviewed_data' and (attempt / 'export/defined_data.tsv').exists():
            defined = ranges(table(attempt / 'export/defined_data.tsv'))
            for row in expected:
                start = address_value(row['address']); wanted = [(start, start + int(row['length']))]
                if subtract(wanted, defined): errors.append({'reviewed_data_not_defined': row['address']})
        if key in {'reviewed_switches', 'reviewed_continuations'} and (attempt / 'export/functions.tsv').exists():
            bodies = {row['address'].lower(): body_ranges(row['body_ranges']) for row in table(attempt / 'export/functions.tsv')}
            for row in expected:
                if not within(address_value(row['required_target' if key == 'reviewed_continuations' else 'target']), bodies.get(row['owner'].lower(), [])):
                    errors.append({'reviewed_switch_target_outside_owner': row_key(row)})
    return errors


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def address_value(value):
    """Ghidra DOS segmented addresses use paragraph segment plus offset."""
    if ':' in value:
        segment, offset = value.split(':', 1)
        return int(segment, 16) * 16 + int(offset, 16)
    return int(value, 16)


def ranges(rows):
    result = []
    for row in rows:
        start, stop = address_value(row['start']), address_value(row['end_inclusive']) + 1
        if stop <= start or stop - start != int(row['length']):
            raise ValueError('Invalid declared range: ' + repr(row))
        result.append((start, stop))
    return result


def merge(intervals):
    result = []
    for start, stop in sorted(intervals):
        if stop <= start:
            raise ValueError('Empty or reversed interval')
        if result and start <= result[-1][1]:
            result[-1] = (result[-1][0], max(result[-1][1], stop))
        else:
            result.append((start, stop))
    return result


def intersect(left, right):
    a, b = merge(left), merge(right)
    result = []
    i = j = 0
    while i < len(a) and j < len(b):
        start, stop = max(a[i][0], b[j][0]), min(a[i][1], b[j][1])
        if start < stop:
            result.append((start, stop))
        if a[i][1] <= b[j][1]: i += 1
        else: j += 1
    return result


def subtract(left, right):
    result = []
    right = merge(right)
    first = 0
    for start, stop in merge(left):
        cursor = start
        while first < len(right) and right[first][1] <= cursor:
            first += 1
        for begin, end in right[first:]:
            if end <= cursor: continue
            if begin >= stop: break
            if begin > cursor: result.append((cursor, min(begin, stop)))
            cursor = max(cursor, end)
            if cursor >= stop: break
        if cursor < stop: result.append((cursor, stop))
    return result


def size(intervals):
    return sum(stop - start for start, stop in merge(intervals))


def within(address, intervals):
    return any(start <= address < stop for start, stop in intervals)


def body_ranges(value):
    return [(address_value(a), address_value(b) + 1) for part in value.split(';') if part
            for a, b in [part.split('-', 1)]]


def safe_file(root, relative):
    path = (root / relative).resolve()
    if root.resolve() not in path.parents:
        raise ValueError('Export index path escapes export directory')
    return path


def verify_module(item, directory):
    errors = []
    report = {'module_id': item['id'], 'export_path': str(directory), 'errors': errors}
    for name in REQUIRED:
        if not (directory / name).is_file():
            errors.append({'missing_file': name})
    if errors:
        return report
    try:
        summary = json.loads((directory / 'summary.json').read_text())
        report['summary'] = summary
        if summary.get('input_sha256') != item['input_sha256'] or summary.get('module_id') != item['id'] or not summary.get('export_complete'):
            errors.append({'summary_identity_or_completion': False})
        binary = Path(item['input_path'])
        if digest(binary) != item['input_sha256']:
            errors.append({'input_changed': str(binary)})
        raw_input = binary.read_bytes()
        pe = None if item.get('input_format') == 'raw' else pefile.PE(data=raw_input, fast_load=True)
        base = pe.OPTIONAL_HEADER.ImageBase if pe else int(item['load_base'])
        if pe and address_value(summary['image_base']) != base:
            errors.append({'image_base_mismatch': True})
        if not pe and summary['language'] != item['language']:
            errors.append({'raw_processor_language_mismatch': True})
        mapped_segments = []
        if pe:
            mapped_segments.append((base, raw_input[:pe.OPTIONAL_HEADER.SizeOfHeaders]))
            for section in pe.sections:
                length = max(section.SizeOfRawData, section.Misc_VirtualSize)
                contents = raw_input[section.PointerToRawData:section.PointerToRawData + section.SizeOfRawData]
                mapped_segments.append((base + section.VirtualAddress, contents + bytes(length - len(contents))))
        else:
            mapped_segments.append((base, raw_input))

        def input_bytes(at, length):
            for start, content in mapped_segments:
                if start <= at and at + length <= start + len(content):
                    return content[at - start:at - start + length]
            return None

        instruction_rows = table(directory / 'assembly.tsv')
        instructions = {}
        byte_mismatches = []
        instruction_ranges = []
        for row in instruction_rows:
            address = address_value(row['address'])
            raw = bytes.fromhex(row['bytes'])
            if address in instructions or not raw:
                errors.append({'duplicate_or_empty_instruction': row['address']})
            instructions[address] = row
            instruction_ranges.append((address, address + len(raw)))
            actual = input_bytes(address, len(raw))
            if raw != actual:
                byte_mismatches.append(row['address'])
        if byte_mismatches:
            errors.append({'instruction_byte_mismatches': byte_mismatches})
        if len(instruction_rows) != summary['instructions']:
            errors.append({'instruction_count': len(instruction_rows)})
        instruction_addresses = sorted(instructions)
        report['instruction_bytes_compared'] = sum(len(bytes.fromhex(r['bytes'])) for r in instruction_rows)

        memory = table(directory / 'memory.tsv')
        executable = ranges([row for row in memory if row['execute'] == 'true' and row['initialized'] == 'true'])
        executable = merge(executable)
        pe_executable_raw = merge([(base + section.VirtualAddress, base + section.VirtualAddress + section.SizeOfRawData)
                                   for section in pe.sections if section.Characteristics & 0x20000000 and section.SizeOfRawData]) if pe else [(base, base + len(raw_input))]
        report['pe_executable_mapping'] = {'expected_file_backed_ranges': pe_executable_raw,
                                          'ghidra_initialized_executable_ranges': executable,
                                          'matches': executable == pe_executable_raw,
                                          'scope': 'Independent PE executable section raw extents or declared raw-view extent; file padding remains included.'}
        if executable != pe_executable_raw:
            errors.append({'executable_mapping_differs_from_pe': report['pe_executable_mapping']})
        memory_audit = []
        for block in memory:
            if block['initialized'] != 'true': continue
            at, length = address_value(block['start']), int(block['length'])
            expected_bytes = input_bytes(at, length)
            expected_hash = hashlib.sha256(expected_bytes).hexdigest() if expected_bytes is not None else None
            memory_audit.append({'name': block['name'], 'start': block['start'], 'bytes': length,
                                 'recorded_sha256': block.get('sha256'), 'expected_sha256': expected_hash,
                                 'classification': 'input bytes or PE zero-fill' if expected_bytes is not None else 'loader-created memory outside source image; no original-byte claim'})
            if expected_hash is not None and block.get('sha256') and block['sha256'] != expected_hash:
                errors.append({'initialized_memory_differs_from_input': memory_audit[-1]})
        report['initialized_memory_audit'] = memory_audit
        report['initialized_memory_hashes_available'] = all(bool(block.get('sha256')) for block in memory if block['initialized'] == 'true')
        data = ranges(table(directory / 'defined_data.tsv'))
        expected = {'executable_instruction_ranges.tsv': intersect(executable, instruction_ranges),
                    'executable_defined_data_ranges.tsv': subtract(intersect(executable, data), instruction_ranges),
                    'executable_undefined_ranges.tsv': subtract(subtract(executable, instruction_ranges), data)}
        partition_sizes = []
        for name, expected_ranges in expected.items():
            observed = ranges(table(directory / name))
            if merge(observed) != merge(expected_ranges) or sum(b-a for a,b in observed) != size(observed):
                errors.append({'coverage_ranges': name})
            partition_sizes.append(size(observed))
        if sum(partition_sizes) != size(executable):
            errors.append({'coverage_partition_size': partition_sizes})
        for field, value in zip(['executable_instruction_bytes', 'executable_defined_data_bytes', 'executable_undefined_bytes'], partition_sizes):
            if summary[field] != value: errors.append({'coverage_count': field, 'actual': value})
        if summary['executable_bytes'] != size(executable): errors.append({'executable_bytes': size(executable)})

        rows = table(directory / 'functions.tsv')
        addresses, c_files, asm_files, all_bodies = set(), set(), set(), []
        body_table = table(directory / 'function_bodies.tsv')
        body_by_function = {}
        for row in body_table:
            body_by_function.setdefault(row['function'], []).extend(ranges([row]))
        attempts = [json.loads(line) for line in (directory / 'decompile_attempts.jsonl').read_text().splitlines() if line]
        attempts_by_function = {}
        for attempt in attempts:
            attempts_by_function.setdefault(attempt['function'], []).append(attempt)
        failed_rows = table(directory / 'failures.tsv')
        failed_addresses = {r['address'] for r in failed_rows}
        success = failed = retried = 0
        combined_parts = [(directory / 'full_decompilation.c').read_text().splitlines(keepends=True)[0]]
        for row in rows:
            address = row['address']
            if address in addresses: errors.append({'duplicate_function': address})
            addresses.add(address)
            body = body_ranges(row['body_ranges'])
            all_bodies.extend(body)
            if size(body) != int(row['body_bytes']) or merge(body_by_function.get(address, [])) != merge(body):
                errors.append({'function_body': address})
            asm = safe_file(directory, row['asm_file'])
            asm_files.add(row['asm_file'])
            if not asm.is_file():
                errors.append({'missing_function_assembly': address})
            else:
                observed = {}
                for line in asm.read_text().splitlines():
                    if line.startswith(';') or not line: continue
                    parts = line.split('\t', 2)
                    at = address_value(parts[0])
                    if at in observed: errors.append({'duplicate_function_instruction': address, 'at': parts[0]})
                    observed[at] = parts[1]
                wanted = {}
                for begin, end in body:
                    low, high = bisect_left(instruction_addresses, begin), bisect_left(instruction_addresses, end)
                    wanted.update((at, instructions[at]['bytes']) for at in instruction_addresses[low:high])
                if observed != wanted: errors.append({'per_function_assembly_differs': address})
            function_attempts = attempts_by_function.get(address, [])
            if len(function_attempts) != int(row['attempts']) or [a['attempt'] for a in function_attempts] != list(range(1, len(function_attempts) + 1)):
                errors.append({'function_attempt_count': address})
            if len(function_attempts) > 1: retried += 1
            if row['status'] == 'decompiled':
                success += 1
                c = safe_file(directory, row['c_file'])
                c_files.add(row['c_file'])
                if not c.is_file() or item['input_sha256'] not in c.read_text() or not function_attempts or not function_attempts[-1]['nonempty_c']:
                    errors.append({'missing_or_unattributed_c': address})
                else: combined_parts.append(c.read_text() + '\n')
                if address in failed_addresses: errors.append({'successful_function_in_failure_ledger': address})
            elif row['status'] == 'failed':
                failed += 1
                if row['c_file'] or address not in failed_addresses:
                    errors.append({'failure_ledger_missing_or_fake_c': address})
                combined_parts.append('/* C unavailable for ' + address + '; see ' + row['asm_file'] + ' and decompile_attempts.jsonl. */\n')
            else: errors.append({'unknown_function_status': row['status']})
        if set(body_by_function) != addresses or set(attempts_by_function) != addresses:
            errors.append({'body_or_attempt_function_set_differs': True})
        if len(failed_rows) != failed or len(failed_addresses) != failed:
            errors.append({'failure_count': len(failed_rows)})
        if (len(rows), success, failed, retried) != (summary['functions'], summary['decompiled'], summary['failed'], summary['retried_functions']):
            errors.append({'function_summary_counts': [len(rows), success, failed, retried]})
        if c_files != {str(p.relative_to(directory)) for p in (directory / 'functions').glob('*.c')}:
            errors.append({'c_file_set_differs': True})
        if asm_files != {str(p.relative_to(directory)) for p in (directory / 'assembly').glob('*.asm')}:
            errors.append({'asm_file_set_differs': True})
        if ''.join(combined_parts) != (directory / 'full_decompilation.c').read_text():
            errors.append({'combined_c_differs_from_per_function_c': True})
        outside = ranges(table(directory / 'instructions_outside_functions.tsv'))
        if merge(outside) != subtract(instruction_ranges, all_bodies) or size(outside) != summary['instruction_bytes_outside_functions']:
            errors.append({'instructions_outside_functions': True})
        origins = table(directory / 'pcode_origins.tsv')
        outside_origins = 0
        for row in origins:
            address = address_value(row['instruction_origin'])
            actual_inside = within(address, executable)
            outside_origins += not actual_inside
            if row['function'] not in addresses or (row['inside_executable'] == 'true') != actual_inside or (row['decoded_instruction'] == 'true') != (address in instructions):
                errors.append({'pcode_origin_classification': row})
        if outside_origins != summary['pcode_origins_outside_executable']:
            errors.append({'pcode_origin_summary': outside_origins})
        for filename, count_field in [('strings.tsv', 'strings'), ('references.tsv', 'references'), ('unresolved_control_flow.tsv', 'computed_control_flow_sites')]:
            count = len(table(directory / filename))
            if count != summary[count_field]: errors.append({'table_count': filename, 'actual': count})
    except Exception as error:
        errors.append({'verification_exception': str(error)})
    report['scope'] = 'Output/index/byte integrity only. Decompiler failure, undefined code and indirect-target counts remain findings even when this verification passes.'
    return report


def verify_corpus(corpus, modules=None):
    from workflow import tree_manifest
    results, errors = [], []
    for item in modules if modules is not None else corpus['modules']:
        latest_path = Path(corpus['output_root']) / 'modules' / item['id'] / 'latest.json'
        if not latest_path.exists():
            errors.append({'missing_export': item['id']}); continue
        job = json.loads(latest_path.read_text())
        export = Path(job['attempt_path']) / 'export'
        result = verify_module(item, export)
        result['errors'].extend(verify_requested_edits(job, item))
        if job.get('state') != 'export_verified' or job.get('exit_code') != 0:
            result['errors'].append({'job_not_verified': job.get('state')})
        if tree_manifest(export) != job.get('export_files'):
            result['errors'].append({'export_files_changed_after_job': True})
        project = Path(item['project_dir'])
        if not (project / (item['project_name'] + '.gpr')).exists():
            result['errors'].append({'saved_project_missing': True})
        results.append(result)
        if result['errors']: errors.append({'module_id': item['id'], 'errors': result['errors']})
    return {'schema': 1, 'modules': results, 'errors': errors,
            'scope': 'Audit of selected module exports; no whole-code-coverage or port-parity claim.',
            'installer_boundary': corpus.get('installer_boundary')}
