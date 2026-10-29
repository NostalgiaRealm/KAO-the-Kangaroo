"""Targeted CPU-only ownership, schedule and fail-safe checks; no X/Wine use."""
import importlib.util
import json
import os
from pathlib import Path
import unittest
from types import SimpleNamespace

path = Path(__file__).with_name('capture_player_controls.py')
spec = importlib.util.spec_from_file_location('capture_controls', path)
m = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)


def row(tick=100):
    return dict(width=640, height=480, bpp=32, scene='level.01', gameplay=1,
                health=100, lives=2, livePhase=1, drawPhase=0,
                position=[0, 100, 0], floorNormal=[0, 1, 0], worldTick=tick)


class CaptureChecks(unittest.TestCase):
    def test_all_bounded_schedules_release_and_validate(self):
        for name, case in m.CASES.items():
            with self.subTest(case=name):
                m.validate_case(case)
                applied = []
                index = 0
                for tick in range(case['durationTicks']):
                    transition = m.next_schedule(case, index, tick)
                    if transition:
                        applied.append((transition[0], sorted(transition[1])))
                        index += 1
                self.assertEqual(index, len(case['schedule']))
                self.assertEqual(applied[-1][1], [])

    def test_schedule_cannot_catch_up_a_missed_press(self):
        with self.assertRaisesRegex(RuntimeError, 'Missed scheduled'):
            m.next_schedule(m.CASES['tap4'], 0, 12)
        self.assertEqual(m.next_schedule(m.CASES['tap4'], 0, 11), (8, {'jump'}))

    def test_schedule_rejects_arbitrary_keys_and_unreleased_hold(self):
        for schedule in [[(8, ['Escape']), (12, [])], [(8, ['jump'])],
                         [(7, ['jump']), (12, [])], [(8, []), (8, [])]]:
            with self.assertRaises(ValueError):
                m.validate_case({'durationTicks': 180, 'schedule': schedule})

    def test_live_field_map_matches_source_inventory(self):
        d = json.loads((m.ROOT / 'evidence/reference/next-capture-plan.json').read_text())['playerFields']
        self.assertEqual(len(m.FIELDS), 54)
        self.assertEqual({k: (int(v['address'], 16), v['littleEndianStruct']) for k, v in d.items()},
                         {k: m.FIELDS[k] for k in d})
        self.assertEqual(m.FIELDS['forwardDisplacement'], (0x5661a4, 'f'))

    def test_non_clone_pid_rejected_without_x_input(self):
        with self.assertRaisesRegex(RuntimeError, 'exact copied reference'):
            m.process_identity(os.getpid())

    def test_mode_scene_health_clock_and_region_guards(self):
        baseline = row()
        m.validate_row(row(104), baseline, 100)
        mutations = [dict(bpp=16), dict(scene='boss.01'), dict(gameplay=0),
                     dict(health=0), dict(health=80), dict(lives=1),
                     dict(livePhase=5), dict(drawPhase=4), dict(worldTick=99),
                     dict(worldTick=113), dict(position=[321, 100, 0]),
                     dict(position=[0, 19, 0]), dict(position=[0, 451, 0]),
                     dict(position=[float('nan'), 100, 0])]
        for changes in mutations:
            with self.subTest(changes=changes), self.assertRaises(RuntimeError):
                m.validate_row({**row(104), **changes}, baseline, 100)

    def test_focus_failure_prevents_press_but_cleanup_still_releases(self):
        events = []
        window = m.OwnedWindow.__new__(m.OwnedWindow)
        window.held = {'jump'}
        window.codes = {'jump': 65, 'forward': 111}
        window.X = SimpleNamespace(KeyPress=2, KeyRelease=3)
        window.d = SimpleNamespace(sync=lambda: None)
        window.xtest = SimpleNamespace(fake_input=lambda *args: events.append(args[1:]))
        window.inspect = lambda: (_ for _ in ()).throw(RuntimeError('Lost focus'))
        with self.assertRaisesRegex(RuntimeError, 'Lost focus'):
            window.keys({'forward'})
        self.assertEqual(events, [])
        self.assertEqual(window.release(), ['jump'])
        self.assertEqual(events, [(3, 65)])
        self.assertEqual(window.held, set())


if __name__ == '__main__':
    unittest.main()
