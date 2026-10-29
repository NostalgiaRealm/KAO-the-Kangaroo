#!/usr/bin/env python3
"""Run the seven-entry recovery in a fresh project copy, preserving the baseline."""
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[3]
DEST = ROOT / 'recovered-source/supplements/installed-kao-startup-exit-20261026'
PROJECT = ROOT / 'recovered-source/projects/installed-kao.exe'


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def tree(path):
    return {str(p.relative_to(path)): sha(p) for p in sorted(path.rglob('*')) if p.is_file()}


def main():
    if DEST.exists():
        raise FileExistsError(DEST)
    fixed = [
        ROOT / 'recovered-source/inputs/installed-kao.exe/kao.exe',
        ROOT / 'recovered-source/modules/installed-kao.exe/latest.json',
        ROOT / 'recovered-source/modules/installed-kao.exe/attempt-0003/export/functions.tsv',
        ROOT / 'recovered-source/modules/installed-kao.exe/attempt-0003/export/function_bodies.tsv',
        ROOT / 'recovered-source/modules/installed-kao.exe/attempt-0003/export/assembly.tsv',
        ROOT / 'recovered-source/modules/installed-kao.exe/attempt-0003/export/full_decompilation.c',
        ROOT / 'recovered-source/modules/installed-kao.exe/attempt-0003/export/summary.json',
    ]
    before = {str(p.relative_to(ROOT)): sha(p) for p in fixed}
    project_before = tree(PROJECT)
    assert not any('lock' in path for path in project_before), 'Project is in use'
    DEST.mkdir(parents=True)
    shutil.copytree(PROJECT, DEST / 'project')
    assert tree(DEST / 'project') == project_before
    scripts = DEST / 'scripts'
    scripts.mkdir()
    files = [
        ROOT / 'tools/native/full_game/ExportReviewedSupplement.java',
        ROOT / 'tools/native/full_game/review_main_initializer_gaps.py',
        ROOT / 'tools/native/full_game/run_main_startup_supplement.py',
        ROOT / 'tools/native/full_game/reviewed-entries/installed-kao.exe-startup-exit.tsv',
        ROOT / 'tools/native/full_game/reviewed-entries/installed-kao.exe-startup-exit-instructions.tsv',
        ROOT / 'evidence/native/main-startup-exit-gap-review-20261026.json',
    ]
    for path in files:
        shutil.copy2(path, scripts / path.name)
    expected = before['recovered-source/inputs/installed-kao.exe/kao.exe']
    command = [
        '/home/rick/.local/bin/ghidra-headless', str(DEST / 'project'), 'kao',
        '-process', 'kao.exe', '-noanalysis', '-scriptPath', str(scripts),
        '-max-cpu', '1', '-log', str(DEST / 'ghidra.log'), '-scriptlog', str(DEST / 'script.log'),
        '-postScript', 'ExportReviewedSupplement.java', expected,
        str(scripts / 'installed-kao.exe-startup-exit.tsv'),
        str(scripts / 'installed-kao.exe-startup-exit-instructions.tsv'), str(DEST / 'export'),
    ]
    job = dict(scope='Seven explicit entry points only; copied project; no global analysis or canonical export replacement.', command=command, baseline_files_before=before, baseline_project_before=project_before, copied_project_before=tree(DEST/'project'), tool_snapshots={p.name:sha(p) for p in scripts.iterdir()}, state='started')
    (DEST / 'job.json').write_text(json.dumps(job, indent=2)+'\n')
    with (DEST / 'console.txt').open('x') as console:
        process = subprocess.run(command, cwd=ROOT, stdout=console, stderr=subprocess.STDOUT, timeout=240)
    job['return_code'] = process.returncode
    job['baseline_files_after'] = {str(p.relative_to(ROOT)): sha(p) for p in fixed}
    job['baseline_project_after'] = tree(PROJECT)
    job['original_files_and_project_unchanged'] = before == job['baseline_files_after'] and project_before == job['baseline_project_after']
    # Ghidra can return zero after a post-script exception: the completion receipt is mandatory.
    job['completion_receipt_present'] = (DEST/'export/COMPLETE.tsv').is_file()
    job['state'] = 'targeted_export_complete_pending_independent_verification' if process.returncode == 0 and job['original_files_and_project_unchanged'] and job['completion_receipt_present'] else 'failed_retained'
    (DEST / 'job.json').write_text(json.dumps(job, indent=2)+'\n')
    print(json.dumps({'supplement':str(DEST.relative_to(ROOT)), 'state':job['state'], 'original_files_and_project_unchanged':job['original_files_and_project_unchanged']}))
    if job['state'] == 'failed_retained':
        sys.exit(1)


if __name__ == '__main__':
    main()
