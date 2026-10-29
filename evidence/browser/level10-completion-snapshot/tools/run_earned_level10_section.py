"""One actual Level10 pause, one bounded prediction, then ordinary keys only on success."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
os.chdir(ROOT)
a = argparse.ArgumentParser(description=__doc__)
a.add_argument('before')
a.add_argument('route')
a.add_argument('after')
a.add_argument('--reuse-before', action='store_true')
args = a.parse_args()
label = 'earned-level10-course1-crp'
for name in (args.before, args.after):
    if not re.fullmatch('[a-z0-9-]+', name):
        a.error('Fresh lowercase observation identifiers required')
route_path = Path(args.route)
route = json.loads(route_path.read_text())
tag = route['tag']
if not re.fullmatch('[a-z0-9-]+', tag) or args.before == args.after:
    a.error('Unique route tag and distinct before/after required')
base = Path('evidence/browser')
receipt = base / f'{label}-{args.before}-{tag}-step.json'
if receipt.exists():
    raise SystemExit('Refusing to overwrite retained receipt')
record = {'scope': __doc__, 'label': label, 'route': args.route, 'commands': []}
env = {**os.environ, 'KAO_EXPECT_BUNDLE': 'index-CRP2wjzP.js'}

def save():
    receipt.write_text(json.dumps(record, indent=2) + '\n')

def command(argv, suffix):
    log = base / f'{label}-{args.before}-{tag}-{suffix}.log'
    with log.open('x') as out:
        result = subprocess.run(argv, env=env, stdout=out, stderr=subprocess.STDOUT)
    record['commands'].append({'arguments': argv, 'exitCode': result.returncode, 'log': str(log)})
    save()
    return result.returncode

def capture(name, reuse=False):
    if command(['node', 'tools/capture_owned_scene_handle.mjs', label, 'level.10'], name + '-handle'):
        raise RuntimeError('Owned paused-scene capture failed')
    path = base / f'level10-course1-crp-{name}-context.json'
    if not reuse:
        if command(['node', 'tools/capture_level10_context.mjs', label, name], name + '-context'):
            raise RuntimeError('Actual context capture failed')
    context = json.loads(path.read_text())
    actual = json.loads(Path(f'.local/reference/{label}/scene-scopes.json').read_text())['observation']
    if context['before'] != context['after'] or context['bundle'] != 'index-CRP2wjzP.js' or any(actual[k] != context['before'][k] for k in ['tick', 'mode', 'scene', 'state']):
        raise RuntimeError('Actual pause differs from context')
    record[name] = {'tick': actual['tick'], 'state': actual['state'], 'context': str(path)}
    save()

try:
    capture(args.before, args.reuse_before)
    model = base / f'level10-continuation-course1-crp-{args.before}-{tag}-CRP2wjzP.json'
    if model.exists():
        raise RuntimeError('Refusing to overwrite or silently reuse a prediction')
    if command(['python3', 'tools/run_frozen_planner.py', '--bundle', 'index-CRP2wjzP.js', 'tools/plan_level10_route.mjs', str(ROOT / '.local/reference/validated-CRP2wjzP-site/assets'), args.before, args.route], 'model'):
        raise RuntimeError('Detached model execution failed')
    predicted = json.loads(model.read_text())
    record['model'] = {'path': str(model), 'result': predicted['result']}
    if not predicted['result']['ok']:
        record['result'] = 'Prediction rejected; actual pause unchanged'
        save()
        print(json.dumps({'receipt': str(receipt), 'result': record['result'], 'model': predicted['result']}, indent=2))
        sys.exit(2)
    live_route = base / f'{label}-{args.before}-{tag}-live-route.json'
    route.update(sourceModel=str(model), sourceModelSha256=hashlib.sha256(model.read_bytes()).hexdigest(), startTick=predicted['actualStart']['tick'], expectedStart=predicted['actualStart'])
    with live_route.open('x') as out:
        json.dump(route, out, indent=2)
        out.write('\n')
    live_tag = args.before + '-' + tag
    status = command(['node', 'tools/drive_level10_route.mjs', label, str(live_route), live_tag], 'live')
    observed = json.loads((base / f'{label}-{live_tag}-vehicle-route.json').read_text())
    record['live'] = {k: observed.get(k) for k in ['success', 'reason', 'after']}
    after = observed.get('after', {})
    if after.get('mode') == 'paused' and after.get('scene') == 'level.10' and after.get('state', {}).get('health', 0) > 0:
        capture(args.after)
    record['result'] = 'Observed route passed' if status == 0 and observed.get('success') else 'Observed route stopped; no automatic retry'
    save()
    print(json.dumps({'receipt': str(receipt), 'result': record['result'], 'after': after.get('state')}, indent=2))
    sys.exit(status)
except Exception as error:
    record['error'] = str(error)
    save()
    raise
