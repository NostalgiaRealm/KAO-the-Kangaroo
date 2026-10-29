"""Hash/source coverage audit; does not rerun timing fixtures or browser work."""
import hashlib
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]


def sha(path): return hashlib.sha256(path.read_bytes()).hexdigest()


def imports(entry):
    pending, found = [ROOT / entry], set()
    while pending:
        file = pending.pop().resolve()
        if file in found: continue
        found.add(file)
        for name in re.findall(r'(?:from\s*|import\s*)[\'\"](\.[^\'\"]+)[\'\"]', file.read_text()):
            imported = (file.parent / name).resolve()
            if imported.is_file(): pending.append(imported)
    return {str(p.relative_to(ROOT)): sha(p) for p in sorted(found)}


def main():
    output = ROOT / 'evidence/native/timing-coverage-oonm.json'
    if output.exists(): raise SystemExit('Refusing existing audit')
    index_path = ROOT / 'evidence/browser/DAkDqJGT-validation-index.json'
    index = json.loads(index_path.read_text()); archived = {f['source']: f for f in index['files'] if isinstance(f, dict)}
    report = {'scope': 'Static current-source/import and retained evidence audit. Archived co-location does not prove the old report executed those later sources. Seven-schedule reports remain historical. No source/player simulation or browser executed by this tool.',
              'baselineIndex': str(index_path.relative_to(ROOT)), 'baselineIndexSha256': sha(index_path), 'validators': [], 'focusedReports': []}
    for tool, evidence in [('tools/validate_timing.mjs', 'evidence/native/render-schedule-comparison.json'),
                           ('tools/validate_particle_timing.mjs', 'evidence/native/particle-render-schedules.json')]:
        closure = imports(tool); data = json.loads((ROOT / evidence).read_text())
        report['validators'].append({'tool': tool, 'report': evidence, 'reportSha256': sha(ROOT / evidence),
            'renderSchedules': [r['renderSchedule'] for r in data['results']], 'embeddedSourceHashes': 'sources' in data,
            'currentImportClosure': closure, 'importsTriangleWorld': 'src/game/collision.js' in closure,
            'changedVersusDAk': [name for name, digest in closure.items() if name not in archived or archived[name]['sha256'] != digest],
            'retainedReportMatchesDAkArchive': archived[evidence]['sha256'] == sha(ROOT / evidence),
            'limitation': 'Static relative import closure excludes package internals and runtime data loads; original fixture uses prescribed collision/poses, not TriangleWorld carry.'})
    for name in ['evidence/native/boarding-floor-two-schedule-comparison.json', 'evidence/native/player-native-trig-two-schedule-comparison.json', 'evidence/native/player-latest-two-schedule-oonm.json']:
        data = json.loads((ROOT / name).read_text())
        report['focusedReports'].append({'path': name, 'sha256': sha(ROOT / name), 'sources': data['sources'],
            'matchingSourceCount': sum((ROOT / p).is_file() and sha(ROOT / p) == digest for p, digest in data['sources'].items()),
            'changedRecordedSources': [p for p, digest in data['sources'].items() if not (ROOT / p).is_file() or sha(ROOT / p) != digest],
            'schedules': [r['rate'] for r in data['results']]})
    report['currentProductChangesVersusDAk'] = [str(p.relative_to(ROOT)) for p in sorted((ROOT / 'src').rglob('*.js')) if str(p.relative_to(ROOT)) not in archived or sha(p) != archived[str(p.relative_to(ROOT))]['sha256']]
    report['carryCoverage'] = {'native': 'evidence/native/level12-platform-carry-bounded.json', 'builtBrowser': 'evidence/browser/platform-carry-built-oonm-c.json',
        'conclusion': 'Neither retained seven-schedule validator imports the changed carry module. Latest player60Hz/irregular follow-up refreshes stale source hashes with identical2000-tick state/event/audio histories. Carry cutoff is separately checked against original instructions and the latest built browser, including ordinary support; this does not extend the old seven-schedule claims to every current component or physical display.'}
    report['toolSha256'] = sha(Path(__file__))
    output.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps({'output': str(output.relative_to(ROOT)), 'closures': [(r['tool'],len(r['currentImportClosure']),r['changedVersusDAk'],r['importsTriangleWorld']) for r in report['validators']],
        'focusedReports': [(r['path'],r['changedRecordedSources']) for r in report['focusedReports']], 'productChangesVersusDAk': report['currentProductChangesVersusDAk']}, indent=2))


if __name__ == '__main__': main()
