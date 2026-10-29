"""Fresh copied-tool preparation, isolated outputs, byte/semantic comparison.

Never replaces public assets, dist, existing evidence or source installation.
"""
import argparse
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ['tools/prepare_assets.py', 'tools/kao_formats.py', 'tools/adp_decode.c',
         'tools/native/export_progression_reference.py', 'tools/native/export_startup_ui.py',
         'tools/native/export_frontend_menus.py']


def digest(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def inventory(directory):
    return {p.relative_to(directory).as_posix(): {'bytes': p.stat().st_size, 'sha256': digest(p)}
            for p in sorted(directory.rglob('*')) if p.is_file()}


def differences(a, b, prefix='', limit=40):
    result = []
    if type(a) is not type(b): return [{'path': prefix, 'kind': 'type', 'current': type(a).__name__, 'generated': type(b).__name__}]
    if isinstance(a, dict):
        for key in sorted(set(a) | set(b)):
            child = f'{prefix}/{key}'
            if key not in a or key not in b: result.append({'path': child, 'kind': 'missing-key', 'current': key in a, 'generated': key in b})
            else: result.extend(differences(a[key], b[key], child, limit))
            if len(result) >= limit: return result[:limit]
    elif isinstance(a, list):
        if len(a) != len(b): result.append({'path': prefix, 'kind': 'length', 'current': len(a), 'generated': len(b)})
        for i, (left, right) in enumerate(zip(a, b)):
            result.extend(differences(left, right, f'{prefix}/{i}', limit))
            if len(result) >= limit: return result[:limit]
    elif a != b: result.append({'path': prefix, 'kind': 'value', 'current': a, 'generated': b})
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, required=True)
    parser.add_argument('--tag', required=True)
    args = parser.parse_args()
    if not args.tag or any(c not in 'abcdefghijklmnopqrstuvwxyz0123456789-' for c in args.tag): parser.error('Lowercase unique tag required')
    source = args.source.resolve(); work = ROOT / '.local/reference' / f'asset-repro-{args.tag}'
    output = ROOT / 'evidence' / f'assets-reproducibility-{args.tag}.json'
    if work.exists() or output.exists(): raise SystemExit('Refusing existing reproduction tree/evidence')
    work.mkdir(parents=True); (work / 'evidence/native').mkdir(parents=True)
    originals = {name: digest(source / name) for name in ['kao.pak', 'kao.exe', 'x-ray.avi', 'tate.avi']}
    tool_hashes = {name: digest(ROOT / name) for name in TOOLS}
    for name in TOOLS:
        destination = work / name; destination.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / name, destination)
        assert digest(destination) == tool_hashes[name]
    before = inventory(ROOT / 'public/assets')
    dist_bundle = next((ROOT / 'dist/assets').glob('index-*.js'))
    dist_hash = digest(dist_bundle)
    command = [sys.executable, 'tools/prepare_assets.py', '--source', str(source),
               '--output', 'public/assets', '--extract', 'extracted', '--decoded', 'decoded']
    # All descendants inherit one allowed logical CPU and lowest ordinary
    # priority, including FFmpeg; no rendering/native process is manipulated.
    cpu = min(os.sched_getaffinity(0))
    def lower_priority():
        os.nice(19); os.sched_setaffinity(0, {cpu})
    started = time.monotonic()
    report = {'scope': __doc__.strip(), 'startedAt': datetime.now(timezone.utc).isoformat(),
              'source': str(source), 'workspace': str(work.relative_to(ROOT)), 'copiedTools': tool_hashes,
              'sourceInputHashesBefore': originals, 'command': command, 'cwd': str(work), 'cpu': cpu, 'nice': 19,
              'baselinePreparedFiles': len(before), 'baselinePreparedBytes': sum(x['bytes'] for x in before.values()),
              'distBundle': str(dist_bundle.relative_to(ROOT)), 'distBundleSha256': dist_hash}
    with (work / 'preparation.log').open('x') as log:
        completed = subprocess.run(command, cwd=work, stdout=log, stderr=subprocess.STDOUT, preexec_fn=lower_priority)
    report['exitCode'] = completed.returncode; report['seconds'] = time.monotonic() - started
    report['log'] = str((work / 'preparation.log').relative_to(ROOT))
    report['sourceInputHashesAfter'] = {name: digest(source / name) for name in originals}
    report['originalInputsUnchanged'] = originals == report['sourceInputHashesAfter']
    report['toolsUnchanged'] = all(digest(ROOT / name) == value for name, value in tool_hashes.items())
    current = inventory(ROOT / 'public/assets'); generated = inventory(work / 'public/assets')
    report['currentPreparedUnchanged'] = before == current
    report['distBundleUnchanged'] = digest(dist_bundle) == dist_hash
    report['generatedFiles'] = len(generated); report['generatedBytes'] = sum(x['bytes'] for x in generated.values())
    report['missingGenerated'] = sorted(set(current) - set(generated)); report['additionalGenerated'] = sorted(set(generated) - set(current))
    different = [name for name in sorted(set(current) & set(generated)) if current[name]['sha256'] != generated[name]['sha256']]
    report['byteIdenticalCommonFiles'] = len(set(current) & set(generated)) - len(different)
    report['different'] = []
    for name in different:
        old, new = ROOT / 'public/assets' / name, work / 'public/assets' / name
        row = {'path': name, 'current': current[name], 'generated': generated[name]}
        if name.endswith('.json'):
            a, b = json.loads(old.read_text()), json.loads(new.read_text()); row['jsonEqual'] = a == b
            if a != b: row['firstSemanticDifferences'] = differences(a, b)
        elif name.endswith('.png'):
            from PIL import Image
            a, b = Image.open(old).convert('RGBA'), Image.open(new).convert('RGBA')
            row['rgbaEqual'] = a.size == b.size and a.tobytes() == b.tobytes()
            row['dimensions'] = [a.size, b.size]
        report['different'].append(row)
    report['generatedInventory'] = generated
    report['preparationSummary'] = json.loads((work / 'evidence/assets-preparation.json').read_text()) if (work / 'evidence/assets-preparation.json').exists() else None
    report['exactPreparedTreeMatch'] = not different and not report['missingGenerated'] and not report['additionalGenerated']
    report['toolSha256'] = digest(Path(__file__))
    with output.open('x') as stream: json.dump(report, stream, indent=2); stream.write('\n')
    print(json.dumps({'output': str(output.relative_to(ROOT)), 'differentFiles': len(report['different']),
        **{k: report[k] for k in ['exitCode','seconds','generatedFiles','byteIdenticalCommonFiles','missingGenerated','additionalGenerated','originalInputsUnchanged','currentPreparedUnchanged','distBundleUnchanged','exactPreparedTreeMatch']}}, indent=2))
    return completed.returncode


if __name__ == '__main__': raise SystemExit(main())
