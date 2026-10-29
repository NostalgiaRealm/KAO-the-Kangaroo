"""Synthetic observer contract checks; no Wine, X server, or gameplay claims."""
import copy
import unittest
from tools.native.platform_route_observer import run_route, sample_platforms


class ObserverContract(unittest.TestCase):
    def setUp(self):
        self.route = {'steps': [{'keys': ['Up'], 'ticks': 2, 'startPosition': [0, 0, 0],
            'endPosition': [2, 0, 0], 'startRadius': 1, 'endRadius': 1,
            'minimumY': -1, 'health': 80, 'groundedEnd': True, 'supportEnd': 'szalupa_1'}],
            'observe': {'platform': 'szalupa_1', 'ticks': 2}}
        self.rows = [{'scene': 'level.12', 'playing': 1, 'menuVisible': 0,
            'mode': [640, 480, 32], 'worldTick': i, 'health': 80,
            'position': [min(i, 2), 0, 0], 'grounded': 1,
            'platformObservation': {'supportName': 'szalupa_1', 'sameTick': True}}
            for i in range(8)]
        self.keys, self.releases = [], 0

    def run_fixture(self):
        rows = iter(self.rows)
        def release(): self.releases += 1
        return run_route(self.route, lambda: copy.deepcopy(next(rows)), lambda: None,
                         lambda keys: self.keys.append(keys), release, lambda _: None,
                         lambda: 0, 100)

    def test_bounded_walk_and_passive_support(self):
        result = self.run_fixture()
        self.assertTrue(result['completed'])
        self.assertEqual(self.keys, [{'Up'}])
        self.assertEqual(self.releases, 2)
        self.assertEqual(len(result['samples']), 6)

    def test_heal_then_hit_releases(self):
        self.rows[1]['health'], self.rows[2]['health'] = 100, 90
        with self.assertRaisesRegex(RuntimeError, 'damage'): self.run_fixture()
        self.assertEqual(self.releases, 1)

    def test_wrong_landing_owner_releases(self):
        self.rows[2]['platformObservation']['supportName'] = 'szalupa_2'
        with self.assertRaisesRegex(RuntimeError, 'wrong owner'): self.run_fixture()
        self.assertGreaterEqual(self.releases, 1)

    def test_tick_gap_releases(self):
        self.rows[1]['worldTick'] = 20
        with self.assertRaisesRegex(RuntimeError, 'observation gap'): self.run_fixture()
        self.assertEqual(self.keys, [{'Up'}])
        self.assertEqual(self.releases, 1)

    def test_passive_support_loss_releases(self):
        self.rows[4]['grounded'] = 0
        with self.assertRaisesRegex(RuntimeError, 'support changed'): self.run_fixture()
        self.assertEqual(self.releases, 2)

    def test_initial_platform_phase_guard_before_keys(self):
        self.route['_observedStartPlatform'] = {'frame': 0, 'motion': 0, 'frozen': 1,
                                               'reverse': 0, 'position': [1, 2, 3]}
        self.rows[0]['platformObservation']['platforms'] = {'szalupa_1': {
            **self.route['_observedStartPlatform'], 'frame': 1}}
        with self.assertRaisesRegex(RuntimeError, 'starting platform phase'): self.run_fixture()
        self.assertEqual(self.keys, [])
        self.assertEqual(self.releases, 1)

    def test_platform_fields_and_tick_brackets(self):
        base = 0x100000
        values = {0x557d3c: 10, 0x635750: 1, 0x635754: base, 0x565964: base,
                  base + 0x98: b'szalupa_1\0', base + 0x178: [1, 2, 3],
                  base + 0xb8: [1., 0., 0., 0., 0., 1., 0., 0., 0., 0., 1., 0., 1., 2., 3., 1.]}
        def read(address, fmt):
            return values.get(address, [0, 0, 0] if fmt in ('3f', '3H') else 0)
        result = sample_platforms(read, ['szalupa_1'])
        self.assertTrue(result['sameTick'])
        self.assertEqual(result['supportName'], 'szalupa_1')
        self.assertEqual(result['platforms']['szalupa_1']['position'], [1, 2, 3])
        with self.assertRaisesRegex(RuntimeError, 'missing'): sample_platforms(read, ['szalupa_2'])


if __name__ == '__main__': unittest.main()
