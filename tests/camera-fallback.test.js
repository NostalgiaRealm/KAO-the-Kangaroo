import test from 'node:test';
import assert from 'node:assert/strict';
import { NativeCamera } from '../src/game/camera.js';

const actor = () => ({ position: { x: 0, y: 20, z: 0 }, yawUnits: 0, tick: 1, lookEligible: true });
const config = { 'cma.dist': 180, 'cma.target': 10, 'cma.origin': 250 };
const near = (a, b) => assert.ok(Math.abs(a-b) < .0001, `${a} != ${b}`);

test('camera fallback backs off 28 from the intersection plane, delaying endpoint X/Z until next tick', () => {
  const player = actor(), checks = [], segments = [];
  const camera = new NativeCamera(player, config, {
    smoothing: false,
    isSafe: candidate => { checks.push({ ...candidate }); return checks.length > 21; },
    intersectSegment: (from, to, options) => {
      segments.push({ from, to, options });
      return { point: { x: 0, y: from.y+(to.y-from.y)*100/to.z, z: 100 }, plane: [0,0,1,-100] };
    },
  });
  const previous = { ...camera.endpoint }; camera.endpoint.y = 900;
  camera.update({}, player);
  assert.equal(checks.length, 23); // 21 candidates, fallback, diagnostic retry.
  assert.equal(segments.length, 1); assert.deepEqual(segments[0].options, { objectMask: 3 });
  near(segments[0].to.z, 203); // Last failed table entry used currentDistance - 5.
  near(camera.currentDistance, 72); near(camera.currentHeight, 30+240*72/203);
  assert.equal(camera.failTicks, 0); assert.equal(camera.collisionFallbackPending, false);
  assert.equal(camera.endpoint.x, previous.x); assert.equal(camera.endpoint.z, previous.z);
  assert.equal(camera.endpoint.y, 270);
  camera.update({}, player, { tick: 1 });
  near(camera.endpoint.z, 77); assert.equal(checks.length, 24);
});

test('after four failures the native cycle alternates optimum, above-head, and intersection', () => {
  const player = actor(), checks = [], segments = [];
  const camera = new NativeCamera(player, config, {
    isSafe: candidate => { checks.push({ ...candidate }); return false; },
    intersectSegment: (from, to) => { segments.push({ from, to }); return null; },
  });
  for (let tick = 0; tick < 7; tick++) {
    const start = checks.length; camera.update({}, player, { tick });
    assert.equal(camera.failTicks, tick+1);
    assert.equal(checks.length-start, tick < 4 ? 22 : 5);
    const fallback = checks.at(-1);
    if (tick === 4) { near(fallback.z, 208); assert.equal(fallback.y, 270); }
    if (tick === 5) { near(fallback.z, 20); assert.equal(fallback.y, 300); }
  }
  assert.equal(segments.length, 5);
  near(segments[4].to.z, 208); // Last of four candidates leaves distance fixed.
  assert.equal(camera.snapshot().failTicks, 7);
});

test('fallback reflects both segment points and plane normals for prepared world coordinates', () => {
  const player = actor(); let count = 0, segment;
  const camera = new NativeCamera(player, config, {
    coordinateZ: -1,
    isSafe: () => ++count > 21,
    intersectSegment: (from, to) => {
      segment = { from, to };
      return { point: { x: 0, y: from.y+(to.y-from.y)*(-100)/to.z, z: -100 }, plane: [0,0,-1,-100] };
    },
  });
  camera.update({}, player);
  near(segment.to.z, -203); near(camera.currentDistance, 72);
  near(camera.currentHeight, 30+240*72/203);
  assert.equal(camera.failTicks, 0);
});

test('an unavailable intersection query remains explicit instead of fabricating a clear segment', () => {
  const player = actor(), camera = new NativeCamera(player, config, { isSafe: () => false });
  camera.endpoint.y = 900; camera.update({}, player);
  assert.equal(camera.failTicks, 1); assert.equal(camera.collisionFallbackPending, true);
  assert.equal(camera.currentDistance, 208); assert.equal(camera.endpoint.y, 270);
});
