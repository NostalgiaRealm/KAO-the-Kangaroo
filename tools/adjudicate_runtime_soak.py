#!/usr/bin/env python3
"""Review the retained twelve-cycle run offline without changing its raw result."""
import hashlib
import json
import math
import statistics
from datetime import datetime, timezone
from pathlib import Path

base = Path('evidence/browser/runtime-soak-xkoljxto-a')
raw_path = base.with_suffix('.json')
review_path = Path(str(base) + '-independent-review.json')
output = Path(str(base) + '-adjudication.json')
if output.exists():
    raise SystemExit(f'Refusing to overwrite {output}')
sha = lambda p: hashlib.sha256(Path(p).read_bytes()).hexdigest()
raw = json.loads(raw_path.read_text())
review = json.loads(review_path.read_text())
assert sha(raw_path) == review['rawReportSha256']
assert raw['passed'] is False
assert sha(str(base) + '-executed.mjs') == raw['toolSha256']
assert raw['bundleSha256'] == sha('dist/assets/' + raw['bundle'])
rows = raw['rows']
assert len(rows) == raw['criteria']['cycles'] == 12
assert raw['errors'] == raw['httpFailures'] == raw['outsideRequests'] == []
assert raw['cleanup'] == {'browserClosed': True, 'serverClosed': True}
for row in rows:
    assert row['settled']['resources'] == {'geometries': 0, 'textures': 0}
    for key in ('voices', 'physical', 'emitters', 'owners'):
        assert row['settled']['audio'][key] == 0
    assert row['entry']['music']['track'].endswith('/1.adp.wav')
    assert row['settled']['music']['track'].endswith('/101.adp.wav')
    assert row['settled']['music']['paused'] is False
    assert row['settled']['music']['time'] > 0
assert len(set(row['settled']['audio']['buffers'] for row in rows)) == 1
tracks = [int(row['url'].split('/')[-1].split('.')[0]) for row in raw['requestFailures']]
assert tracks == [80, 100] + [1, 101] * 11 + [1]
assert all(row['error'] == 'net::ERR_ABORTED' for row in raw['requestFailures'])
assert review['independentPostRunCopyCheck']['allHashesMatch']
assert review['independentPostRunCopyCheck']['fileCount'] == raw['copiedFileCount'] == 2931
assert review['assessmentIndependentlyRecomputed'] == raw['assessment']
a, c = raw['assessment'], raw['criteria']
assert a['warmHeapRange'] <= max(2 * 1024 * 1024, a['warmHeapMedian'] * .1)
assert a['warmHeapSlopePerCycle'] <= c['postGcHeapSlopeBytesPerCycle']
assert a['domNodeRange'] <= c['postGcDomNodeRange']
assert a['listenerRange'] <= c['postGcListenerRange']
# Only successive callback timestamps form actual rAF intervals. The first
# recorded delta uses performance.now() and may be negative by less than 1 ms.
timings = []
for row in rows:
    intervals = sorted(row['frames']['intervals'][1:])
    assert all(v > 0 for v in intervals)
    timings.append({'cycle': row['cycle'], 'successiveIntervalCount': len(intervals),
                    'meanMilliseconds': statistics.mean(intervals),
                    'p95Milliseconds': intervals[math.ceil(len(intervals) * .95) - 1],
                    'maxMilliseconds': max(intervals)})
report = {
    'reviewedAt': datetime.now(timezone.utc).isoformat(),
    'scope': 'Offline adjudication of retained run; no browser or test repetition.',
    'rawReport': str(raw_path), 'rawReportSha256': sha(raw_path), 'rawPassed': False,
    'independentReview': str(review_path), 'independentReviewSha256': sha(review_path),
    'executedToolSha256Verified': True, 'bundle': raw['bundle'],
    'bundleSha256': raw['bundleSha256'], 'declaredResourceCriteriaPassed': True,
    'standaloneCopiedSiteEvidenceAccepted': True,
    'requestClassification': review['requestClassification'],
    'assessment': a, 'successiveCallbackTiming': timings,
    'limits': review['limits'] + [
        'Count/elapsed rAF estimates include the first callback; interval statistics here exclude its mixed-clock delta.',
        'Only the observed 562 unique requests establish runtime independence for this flow, not every unvisited level.',
    ],
}
with output.open('x') as f:
    json.dump(report, f, indent=2)
    f.write('\n')
print(json.dumps({'output': str(output), 'resourceCriteriaPassed': True,
                  'rawPassed': False, 'timingCycles': len(timings)}))
