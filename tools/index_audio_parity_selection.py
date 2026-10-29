#!/usr/bin/env python3
"""Index retained audio comparisons without rerunning audio or game checks.

Each selection names an existing analysis/manifest pair and optional metadata.
Input, analyzer and metadata-report hashes are verified before exclusive output.
Actual browser bundle identities remain attached to each individual recording.
"""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def read(path):
    return json.loads(path.read_text())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('selection', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    selection_path = args.selection.resolve()
    selection = read(selection_path)
    output = args.output.resolve()
    if output.exists():
        raise FileExistsError(output)
    files = {}

    def record(path, expected=None):
        path = path.resolve()
        relative = str(path.relative_to(ROOT))
        sha = digest(path)
        if expected and sha != expected:
            raise ValueError(f'Changed input: {relative}')
        files[relative] = {'path': relative, 'sha256': sha, 'bytes': path.stat().st_size}
        return files[relative]

    record(selection_path)
    record(Path(__file__))
    results = []
    criteria = None
    counts = Counter()
    bundles = {}
    for entry in selection['selections']:
        analysis_path = ROOT / entry['analysis']
        manifest_path = analysis_path.with_name(analysis_path.name.replace('-analysis.json', '-manifest.json'))
        analysis = read(analysis_path)
        record(analysis_path)
        record(manifest_path, analysis['manifestSha256'])
        record(ROOT / analysis['executedToolSnapshot'], analysis['toolSha256'])
        if criteria is None:
            criteria = analysis['criteria']
        elif criteria != analysis['criteria']:
            raise ValueError(f'Inconsistent criteria: {analysis_path}')
        for path, identity in analysis['inputs'].items():
            record(Path(path), identity['sha256'])

        reports = {}
        windows = []
        for observation in analysis['observations']:
            evidence = observation['sourceIdentityEvidence']
            report_path = (analysis_path.parent / evidence['report']).resolve()
            identity = record(report_path)
            report = read(report_path)
            role = observation['id'].split('-', 1)[0]
            if role not in ('native', 'browser'):
                raise ValueError(f'Unknown recording role: {role}')
            if role in reports and reports[role]['path'] != identity['path']:
                raise ValueError(f'Multiple {role} reports in one selection')
            reports[role] = dict(identity)
            if role == 'browser':
                reports[role].update(bundle=report['bundle'], bundleSha256=report['bundleSha256'], target=report['target'])
                bundles[report['bundle']] = report['bundleSha256']
                if report['bundle'] != entry['expectedBundle']:
                    raise ValueError(f'Unexpected captured bundle: {identity["path"]}')
                if not report.get('captureSucceeded'):
                    raise ValueError(f'Failed browser capture: {identity["path"]}')
            elif not report.get('completed'):
                raise ValueError(f'Incomplete native capture: {identity["path"]}')
            windows.append({
                'id': observation['id'], 'kind': observation['kind'],
                'source': observation['source'], 'sourceIdentityEvidence': evidence,
                'acceptedFitCount': observation['acceptedFitCount'],
                'eligibleWindowCount': observation['eligibleWindowCount'],
                'windowCount': len(observation['windows']),
                'windows': [{k: w.get(k) for k in (
                    'captureStartSeconds', 'sourceStartSeconds', 'correlation',
                    'peakMargin', 'captureClippedFraction', 'alignmentAccepted',
                    'isolatedGainEligible', 'gainDb')} for w in observation['windows']],
            })
        metadata = None
        if entry.get('metadata'):
            metadata_path = ROOT / entry['metadata']
            raw = read(metadata_path)
            metadata = dict(record(metadata_path))
            for role in ('native', 'browser'):
                saved = raw[role]
                identity = record(ROOT / saved['path'], saved['sha256'])
                if identity['path'] != reports[role]['path']:
                    raise ValueError(f'Metadata selects a different {role} recording')
            metadata.update(
                captureStatus=raw['captureStatus'],
                rangeGroups=len(raw['browserRangeAudit']['groups']),
                rangeMismatches=sum(not g['matches'] for g in raw['browserRangeAudit']['groups']),
                ambient=[{'nativePhase': p['nativePhase'], 'browserPhase': p['browserPhase'],
                          'nativeTicks': p['nativeTicks'], 'browserTicks': p['browserTicks'],
                          'ambient': p.get('ambient')} for p in raw['phases']
                         if p['nativePhase'] in ('stationary-baseline', 'stationary-effects-only')],
            )
        for comparison in analysis['comparisons']:
            counts[comparison['status']] += 1
        results.append({'selection': entry['label'], 'analysis': str(analysis_path.relative_to(ROOT)),
                        'analysisSha256': digest(analysis_path), 'reports': reports,
                        'metadata': metadata, 'comparisons': analysis['comparisons'],
                        'observations': windows, 'qualification': entry['qualification']})
    for path in selection.get('supplementalEvidence', []):
        record(ROOT / path)
    result = {
        'scope': selection['scope'], 'pending': selection.get('pending', []),
        'selectionFile': str(selection_path.relative_to(ROOT)),
        'bundles': [{'name': key, 'sha256': value} for key, value in sorted(bundles.items())],
        'criteria': criteria, 'statusCounts': dict(counts), 'results': results,
        'verification': 'All listed hashes verified from retained files; no new runtime or waveform analysis performed.',
        'files': sorted(files.values(), key=lambda row: row['path']),
    }
    with output.open('x') as stream:
        json.dump(result, stream, indent=2, allow_nan=False)
        stream.write('\n')
    print(json.dumps({'output': str(output.relative_to(ROOT)), 'sha256': digest(output),
                      'records': len(results), 'verifiedFiles': len(files), 'statusCounts': dict(counts)}))


if __name__ == '__main__':
    main()
