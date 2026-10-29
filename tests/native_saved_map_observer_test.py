"""Focused saved-map context checks; no runtime or storage mutations."""
import copy
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.native.saved_map_observer import expected_map, read_saved_map, validate_saved_map


class SavedMapContext(unittest.TestCase):
    def setUp(self):
        self.expected = expected_map((ROOT / 'evidence/browser/earned-level10-crp-slot0.sav').read_bytes())

    def test_genuine_save_header_and_unlocks(self):
        self.assertEqual({k: self.expected[k] for k in ('coins', 'lives', 'gloves', 'selected', 'difficulty', 'cheated')},
                         {'coins': 544, 'lives': 0, 'gloves': 0, 'selected': 10, 'difficulty': 2, 'cheated': 0})
        self.assertEqual(self.expected['unlocked'], [1] * 11 + [0] * 20)

    def test_original_map_fields_not_uninitialized_player_globals(self):
        values = {0x6473C0: 31, 0x6473C4: 10, 0x4D2D48: 2, 0x647340: 0,
                  0x644DD8: 544, 0x647344: 0, 0x644F74: 0, 0x644F70: 0,
                  0x566080: 0, 0x56600C: 0}
        values.update({0x645264 + i * 0x110: value for i, value in enumerate(self.expected['unlocked'])})
        calls = []
        def read(address, fmt):
            calls.append((address, fmt))
            return values[address]
        actual = read_saved_map(read)
        self.assertTrue(validate_saved_map(actual, self.expected))
        self.assertIn((0x644DD8, 'H'), calls)
        self.assertIn((0x644F74, 'B'), calls)
        self.assertNotIn((0x566080, 'I'), calls)

    def test_genuine_inventory_selection_and_unlock_mismatches_reject(self):
        for key in ['coins', 'lives', 'gloves', 'selected', 'difficulty', 'cheated', 'loadedSlot', 'levelCount']:
            actual = copy.deepcopy(self.expected)
            actual[key] += 1
            with self.subTest(key=key), self.assertRaisesRegex(RuntimeError, 'differs from genuine save'):
                validate_saved_map(actual, self.expected)
        actual = copy.deepcopy(self.expected)
        actual['unlocked'][11] = 1
        with self.assertRaisesRegex(RuntimeError, 'unlocked'):
            validate_saved_map(actual, self.expected)

    def test_changed_save_checksum_rejects(self):
        data = bytearray((ROOT / 'evidence/browser/earned-level10-crp-slot0.sav').read_bytes())
        data[28] ^= 1
        with self.assertRaisesRegex(ValueError, 'checksum'):
            expected_map(data)

    def test_invalid_count_does_not_follow_arbitrary_records(self):
        calls = []
        def read(address, fmt):
            calls.append(address)
            return 0xffffffff
        actual = read_saved_map(read)
        self.assertIsNone(actual['unlocked'])
        self.assertEqual(len(calls), 8)
        with self.assertRaisesRegex(RuntimeError, 'genuine save'):
            validate_saved_map(actual, self.expected)


if __name__ == '__main__':
    unittest.main()
