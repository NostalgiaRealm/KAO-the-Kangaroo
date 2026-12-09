#!/usr/bin/env python3
"""Freeze and export original Kao modules without executing target binaries.

plan reads only; prepare creates an immutable input corpus and clones the old
analysis project; run launches Ghidra only against owned inputs/projects.
Every export attempt gets a new directory. Failed or older attempts survive.
"""
from __future__ import annotations
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import time

import pefile

ROOT = Path(__file__).resolve().parents[3]
TOOLS = Path(__file__).resolve().parent
DEFAULT_INVENTORY = ROOT / 'evidence/native/full-game-decompilation-inventory-20261026.json'
DEFAULT_OUTPUT = ROOT / 'recovered-source'
OLD_PROJECT = ROOT / 'evidence/native/ghidra'
EXCLUDED = {'external-reference-wrapper', 'installer-redistributable'}


def digest(path: Path) -> str:
    h = hashlib.sha256()
    with path.open('rb') as stream:
        for data in iter(lambda: stream.read(1024 * 1024), b''):
            h.update(data)
    return h.hexdigest()


def load(path: Path):
    return json.loads(path.read_text())


def write_new(path: Path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open('x') as stream:
        json.dump(data, stream, indent=2)
        stream.write('\n')


def update_json(path: Path, data):
    temp = path.with_suffix(path.suffix + '.tmp')
    with temp.open('x') as stream:
        json.dump(data, stream, indent=2)
        stream.write('\n')
    temp.replace(path)


def now():
    return time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())


def safe(value):
    return re.sub(r'[^A-Za-z0-9_.-]', '-', value).lower()


def tree_manifest(path: Path):
    return [{'path': str(p.relative_to(path)), 'bytes': p.stat().st_size, 'sha256': digest(p)}
            for p in sorted(path.rglob('*')) if p.is_file()]


def selected_modules(inventory):
    jobs = []
    for item in inventory['modules']:
        if item['format'] != 'PE' or item['classification'] in EXCLUDED:
            continue
        jobs.append({'id': safe(item['source'] + '-' + item['relativePath']),
                     'kind': 'original-pe', 'source_path': item['path'],
                     'source_sha256': item['sha256'], 'classification': item['classification'],
                     'source_relative_path': item['relativePath'],
                     'seed_project': item['classification'] == 'game-runtime'})
    ids = [item['id'] for item in jobs]
    if not jobs or len(ids) != len(set(ids)):
        raise ValueError('Missing modules or duplicate stable module IDs')
    return sorted(jobs, key=lambda j: (not j['seed_project'], j['id']))


def owned_output(path: Path) -> Path:
    path = path.resolve()
    if path == ROOT or ROOT not in path.parents:
        raise ValueError('Output must be a dedicated directory below this project')
    return path


def assert_sources(corpus):
    failures = []
    for item in corpus['modules']:
        for key, expected in [('source_path', item['source_sha256']),
                              ('input_path', item['input_sha256'])]:
            path = Path(item[key])
            if not path.is_file() or digest(path) != expected:
                failures.append({'path': str(path), 'expected_sha256': expected})
    for item in corpus.get('protected_evidence', []):
        path = Path(item['path'])
        if not path.is_file() or digest(path) != item['sha256']:
            failures.append({'protected_evidence_changed': str(path)})
    original = Path(corpus['existing_project']['source'])
    if tree_manifest(original) != corpus['existing_project']['files']:
        failures.append({'existing_project_changed': str(original)})
    frozen = Path(corpus['existing_project']['snapshot'])
    if tree_manifest(frozen) != corpus['existing_project']['files']:
        failures.append({'existing_project_snapshot_changed': str(frozen)})
    if failures:
        raise ValueError(json.dumps({'preservation_failures': failures}))


def mapped_image_to_pe(mapped: bytes):
    """Rehouse captured section RVA bytes into a PE file layout for analysis.

    The raw capture is retained separately. Only section raw file pointers/sizes
    and the PE checksum change in this explicitly derived, non-executable view.
    This does not decrypt unavailable code or reverse runtime pointer patching.
    """
    pe = pefile.PE(data=mapped, fast_load=True)
    if len(mapped) != pe.OPTIONAL_HEADER.SizeOfImage:
        raise ValueError('Mapped capture does not cover declared SizeOfImage')
    alignment = pe.OPTIONAL_HEADER.FileAlignment
    if alignment <= 0 or alignment & (alignment - 1):
        raise ValueError('Unexpected PE file alignment')
    align = lambda number: (number + alignment - 1) // alignment * alignment
    output = bytearray(mapped[:pe.OPTIONAL_HEADER.SizeOfHeaders])
    if len(output) < pe.OPTIONAL_HEADER.SizeOfHeaders:
        raise ValueError('Truncated mapped headers')
    sections = []
    for section in pe.sections:
        begin, length = section.VirtualAddress, section.Misc_VirtualSize
        if begin + length > len(mapped):
            raise ValueError('Section exceeds mapped capture')
        offset, size = align(len(output)), align(length)
        output.extend(b'\0' * (offset + size - len(output)))
        output[offset:offset + length] = mapped[begin:begin + length]
        header = section.get_file_offset()
        struct.pack_into('<II', output, header + 16, size, offset)
        sections.append({'name': section.Name.rstrip(b'\0').decode(errors='replace'),
                         'rva': begin, 'mapped_bytes': length, 'raw_offset': offset,
                         'raw_bytes': size, 'sha256': hashlib.sha256(mapped[begin:begin + length]).hexdigest()})
    struct.pack_into('<I', output, pe.OPTIONAL_HEADER.get_field_absolute_offset('CheckSum'), 0)
    rebuilt = pefile.PE(data=bytes(output), fast_load=True)
    for section in sections:
        if rebuilt.get_data(section['rva'], section['mapped_bytes']) != mapped[section['rva']:section['rva'] + section['mapped_bytes']]:
            raise ValueError('Mapped-image reconstruction changed section bytes')
    return bytes(output), sections


def plan(inventory_path: Path, output: Path):
    inventory = load(inventory_path)
    jobs = selected_modules(inventory)
    return {'scope': 'Plan only. No binary execution, import, copy or decompilation.',
            'output': str(output), 'inventory': str(inventory_path),
            'inventory_sha256': digest(inventory_path), 'modules': jobs,
            'derived_runtime_view': {'source': str(ROOT / 'evidence/reference/Kaodll32-live.bin'),
                                     'kind': 'captured mapped image reconstructed into PE file layout',
                                     'replaces_original': False},
            'existing_project': str(OLD_PROJECT),
            'installer_boundary': inventory.get('installerArchiveBoundary'),
            'separate_scope': ['d7vk compatibility wrapper', 'installer utilities and unevaluated cabinet contents'],
            'commands': ['prepare', 'run', 'verify']}


def prepare(inventory_path: Path, output: Path):
    inventory = load(inventory_path)
    jobs = selected_modules(inventory)
    for reserved in ['corpus.json', 'inputs', 'projects', 'snapshots', 'modules', 'verification']:
        if (output / reserved).exists():
            raise FileExistsError(f'Refusing to overwrite {output / reserved}')
    for item in jobs:
        if digest(Path(item['source_path'])) != item['source_sha256']:
            raise ValueError('Original input changed: ' + item['source_path'])
    if any('.lock' in p.name for p in OLD_PROJECT.rglob('*')):
        raise ValueError('Existing project has lock files; obtain a stable closed project before copying')
    before = tree_manifest(OLD_PROJECT)
    if not before:
        raise ValueError('Existing Ghidra project is missing')
    output.mkdir(parents=True, exist_ok=True)
    snapshot = output / 'snapshots/existing-kao-project'
    shutil.copytree(OLD_PROJECT, snapshot)
    if tree_manifest(snapshot) != before or tree_manifest(OLD_PROJECT) != before:
        raise ValueError('Existing Ghidra project changed during snapshot')
    protected = []
    for name in ['Kaodll32-live.bin', 'Kaodll32-live.json', 'rng-live-callsite.json']:
        source = ROOT / 'evidence/reference' / name
        protected.append({'path': str(source), 'sha256': digest(source)})
        dest = output / 'inputs/derived-kaodll32-live' / name
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source, dest)
    for item in jobs:
        source = Path(item['source_path'])
        dest = output / 'inputs' / item['id'] / source.name
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source, dest)
        dest.chmod(0o444)
        item.update(input_path=str(dest), input_sha256=digest(dest),
                    project_dir=str(output / 'projects' / item['id']),
                    project_name='kao' if item['seed_project'] else 'analysis',
                    program_name=source.name)
        if item['seed_project']:
            shutil.copytree(snapshot, Path(item['project_dir']))
    capture = ROOT / 'evidence/reference/Kaodll32-live.bin'
    derived, sections = mapped_image_to_pe(capture.read_bytes())
    target = output / 'inputs/derived-kaodll32-live/Kaodll32-live-reconstructed.dll'
    target.write_bytes(derived)
    target.chmod(0o444)
    write_new(target.with_suffix('.provenance.json'), {
        'scope': 'Derived file-layout view of the retained mapped runtime capture; not an original disk DLL or newly observed runtime.',
        'capture_path': str(capture), 'capture_sha256': digest(capture),
        'analysis_input_sha256': digest(target), 'sections': sections,
        'changed_header_fields': ['section.PointerToRawData', 'section.SizeOfRawData', 'OptionalHeader.CheckSum'],
        'limitations': ['Existing patched pointers, process relocations and capture coverage remain as recorded.',
                       'This view does not replace disk Kaodll32.dll and cannot prove all protection paths executed.']})
    jobs.append({'id': 'derived-kaodll32-live', 'kind': 'derived-runtime-pe',
                 'source_path': str(capture), 'source_sha256': digest(capture),
                 'input_path': str(target), 'input_sha256': digest(target),
                 'classification': 'protected-runtime-derived-view', 'seed_project': False,
                 'project_dir': str(output / 'projects/derived-kaodll32-live'),
                 'project_name': 'analysis', 'program_name': target.name})
    corpus = {'schema': 1, 'created_utc': now(), 'output_root': str(output),
              'inventory_path': str(inventory_path), 'inventory_sha256': digest(inventory_path),
              'modules': jobs, 'protected_evidence': protected,
              'existing_project': {'source': str(OLD_PROJECT), 'snapshot': str(snapshot), 'files': before},
              'installer_boundary': inventory.get('installerArchiveBoundary'),
              'scope': 'Seven visible original PE images plus a separately identified retained runtime-derived view. Supplemental installer inventory may identify additional distinct inputs. Export success is not full binary coverage or port parity.'}
    assert_sources(corpus)
    write_new(output / 'corpus.json', corpus)
    return corpus


def next_attempt(directory: Path) -> Path:
    numbers = [int(p.name.removeprefix('attempt-')) for p in directory.glob('attempt-*')
               if p.is_dir() and re.fullmatch(r'attempt-\d+', p.name)]
    path = directory / f'attempt-{max(numbers, default=0) + 1:04d}'
    path.mkdir(parents=True, exist_ok=False)
    return path


def extend_support(output: Path):
    """Append bounded DOS views and link completed installer inventory.

    The prior corpus manifest is retained verbatim; this does not reinterpret
    installer redistributables as first-party game modules.
    """
    corpus_path = output / 'corpus.json'
    corpus = load(corpus_path)
    assert_sources(corpus)
    if any(m['id'].startswith('nomouse-') for m in corpus['modules']):
        raise ValueError('NOMOUSE support views already present')
    report_path = ROOT / 'evidence/native/installer-inventory-20261026/inventory.json'
    report = load(report_path)
    source = Path('/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/NOMOUSE.COM')
    expected = report['nomouse']['original']['sha256']
    if digest(source) != expected or not report['originalsUnchanged']:
        raise ValueError('Installer evidence or original NOMOUSE identity failed')
    content = source.read_bytes()
    additions = []
    for name, begin, load_base, entry in [('nomouse-original', 0, 0x100, '0000:0100'),
                                           ('nomouse-relocated-file20', 0x20, 0, '0000:0000')]:
        target = output / 'inputs' / name / ('NOMOUSE.COM' if begin == 0 else 'NOMOUSE-file20.bin')
        target.parent.mkdir(parents=True, exist_ok=False)
        target.write_bytes(content[begin:]); target.chmod(0o444)
        item = {'id': name, 'kind': 'original-dos-raw' if begin == 0 else 'derived-dos-segment-view',
                'classification': 'original-DOS-protection-support-code',
                'source_path': str(source), 'source_sha256': expected,
                'source_range': [begin, len(content)], 'input_path': str(target), 'input_sha256': digest(target),
                'input_format': 'raw', 'language': 'x86:LE:16:Real Mode',
                'load_base': load_base, 'entry_address': entry, 'entry_name': name.replace('-', '_') + '_entry',
                'seed_project': False, 'project_dir': str(output / 'projects' / name),
                'project_name': 'analysis', 'program_name': target.name,
                'scope': 'Normalized CS=0 static address view of the source-evidenced initial or relocated entry. No DOS execution or dynamic self-modification claim.',
                'entry_evidence': str(report_path)}
        write_new(target.with_suffix(target.suffix + '.provenance.json'), item)
        additions.append(item)
    revision = next_attempt(output / 'corpus-revisions')
    shutil.copyfile(corpus_path, revision / 'corpus-before.json')
    corpus['modules'].extend(additions)
    corpus['supplementary_installer_inventory'] = {'path': str(report_path), 'sha256': digest(report_path),
                                                'scope': report['scope'], 'originalsUnchanged': report['originalsUnchanged']}
    corpus['installer_boundary'] = {'status': 'valid members inventoried and extracted by separate helper',
                                   'report': str(report_path), 'sha256': digest(report_path),
                                   'scope': 'Installer redistributables and invalid/deleted slots remain separately classified in the report; no additional game PE was found. NOMOUSE has separate static DOS analysis views.'}
    corpus['scope'] = 'Seven distinct original game/renderer/launcher/protection PE files, one separately labeled captured runtime-derived PE view, and two DOS protection-support address views. Complete installer inventory is linked; export success remains distinct from code coverage or port parity.'
    corpus.setdefault('protected_evidence', []).append({'path': str(report_path), 'sha256': digest(report_path)})
    update_json(corpus_path, corpus)
    write_new(revision / 'revision.json', {'added_modules': [m['id'] for m in additions], 'prior_manifest_sha256': digest(revision / 'corpus-before.json'), 'new_manifest_sha256': digest(corpus_path)})
    assert_sources(corpus)
    return corpus


def add_dos_rebased(output: Path):
    corpus_path = output / 'corpus.json'
    corpus = load(corpus_path)
    assert_sources(corpus)
    name = 'nomouse-relocated-cs1000'
    if any(item['id'] == name for item in corpus['modules']):
        raise ValueError('Rebased view already exists')
    original = next(item for item in corpus['modules'] if item['id'] == 'nomouse-relocated-file20')
    target = output / 'inputs' / name / 'NOMOUSE-file20-cs1000.bin'
    target.parent.mkdir(parents=True, exist_ok=False)
    shutil.copyfile(original['input_path'], target); target.chmod(0o444)
    item = dict(original, id=name, input_path=str(target), input_sha256=digest(target),
                load_base=0x10000, entry_address='1000:0000', entry_name='nomouse_relocated_cs1000_entry',
                project_dir=str(output / 'projects' / name), program_name=target.name,
                kind='derived-dos-rebased-tool-workaround',
                scope='Additional normalized CS1000 static view of identical file[0x20:] bytes. Retained CS0 view records Ghidra zero-address thunk underflow; actual historical DOS segment remains unknown. This is a tool workaround, not a new original artifact.')
    write_new(target.with_suffix('.provenance.json'), item)
    revision = next_attempt(output / 'corpus-revisions')
    shutil.copyfile(corpus_path, revision / 'corpus-before.json')
    corpus['modules'].append(item)
    corpus['scope'] += ' An additional byte-identical rebased DOS view retains a documented Ghidra zero-address workaround; it is not another original file.'
    update_json(corpus_path, corpus)
    write_new(revision / 'revision.json', {'added_modules': [name], 'prior_manifest_sha256': digest(revision / 'corpus-before.json'), 'new_manifest_sha256': digest(corpus_path)})
    assert_sources(corpus)
    return item


def script_hashes(reviewed=None, raw=False, reviewed_data=None, reviewed_boundaries=None, reviewed_switches=None, reviewed_continuations=None):
    names = ['ExportAuditedModule.java', 'workflow.py', 'verify_exports.py']
    if reviewed is not None: names.append('RecoverReviewedEntries.java')
    if raw: names.append('PrepareRawView.java')
    if reviewed_data is not None: names.append('DefineReviewedData.java')
    if reviewed_boundaries is not None: names.append('RepairReviewedBoundaries.java')
    if reviewed_switches is not None: names.append('RecoverReviewedSwitches.java')
    if reviewed_continuations is not None: names.append('ContinueReviewedNops.java')
    return {name: digest(TOOLS / name) for name in names}


def freeze_scripts(output, attempt, hashes):
    records = []
    local = attempt / 'scripts'
    local.mkdir()
    for name, expected in hashes.items():
        content = (TOOLS / name).read_bytes()
        if hashlib.sha256(content).hexdigest() != expected:
            raise ValueError('Tool changed while preparing attempt: ' + name)
        target = output / 'tooling' / expected / name
        target.parent.mkdir(parents=True, exist_ok=True)
        if target.exists():
            if target.read_bytes() != content: raise ValueError('Tool snapshot digest collision')
        else: target.write_bytes(content)
        (local / name).write_bytes(content)
        records.append({'name': name, 'sha256': expected, 'path': str(target), 'attempt_path': str(local / name)})
    write_new(attempt / 'tool-source-manifest.json', {'scope': 'Exact source snapshots frozen before the attempt; Ghidra loads Java only from this attempt.', 'sources': records})
    return local


def command_for(item, attempt, ghidra, first_timeout, retry_timeout, max_cpu, scripts, reviewed=None, reviewed_data=None, reviewed_boundaries=None, reviewed_switches=None, reviewed_continuations=None):
    project = Path(item['project_dir'])
    have_project = (project / (item['project_name'] + '.gpr')).exists()
    action = ['-process', item['program_name'], '-noanalysis'] if have_project else ['-import', item['input_path']]
    if not have_project and item.get('input_format') == 'raw':
        action += ['-loader', 'BinaryLoader', '-processor', item['language'], '-cspec', 'default',
                   '-loader-baseAddr', item['entry_address'], '-preScript', 'PrepareRawView.java',
                   item['input_sha256'], item['entry_address'], item['entry_name']]
    command = [str(ghidra), str(project), item['project_name'], *action,
            '-scriptPath', str(scripts), '-max-cpu', str(max_cpu), '-analysisTimeoutPerFile', '1800',
            '-log', str(attempt / 'ghidra.log'), '-scriptlog', str(attempt / 'script.log'),
            ]
    if reviewed_data is not None:
        command += ['-postScript', 'DefineReviewedData.java', item['input_sha256'], str(reviewed_data), str(attempt / 'reviewed-data-audit.tsv')]
    if reviewed_boundaries is not None:
        command += ['-postScript', 'RepairReviewedBoundaries.java', item['input_sha256'], str(reviewed_boundaries), str(attempt / 'reviewed-boundaries-audit.tsv')]
    if reviewed is not None:
        command += ['-postScript', 'RecoverReviewedEntries.java', item['input_sha256'], str(reviewed), str(attempt / 'reviewed-recovery.tsv')]
    if reviewed_switches is not None:
        command += ['-postScript', 'RecoverReviewedSwitches.java', item['input_sha256'], str(reviewed_switches), str(attempt / 'reviewed-switches-audit.tsv')]
    if reviewed_continuations is not None:
        command += ['-postScript', 'ContinueReviewedNops.java', item['input_sha256'], str(reviewed_continuations), str(attempt / 'reviewed-continuations-audit.tsv')]
    return command + ['-postScript', 'ExportAuditedModule.java', str(attempt / 'export'),
                      item['id'], item['input_sha256'], str(first_timeout), str(retry_timeout)]


def run_one(corpus, item, ghidra, first_timeout=45, retry_timeout=180, max_cpu=2, force=False, reviewed=None, reviewed_data=None, reviewed_boundaries=None, reviewed_switches=None, reviewed_continuations=None):
    from verify_exports import verify_module, verify_requested_edits
    assert_sources(corpus)
    output = Path(corpus['output_root'])
    directory = output / 'modules' / item['id']
    latest = directory / 'latest.json'
    scripts = script_hashes(reviewed, item.get('input_format') == 'raw', reviewed_data, reviewed_boundaries, reviewed_switches, reviewed_continuations)
    if latest.exists() and not force and all(value is None for value in [reviewed, reviewed_data, reviewed_boundaries, reviewed_switches, reviewed_continuations]):
        previous = load(latest)
        if previous.get('state') == 'export_verified' and previous.get('scripts_sha256') == scripts:
            verified = verify_module(item, Path(previous['attempt_path']) / 'export')
            if not verified['errors']:
                print('SKIP verified export ' + item['id'], flush=True)
                return previous
    attempt = next_attempt(directory)
    script_directory = freeze_scripts(output, attempt, scripts)
    reviewed_copy = None
    if reviewed is not None:
        reviewed_copy = attempt / 'reviewed-entries.tsv'
        shutil.copyfile(reviewed, reviewed_copy)
    data_copy = None
    if reviewed_data is not None:
        data_copy = attempt / 'reviewed-data.tsv'
        shutil.copyfile(reviewed_data, data_copy)
    boundaries_copy = None
    if reviewed_boundaries is not None:
        boundaries_copy = attempt / 'reviewed-boundaries.tsv'
        shutil.copyfile(reviewed_boundaries, boundaries_copy)
    switches_copy = None
    if reviewed_switches is not None:
        switches_copy = attempt / 'reviewed-switches.tsv'
        shutil.copyfile(reviewed_switches, switches_copy)
    continuations_copy = None
    if reviewed_continuations is not None:
        continuations_copy = attempt / 'reviewed-continuations.tsv'
        shutil.copyfile(reviewed_continuations, continuations_copy)
    project = Path(item['project_dir'])
    project.mkdir(parents=True, exist_ok=True)
    before = tree_manifest(project)
    cmd = command_for(item, attempt, ghidra, first_timeout, retry_timeout, max_cpu, script_directory, reviewed_copy, data_copy, boundaries_copy, switches_copy, continuations_copy)
    record = {'module_id': item['id'], 'kind': item['kind'], 'state': 'running',
              'input_sha256': item['input_sha256'], 'started_utc': now(),
              'attempt_path': str(attempt), 'command': cmd, 'scripts_sha256': scripts,
              'owned_project_before': before}
    if reviewed is not None:
        record['reviewed_entries'] = {'source': str(reviewed), 'snapshot': str(reviewed_copy), 'sha256': digest(reviewed_copy)}
    if reviewed_data is not None:
        record['reviewed_data'] = {'source': str(reviewed_data), 'snapshot': str(data_copy), 'sha256': digest(data_copy)}
    if reviewed_boundaries is not None:
        record['reviewed_boundaries'] = {'source': str(reviewed_boundaries), 'snapshot': str(boundaries_copy), 'sha256': digest(boundaries_copy)}
    if reviewed_switches is not None:
        record['reviewed_switches'] = {'source': str(reviewed_switches), 'snapshot': str(switches_copy), 'sha256': digest(switches_copy)}
    if reviewed_continuations is not None:
        record['reviewed_continuations'] = {'source': str(reviewed_continuations), 'snapshot': str(continuations_copy), 'sha256': digest(continuations_copy)}
    write_new(attempt / 'job.json', record)
    if latest.exists(): update_json(latest, record)
    else: write_new(latest, record)
    env = os.environ.copy()
    env['GHIDRA_HEADLESS_MAXMEM'] = '4G'
    print('START ' + item['id'] + ' -> ' + str(attempt), flush=True)
    start = time.monotonic()
    try:
        with (attempt / 'console.log').open('x') as console:
            process = subprocess.run(cmd, cwd=ROOT, env=env, stdout=console, stderr=subprocess.STDOUT)
        record['exit_code'] = process.returncode
        preservation_error = None
        try: assert_sources(corpus)
        except Exception as error: preservation_error = str(error)
        verification = verify_module(item, attempt / 'export')
        verification['errors'].extend(verify_requested_edits(record, item))
        record.update(state='export_verified' if process.returncode == 0 and not verification['errors'] and preservation_error is None else 'failed',
                      verification=verification, preservation_error=preservation_error)
    except BaseException as error:
        record.update(state='interrupted' if isinstance(error, KeyboardInterrupt) else 'failed', error=str(error))
        raise
    finally:
        record.update(finished_utc=now(), elapsed_seconds=round(time.monotonic() - start, 3), owned_project_after=tree_manifest(project))
        if (attempt / 'export').exists():
            record['export_files'] = tree_manifest(attempt / 'export')
        update_json(attempt / 'job.json', record)
        update_json(latest, record)
    print(record['state'].upper() + ' ' + item['id'] + ' ' + str(record['elapsed_seconds']) + 's', flush=True)
    if record.get('preservation_error'):
        raise ValueError(record['preservation_error'])
    return record


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action', choices=['plan', 'prepare', 'extend-support', 'add-dos-rebased', 'run', 'verify'])
    parser.add_argument('--output', type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument('--inventory', type=Path, default=DEFAULT_INVENTORY)
    parser.add_argument('--module', action='append', default=[])
    parser.add_argument('--ghidra', type=Path, default=Path(shutil.which('ghidra-headless') or 'ghidra-headless'))
    parser.add_argument('--first-timeout', type=int, default=45)
    parser.add_argument('--retry-timeout', type=int, default=180)
    parser.add_argument('--max-cpu', type=int, choices=range(1, 9), default=2)
    parser.add_argument('--new-attempt', action='store_true', help='Retain previous exports and run a new attempt even when verified')
    parser.add_argument('--reviewed-entries', type=Path, help='Explicit reviewed-entry TSV; requires one exact --module and creates a fresh attempt')
    parser.add_argument('--reviewed-data', type=Path, help='Explicit reviewed data TSV; applies before reviewed function entries')
    parser.add_argument('--reviewed-boundaries', type=Path, help='Exact byte-proven unowned instruction boundary repairs before reviewed function entries')
    parser.add_argument('--reviewed-switches', type=Path, help='Exact reviewed computed-jump edges and function-body reconstruction after reviewed entries')
    parser.add_argument('--reviewed-continuations', type=Path, help='Exact source-proven existing-function NOP fallthrough continuations')
    args = parser.parse_args()
    output = owned_output(args.output)
    if args.first_timeout < 1 or args.retry_timeout < args.first_timeout:
        parser.error('Timeouts must be positive and retry must not be shorter than first attempt')
    if args.action == 'plan':
        print(json.dumps(plan(args.inventory, output), indent=2)); return
    if args.action == 'prepare':
        corpus = prepare(args.inventory, output)
        print(json.dumps({'corpus': str(output / 'corpus.json'), 'modules': [m['id'] for m in corpus['modules']]}, indent=2)); return
    if args.action == 'extend-support':
        corpus = extend_support(output)
        print(json.dumps({'corpus': str(output / 'corpus.json'), 'modules': [m['id'] for m in corpus['modules']]}, indent=2)); return
    if args.action == 'add-dos-rebased':
        print(json.dumps(add_dos_rebased(output), indent=2)); return
    corpus = load(output / 'corpus.json')
    assert_sources(corpus)
    selected = [m for m in corpus['modules'] if not args.module or m['id'] in args.module]
    missing = set(args.module) - {m['id'] for m in selected}
    if missing:
        parser.error('Unknown module IDs: ' + ','.join(sorted(missing)))
    if any(value is not None for value in [args.reviewed_entries, args.reviewed_data, args.reviewed_boundaries, args.reviewed_switches, args.reviewed_continuations]) and (args.action != 'run' or len(selected) != 1):
        parser.error('Reviewed edits require run and one exact --module')
    if args.action == 'verify':
        from verify_exports import verify_corpus
        report = verify_corpus(corpus, selected)
        directory = next_attempt(output / 'verification')
        write_new(directory / 'report.json', report)
        print(json.dumps(report, indent=2))
        raise SystemExit(bool(report['errors']))
    results = [run_one(corpus, item, args.ghidra.resolve(), args.first_timeout, args.retry_timeout,
                       args.max_cpu, args.new_attempt, args.reviewed_entries, args.reviewed_data, args.reviewed_boundaries, args.reviewed_switches, args.reviewed_continuations) for item in selected]
    raise SystemExit(any(item['state'] != 'export_verified' for item in results))


if __name__ == '__main__':
    main()
