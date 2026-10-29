"""Pure wrapper argument/path/admission checks. Never imports the live wrapper."""
import argparse
import sys
from pathlib import Path
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from level11_model_cadences import parse_model_cadences, model_paths, predictions_pass


class ModelCadences(unittest.TestCase):
    def test_arguments_are_bounded_distinct_and_ordered(self):
        self.assertEqual(parse_model_cadences('5'), [5])
        self.assertEqual(parse_model_cadences('10,5,1,16'), [10, 5, 1, 16])
        for value in ['', '0', '17', '5,5', '05,5', '5,', '5.5', '-1', '5, 10']:
            with self.assertRaises(argparse.ArgumentTypeError):
                parse_model_cadences(value)

    def test_default_names_remain_historical_and_other_cadences_do_not_collide(self):
        args = ('earned-level11-course2-latest', 'pal10', 'center', 'index-D7-wt8RR.js')
        default = model_paths(*args, 5)
        self.assertEqual(default['path'], 'evidence/browser/level11-continuation-course2-latest-pal10-center-D7-wt8RR.json')
        self.assertEqual(default['log'], 'evidence/browser/level11-course2-latest-pal10-center-model.log')
        other = model_paths(*args, 10)
        self.assertEqual(other['path'], default['path'].removesuffix('.json') + '-cadence10.json')
        self.assertEqual(other['log'], default['log'].removesuffix('.log') + '-cadence10.log')
        self.assertEqual(model_paths('earned-level11-course1', *args[1:], 5)['path'], 'evidence/browser/level11-continuation-pal10-center-D7-wt8RR.json')
        self.assertEqual(len({model_paths(*args, cadence)['path'] for cadence in range(1, 17)}), 16)

    def test_every_requested_model_must_pass_before_admission(self):
        passed = [{'cadence': c, 'exitCode': 0, 'result': {'ok': True}} for c in [5, 10]]
        self.assertTrue(predictions_pass([5, 10], passed))
        self.assertTrue(predictions_pass([5], passed[:1]))
        self.assertFalse(predictions_pass([5, 10], passed[:1]))
        self.assertFalse(predictions_pass([5, 10], list(reversed(passed))))
        self.assertFalse(predictions_pass([], []))
        for failure in [{'exitCode': 1}, {'exitCode': 0, 'result': {'ok': False}}, {'exitCode': 0}, {'exitCode': 0, 'result': {'ok': 1}}]:
            self.assertFalse(predictions_pass([5, 10], [passed[0], {'cadence': 10, **failure}]))


if __name__ == '__main__':
    unittest.main()
