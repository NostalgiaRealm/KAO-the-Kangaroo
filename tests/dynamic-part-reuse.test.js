import test from 'node:test';
import assert from 'node:assert/strict';
import { TriangleWorld } from '../src/game/collision.js';

// PD088: updateDynamicPart reuses item storage. A reused bucket must hold exactly
// what a freshly built bucket holds for the same part.
const view = bucket => bucket.items.map(item => ({
  triangle: [item.triangle.a, item.triangle.b, item.triangle.c].map(v => v.toArray()),
  normal: item.normal.toArray(), planeDistance: item.planeDistance, box: [item.box.min.toArray(), item.box.max.toArray()],
  polygon: item.polygon.map(v => v.toArray()), owner: [item.ownerBox.min.toArray(), item.ownerBox.max.toArray()],
  rest: [item.nativeProxyPlane, item.type, item.damage, item.name, item.sourceOffset, item.faceIndex, item.kind, item.supportPart, item.enabled],
}));
function part(seed, { polygons = true, proxy = true, quad = true } = {}) {
  let s = seed; const r = () => { s = (s * 1103515245 + 12345) & 0x7fffffff; return s / 0x7fffffff * 200 - 100; };
  const positions = new Float32Array(Array.from({ length: 18 }, r));
  return { name: 'p', kind: 'proxy', sourceOffset: 7, damage: 3, nativeProxyPlane: proxy, positions,
    indices: [0, 1, 2, 0, 2, 3, 4, 5, 1], types: [0x80, 0, 0x4000], supportParts: [-1, 2, 2], faceIndices: polygons ? [0, 0, 1] : undefined,
    polygons: polygons ? [quad ? [0, 1, 2, 3] : [0, 1, 2], [4, 5, 1]] : undefined };
}
test('PD088: reused dynamic-part buckets match freshly built buckets', () => {
  const world = new TriangleWorld([]);
  const cases = [part(1), part(2), part(3, { proxy: false }), part(4, { polygons: false }), part(5, { quad: false }), part(6), { ...part(7), queryBounds: { min: [-1, -2, -3], max: [4, 5, 6] } }];
  let previous;
  for (const p of cases) {
    const reused = world.updateDynamicPart(p), fresh = new TriangleWorld([]).updateDynamicPart(p);
    if (previous) assert.equal(reused, previous, 'bucket storage is reused');
    assert.deepEqual(view(reused), view(fresh));
    assert.deepEqual([reused.box.min.toArray(), reused.box.max.toArray()], [fresh.box.min.toArray(), fresh.box.max.toArray()]);
    previous = reused;
  }
});
test('PD088: deferred items use the positions captured at update time and are built by queries', () => {
  const p = { ...part(11), bounds: { min: [-100, -100, -100], max: [100, 100, 100] } }, expected = view(new TriangleWorld([]).updateDynamicPart(p));
  const world = new TriangleWorld([]), bucket = world.updateDynamicPart(p);
  assert.ok(bucket.pending, 'triangles are deferred while the owner box is known');
  p.positions.fill(5); // the producer mutates its buffer in place after the update
  assert.ok(world.nearby({ x: 0, y: 0, z: 0 }, 150, { objectMask: 1 }).length > 0);
  assert.equal(bucket.pending, null, 'an overlapping query builds the triangles');
  assert.deepEqual(view(bucket), expected);
  // Without owner bounds the bucket box needs the triangles, so they are built at once.
  const unbounded = new TriangleWorld([]).updateDynamicPart(part(12));
  assert.equal(unbounded.pending, null);
});
