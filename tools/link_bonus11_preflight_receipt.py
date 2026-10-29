"""Link retained Bonus11 predictions to one completed ordinary slide command.

Reads evidence only. The growing harness report is represented by an embedded
copy of the selected commands, not by a claim that its later bytes are frozen.
No models, browser access, input or state restoration are performed.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ['label', 'before', 'after', 'route', 'section']:
        parser.add_argument(name)
    parser.add_argument('command_seq', type=int)
    args = parser.parse_args()
    if not re.fullmatch(r'earned-level11-[a-zA-Z0-9_-]+', args.label):
        parser.error('Owned Level11 campaign label required')
    for value in [args.before, args.after, args.section]:
        if not re.fullmatch(r'[a-z0-9-]+', value):
            parser.error('Lowercase observation and section identifiers required')

    def read(name):
        return json.loads((ROOT / name).read_bytes())

    def sha(name):
        return hashlib.sha256((ROOT / name).read_bytes()).hexdigest()

    stem = args.label.replace('earned-level11-', 'bonus11-', 1)
    before_path = f'evidence/browser/{stem}-{args.before}-context.json'
    after_path = f'evidence/browser/{stem}-{args.after}-context.json'
    before, after, route = read(before_path), read(after_path), read(args.route)
    bundle = before['bundle']
    assert before['label'] == after['label'] == args.label
    assert after['bundle'] == bundle
    assert before['before'] == before['after'] and after['before'] == after['after']
    assert before['scene'] == after['scene'] == route['scene'] == 'bonus.11'
    assert before['before']['mode'] == after['before']['mode'] == 'paused'
    slides = [c for c in route['sections'][args.section] if c['kind'] == 'slide']
    assert len(slides) == 1

    harness_path = f'evidence/browser/{args.label}.json'
    harness_bytes = (ROOT / harness_path).read_bytes()
    harness = json.loads(harness_bytes)
    commands = harness['commands']
    actual = next(c for c in commands if c['seq'] == args.command_seq)
    assert all(actual.get(key) == value for key, value in slides[0].items())
    assert not actual.get('error') and not actual.get('interrupted')
    assert actual.get('endReason') == 'section boundary reached'
    assert actual['result']['tick'] == after['tick']
    assert actual['result']['state'] == after['before']['state']
    assert actual['result']['mode'] == 'paused'
    resume = next(c for c in commands if c['seq'] == args.command_seq - 1)
    assert resume['kind'] == 'ui' and resume['name'] == 'CONTINUE'
    assert resume['startTick'] == before['tick']
    assert resume['result']['state'] == before['before']['state']
    assert before['tick'] <= actual['startTick'] < after['tick']

    models = []
    for cadence in [5, 8]:
        name = (f'evidence/browser/bonus11-continuation-{stem.removeprefix("bonus11-")}'
                f'-{args.before}-{args.section}-{bundle[6:-3]}'
                f'{"" if cadence == 5 else "-cadence8"}.json')
        model = read(name)
        assert model['cadence'] == cadence and model['bundle'] == bundle
        assert model['result']['ok'] is True and model['start']['tick'] == before['tick']
        assert model['sources'][args.route] == sha(args.route)
        assert model['sources'][before_path] == sha(before_path)
        models.append({'path': name, 'sha256': sha(name), 'cadence': cadence,
                       'result': model['result'], 'manifest': model['sourceManifest'],
                       'manifestFinalSha256': sha(model['sourceManifest']),
                       'manifestExecutionSha256': model['sourceManifestSha256']})

    files = [args.route, before_path, after_path]
    files += [f'evidence/browser/{stem}-{tag}-{suffix}.json'
              for tag in [args.before, args.after] for suffix in ['state', 'planning-state']]
    output = ROOT / f'evidence/browser/{args.label}-bonus-{args.before}-{args.section}-linked-receipt.json'
    report = {'scope': __doc__, 'label': args.label, 'bundle': bundle,
              'beforeTick': before['tick'], 'afterTick': after['tick'],
              'route': args.route, 'section': args.section, 'models': models,
              'ordinaryCommandPassed': True, 'actualCommands': [resume, actual],
              'harnessSnapshot': {'path': harness_path,
                                  'readSha256': hashlib.sha256(harness_bytes).hexdigest(),
                                  'note': 'Harness continues growing. The selected command copies in this receipt are retained evidence.'},
              'afterCapture': after_path,
              'files': [{'path': name, 'sha256': sha(name)} for name in files],
              'manifestHashNote': 'The frozen runner adds exitCode and finishedAt after the planner completes. Planner-time and final manifest hashes are recorded separately.'}
    with output.open('x') as stream:
        json.dump(report, stream, indent=2)
        stream.write('\n')
    print(json.dumps({'receipt': str(output.relative_to(ROOT)),
                      'actualCommand': args.command_seq, 'afterTick': after['tick']}))


if __name__ == '__main__':
    main()
