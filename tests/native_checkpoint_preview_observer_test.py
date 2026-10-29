"""Offline guard checks for the native preview tool; no runtime evidence."""
import copy
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.native.checkpoint_preview_observer import guard, read_checkpoint, run_preview


def row(tick=304, placed=False):
    return {'scene': 'level.11', 'playing': 1, 'menuVisible': 0,
            'mode': [640, 480, 32], 'maskActive': 0, 'worldTick': tick,
            'health': 100, 'coins': 544, 'lives': 0, 'grounded': 1,
            'floorNormal': [0, 1, 0], 'position': [121, -357, 124],
            'checkpointObservation': {'carried': int(not placed), 'visible': int(placed),
                'pendingState': 0, 'nextPlacementTick': 0, 'archiveAvailable': 1,
                'position': [121, -237, 124], 'type': 11, 'frameCount': 31,
                'scale': .5, 'activeTexture': 123, 'availableTexture': 123,
                'lastDrawAnimation': [0, (tick >> 2) % 31, 0, ((tick >> 2) + 1) % 31, 0]}}


class PreviewGuards(unittest.TestCase):
    def run_case(self, mutate=None, inspect=None):
        state = {'tick': 300, 'events': [], 'captures': []}
        def sample():
            state['tick'] += 4
            value = row(state['tick'], state['tick'] >= 312)
            if mutate:
                mutate(value)
            return value
        try:
            value = run_preview(sample, inspect or (lambda: None),
                lambda keys: state['events'].append(list(keys)),
                lambda: state['events'].append([]),
                lambda name, value: state['captures'].append((name, copy.deepcopy(value))),
                lambda delay: None, lambda: state['tick'] / 125, 100)
            return value, state
        finally:
            self.state = state

    def test_one_ordinary_placement_with_bounded_release_and_observation(self):
        result, state = self.run_case()
        self.assertEqual(result['action'], {'key': 'Return', 'startTick': 304, 'releaseTick': 312})
        self.assertEqual(state['events'][0], ['Return'])
        self.assertTrue(all(event == [] for event in state['events'][1:]))
        self.assertEqual(result['firstObservedCommitTick'], 312)
        self.assertEqual(result['endTick'], 684)
        self.assertEqual(result['observedSourceFrames'], list(range(31)))
        self.assertEqual(len(state['captures']), 13)

    def test_preflight_rejects_missing_texture_without_input(self):
        def mutate(value):
            value['checkpointObservation']['activeTexture'] = 0
        with self.assertRaisesRegex(RuntimeError, 'texture alias'):
            self.run_case(mutate)
        self.assertEqual(self.state['events'], [])

    def test_damage_stops_and_releases(self):
        def mutate(value):
            if value['worldTick'] >= 316:
                value['health'] = 80
        with self.assertRaisesRegex(RuntimeError, 'Inventory changed'):
            self.run_case(mutate)
        self.assertEqual(self.state['events'][-1], [])

    def test_no_placement_times_out_and_releases(self):
        def mutate(value):
            value['checkpointObservation']['carried'] = 1
            value['checkpointObservation']['visible'] = 0
        with self.assertRaisesRegex(RuntimeError, 'within64ticks'):
            self.run_case(mutate)
        self.assertEqual(self.state['events'][-1], [])

    def test_tick_gap_and_changed_scene_are_rejected(self):
        initial = row()
        with self.assertRaisesRegex(RuntimeError, 'observation gap'):
            guard(row(320), initial, 304)
        wrong = row(308)
        wrong['scene'] = 'menu'
        with self.assertRaisesRegex(RuntimeError, 'left active Level11'):
            guard(wrong, initial, 304)

    def test_focus_failure_releases_held_key(self):
        count = 0
        def inspect():
            nonlocal count
            count += 1
            if count == 3:
                raise RuntimeError('Owned window lost focus')
        with self.assertRaisesRegex(RuntimeError, 'lost focus'):
            self.run_case(inspect=inspect)
        self.assertEqual(self.state['events'][0], ['Return'])
        self.assertEqual(self.state['events'][-1], [])

    def test_source_field_layout_and_read_tick_bracket(self):
        values = {0x557D3C: 340, 0x522F4C: 0x5231E0, 0x522E8C: 0x5233A0,
                  0x523218: 0x30010000, 0x566B74: 0, 0x566BB0: 433,
                  0x557D38: 0, 0x523660: 1, 0x52366C: 0x30020000,
                  0x523618: [121, -237, 124], 0x523628: 11,
                  0x523641: 1, 0x523640: 0, 0x52363C: -237,
                  0x523208: 123, 0x5233C8: 123, 0x522F50: .5,
                  0x30010000: 31, 0x52326C: [0, 23, 0, 24, 0]}
        actual = read_checkpoint(lambda address, fmt: values[address])
        self.assertTrue(actual['sameTickRead'])
        self.assertEqual(actual['lastDrawAnimation'], [0, 23, 0, 24, 0])
        self.assertEqual(actual['frameCount'], 31)
        self.assertEqual(actual['activeTexture'], actual['availableTexture'])


if __name__ == '__main__':
    unittest.main()
