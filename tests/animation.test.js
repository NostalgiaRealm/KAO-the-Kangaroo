import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {spawnSync} from 'node:child_process';
import {poseModel, poseBlendedModel, vertexGroupIndex, nativeSlerp, ModelAnimation} from '../src/animation.js';

const key = (group = 0, rz = 0, tx = 0, reverse = false) => [group & 255, (group >> 8) | (reverse ? 128 : 0), 0, 0, rz, tx, 0, 0];
const motion = (name, keys) => ({name, frameCount: keys.length, keys: keys.map(k => [k])});
const model = (groups, motions) => ({objects: [{name: 'part', vertexCount: 1, groups: groups.map(v => [v])}], mesh: {sourceIndices: [0, 0]}, motions});
const close = (actual, expected, epsilon = 2e-6) => actual.forEach((v, i) => assert.ok(Math.abs(v - expected[i]) < epsilon, `${i}: ${v} != ${expected[i]}`));

test('rigid quarter-turn interpolation preserves radius and wraps last to first', () => {
  const turn = motion('turn', [key(), key(0, 16384)]), data = model([[1, 0, 0]], [turn]);
  const vertices = new Float32Array(3);
  poseModel(data, turn, 0.5, vertices);
  close(vertices, [Math.SQRT1_2, 0, -Math.SQRT1_2]);
  assert.ok(Math.abs(Math.hypot(...vertices) - 1) < 1e-6);
  poseModel(data, turn, 1.5, vertices); close(vertices, [Math.SQRT1_2, 0, -Math.SQRT1_2]);
  poseModel(data, turn, -0.5, vertices); close(vertices, [Math.SQRT1_2, 0, -Math.SQRT1_2]);
});

test('four-key blend interpolates shape and translation before applying rigid rotation', () => {
  const a = motion('a', [key(), key(1, 16384, 4)]), b = motion('b', [key(1, 16384, 6), key(2, 32768, 8)]);
  const data = model([[1, 0, 0], [3, 0, 0], [5, 0, 0]], [a, b]);
  close(poseBlendedModel(data, a, 0.5, b, 0.5, 0.5, new Float32Array(3)), [4.5, 0, -3]);
});

test('group uses 15 bits; bit 15 reverses the matrix without hiding a part', () => {
  const groups = Array.from({length: 257}, () => [0, 0, 0]); groups[256] = [2, 3, 4];
  const a = motion('a', [key(256, 0, 10, true)]), b = motion('b', [key(256, 0, 20)]), data = model(groups, [a, b]);
  assert.equal(vertexGroupIndex(a.keys[0][0]), 256);
  close(poseModel(data, a, 0, new Float32Array(3)), [8, -4, 3]);
  // Native reversal follows the source current key, even when weight reaches one.
  close(poseBlendedModel(data, a, 0, b, 0, 1, new Float32Array(3)), [18, -4, 3]);
});

test('SLERP handles equivalent negative quaternions and normalizes the small-angle path', () => {
  close(nativeSlerp([0, 0, 0, 1], [0, 0, 0, -1], 0.5), [0, 0, 0, 1]);
  assert.ok(Math.abs(Math.hypot(...nativeSlerp([0, 0, 0, 1], [0.001, 0, 0, 1], 0.3)) - 1) < 1e-7);
});

test('ModelAnimation writes all texture-split instances and updates fractional frames', () => {
  const turn = motion('turn', [key(), key(0, 16384)]), data = model([[1, 0, 0]], [turn]);
  const position = {array: new Float32Array(6), needsUpdate: false};
  const animation = new ModelAnimation(data, {geometry: {getAttribute: () => position}});
  animation.interpolated(0.5);
  close(position.array, [Math.SQRT1_2, 0, -Math.SQRT1_2, Math.SQRT1_2, 0, -Math.SQRT1_2]);
  assert.equal(position.needsUpdate, true);
  animation.interpolated(0.75);
  assert.ok(position.array[0] < 0.5);
  assert.equal(animation.set('TURN'), true);
});

test('shipped hero poses agree with converter across combined-axis rotations', t => {
  const path = 'public/assets/models/charact/denis.win/output.bin.json';
  if (!fs.existsSync(path)) { t.skip('Prepare owned assets first'); return; }
  const data = JSON.parse(fs.readFileSync(path));
  const result = spawnSync('python3', ['-c', `import sys,json
sys.path.insert(0,'tools')
from kao_formats import pose_vertices
m=json.load(open('${path}'))
print(json.dumps([pose_vertices(m['objects'],x['keys'][0]) for x in m['motions'][:4]]))`], {encoding: 'utf8', maxBuffer: 4 * 1024 * 1024});
  assert.equal(result.status, 0, result.stderr);
  const expected = JSON.parse(result.stdout);
  for (let i = 0; i < expected.length; i++) {
    const output = new Float32Array(expected[i].length * 3);
    poseModel(data, data.motions[i], 0, output);
    close(output, expected[i].flat(), 0.0001);
  }
});
