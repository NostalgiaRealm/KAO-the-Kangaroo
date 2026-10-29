"""Supervised, bounded Level11 water crossings. Default is read-only dry run.

Execution delegates every input to the existing guarded section wrapper.
Never retries an actual movement, loads a checkpoint, or writes game state.
"""
import argparse
import hashlib
import json
import math
import os
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[1]
IDENTIFIER = re.compile(r'[a-z0-9-]+')


def require(condition, message):
    if not condition:
        raise ValueError(message)


def read_json(path):
    return json.loads(Path(path).read_text())


def section_route(crossing, key):
    return crossing.get('jumpRoute', crossing['route']) if key == 'jumpSection' else crossing['route']


def validate_plan(plan, root=ROOT):
    require(plan.get('schema') == 'kao-level11-waterchain-v1', 'Wrong plan schema')
    require(re.fullmatch(r'earned-level11-[a-zA-Z0-9_-]+', plan.get('label', '')), 'Invalid owned label')
    require(plan.get('bundle') in ['index-D7-wt8RR.js', 'index-CcNev4b6.js'] and plan.get('modelCadences') == [5, 10], 'Reviewed exact Level11 bundle and cadences5,10 required')
    require(set(plan.get('chains', {})) == {'first', 'second', 'upper'}, 'Three explicit chains required')
    for name, crossings in plan['chains'].items():
        require(bool(crossings), 'Empty chain')
        for index, crossing in enumerate(crossings):
            require(re.fullmatch(r'pal\d+', crossing['source']), 'Invalid source platform')
            require(crossing['target'] == 'bank' or re.fullmatch(r'pal\d+', crossing['target']), 'Invalid target platform')
            for key in ['sourceOwner', 'targetOwner']:
                require(type(crossing[key]) is int and crossing[key] > 0, 'Invalid owner')
            if index:
                prior = crossings[index - 1]
                require(prior['target'] == crossing['source'] and prior['targetOwner'] == crossing['sourceOwner'], 'Broken explicit ownership chain')
            routes = {}
            for prefix in ['route'] + (['jumpRoute'] if 'jumpRoute' in crossing else []):
                file = crossing[prefix]
                require(re.fullmatch(r'tools/routes/level11-[a-z0-9-]+\.json', file), 'Unsafe route path')
                raw = (root / file).read_bytes()
                require(hashlib.sha256(raw).hexdigest() == crossing[prefix + 'Sha256'], 'Route changed; review plan again')
                routes[file] = json.loads(raw)
                require(routes[file]['scene'] == 'level.11', 'Wrong route scene')
            for key, owner in [('edgeSection', crossing['sourceOwner']), ('jumpSection', crossing['targetOwner'])]:
                route = routes[section_route(crossing, key)]
                section = crossing[key]
                require(IDENTIFIER.fullmatch(section), 'Invalid section')
                commands = route['sections'][section]
                require(commands[-1].get('pauseAfter') is True, 'Section must end in ordinary Pause')
                require(route['reviewExpectations'][section]['groundObject'] == owner, 'Route owner differs from plan')
            jump_route = routes[section_route(crossing, 'jumpSection')]
            jumps = [s for s in jump_route['sections'][crossing['jumpSection']] if s.get('jump')]
            require(len(jumps) == 1 and jumps[0].get('land') is True, 'One grounded jump required')
            if crossing['target'] == 'bank':
                require(jumps[0]['jumpTicks'] == 60 and math.isfinite(crossing['staticTargetY']), 'Static bank requires60-tick jump and floorY')
                require(jumps[0].get('settleOnLanding') is True and jumps[0].get('landingOwner') == crossing['targetOwner'], 'Static bank requires settled exact owner')
                if name == 'upper':
                    require(jump_route['driverContract']['minimumY'] == -305, 'Upper bank must retain its stricter floor guard')
            else:
                require(jumps[0]['jumpTicks'] == 90 and jumps[0].get('settleOnLanding') is True and jumps[0].get('landingOwner') == crossing['targetOwner'], 'Moving jump requires90 ticks, settling and exact owner')
    return plan


def select_crossings(plan, chain, start, maximum):
    crossings = plan['chains'][chain]
    indexes = [i for i, crossing in enumerate(crossings) if crossing['source'] == start]
    require(len(indexes) == 1 and 1 <= maximum <= 12, 'Explicit start and bounded crossing count required')
    return crossings[indexes[0]:indexes[0] + maximum]


def validate_endpoint(observation, owner):
    state = observation.get('state') or {}
    require(observation.get('mode') == 'paused' and observation.get('scene') == 'level.11', 'Actual endpoint is not paused Level11')
    require(observation.get('grounded') is True and observation.get('groundObject') == owner, 'Actual endpoint support differs')
    require(all(isinstance(state.get(k), (int, float)) and math.isfinite(state[k]) for k in ['x', 'y', 'z', 'health']), 'Invalid actual pose/health')
    require(state['health'] > 0 and state.get('fallTicks') == 0 and state.get('deathTicks') == 0, 'Actual death/fall cannot continue')
    return observation


def model_only_rejection(receipt, before):
    """Only an ordinary rejected prediction may lead to the next phase guess."""
    models = receipt.get('models', [])
    return (receipt.get('result') == 'At least one prediction rejected or failed; actual pause unchanged'
            and receipt.get(before, {}).get('reusedUnchangedActualCapture') is True
            and receipt.get(before, {}).get('before', {}).get('mode') == 'paused'
            and receipt.get('modelCadences') == [5, 10]
            and [m.get('cadence') for m in models] == [5, 10]
            and all(m.get('exitCode') == 0 and type(m.get('result', {}).get('ok')) is bool for m in models)
            and any(m['result']['ok'] is False for m in models)
            and 'live' not in receipt and 'error' not in receipt
            and not any('tools/drive_continuous_playthrough.mjs' in c.get('arguments', []) for c in receipt.get('commands', [])))


def actual_capture(label, tag, owner, bundle='index-D7-wt8RR.js'):
    prefix = ROOT / 'evidence/browser' / f'{label.removeprefix("earned-")}-{tag}'
    context, state = read_json(str(prefix) + '-context.json'), read_json(str(prefix) + '-state.json')
    require(context['label'] == label and context['bundle'] == bundle, 'Capture provenance differs')
    require(context['before'] == context['after'] and context['tick'] == state['tick'], 'Capture changed or tick mismatch')
    physics = state['playerPhysics']
    observation = {**context['before'], 'grounded': physics['grounded'], 'groundObject': physics['groundObject']}
    require(observation['state'] == state['state'], 'Capture public state differs')
    return validate_endpoint(observation, owner)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('plan')
    parser.add_argument('--chain', choices=['first', 'second', 'upper'], required=True)
    parser.add_argument('--start', required=True, help='Explicit source, e.g.pal7; no automatic bank-to-next-chain traversal')
    parser.add_argument('--before', required=True, help='Existing actual paused capture tag')
    parser.add_argument('--run-id', required=True, help='New unique lowercase evidence tag')
    parser.add_argument('--max-crossings', type=int, default=1)
    parser.add_argument('--phase-candidates', type=int, choices=[1, 2, 3], default=1)
    parser.add_argument('--execute', action='store_true', help='Explicitly run guarded ordinary input; default validates only')
    args = parser.parse_args()
    os.chdir(ROOT)
    for value in [args.before, args.run_id]:
        require(IDENTIFIER.fullmatch(value), 'Invalid observation/run identifier')
    plan = validate_plan(read_json(args.plan))
    selected = select_crossings(plan, args.chain, args.start, args.max_crossings)
    progress_path = Path(f'evidence/browser/{plan["label"]}-{args.run_id}-waterchain-progress.json')
    require(not progress_path.exists(), 'Refusing existing runner progress')
    # Unique evidence namespace prevents a later after-capture collision from
    # being discovered only after an actual movement has already happened.
    for directory in ['evidence/browser', 'evidence/native/level11-rest', 'tools/routes']:
        require(not list(Path(directory).glob(f'*{args.run_id}*')), 'Run identifier already appears in retained output paths')
    if not args.execute:
        print(json.dumps({'dryRun': True, 'label': plan['label'], 'bundle': plan['bundle'], 'before': args.before,
                          'crossings': selected, 'phaseCandidates': args.phase_candidates, 'progress': str(progress_path),
                          'scope': 'Static plan/route/hash validation only; actual pause and path availability are checked again during execution.'}, indent=2))
        return 0
    record = {'scope': 'Supervised wrapper orchestration; ordinary inputs only, no actual retry or checkpoint/state writes.',
              'plan': args.plan, 'planSha256': hashlib.sha256(Path(args.plan).read_bytes()).hexdigest(),
              'label': plan['label'], 'bundle': plan['bundle'], 'crossings': selected, 'steps': [], 'currentObservation': args.before}
    with progress_path.open('x') as stream:
        json.dump(record, stream, indent=2)
    def save():
        progress_path.write_text(json.dumps(record, indent=2) + '\n')
    def run(command, log):
        with Path(log).open('x') as stream:
            status = subprocess.run(command, stdout=stream, stderr=subprocess.STDOUT,
                                    env={**os.environ, 'KAO_LEVEL11_RUN_STEM': plan['label'].removeprefix('earned-'), 'KAO_EXPECT_BUNDLE': plan['bundle']}).returncode
        return status
    def wrapper(before, route, section, after, owner):
        receipt_file = Path(f'evidence/browser/{plan["label"]}-{before}-{section}-step.json')
        require(not receipt_file.exists(), 'Refusing existing wrapper receipt')
        log = f'evidence/browser/{plan["label"]}-{args.run_id}-{section}-wrapper.log'
        command = ['python3', 'tools/run_earned_level11_section.py', plan['label'], before, route, section, after,
                   '--bundle', plan['bundle'], '--reuse-before', '--model-cadences', '5,10']
        status = run(command, log)
        receipt = read_json(receipt_file)
        record['steps'].append({'receipt': str(receipt_file), 'log': log, 'exitCode': status, 'result': receipt.get('result')})
        save()
        if status == 0:
            require(receipt.get('result') == 'Observed route passed' and receipt.get('live', {}).get('success') is True, 'Wrapper did not record actual success')
            validate_endpoint(receipt['live']['after'], owner)
            endpoint = actual_capture(plan['label'], after, owner, plan['bundle'])
            require(all(endpoint[k] == receipt['live']['after'][k] for k in ['tick', 'mode', 'scene', 'state', 'grounded', 'groundObject']), 'Post-wrapper pause differs from actual receipt')
            record['currentObservation'] = after
            record['actualEndpoint'] = endpoint
            save()
            return True
        if status == 2 and model_only_rejection(receipt, before):
            return False
        raise RuntimeError('Actual route or tool failed; stop with no automatic retry')
    try:
        before = args.before
        for crossing in selected:
            actual_capture(plan['label'], before, crossing['sourceOwner'], plan['bundle'])
            identity = f'{args.run_id}-{crossing["source"]}-{crossing["target"]}'
            edge, landed = identity + '-edge', identity + '-land'
            if not wrapper(before, crossing['route'], crossing['edgeSection'], edge, crossing['sourceOwner']):
                raise RuntimeError('Edge prediction rejected; stop before input')
            phase_log = f'evidence/browser/{plan["label"]}-{identity}-phase.log'
            command = ['node', 'tools/plan_level11_phase_wait.mjs', edge, str(crossing['sourceOwner']), str(crossing['targetOwner']), section_route(crossing, 'jumpSection'), crossing['jumpSection']]
            if 'staticTargetY' in crossing:
                command.append(str(crossing['staticTargetY']))
            require(run(command, phase_log) == 0, 'Phase screen failed; actual edge remains paused')
            phase = json.loads(Path(phase_log).read_text().splitlines()[-1])
            require(phase['expectedGroundObject'] == crossing['targetOwner'] and re.fullmatch(r'tools/routes/level11-phase-[a-z0-9-]+\.json', phase['route']), 'Phase output owner/path differs')
            generated = read_json(phase['route'])
            sections = list(generated['sections'])
            require(sections and sections[0] == phase['section'], 'Phase order differs')
            success = False
            for section in sections[:args.phase_candidates]:
                require(IDENTIFIER.fullmatch(section), 'Unsafe generated section')
                # Wrapper re-verifies the same live pause before every prediction.
                # A second candidate is reached only after a proved model-only rejection.
                if wrapper(edge, phase['route'], section, landed, crossing['targetOwner']):
                    success = True
                    break
            require(success, 'All permitted phase predictions rejected; actual edge remains paused')
            before = landed
        record['result'] = 'Requested bounded crossings completed through observed ordinary input'
        save()
        print(json.dumps({'progress': str(progress_path), 'result': record['result'], 'actualEndpoint': record['actualEndpoint']}, indent=2))
        return 0
    except Exception as error:
        record['error'] = str(error)
        record['result'] = 'Stopped; no automatic actual retry, load or restart'
        save()
        raise


if __name__ == '__main__':
    raise SystemExit(main())
