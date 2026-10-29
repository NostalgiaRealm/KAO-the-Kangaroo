"""Capture one actual pause, predict one route, then send only ordinary keys.

Does not create a browser, edit storage, restore live state or retry a failure.
Each invocation is a new explicitly named section with retained evidence.
"""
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
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('label')
parser.add_argument('before')
parser.add_argument('route')
parser.add_argument('section')
parser.add_argument('after')
parser.add_argument('--bundle', choices=['index-BJtlFwMf.js', 'index-CRP2wjzP.js'], required=True)
parser.add_argument('--reuse-before', action='store_true', help='Reuse the preceding actual capture only after verifying the live pause is unchanged')
args = parser.parse_args()
if not re.fullmatch(r'earned-level09-[a-zA-Z0-9_-]+', args.label):
    parser.error('Owned earned Level09 label required')
if any(not re.fullmatch(r'[a-z0-9-]+', value) for value in (args.before, args.after, args.section)):
    parser.error('Observation and section names must be lowercase identifiers')
if args.before == args.after:
    parser.error('Distinct before/after observations required')
tag = args.bundle[6:-3]
stem = args.label.removeprefix('earned-')
env = {**os.environ, 'KAO_EXPECT_BUNDLE': args.bundle, 'KAO_LEVEL09_RUN_LABEL': args.label}
receipt = Path(f'evidence/browser/{args.label}-{args.before}-{args.section}-step.json')
if receipt.exists():
    raise SystemExit('Refusing to overwrite section receipt')
record = {'scope': 'One detached prediction from a fresh actual pause, followed only on success by ordinary trusted input. No live state/storage writes and no automatic retry.',
          'label': args.label, 'bundle': args.bundle, 'route': args.route, 'section': args.section, 'commands': []}
def save():
    receipt.write_text(json.dumps(record, indent=2) + '\n')
def execute(command, log):
    log = Path(log)
    if log.exists():
        raise RuntimeError(f'Refusing to overwrite log: {log}')
    with log.open('x') as stream:
        result = subprocess.run(command, env=env, stdout=stream, stderr=subprocess.STDOUT)
    record['commands'].append({'arguments': command, 'exitCode': result.returncode, 'log': str(log)})
    save()
    return result.returncode
def capture(observation, reuse=False):
    prefix = f'evidence/browser/{stem}-{observation}'
    if reuse:
        context = json.loads(Path(prefix + '-context.json').read_text())
        if context['bundle'] != args.bundle or context['label'] != args.label or context['before'] != context['after']:
            raise RuntimeError('Saved before-context provenance mismatch')
        if execute(['node', 'tools/capture_owned_scene_handle.mjs', args.label, 'level.09'], f'{prefix}-reuse-handle.log'):
            raise RuntimeError('Actual pause verification failed')
        current = json.loads(Path(f'.local/reference/{args.label}/scene-scopes.json').read_text())['observation']
        before = context['before']
        if any(current[key] != before[key] for key in ('tick', 'mode', 'scene', 'state')):
            raise RuntimeError('Actual pause differs from saved capture; no route sent')
        record[observation] = {'reusedUnchangedActualCapture': True, 'tick': current['tick'], 'before': before}
        save()
        return
    for suffix in ('-state.json', '-planning-state.json', '-context.json'):
        if Path(prefix + suffix).exists():
            raise RuntimeError('Refusing to overwrite an actual observation')
    commands = [
        ['node', 'tools/capture_owned_scene_handle.mjs', args.label, 'level.09'],
        ['node', '.local/reference/read-scene-snapshot.mjs', f'{stem}-{observation}-state', args.label, '[-6000,6000,-6000,8000]'],
        ['node', '.local/reference/read-planning-state.mjs', args.label, f'{stem}-{observation}-planning-state'],
        ['node', 'tools/capture_level09_context.mjs', args.label, observation],
    ]
    for index, command in enumerate(commands):
        if execute(command, f'{prefix}-capture{index}.log'):
            raise RuntimeError('Read-only actual capture failed; no route sent')
    context = json.loads(Path(prefix + '-context.json').read_text())
    if context['before'] != context['after']:
        raise RuntimeError('Actual state changed during capture')
    record[observation] = {k: context[k] for k in ('bundle', 'tick', 'before')}
    save()

try:
    capture(args.before, reuse=args.reuse_before)
    model_prefix = '' if args.label == 'earned-level09-course1' else stem.removeprefix('level09-') + '-'
    model = Path(f'evidence/browser/level09-continuation-{model_prefix}{args.before}-{args.section}-{tag}.json')
    if model.exists():
        raise RuntimeError('Refusing to reuse existing model outcome')
    command = ['python3', 'tools/run_frozen_planner.py', '--bundle', args.bundle, 'tools/plan_level09_continuation.mjs',
               str(ROOT / f'.local/reference/validated-{tag}-site/assets'), args.before, args.route, args.section]
    if execute(command, f'evidence/browser/{stem}-{args.before}-{args.section}-model.log'):
        raise RuntimeError('Detached model execution failed; no route sent')
    predicted = json.loads(model.read_text())
    record['model'] = {'path': str(model), 'result': predicted['result']}
    if not predicted['result']['ok']:
        record['result'] = 'Prediction rejected; actual pause unchanged'
        save()
        print(json.dumps({'receipt': str(receipt), 'result': record['result'], 'model': predicted['result']}, indent=2))
        sys.exit(2)
    live = Path(f'evidence/browser/{args.label}-{args.section}-{args.before}-continuous.json')
    if live.exists():
        raise RuntimeError('Refusing to overwrite live route evidence')
    status = execute(['node', 'tools/drive_continuous_playthrough.mjs', args.label, args.route, args.section, args.before],
                     f'evidence/browser/{stem}-{args.before}-{args.section}-live.log')
    observed = json.loads(live.read_text())
    record['live'] = {'path': str(live), 'success': observed.get('success'), 'reason': observed.get('reason'), 'after': observed.get('after')}
    after = observed.get('after', {})
    if after.get('mode') == 'paused' and after.get('scene') == 'level.09' and after.get('state', {}).get('health', 0) > 0:
        capture(args.after)
    record['result'] = 'Observed route passed' if status == 0 and observed.get('success') else 'Observed route stopped; no automatic retry'
    save()
    print(json.dumps({'receipt': str(receipt), 'result': record['result'], 'after': after}, indent=2))
    sys.exit(status)
except Exception as error:
    record['error'] = str(error)
    save()
    raise
