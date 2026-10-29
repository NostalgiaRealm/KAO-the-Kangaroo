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
from level11_model_cadences import parse_model_cadences, model_paths, predictions_pass
from level11_exit_admission import admit_expected_exit_files

ROOT = Path(__file__).resolve().parents[1]
os.chdir(ROOT)
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('label')
parser.add_argument('before')
parser.add_argument('route')
parser.add_argument('section')
parser.add_argument('after')
parser.add_argument('--bundle', choices=['index-CRP2wjzP.js','index-D7-wt8RR.js','index-CcNev4b6.js'], required=True)
parser.add_argument('--reuse-before', action='store_true', help='Reuse the preceding actual capture only after verifying the live pause is unchanged')
parser.add_argument('--model-cadences', type=parse_model_cadences, default=[5], help='Require every requested detached cadence prediction to pass; default5, e.g.5,10. Sensitivity screen only.')
parser.add_argument('--expect-original-exit', action='store_true', help='Admit only the exact shipped Level11 finish request for a bounded ordinary exit attempt. Does not declare live success or completion.')
args = parser.parse_args()
if not re.fullmatch(r'earned-level11-[a-zA-Z0-9_-]+', args.label):
    parser.error('Owned earned Level11 label required')
if any(not re.fullmatch(r'[a-z0-9-]+', value) for value in (args.before, args.after, args.section)):
    parser.error('Observation and section names must be lowercase identifiers')
if args.before == args.after:
    parser.error('Distinct before/after observations required')
tag = args.bundle[6:-3]
stem = args.label.removeprefix('earned-')
env = {**os.environ, 'KAO_EXPECT_BUNDLE': args.bundle, 'KAO_LEVEL11_RUN_LABEL': args.label}
receipt = Path(f'evidence/browser/{args.label}-{args.before}-{args.section}-step.json')
if receipt.exists():
    raise SystemExit('Refusing to overwrite section receipt')
record = {'scope': 'Detached cadence predictions from one actual pause, followed only if every requested prediction passes by ordinary trusted input. Cadence sensitivity is not a guarantee of live input delivery. No live state/storage writes and no automatic retry.',
          'label': args.label, 'bundle': args.bundle, 'route': args.route, 'section': args.section, 'modelCadences': args.model_cadences, 'models': [], 'commands': []}
record['expectOriginalExit'] = args.expect_original_exit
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
        if execute(['node', 'tools/capture_owned_scene_handle.mjs', args.label, 'level.11'], f'{prefix}-{args.section}-reuse-handle.log'):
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
        ['node', 'tools/capture_owned_scene_handle.mjs', args.label, 'level.11'],
        ['node', '.local/reference/read-scene-snapshot.mjs', f'{stem}-{observation}-state', args.label, '[-1200,18000,-5000,1000]'],
        ['node', '.local/reference/read-planning-state.mjs', args.label, f'{stem}-{observation}-planning-state'],
        ['node', 'tools/capture_level11_context.mjs', args.label, observation],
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
    plans = [(cadence, model_paths(args.label, args.before, args.section, args.bundle, cadence)) for cadence in args.model_cadences]
    for cadence, paths in plans:
        if any(Path(file).exists() for file in paths.values()):
            raise RuntimeError(f'Refusing to reuse existing cadence{cadence} model outcome or log')
    for cadence, paths in plans:
        command = ['python3', 'tools/run_frozen_planner.py', '--bundle', args.bundle, 'tools/plan_level11_continuation.mjs',
                   str(ROOT / f'.local/reference/validated-{tag}-site/assets'), args.before, args.route, args.section, str(cadence)]
        status = execute(command, paths['log'])
        outcome = {'cadence': cadence, **paths, 'exitCode': status}
        record['models'].append(outcome)
        if status == 0:
            predicted = json.loads(Path(paths['path']).read_text())
            if predicted.get('cadence') != cadence:
                raise RuntimeError('Detached model cadence does not match request; no route sent')
            outcome['result'] = predicted['result']
            if args.expect_original_exit:
                outcome['expectedExitAdmission'] = admit_expected_exit_files(predicted,
                    route_file=args.route, context_file=f'evidence/browser/{stem}-{args.before}-context.json',
                    scene_file=str(ROOT / f'.local/reference/validated-{tag}-site/assets/scenes/level.11.json'),
                    section=args.section, bundle=args.bundle)
            if cadence == 5:
                record['model'] = {'path': paths['path'], 'result': predicted['result']}
        save()
    admitted = (len(record['models']) == len(args.model_cadences) and
                all(item.get('exitCode') == 0 and item.get('expectedExitAdmission', {}).get('admitted') is True for item in record['models'])) if args.expect_original_exit else predictions_pass(args.model_cadences, record['models'])
    if not admitted:
        record['result'] = 'At least one prediction rejected or failed; actual pause unchanged'
        save()
        print(json.dumps({'receipt': str(receipt), 'result': record['result'], 'models': record['models']}, indent=2))
        sys.exit(2)
    live = Path(f'evidence/browser/{args.label}-{args.section}-{args.before}-continuous.json')
    if live.exists():
        raise RuntimeError('Refusing to overwrite live route evidence')
    status = execute(['node', 'tools/drive_continuous_playthrough.mjs', args.label, args.route, args.section, args.before] + (['--expect-original-exit', str(receipt)] if args.expect_original_exit else []),
                     f'evidence/browser/{stem}-{args.before}-{args.section}-live.log')
    observed = json.loads(live.read_text())
    record['live'] = {'path': str(live), 'success': observed.get('success'), 'reason': observed.get('reason'), 'after': observed.get('after')}
    if args.expect_original_exit:
        record['live']['exitObservation'] = observed.get('exitObservation')
    after = observed.get('after', {})
    if after.get('mode') == 'paused' and after.get('scene') == 'level.11' and after.get('state', {}).get('health', 0) > 0:
        capture(args.after)
    record['result'] = 'Observed route passed' if status == 0 and observed.get('success') else 'Observed route stopped; no automatic retry'
    if args.expect_original_exit:
        record['result'] = 'Exit attempt ended; inspect retained live observations and independently capture actual world map/named save. No completion claim.'
    save()
    print(json.dumps({'receipt': str(receipt), 'result': record['result'], 'after': after}, indent=2))
    sys.exit(status)
except Exception as error:
    record['error'] = str(error)
    save()
    raise
