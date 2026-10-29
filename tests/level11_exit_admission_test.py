"""Synthetic admission guards only; no campaign traversal or live inputs."""
import copy
import hashlib
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from level11_exit_admission import CONTRACT, FINISH_MIN, FINISH_MAX, FINISH_RULE, admit_expected_exit, admit_expected_exit_files, verify_exit_receipt


class ExitAdmission(unittest.TestCase):
    def setUp(self):
        root = Path(__file__).resolve().parents[1]
        self.route = json.loads((root / 'tools/routes/level11-original-finish.json').read_text())
        self.scene = json.loads((root / 'public/assets/scenes/level.11.json').read_text())
        self.bundle = 'index-D7-wt8RR.js'
        before = {'mode': 'paused', 'scene': 'level.11'}
        self.context = {'bundle': self.bundle, 'tick': 100, 'before': before, 'after': copy.deepcopy(before),
                        'events': {'zones': [['zone_finish', {'enabled': True}]]}}
        self.model = {'bundle': self.bundle, 'section': 'original-finish',
                      'start': {'tick': 100, 'health': 50, 'position': {'x': 17000, 'y': -84, 'z': -3780}},
                      'result': {'ok': False, 'stopReason': 'scene transition request', 'minimumHealth': 50, 'maximumFall': 0,
                                 'end': {'tick': 300, 'health': 50, 'fallTicks': 0, 'position': {'x': 17168, 'y': -84, 'z': -3536}}},
                      'finalWorld': {'zones': [['zone_finish', {'enabled': False}]]},
                      'unsupported': [], 'pendingEnemies': [], 'requests': [{'kind': 'next', 'target': 'statek.24'}]}

    def admit(self):
        return admit_expected_exit(self.model, route=self.route, context=self.context, scene=self.scene,
                                   section='original-finish', bundle=self.bundle)

    def test_exact_shipped_rule_and_hero_height_admit_attempt_only(self):
        before = copy.deepcopy(self.model)
        admission = self.admit()
        self.assertTrue(admission['admitted'])
        self.assertEqual(self.model, before)
        self.assertIs(self.model['result']['ok'], False)
        self.assertLess(self.model['result']['end']['position']['y'], FINISH_MIN[1])

    def test_other_requests_or_stop_reasons_fail_closed(self):
        original = copy.deepcopy(self.model)
        for requests in [[], [{'kind': 'bonus', 'target': 'bonus.11'}], [{'kind': 'next', 'target': 'level.12'}],
                         [{'kind': 'next', 'target': 'statek.24'}] * 2]:
            self.model = copy.deepcopy(original); self.model['requests'] = requests
            with self.assertRaises(ValueError): self.admit()
        for reason in ['death', 'damage', 'all observed targets reached', 'unsupported component context']:
            self.model = copy.deepcopy(original); self.model['result']['stopReason'] = reason
            with self.assertRaises(ValueError): self.admit()

    def test_disabled_source_enabled_destination_damage_fall_and_wrong_zone_reject(self):
        cases = [('context', ('events', 'zones'), [['zone_finish', {'enabled': False}]]),
                 ('model', ('finalWorld', 'zones'), [['zone_finish', {'enabled': True}]]),
                 ('model', ('result', 'minimumHealth'), 49),
                 ('model', ('result', 'maximumFall'), 1),
                 ('model', ('result', 'end', 'position', 'z'), -3400),
                 ('model', ('result', 'end', 'position', 'y'), -147),
                 ('model', ('start', 'position', 'x'), 2000),
                 ('scene', ('scripts', 'prog_run'), FINISH_RULE.replace(':5', ':6')),
                 ('route', ('expectedOriginalExit', 'target'), 'level.12')]
        for attribute, keys, value in cases:
            previous = copy.deepcopy(getattr(self, attribute)); target = getattr(self, attribute)
            for key in keys[:-1]: target = target[key]
            target[keys[-1]] = value
            with self.subTest(attribute=attribute, keys=keys), self.assertRaises(ValueError): self.admit()
            setattr(self, attribute, previous)

    def test_file_hashes_bind_actual_context_route_and_immutable_scene(self):
        with tempfile.TemporaryDirectory() as temporary:
            files = []
            self.model['sources'] = {}
            for name, record in [('route', self.route), ('context', self.context), ('scene', self.scene)]:
                path = Path(temporary) / f'{name}.json'; raw = json.dumps(record).encode(); path.write_bytes(raw)
                self.model['sources'][str(path)] = hashlib.sha256(raw).hexdigest(); files.append(str(path))
            kwargs = dict(route_file=files[0], context_file=files[1], scene_file=files[2], section='original-finish', bundle=self.bundle)
            self.assertTrue(admit_expected_exit_files(self.model, **kwargs)['admitted'])
            Path(files[0]).write_text('{}')
            with self.assertRaises(ValueError): admit_expected_exit_files(self.model, **kwargs)

    def test_driver_receipt_rechecks_models_and_sources_before_browser_attach(self):
        root = Path(__file__).resolve().parents[1]
        scene = root / '.local/reference/validated-D7-wt8RR-site/assets/scenes/level.11.json'
        self.assertTrue(scene.is_file(), 'Exact archived scene fixture required')
        previous = Path.cwd()
        with tempfile.TemporaryDirectory() as temporary:
            try:
                os.chdir(temporary)
                context = Path('evidence/browser/level11-unexecuted-final-context.json')
                context.parent.mkdir(parents=True); context.write_text(json.dumps(self.context))
                route = Path(temporary) / 'route.json'; route.write_text(json.dumps(self.route))
                self.model.update(cadence=5, observation='final', sources={})
                for source in (context, route, scene):
                    self.model['sources'][str(source)] = hashlib.sha256(source.read_bytes()).hexdigest()
                model = Path(temporary) / 'model.json'; model.write_text(json.dumps(self.model))
                receipt = {'label': 'earned-level11-unexecuted', 'route': str(route), 'section': 'original-finish',
                           'expectOriginalExit': True, 'bundle': self.bundle, 'modelCadences': [5], 'final': {},
                           'models': [{'path': str(model), 'cadence': 5, 'exitCode': 0, 'expectedExitAdmission': {'admitted': True}}]}
                filename = Path(temporary) / 'receipt.json'; filename.write_text(json.dumps(receipt))
                kwargs = dict(owner=receipt['label'], route_file=str(route), section='original-finish')
                self.assertEqual(len(verify_exit_receipt(filename, **kwargs)['models']), 1)
                context.write_text('{}')
                with self.assertRaises(ValueError): verify_exit_receipt(filename, **kwargs)
            finally:
                os.chdir(previous)


if __name__ == '__main__': unittest.main()
