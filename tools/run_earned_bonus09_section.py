"""Predict one Bonus09 section from an actual pause, then use ordinary keys.

No browser creation, runtime restoration, storage writes or automatic retry.
Historical route templates are copied with explicit current-context provenance.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[1]
os.chdir(ROOT)
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('label')
parser.add_argument('before')
parser.add_argument('route')
parser.add_argument('after')
parser.add_argument('--bundle', choices=['index-BJtlFwMf.js', 'index-CRP2wjzP.js'], required=True)
parser.add_argument('--reuse-before', action='store_true')
args = parser.parse_args()
if not re.fullmatch(r'earned-level09-[a-zA-Z0-9_-]+', args.label):
    parser.error('Expected owned earned Level09 label')
if any(not re.fullmatch(r'[a-z0-9-]+', v) for v in (args.before, args.after)) or args.before == args.after:
    parser.error('Expected distinct lowercase observation names')
stem = 'bonus09-' + args.label.removeprefix('earned-')
tag = args.bundle[6:-3]
section = args.before + '-to-' + args.after
prefix = f'evidence/browser/{stem}-{section}'
receipt = Path(prefix + '-step.json')
if receipt.exists():
    raise SystemExit('Refusing to overwrite step receipt')
env = {**os.environ, 'KAO_EXPECT_BUNDLE': args.bundle}
record = {'scope': __doc__, 'label': args.label, 'bundle': args.bundle, 'template': args.route, 'commands': []}

def save():
    receipt.write_text(json.dumps(record, indent=2) + '\n')

def execute(command, log):
    with Path(log).open('x') as stream:
        status = subprocess.run(command, env=env, stdout=stream, stderr=subprocess.STDOUT).returncode
    record['commands'].append({'arguments': command, 'log': log, 'exitCode': status})
    save()
    return status

def capture(name, reuse=False):
    p = f'evidence/browser/{stem}-{name}'
    if execute(['node', 'tools/capture_owned_scene_handle.mjs', args.label, 'bonus.09'], p + ('-reuse' if reuse else '') + '-handle.log'):
        raise RuntimeError('Scene handle capture failed')
    if reuse:
        context = json.loads(Path(p + '-context.json').read_text())
        current = json.loads(Path(f'.local/reference/{args.label}/scene-scopes.json').read_text())['observation']
        if context['label'] != args.label or context['bundle'] != args.bundle or context['before'] != context['after']:
            raise RuntimeError('Saved context provenance mismatch')
        if any(current[k] != context['before'][k] for k in ('tick', 'mode', 'scene', 'state')):
            raise RuntimeError('Actual pause changed; no input sent')
    else:
        if any(Path(p + s).exists() for s in ('-state.json', '-planning-state.json', '-context.json')):
            raise RuntimeError('Refusing to overwrite actual observations')
        commands = [
            ['node', '.local/reference/read-scene-snapshot.mjs', f'{stem}-{name}-state', args.label, '[-8000,8000,-8000,8000]'],
            ['node', '.local/reference/read-planning-state.mjs', args.label, f'{stem}-{name}-planning-state'],
            ['node', 'tools/capture_bonus09_context.mjs', args.label, name],
        ]
        for i, command in enumerate(commands):
            if execute(command, p + f'-capture{i}.log'):
                raise RuntimeError('Actual capture failed')
        context = json.loads(Path(p + '-context.json').read_text())
        if context['before'] != context['after']:
            raise RuntimeError('Capture changed during observation')
    record[name] = {'tick': context['tick'], 'state': context['before']['state'], 'context': p + '-context.json'}
    save()
    return p

try:
    before = capture(args.before, args.reuse_before)
    route_bytes = Path(args.route).read_bytes()
    route = json.loads(route_bytes)
    if route['scene'] != 'bonus.09' or len(route['sections']) != 1:
        raise RuntimeError('Expected one Bonus09 template section')
    steps = next(iter(route['sections'].values()))
    route['sections'] = {'collection': steps}
    route['sourceBundle'] = args.bundle
    route['scope'] = 'Copied ordinary-input route, evaluated from this actual paused context on the explicitly selected frozen bundle. No live state writes.'
    route['templateProvenance'] = {'path': args.route, 'sha256': hashlib.sha256(route_bytes).hexdigest()}
    if 'detachedContext' in route:
        route['detachedContext']['context'] = before + '-context.json'
    prepared = Path(prefix + '-route.json')
    with prepared.open('x') as stream:
        json.dump(route, stream, indent=2)
    model_suffix = args.label.removeprefix('earned-level09-') + '-' + section
    model = Path(f'evidence/browser/bonus09-collection-{model_suffix}-{tag}.json')
    if model.exists():
        raise RuntimeError('Refusing to overwrite model')
    command = ['python3', 'tools/run_frozen_planner.py', '--bundle', args.bundle, 'tools/plan_bonus09_collection.mjs',
               str(ROOT / f'.local/reference/validated-{tag}-site/assets'), str(prepared), model_suffix,
               str(len(steps) - 1), before + '-context.json', before + '-state.json', before + '-planning-state.json']
    if execute(command, prefix + '-model.log'):
        raise RuntimeError('Detached prediction failed to execute')
    result = json.loads(model.read_text())['result']
    record['model'] = {'path': str(model), 'result': result}
    if not result['boundedPrefixComplete'] or result['maximumFall'] or result['minimumHealth'] < record[args.before]['state']['health']:
        record['result'] = 'Prediction rejected; no ordinary input sent'
        save()
        print(json.dumps({'receipt': str(receipt), 'result': record['result'], 'prediction': result}, indent=2))
        raise SystemExit(2)
    live = Path(f'evidence/browser/{args.label}-collection-{section}-continuous.json')
    if live.exists():
        raise RuntimeError('Refusing to overwrite live report')
    status = execute(['node', 'tools/drive_continuous_playthrough.mjs', args.label, str(prepared), 'collection', section], prefix + '-live.log')
    observed = json.loads(live.read_text())
    record['live'] = {'path': str(live), 'success': observed.get('success'), 'reason': observed.get('reason'), 'after': observed.get('after')}
    after = observed.get('after', {})
    if after.get('mode') == 'paused' and after.get('scene') == 'bonus.09' and after.get('state', {}).get('health', 0) > 0:
        captured = capture(args.after)
        actual_items = json.loads(Path(captured + '-state.json').read_text())['pickups']
        required = {i for step in steps for i in step.get('coinIndices', [])}
        missing = sorted(required - {i['index'] for i in actual_items if i['collected']})
        record['missingRequiredCoins'] = missing
        if missing:
            status = 3
    record['result'] = 'Observed route and requested pickups passed' if status == 0 and observed.get('success') else 'Observed route stopped; no automatic retry'
    save()
    print(json.dumps({'receipt': str(receipt), 'result': record['result'], 'after': after, 'missingRequiredCoins': record.get('missingRequiredCoins')}, indent=2))
    raise SystemExit(status)
except Exception as error:
    record['error'] = str(error)
    save()
    raise
