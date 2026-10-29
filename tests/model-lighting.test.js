import test from 'node:test';
import assert from 'node:assert/strict';
import { Matrix4, MeshBasicMaterial } from 'three';
import { nativeNormalIntensity, nativeModelColors, applyNativeColorModulation } from '../src/model-lighting.js';
test('native view-space X lighting lookup keeps asymmetric clamp and byte rounding', () => {
  assert.equal(nativeNormalIntensity(1, 0, 0), .25);
  assert.equal(nativeNormalIntensity(-1, 0, 0), Math.fround(.98));
  assert.equal(nativeNormalIntensity(0, 1, 0), .75);
  assert.equal(nativeNormalIntensity(0, 0, 0), 0);
  const colors = nativeModelColors([0,0,0, 0,1,0, 0,0,1], [[0,1,2]], new Matrix4(), [0,1,2]);
  assert.ok([...colors].every(v => Math.abs(v - 63 / 255) < 1e-7));
  const opposite = nativeModelColors([0,0,0, 0,1,0, 0,0,1], [[0,1,2]], new Matrix4().makeRotationY(Math.PI), [0,1,2]);
  assert.ok([...opposite].every(v => Math.abs(v - 249 / 255) < 1e-7));
});
test('shared source normals are averaged independent of display duplication', () => {
  const positions = [0,0,0, 0,1,0, 0,0,1, 10,0,0];
  const colors = nativeModelColors(positions, [[0,1,2],[0,2,3]], new Matrix4(), [0,1,0,3]);
  assert.deepEqual([...colors.slice(0,3)], [...colors.slice(6,9)]);
  assert.ok(colors[0] > colors[3]); // Equal face weights, despite different areas.
});
test('encoded modulation hook composes and is idempotent', () => {
  const material = new MeshBasicMaterial(); let previous = 0;
  material.onBeforeCompile = () => previous++;
  applyNativeColorModulation(material); applyNativeColorModulation(material);
  const shader = { fragmentShader: '#include <color_fragment>' }; material.onBeforeCompile(shader);
  assert.equal(previous, 1); assert.match(shader.fragmentShader, /sRGBTransferOETF/); assert.match(shader.fragmentShader, /sRGBTransferEOTF/);
  assert.equal(material.toneMapped, false);
});
test('encoded modulation reinstalls on a Three material clone', () => {
  const original=applyNativeColorModulation(new MeshBasicMaterial()),clone=original.clone();
  assert.equal(clone.userData.nativeEncodedModulation,true);
  applyNativeColorModulation(clone);
  const shader={fragmentShader:'#include <color_fragment>'};clone.onBeforeCompile(shader);
  assert.match(shader.fragmentShader,/sRGBTransferOETF/);assert.match(shader.fragmentShader,/sRGBTransferEOTF/);
});
