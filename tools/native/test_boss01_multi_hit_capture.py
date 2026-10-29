"""Only the new bounded multi-hit observer policy; no Wine/X/display use."""
import unittest
from tools.native import capture_boss01_first_cycle as m
from tools.native.test_capture_boss01_first_cycle import row, run_fake


class MultiHitCaptureChecks(unittest.TestCase):
    def test_default_first_hit_boundary_is_unchanged(self):
        rows = [row(100), row(101), row(102)]
        rows[1]['hits'] = 1
        rows[2]['hits'] = 2
        report, emitted, window, error = run_fake(rows)
        self.assertIsNone(error)
        self.assertEqual(report['status'], 'completed')
        self.assertEqual(report['targetHits'], 1)
        self.assertEqual([r['hits'] for r in emitted], [0, 1])
        self.assertFalse(window.held)

    def test_requested_three_hits_continue_at_one_and_two_then_release(self):
        rows = [row(100 + i) for i in range(4)]
        for i, r in enumerate(rows):
            r['hits'] = i
            for actor in r['actors']:
                actor.update(cooldown=0, fade=-1)
        report, emitted, window, error = run_fake(rows, strategy='radial', target_hits=3, max_ticks=5000)
        self.assertIsNone(error)
        self.assertEqual([r['hits'] for r in emitted], [0, 1, 2, 3])
        self.assertEqual(report['status'], 'completed')
        self.assertEqual(report['targetHits'], 3)
        self.assertFalse(window.held)

    def test_repeat_guard_rejects_damage_rewind_skipped_hit_and_difficulty_overrun(self):
        for name, mutate, expected in [
            ('damage', lambda r: r.update(health=80), 'Damage/life'),
            ('skipped', lambda r: r.update(hits=3), 'skipped hit'),
            ('rewind', lambda r: r.update(hits=0), 'rewind'),
        ]:
            rows = [row(100), row(101), row(102)]
            rows[1]['hits'] = 1
            rows[2]['hits'] = 2
            mutate(rows[2])
            report, emitted, window, error = run_fake(rows, target_hits=3)
            self.assertIn(expected, error, name)
            self.assertFalse(window.held, name)
            self.assertEqual(len(emitted), 3, name)
        initial = row(100)
        initial['requiredHits'] = 2
        report, emitted, window, error = run_fake([initial], target_hits=3)
        self.assertIn('difficulty requirement', error)
        self.assertFalse(window.held)

    def test_scene_transition_before_final_hit_remains_an_abort(self):
        rows = [row(100), row(101), row(102)]
        rows[1]['hits'] = 1
        rows[2].update(hits=2, pendingSceneState=1)
        report, emitted, window, error = run_fake(rows, target_hits=3)
        self.assertIn('scene transition guard', error)
        self.assertFalse(window.held)


if __name__ == '__main__':
    unittest.main()
