"""Link existing source-bound predictions, ordinary input and actual captures.

Read-only with respect to games, saves and retained evidence. Writes one new
receipt; it does not rerun models or reinterpret a failed actual route as passed.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
from level11_model_cadences import model_paths

ROOT = Path(__file__).resolve().parents[1]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ['label', 'before', 'after', 'route', 'section']:
        parser.add_argument(name)
    args = parser.parse_args()
    if not re.fullmatch(r'earned-level11-[a-zA-Z0-9_-]+', args.label):
        parser.error('Owned earned Level11 label required')
    for value in [args.before, args.after, args.section]:
        if not re.fullmatch(r'[a-z0-9-]+', value):
            parser.error('Lowercase observation and section identifiers required')
    def read(name):
        return json.loads((ROOT / name).read_bytes())
    def sha(name):
        return hashlib.sha256((ROOT / name).read_bytes()).hexdigest()
    stem = args.label.removeprefix('earned-')
    before_path = f'evidence/browser/{stem}-{args.before}-context.json'
    after_path = f'evidence/browser/{stem}-{args.after}-context.json'
    before, after = read(before_path), read(after_path)
    bundle = before['bundle']
    assert before['label'] == after['label'] == args.label
    assert after['bundle'] == bundle
    assert before['before'] == before['after'] and after['before'] == after['after']
    actual_path = f'evidence/browser/{args.label}-{args.section}-{args.before}-continuous.json'
    actual = read(actual_path)
    assert actual['label'] == args.label and actual['section'] == args.section
    assert actual['routeSha256'] == sha(args.route)
    for observed, capture in [(actual['before'], before), (actual['after'], after)]:
        assert observed['tick'] == capture['tick'] and observed['state'] == capture['before']['state']
        assert observed['mode'] == capture['before']['mode'] and observed['scene'] == capture['before']['scene']
    models = []
    for cadence in [5, 10]:
        name = model_paths(args.label, args.before, args.section, bundle, cadence)['path']
        model = read(name)
        assert model['cadence'] == cadence and model['bundle'] == bundle and model['result']['ok'] is True
        assert model['sources'][args.route] == sha(args.route) and model['sources'][before_path] == sha(before_path)
        models.append({'path': name, 'sha256': sha(name), 'cadence': cadence, 'result': model['result'],
                       'manifest': model['sourceManifest'], 'manifestFinalSha256': sha(model['sourceManifest']),
                       'manifestExecutionSha256': model['sourceManifestSha256']})
    files = [args.route, before_path, after_path, actual_path]
    files += [f'evidence/browser/{stem}-{tag}-{suffix}.json' for tag in [args.before, args.after] for suffix in ['state', 'planning-state']]
    output = ROOT / f'evidence/browser/{args.label}-{args.before}-{args.section}-linked-receipt.json'
    report = {'scope': 'Evidence linkage after ordinary input. Models were run once from the same actual pause and reviewed by the owner before input. This tool runs no replay, input or state write. Actual failure remains failure even when a later cleanup observation is grounded.',
              'label': args.label, 'bundle': bundle, 'beforeTick': before['tick'], 'afterTick': after['tick'],
              'route': args.route, 'section': args.section, 'models': models,
              'actual': {'path': actual_path, 'success': actual.get('success'), 'reason': actual.get('reason'), 'after': actual['after']},
              'afterCapture': after_path, 'files': [{'path': name, 'sha256': sha(name)} for name in files],
              'manifestHashNote': 'The frozen runner adds exitCode and finishedAt after the planner completes. Planner-time and final retained manifest hashes are recorded separately.'}
    with output.open('x') as stream:
        json.dump(report, stream, indent=2)
        stream.write('\n')
    print(json.dumps({'receipt': str(output.relative_to(ROOT)), 'actualSuccess': actual.get('success'), 'actualReason': actual.get('reason')}))


if __name__ == '__main__':
    main()
