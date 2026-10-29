import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {nativeFilmSkyTick} from '../src/game/film-sky-clock.js';
import {nativeSkyScroll} from '../src/sky.js';

test('shipped intro cuts retain the original accumulated sky phase', () => {
  const manifest = JSON.parse(fs.readFileSync('public/assets/manifest.json', 'utf8'));
  const durations = manifest.intro.map(({scene}) => {
    const data = JSON.parse(fs.readFileSync(`public/assets/scenes/${scene}.json`, 'utf8'));
    return (data.camera.tracks[0].frameCount - 1) * 8;
  });
  assert.deepEqual(durations, [2800, 240, 120, 272, 480, 1720, 800, 680]);
  // Native next-shot dispatch bypasses the old shot's final ordinary update.
  // Each complete shot therefore contributes duration/4 movement updates.
  let completedUpdates = 0;
  for (let index = 0; index < durations.length; index++) {
    const prior = durations.slice(0, index);
    assert.equal(nativeSkyScroll(nativeFilmSkyTick(0, prior)), completedUpdates * 0.14 / 256);
    assert.equal(nativeSkyScroll(nativeFilmSkyTick(3, prior)), completedUpdates * 0.14 / 256);
    assert.equal(nativeSkyScroll(nativeFilmSkyTick(4, prior)), (completedUpdates + 1) * 0.14 / 256);
    completedUpdates += durations[index] / 4;
  }
  // Shot4's reference image exposed the former local-clock reset: it has
  // already accumulated110.6source texels before that shot begins.
  assert.equal(nativeFilmSkyTick(255, durations.slice(0, 3)), 3415);
  assert.equal(nativeSkyScroll(nativeFilmSkyTick(0, durations.slice(0, 3))), 110.60000000000001 / 256);
});

test('an independent film starts from zero and invalid cut phases are rejected', () => {
  assert.equal(nativeFilmSkyTick(0), 0);
  assert.equal(nativeFilmSkyTick(125), 125);
  assert.throws(() => nativeFilmSkyTick(0, [3]), RangeError);
  assert.throws(() => nativeFilmSkyTick(-1, [2800]), RangeError);
});
