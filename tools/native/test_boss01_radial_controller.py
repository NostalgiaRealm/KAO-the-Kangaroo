"""Focused offline radial preparation: observed routes and capture stop guards."""
import json
import math
import subprocess
import unittest

from tools.native import capture_boss01_first_cycle as m
from tools.native.boss01_radial_controller import ObservedBoss01Radial
from tools.native.test_capture_boss01_first_cycle import row, run_fake


def ready_row(tick=100):
    r = row(tick)
    for a in r['actors']:
        a.update(cooldown=0, fade=-1)
    return r


def prepared(tick=100):
    return m.prepared_observation(ready_row(tick))


class RadialChecks(unittest.TestCase):
    def test_all_successful_repeat_observations_match_existing_js_controller(self):
        cases = []
        for hit in (2, 3):
            path = m.ROOT / f'evidence/browser/earned-boss01-course1-hit{hit}-cycle.json'
            cases.append(dict(hit=hit, observations=json.loads(path.read_text())['samples']))
        js = """import fs from 'node:fs';
import {ObservedBoss01RepeatController} from './tools/observed_boss01_repeat_controller.mjs';
console.log(JSON.stringify(JSON.parse(fs.readFileSync(0,'utf8')).map(({hit,observations})=>{
const c=new ObservedBoss01RepeatController({targetHits:hit});return observations.map(o=>c.update(o));})));"""
        expected = json.loads(subprocess.run(['node', '--input-type=module', '-e', js],
            input=json.dumps(cases), text=True, capture_output=True, check=True, cwd=m.ROOT).stdout)
        compared, phases = 0, set()
        for case, decisions in zip(cases, expected):
            controller = ObservedBoss01Radial(target_hits=case['hit'], max_ticks=4000, fresh_entry=False)
            for observation, e in zip(case['observations'], decisions):
                a = controller.update(observation)
                with self.subTest(hit=case['hit'], tick=observation['tick']):
                    for key in ('done', 'success', 'reason', 'phase', 'held', 'keys', 'attacking'):
                        self.assertEqual(a.get(key), e.get(key), key)
                    for av, ev in zip(a['target'], e['target']):
                        self.assertAlmostEqual(av, ev, delta=1e-10)
                    if not a['done']:
                        self.assertAlmostEqual(a['distance'], e['distance'], delta=1e-10)
                phases.add(a['phase']); compared += 1
            self.assertTrue(a['success'])
        self.assertEqual(compared, 794)
        self.assertEqual(phases, {'retreat', 'lure', 'trap', 'dodge'})

    def test_fresh_native_baseline_admits_state1_and_uses_radial_waypoint(self):
        path = m.ROOT / 'evidence/reference/boss01-first-cycle32-20261024.json'
        native = json.loads(path.read_text())['baseline']
        r = ObservedBoss01Radial().update(m.prepared_observation(native))
        self.assertFalse(r['done']); self.assertEqual(r['phase'], 'lure')
        self.assertAlmostEqual(r['target'][0], 123.66065080042998, delta=1e-10)
        self.assertAlmostEqual(r['target'][1], -56.45467437740733, delta=1e-10)
        origin = native['anvilOrigin']
        self.assertAlmostEqual(math.hypot(r['target'][0]-origin[0], r['target'][1]+origin[2]), 180)

    def test_fresh_admission_rejects_ambiguous_home_wait_cooldown_or_nearby_boss(self):
        changes = [lambda o:o['actors'][0].update(wait=0),
            lambda o:o['actors'][0].update(fade=0),
            lambda o:o['actors'][0].update(state=64),
            lambda o:o['actors'][0]['position'].update(x=1),
            lambda o:o['actors'][1].update(cooldown=1),
            lambda o:o['actors'][1].update(state=2),
            lambda o:o['actors'][1]['position'].update(z=-260),
            lambda o:o.update(hits=1)]
        for mutate in changes:
            o = prepared(); mutate(o)
            r = ObservedBoss01Radial(target_hits=2).update(o)
            self.assertTrue(r['done']); self.assertFalse(r['success'])
            self.assertEqual(r['reason'], 'fresh radial admission not satisfied')
            self.assertEqual(r['keys'], [])
        reset = prepared(); reset['actors'][0].update(state=8, wait=-191, fade=0)
        r = ObservedBoss01Radial().update(reset)
        self.assertEqual(r['phase'], 'lure'); self.assertFalse(r['done'])

    def test_early_arming_aborts_even_when_chase_first_appears_in_same_sample(self):
        for state in (1, 2, 4):
            c = ObservedBoss01Radial(); c.update(prepared())
            o = prepared(104); o['actors'][0].update(state=64, wait=149)
            o['actors'][1]['state'] = state
            r = c.update(o)
            self.assertEqual(r['reason'], 'anvil armed before aligned trap/chase')
            self.assertTrue(r['done']); self.assertFalse(r['success']); self.assertEqual(r['keys'], [])

    def test_prior_trap_requires_chase_at_arming_then_dodges_immediately(self):
        for state in (1, 2, 4):
            c = ObservedBoss01Radial(); c.update(prepared())
            chase = prepared(104); chase['actors'][1]['state'] = 2
            self.assertEqual(c.update(chase)['phase'], 'trap')
            armed = prepared(108); armed['actors'][0].update(state=64, wait=150)
            armed['actors'][1]['state'] = state
            r = c.update(armed)
            if state == 1:
                self.assertTrue(r['done']); self.assertIn('before aligned', r['reason'])
            else:
                self.assertFalse(r['done']); self.assertEqual(r['phase'], 'dodge')
                self.assertEqual(r['target'], [0, 120])

    def test_session_keeps_direct_default_and_explicit_radial_releases_on_early_arm(self):
        start = ready_row(); final = ready_row(104); final['hits'] = 1
        direct, _, _, error = run_fake([start, final])
        self.assertIsNone(error); self.assertEqual(direct['strategy'], 'direct')
        self.assertEqual(direct['decisions'][0]['keys'], ['forward'])
        armed = ready_row(104); armed['actors'][0].update(state=64, wait=149)
        radial, emitted, window, error = run_fake([start, armed], strategy='radial')
        self.assertIsNone(error); self.assertEqual(radial['strategy'], 'radial')
        self.assertEqual(radial['status'], 'aborted')
        self.assertIn('before aligned', radial['reason'])
        self.assertEqual(radial['decisions'][0]['keys'], ['turnRight'])
        self.assertTrue(radial['cleanup']['allOwnedKeysReleased'])
        self.assertFalse(window.held); self.assertEqual(len(emitted), 2)

    def test_radial_still_obeys_damage_gap_and_first_hit_capture_limits(self):
        for mutate, message in [(lambda r:r.update(health=80), 'Damage'),
                                (lambda r:r.update(worldTick=133, tickBefore=133, tickAfter=133), 'gap')]:
            final = ready_row(104); mutate(final)
            report, _, window, error = run_fake([ready_row(), final], strategy='radial')
            self.assertIn(message, error)
            self.assertTrue(report['cleanup']['allOwnedKeysReleased']); self.assertFalse(window.held)
        final = ready_row(104); final['hits'] = 1
        report, _, window, error = run_fake([ready_row(), final], strategy='radial')
        self.assertIsNone(error); self.assertEqual(report['status'], 'completed')
        self.assertFalse(window.held)

    def test_unknown_strategy_rejected_and_cli_choice_is_visible_without_x(self):
        with self.assertRaisesRegex(ValueError, 'Unknown'):
            m.capture_session(None, None, None, None, {}, strategy='guess')
        p = subprocess.run(['python3', 'tools/native/capture_boss01_first_cycle.py', '--help'],
            capture_output=True, text=True, check=True, cwd=m.ROOT)
        self.assertIn('--strategy {direct,radial}', p.stdout)


if __name__ == '__main__':
    unittest.main()
