"""Offline harness checks only: no X server, Wine process or runtime input."""
import copy
import json
import os
from pathlib import Path
import struct
import subprocess
from types import SimpleNamespace
import unittest

from tools.native import capture_boss01_first_cycle as m


def row(tick=100):
    result = {k: 0 for k in {**m.FIELDS, **m.EXTRA_FIELDS}}
    result.update(worldTick=tick, tickBefore=tick, tickAfter=tick, scene='boss.01',
        gameplay=1, width=640, height=480, bpp=32, health=100, lives=2,
        grounded=1, livePhase=1, drawPhase=0, sourceAnimation=2, targetAnimation=2,
        position=[0, -350, -200], floorNormal=[0, 1, 0], yaw=32768,
        anvilOrigin=[0, -43, 0], requiredHits=3, bossIndex=1,
        actors=[dict(index=0, specialType=5, position=[0, -43, 0], state=1, slot=0, wait=-1),
                dict(index=1, specialType=6, position=[0, -350, 350], state=1, slot=0, wait=-1)])
    return result


def native_from_browser(observation):
    r = row(observation['tick'])
    s = observation['state']
    r.update(position=[s['x'], s['y'], -s['z']], yaw=s['yawUnits'], health=s['health'],
             hits=observation['hits'])
    r['actors'] = []
    for a in observation['actors']:
        p = a['position']
        r['actors'].append({**a, 'position': [p['x'], p['y'], -p['z']]})
        if a['specialType'] == 5:
            p = a['origin']; r['anvilOrigin'] = [p['x'], p['y'], -p['z']]
    return r


class FakeWindow:
    def __init__(self):
        self.held, self.events, self.focus = set(), [], True

    def inspect(self):
        if not self.focus:
            raise RuntimeError('Focus lost')

    def keys(self, keys):
        self.inspect()
        self.events.append(sorted(keys))
        self.held = set(keys)
        return sorted(keys)

    def release(self):
        released = sorted(self.held)
        self.held.clear()
        self.events.append([])
        return released


def run_fake(rows, *, mutate=None, idle_seconds=1, **capture_options):
    window, emitted = FakeWindow(), []
    report = dict(cleanup={}, sampleCount=0, crossTickRows=0, decisions=[], events=[])
    clock = [0.0]
    stream = iter(rows)
    last = [None]

    def sample():
        last[0] = copy.deepcopy(next(stream, last[0]))
        return last[0]

    def emit(r):
        emitted.append(copy.deepcopy(r))
        if mutate:
            mutate(r, window)
        return len(emitted) - 1

    def sleep(seconds):
        clock[0] += seconds

    error = None
    try:
        with m.released_keys(window, report):
            m.capture_session(sample, window, lambda: None, emit, report,
                monotonic=lambda: clock[0], wall=lambda: 1700000000 + clock[0],
                sleep=sleep, idle_seconds=idle_seconds, **capture_options)
    except RuntimeError as e:
        error = str(e)
    return report, emitted, window, error


class BossCaptureChecks(unittest.TestCase):
    def test_decisions_match_successful_browser_trace_and_existing_controller(self):
        path = m.ROOT / 'evidence/browser/earned-boss01-course1-first-cycle.json'
        observations = json.loads(path.read_text())['samples']
        js = """import fs from 'node:fs';
import {ObservedBoss01Controller} from './tools/observed_boss01_controller.mjs';
const c = new ObservedBoss01Controller();
console.log(JSON.stringify(JSON.parse(fs.readFileSync(0,'utf8')).map(o=>c.update(o))));"""
        expected = json.loads(subprocess.run(['node', '--input-type=module', '-e', js],
            input=json.dumps(observations), text=True, capture_output=True, check=True,
            cwd=m.ROOT).stdout)
        controller = m.ObservedBoss01()
        self.assertEqual(len(observations), 162)
        phases = set()
        for observation, e in zip(observations, expected):
            a = controller.update(native_from_browser(observation))
            with self.subTest(tick=observation['tick']):
                for key in ('done', 'success', 'phase', 'keys', 'attacking', 'delta', 'reason'):
                    self.assertEqual(a.get(key), e.get(key), key)
                for av, ev in zip(a['target'], e['target']):
                    self.assertAlmostEqual(av, ev, delta=1e-10)
                if not a['done']:
                    self.assertAlmostEqual(a['distance'], e['distance'], delta=1e-10)
                phases.add(a['phase'])
        self.assertEqual(phases, {'lure', 'trap', 'dodge'})
        self.assertTrue(a['success'])

    def test_native_z_conversion_preserves_yaw_and_original_row(self):
        r = row(); original = copy.deepcopy(r)
        p = m.prepared_observation(r)
        self.assertEqual(p['state']['z'], 200)
        self.assertEqual(p['actors'][1]['position']['z'], -350)
        self.assertEqual(p['state']['yawUnits'], 32768)
        self.assertEqual(r, original)
        self.assertEqual(m.ObservedBoss01().update(r)['keys'], ['forward'])

    def test_lure_arm_immediate_dodge_stun_punch_stop_and_release(self):
        rows = [row(t) for t in (100, 104, 108, 112, 116)]
        rows[1]['actors'][1]['state'] = 2
        rows[2]['actors'][0].update(state=64, wait=149)
        rows[2]['actors'][1]['state'] = 2
        rows[3]['actors'][1].update(state=65, slot=3, position=[0, -350, -135])
        rows[4]['hits'] = 1
        report, emitted, window, error = run_fake(rows)
        self.assertIsNone(error)
        self.assertEqual(report['status'], 'completed')
        self.assertEqual([d['phase'] for d in report['decisions']], ['lure', 'trap', 'dodge', 'dodge', 'dodge'])
        self.assertEqual(report['decisions'][3]['keys'], ['forward', 'punch'])
        self.assertEqual(report['cleanup']['releasedKeys'], ['forward', 'punch'])
        self.assertFalse(window.held)
        self.assertEqual(len(emitted), 5)

    def test_damage_even_on_accepted_hit_is_retained_and_aborts(self):
        damaged = row(104); damaged.update(health=80, hits=1)
        report, emitted, window, error = run_fake([row(), damaged])
        self.assertIn('Damage', error)
        self.assertEqual(emitted[-1]['health'], 80)
        self.assertEqual(emitted[-1]['hits'], 1)
        self.assertTrue(report['cleanup']['allOwnedKeysReleased'])
        self.assertFalse(window.held)

    def test_crossed_tick_never_drives_input_but_is_kept(self):
        crossed = row(104); crossed['tickAfter'] = 105
        crossed['actors'][1].update(state=65, slot=3, position=[0, -350, -135])
        final = row(108); final['hits'] = 1
        report, emitted, window, error = run_fake([row(), crossed, final])
        self.assertIsNone(error)
        self.assertEqual(report['crossTickRows'], 1)
        self.assertEqual([d['tick'] for d in report['decisions']], [100, 108])
        self.assertFalse(emitted[1]['tickStable'])
        self.assertNotIn('punch', [k for e in window.events for k in e])

    def test_stall_and_tick_gap_cleanup(self):
        for rows, expected in [([row()], '250ms'), ([row(), row(133)], 'gap'),
                               ([row(), row(99)], 'rewind')]:
            with self.subTest(expected=expected):
                report, emitted, window, error = run_fake(rows)
                self.assertIn(expected, error)
                self.assertTrue(report['cleanup']['allOwnedKeysReleased'])
                self.assertFalse(window.held)

    def test_focus_loss_releases_without_pressing_again(self):
        _, _, window, error = run_fake([row(), row(104)],
            mutate=lambda r, w: setattr(w, 'focus', False) if r['worldTick'] == 104 else None)
        self.assertIn('Focus', error)
        self.assertEqual(window.events, [['forward'], []])

    def test_guarded_boss_window_rejects_unrelated_key_and_releases_punch(self):
        events = []
        w = m.BossOwnedWindow.__new__(m.BossOwnedWindow)
        w.held, w.codes = {'punch'}, {'punch': 37, 'forward': 111}
        w.X = SimpleNamespace(KeyPress=2, KeyRelease=3)
        w.d = SimpleNamespace(sync=lambda: None)
        w.xtest = SimpleNamespace(fake_input=lambda *args: events.append(args[1:]))
        w.inspect = lambda: (_ for _ in ()).throw(RuntimeError('focus'))
        with self.assertRaisesRegex(RuntimeError, 'unsupported'):
            w.keys({'Escape'})
        with self.assertRaisesRegex(RuntimeError, 'focus'):
            w.keys({'forward'})
        self.assertEqual(events, [])
        self.assertEqual(w.release(), ['punch'])
        self.assertEqual(events, [(3, 37)])

    def test_scene_display_reset_fall_and_nonfinite_guards(self):
        baseline = row()
        changes = [dict(scene='level.01'), dict(gameplay=0), dict(pendingSceneState=7),
            dict(bpp=16), dict(health=0), dict(lives=1), dict(fallTicks=1), dict(deathTicks=1),
            dict(livePhase=5), dict(drawPhase=4), dict(position=[0, -451, 0]),
            dict(position=[651, -350, 0]), dict(position=[float('nan'), -350, 0]),
            dict(anvilOrigin=[1, -43, 0]), dict(hits=2), dict(requiredHits=4), dict(bossIndex=0)]
        for change in changes:
            with self.subTest(change=change), self.assertRaises(RuntimeError):
                m.validate_observation({**row(104), **change}, baseline, 100)
        for change in [dict(grounded=0), dict(hits=1), dict(forward=1)]:
            report, _, _, error = run_fake([{**row(), **change}])
            self.assertIsNotNone(error)
            self.assertEqual(report['events'], [])

    def test_idle_wait_has_advancing_tick_guard_and_no_presses(self):
        r = row(); r['sourceAnimation'] = 39
        report, _, window, error = run_fake([r])
        self.assertIn('250ms', error)
        self.assertEqual(report['events'], [])
        self.assertEqual(window.events, [[]])

    def test_native_actor_offsets_global_origin_and_raw_bytes(self):
        memory = {}
        for name, (address, fmt) in {**m.FIELDS, **m.EXTRA_FIELDS}.items():
            count = len(struct.unpack('<' + fmt, bytes(struct.calcsize('<' + fmt))))
            memory[address] = struct.pack('<' + fmt, *([0] * count))
        memory[0x557d3c] = struct.pack('<I', 500)
        memory[0x513c30] = struct.pack('<I', 2)
        memory[0x523870] = struct.pack('<3f', -55.5, -43, 74.25)
        memory[0x55a888] = b'boss.01\0' + bytes(56)
        actors = bytearray(m.ACTOR_STRIDE * 2)
        for index, special in enumerate((5, 6)):
            struct.pack_into('<i', actors, index * m.ACTOR_STRIDE + 0x210, special)
            struct.pack_into('<i', actors, index * m.ACTOR_STRIDE + 0x258, 149)
        memory[m.ACTOR_BASE] = bytes(actors)
        result = m.sample_native(lambda size, address: memory[address][:size])
        self.assertEqual(result['anvilOrigin'], [-55.5, -43, 74.25])
        self.assertEqual([a['specialType'] for a in result['actors']], [5, 6])
        self.assertEqual([a['wait'] for a in result['actors']], [149, 149])
        self.assertEqual(bytes.fromhex(result['actorBytesHex']), bytes(actors))
        self.assertEqual(result['tickBefore'], result['tickAfter'])
        memory[0x513c30] = struct.pack('<I', 3)
        with self.assertRaisesRegex(RuntimeError, 'two Boss1'):
            m.sample_native(lambda size, address: memory[address][:size])

    def test_wrong_process_and_invalid_float_evidence_handling(self):
        with self.assertRaisesRegex(RuntimeError, 'exact copied reference'):
            m.process_identity(os.getpid())
        encoded = json.dumps(m.json_safe({'position': [float('nan'), float('inf'), 1]}), allow_nan=False)
        self.assertEqual(json.loads(encoded)['position'][0], {'nonfiniteFloat': 'nan'})


if __name__ == '__main__':
    unittest.main()
