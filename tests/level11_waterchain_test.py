"""Pure plan/receipt checks only; no runner execution, subprocess or live access."""
import copy
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from run_level11_waterchain import validate_plan, select_crossings, validate_endpoint, model_only_rejection


class Waterchain(unittest.TestCase):
    def test_existing_explicit_routes_and_owners_match_plan(self):
        plan = validate_plan(json.loads((ROOT / 'tools/routes/level11-supervised-waterchains.json').read_text()))
        self.assertEqual([len(rows) for rows in plan['chains'].values()], [3, 5, 4])
        rows = select_crossings(plan, 'first', 'pal7', 2)
        self.assertEqual([(r['sourceOwner'], r['targetOwner']) for r in rows], [(334216, 336050), (336050, 69930)])
        self.assertEqual(select_crossings(plan, 'upper', 'pal17', 1)[0]['targetOwner'], 1490)
        with self.assertRaises(ValueError):
            select_crossings(plan, 'first', 'pal10', 1)
        for key, value in [('bundle', 'index-DAkDqJGT.js'), ('modelCadences', [5])]:
            changed = copy.deepcopy(plan); changed[key] = value
            with self.assertRaises(ValueError):
                validate_plan(changed)
        changed = copy.deepcopy(plan); changed['chains']['first'][0]['targetOwner'] = 42
        with self.assertRaises(ValueError):
            validate_plan(changed)

    def test_endpoint_requires_living_actual_paused_expected_support(self):
        good = {'tick': 100, 'mode': 'paused', 'scene': 'level.11', 'grounded': True, 'groundObject': 334216,
                'state': {'x': 1, 'y': -400, 'z': 2, 'health': 100, 'fallTicks': 0, 'deathTicks': 0}}
        self.assertEqual(validate_endpoint(good, 334216), good)
        for key, value in [('grounded', False), ('groundObject', 336050), ('mode', 'playing'), ('scene', 'worldmap')]:
            with self.assertRaises(ValueError):
                validate_endpoint({**good, key: value}, 334216)
        for key, value in [('health', 0), ('fallTicks', 1), ('deathTicks', 1), ('x', float('nan'))]:
            with self.assertRaises(ValueError):
                validate_endpoint({**good, 'state': {**good['state'], key: value}}, 334216)

    def test_next_phase_only_after_verified_model_rejection_and_no_live_command(self):
        good = {'result': 'At least one prediction rejected or failed; actual pause unchanged', 'modelCadences': [5, 10],
                'edge': {'reusedUnchangedActualCapture': True, 'before': {'mode': 'paused'}},
                'models': [{'cadence': 5, 'exitCode': 0, 'result': {'ok': True}}, {'cadence': 10, 'exitCode': 0, 'result': {'ok': False}}], 'commands': []}
        self.assertTrue(model_only_rejection(good, 'edge'))
        for field, value in [('live', {}), ('error', 'failed'), ('commands', [{'arguments': ['node', 'tools/drive_continuous_playthrough.mjs']}]), ('edge', {}), ('modelCadences', [5])]:
            self.assertFalse(model_only_rejection({**good, field: value}, 'edge'))
        changed = copy.deepcopy(good); changed['models'][1]['exitCode'] = 1
        self.assertFalse(model_only_rejection(changed, 'edge'))
        changed = copy.deepcopy(good); changed['models'][1]['result']['ok'] = True
        self.assertFalse(model_only_rejection(changed, 'edge'))


if __name__ == '__main__':
    unittest.main()
