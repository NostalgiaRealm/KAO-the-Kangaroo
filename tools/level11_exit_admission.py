"""Fail-closed, CPU-only admission for the shipped Level11 finish request.

This never changes prediction.result.ok and never establishes earned completion.
The caller must retain actual keyboard/transition observations and map/save proof.
"""
import hashlib
import json
from pathlib import Path
import re

FINISH_MIN = [17104.0, -82.0114974975586, -3600.0]
FINISH_MAX = [17232.0, 607.988525390625, -3472.0]
FINISH_RULE = 'z_zone_finish.bInside (c_Denis) -> \\\nz_zone_finish.vEnable(F),\\\nvNext ("statek.24"):5'
CONTRACT = {'scene': 'level.11', 'zone': 'zone_finish', 'kind': 'next', 'target': 'statek.24'}


def admit_expected_exit(prediction, *, route, context, scene, section, bundle):
    """Validate supplied detached records; file provenance is checked separately."""
    def require(condition, message):
        if not condition:
            raise ValueError('Level11 exit admission: ' + message)

    require(route.get('expectedOriginalExit') == CONTRACT, 'explicit exact exit contract required')
    require(route.get('scene') == 'level.11' and scene.get('id') == 'level.11', 'wrong scene')
    require(prediction.get('bundle') == bundle == context.get('bundle'), 'bundle mismatch')
    require(prediction.get('section') == section and section in route.get('sections', {}), 'section mismatch')
    require(context.get('before') == context.get('after') and context.get('before', {}).get('mode') == 'paused', 'unchanged actual pause required')
    require(context['before'].get('scene') == 'level.11', 'actual pause must be Level11')
    require(prediction.get('start', {}).get('tick') == context.get('tick'), 'model start tick mismatch')
    require(FINISH_RULE in scene.get('scripts', {}).get('prog_run', ''), 'shipped finish rule differs')
    zones = [z for z in scene.get('zones', []) if z.get('name') == 'zone_finish']
    require(len(zones) == 1 and zones[0].get('min') == FINISH_MIN and zones[0].get('max') == FINISH_MAX, 'shipped finish volume differs')
    require(dict(context.get('events', {}).get('zones', [])).get('zone_finish', {}).get('enabled') is True, 'finish was not enabled at actual start')
    require(dict(prediction.get('finalWorld', {}).get('zones', [])).get('zone_finish', {}).get('enabled') is False, 'finish did not disable itself')
    result = prediction.get('result', {})
    require(result.get('ok') is False and result.get('stopReason') == 'scene transition request', 'expected request must be the sole stop reason')
    require(prediction.get('requests') == [{'kind': 'next', 'target': 'statek.24'}], 'unexpected or multiple requests')
    require(prediction.get('unsupported') == [] and prediction.get('pendingEnemies') == [], 'unsupported model state')
    end, start = result.get('end', {}), prediction.get('start', {})
    require(result.get('maximumFall') == 0 and end.get('fallTicks') == 0, 'fall occurred')
    require(result.get('minimumHealth', 0) > 0 and end.get('health', 0) > 0, 'death or missing health')
    require(route.get('driverContract', {}).get('stopOnDamage') is True and result['minimumHealth'] >= start.get('health', 101), 'strict no-damage exit required')
    p = end.get('position', {})
    require(all(isinstance(p.get(k), (float, int)) for k in ('x', 'y', 'z')), 'end position missing')
    require(all(lo <= value <= hi for lo, value, hi in zip(FINISH_MIN, [p['x'], p['y'] + 64, p['z']], FINISH_MAX)), 'end hero+64 point outside finish')
    require(0 < end.get('tick', 0) - start.get('tick', 0) <= 1000, 'unbounded exit approach')
    # Scope this exceptional admission to the terminal approach, not a full level
    # route whose unrelated failures could otherwise be hidden by a later exit.
    origin = start.get('position', {})
    require(16600 <= origin.get('x', 0) <= 17300 and -4000 <= origin.get('z', 0) <= -3400, 'start is not the final approach')
    steps = route['sections'][section]
    require(len(steps) == 2 and steps[0].get('kind') == 'walk' and steps[0].get('target') == [17168, -3536] and steps[0].get('land') is True, 'dedicated final walk required')
    require(not steps[0].get('jump') and not steps[0].get('attack') and 0 < steps[0].get('radius', 0) <= 12 and 0 < steps[0].get('maxTicks', 0) <= 750, 'bounded ordinary walk required')
    require(steps[1].get('kind') == 'wait' and 20 <= steps[1].get('ticks', -1) <= 64 and steps[1].get('pauseAfter') is True, 'bounded neutral exit wait required')
    return {'admitted': True, 'kind': 'expected-original-exit-attempt', 'contract': CONTRACT.copy(),
            'scope': 'Detached expected-request admission only. Model remains unsuccessful; actual transition, world map and ordinary named save must be observed separately.'}


def admit_expected_exit_files(prediction, *, route_file, context_file, scene_file, section, bundle):
    records = []
    for filename in (route_file, context_file, scene_file):
        raw = Path(filename).read_bytes()
        if prediction.get('sources', {}).get(str(filename)) != hashlib.sha256(raw).hexdigest():
            raise ValueError(f'Level11 exit admission: model source hash differs: {filename}')
        records.append(json.loads(raw))
    return admit_expected_exit(prediction, route=records[0], context=records[1], scene=records[2], section=section, bundle=bundle)


def verify_exit_receipt(filename, *, owner, route_file, section):
    """Recheck the retained models before the opt-in live driver attaches."""
    receipt = json.loads(Path(filename).read_text())
    if receipt.get('label') != owner or receipt.get('route') != route_file or receipt.get('section') != section or receipt.get('expectOriginalExit') is not True:
        raise ValueError('Level11 exit receipt identity or opt-in differs')
    bundle = receipt.get('bundle', '')
    if not re.fullmatch(r'index-[\w-]+\.js', bundle):
        raise ValueError('Level11 exit receipt bundle missing')
    before = receipt.get('models', [])
    cadences = receipt.get('modelCadences', [])
    if not cadences or [model.get('cadence') for model in before] != cadences or len(set(cadences)) != len(cadences):
        raise ValueError('Level11 exit receipt model cadences differ')
    root = Path(__file__).resolve().parents[1]
    admissions = []
    for model in before:
        if model.get('exitCode') != 0 or model.get('expectedExitAdmission', {}).get('admitted') is not True:
            raise ValueError('Level11 exit receipt includes a rejected model')
        predicted = json.loads(Path(model['path']).read_text())
        if predicted.get('cadence') != model['cadence'] or predicted.get('observation') not in receipt:
            raise ValueError('Level11 exit receipt observation/cadence differs')
        observation = predicted['observation']
        if not re.fullmatch(r'[a-z0-9-]+', observation):
            raise ValueError('Level11 exit observation identifier invalid')
        admissions.append(admit_expected_exit_files(predicted, route_file=route_file,
            context_file=f'evidence/browser/{owner.removeprefix("earned-")}-{observation}-context.json',
            scene_file=str(root / f'.local/reference/validated-{bundle[6:-3]}-site/assets/scenes/level.11.json'),
            section=section, bundle=bundle))
    return {'scope': 'Revalidated detached admission only; no actual inputs or completion claim.', 'models': admissions}


if __name__ == '__main__':
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('receipt'); parser.add_argument('owner'); parser.add_argument('route'); parser.add_argument('section')
    args = parser.parse_args()
    print(json.dumps(verify_exit_receipt(args.receipt, owner=args.owner, route_file=args.route, section=args.section)))
