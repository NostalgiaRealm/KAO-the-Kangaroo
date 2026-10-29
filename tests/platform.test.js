import test from 'node:test';
import assert from 'node:assert/strict';
import { renderDimensions, normalizeSettings, adaptedVerticalFov } from '../src/platform/settings.js';
import { ActionInput, ACTIONS } from '../src/platform/input.js';
import { BrowserStore, StorageFailure } from '../src/platform/storage.js';
import { SimulationClock } from '../src/platform/clock.js';

test('DPR is applied once in native mode; presets choose exact base dimensions', () => {
  for (const scale of [25, 100, 200]) {
    const auto = renderDimensions({ renderScale: scale }, 800, 600, 2);
    assert.deepEqual([auto.width, auto.height], [1600 * scale / 100, 1200 * scale / 100]);
    const explicit = renderDimensions({ resolution: '1280x720', renderScale: scale }, 390, 844, 3);
    assert.deepEqual([explicit.width, explicit.height], [1280 * scale / 100, 720 * scale / 100]);
  }
});
test('render fallback remains proportional and reports reduced effective dimensions', () => {
  const d = renderDimensions({ resolution: '3840x2160', renderScale: 200 }, 1, 1, 1, 4096);
  assert.ok(d.fallback); assert.equal(d.width, 4096); assert.equal(d.height, 2304);
  assert.equal(d.requested.width, 7680);
  assert.ok(adaptedVerticalFov(60, 9 / 16) > 60);
  assert.equal(adaptedVerticalFov(60, 16 / 9), 60);
});
test('settings reject invalid values and retain intentional unbound actions', () => {
  const s = normalizeSettings({ resolution: 'broken', renderScale: NaN, masterVolume: -2, bindings: { jump: [] } });
  assert.equal(s.resolution, 'auto'); assert.equal(s.renderScale, 100); assert.equal(s.masterVolume, 0); assert.deepEqual(s.bindings,{jump:[]});
  assert.equal(normalizeSettings({brightness:2}).brightness,1);assert.equal(normalizeSettings({}).brightness,0.2);
});
test('holding an action on two devices does not release it when one device releases', () => {
  const i = new ActionInput(); i.key('Space', true); i.setSource('touch:1', ['jump']);
  assert.deepEqual([...i.consume().pressed], ['jump']);
  i.key('Space', false); assert.ok(i.consume().held.has('jump'));
  i.removeSource('touch:1'); assert.ok(i.consume().released.has('jump'));
});
test('short taps between ticks retain press and release; OS repeat does not retrigger', () => {
  const i = new ActionInput(); i.key('Space', true); i.key('Space', false);
  const s = i.consume(); assert.ok(s.pressed.has('jump')); assert.ok(s.released.has('jump')); assert.equal(s.held.size, 0);
  i.key('Space', true); i.consume(); i.key('Space', true); assert.equal(i.consume().pressed.size, 0);
});
test('gamepad deadzone/disconnect and focus clear release every original action', () => {
  const i = new ActionInput();
  i.gamepads([{ connected: true, index: 0, axes: [0.8, -1], buttons: [] }]);
  assert.ok(i.held.has('turnRight')); assert.ok(i.held.has('forward'));
  i.gamepads([]); assert.equal(i.held.size, 0);
  i.gamepads([{ connected: true, index: 0, axes: [0.1, -0.1], buttons: [] }]); assert.equal(i.held.size, 0);
  for (const a of Object.keys(ACTIONS)) i.setSource(a, [a]); i.clear(); assert.equal(i.consume().held.size, 0);
});
test('settings survive a new store instance and failed persistence is visible', () => {
  const map = new Map(), memory = { getItem: k => map.get(k) ?? null, setItem: (k, v) => map.set(k, v) };
  new BrowserStore(memory).saveSettings({ resolution: '1920x1080', renderScale: 200 });
  assert.equal(new BrowserStore(memory).settings().renderScale, 200);
  const bad = new BrowserStore({ getItem: () => null, setItem: () => { throw new Error('Quota'); } });
  assert.throws(() => bad.saveSettings({}), StorageFailure);
  map.set('kao-port-v1:settings', '{bad'); assert.throws(() => new BrowserStore(memory).settings(), StorageFailure);
});
test('the scheduler preserves tick-aligned inputs across render schedules (synthetic rate, not native parity)', () => {
  const run = frames => {
    const c = new SimulationClock(1 / 30); let distance = 0;
    for (const time of frames) c.frame(time, (dt, tick) => { if (tick >= 15 && tick < 120) distance += dt * 9; });
    return [c.ticks, distance];
  };
  const expected = run(Array.from({ length: 301 }, (_, i) => i / 30));
  for (const fps of [30, 60, 120, 144, 240]) assert.deepEqual(run(Array.from({ length: fps * 10 + 1 }, (_, i) => i / fps)), expected);
  const times = [0]; for (let t = 0; t < 10;) { t = Math.min(10, t + [0.005, 0.035, 0.08][times.length % 3]); times.push(t); }
  assert.deepEqual(run(times), expected);
});
test('long stalls suspend instead of advancing gameplay invisibly; resume has no time jump', () => {
  const c = new SimulationClock(1 / 30); let ticks = 0;
  c.frame(0, () => ticks++); assert.ok(c.frame(5, () => ticks++).interrupted); assert.equal(ticks, 0);
  c.resume(); c.frame(20, () => ticks++); c.frame(20 + 1 / 30, () => ticks++); assert.equal(ticks, 1);
});
test('pausing inside a simulation callback stops the remaining queued ticks immediately', () => {
  const c = new SimulationClock(0.008); let calls = 0;
  c.frame(0, () => {});
  c.frame(0.1, () => { calls++; c.pause(); });
  assert.equal(calls, 1); assert.equal(c.remainder, 0); assert.equal(c.suspended, true);
});
test('PD087: a per-frame step cap discards excess owed time instead of spiralling', () => {
  const c = new SimulationClock(0.008, { maxStepsPerFrame: 10 }); let ticks = 0;
  c.frame(0, () => {});
  // 0.2 s owes 25 ticks; only 10 run, the excess whole steps are dropped, the fraction is kept.
  assert.equal(c.frame(0.2045, () => ticks++).interrupted, false);
  assert.equal(ticks, 10); assert.ok(Math.abs(c.remainder - 0.0045) < 1e-9); assert.ok(Math.abs(c.droppedSeconds - 0.12) < 1e-9);
  // Under the cap the schedule is unchanged: 60 fps owes about 2 ticks per frame.
  ticks = 0; for (let i = 1; i <= 60; i++) c.frame(0.2045 + i / 60, () => ticks++);
  assert.equal(ticks, 125);
  // Gaps beyond maxGapSeconds still suspend.
  assert.ok(c.frame(5, () => ticks++).interrupted);
  // The default keeps the original's unbounded catch-up.
  const unbounded = new SimulationClock(0.008); let all = 0; unbounded.frame(0, () => {}); unbounded.frame(0.2045, () => all++); assert.equal(all, 25);
});
test('PD090: touch-device Auto keeps a 1280×720 pixel budget, never below ratio 1, presets unaffected', () => {
  const opts = { autoPixels: 1280 * 720 };
  const phone = renderDimensions({}, 411, 834, 2.625, 16384, undefined, opts);
  assert.equal(phone.budgeted, true); assert.ok(phone.width * phone.height <= 1280 * 720 + 2000);
  assert.ok(Math.abs(phone.width / phone.height - 411 / 834) < 0.01); assert.equal(phone.aspect, 411 / 834);
  assert.deepEqual([renderDimensions({}, 411, 834, 2.625).width, renderDimensions({}, 411, 834, 2.625).budgeted], [1079, false]);
  const tablet = renderDimensions({}, 1366, 1024, 2, 16384, undefined, opts);
  assert.deepEqual([tablet.width, tablet.height, tablet.budgeted], [1366, 1024, true]);
  const low = renderDimensions({}, 411, 834, 1.25, 16384, undefined, opts);
  assert.deepEqual([low.width, low.budgeted], [514, false]);
  const preset = renderDimensions({ resolution: '1920x1080' }, 411, 834, 2.625, 16384, undefined, opts);
  assert.deepEqual([preset.width, preset.height, preset.budgeted], [1920, 1080, false]);
  const scaled = renderDimensions({ renderScale: 50 }, 411, 834, 2.625, 16384, undefined, opts);
  assert.equal(scaled.width, Math.round(phone.width * 0.5));
});
