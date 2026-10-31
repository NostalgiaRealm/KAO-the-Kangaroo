/** Original T83d rigid and vertex-group animation.
 * Native: 0x410590 packed angles, 0x411d70 four-key pose, 0x498400 SLERP.
 * Geometry remains in source Z-up axes until the final [x,z,-y] mapping. */
const IDENTITY_KEY = Object.freeze([0, 0, 0, 0, 0, 0, 0, 0]);
const sine = new Float32Array(10240);
for (let i = 0; i < 8192; i++) sine[i] = Math.sin(i * 0.0007669904152862728);
for (const [i, value] of [[0, 0], [2048, 1], [4096, 0], [6144, -1]]) sine[i] = value;
sine.set(sine.subarray(0, 2048), 8192);
const quaternionCache = new WeakMap();
const f = Math.fround;
const lerp = (a, b, t) => a + (b - a) * t;
export const vertexGroupIndex = key => key[0] | ((key[1] & 127) << 8);

export function keyQuaternion(key) {
  let q = quaternionCache.get(key);
  if (q) return q;
  // Native unsigned negation happens before the half-angle table shift.
  const ix = ((-key[2]) & 65535) >>> 4, iy = key[3] >>> 4, iz = ((-key[4]) & 65535) >>> 4;
  const sx = sine[ix], cx = sine[ix + 2048], sy = sine[iy], cy = sine[iy + 2048], sz = sine[iz], cz = sine[iz + 2048];
  const cc = Math.fround(cx * cz), sc = Math.fround(sx * cz), cs = Math.fround(cx * sz), ss = Math.fround(sx * sz);
  // 410633..41066d rounds each product before the final PC24 sum.
  q = [f(f(cy * sc) - f(sy * cs)), -f(f(sy * cc) + f(cy * ss)), f(f(cy * cs) - f(sy * sc)), f(f(cy * cc) + f(sy * ss))];
  quaternionCache.set(key, q);
  return q;
}

export function nativeSlerp(a, b, t) {
  t = f(t); // The original function receives a float argument.
  // 49840e..498428 accumulates X, Z, Y, W at gameplay PC24.
  let dot = f(f(f(f(a[0] * b[0]) + f(a[2] * b[2])) + f(a[1] * b[1])) + f(a[3] * b[3]));
  const negative = dot < 0;
  if (negative) dot = -dot;
  let left = f(1 - t), right = t;
  // Double at native 0x4c7668 is 0.00001. The small-angle path still normalizes.
  if (f(1 - dot) > 0.00001) {
    // CRT 4b308d rounds the product/sqrt before FPATAN. FPATAN and
    // FSIN retain precision until the following ordinary arithmetic.
    const angle = Math.atan2(f(Math.sqrt(f(f(1 - dot) * f(1 + dot)))), dot), divisor = Math.sin(angle);
    left = f(Math.sin(f(f(1 - t) * angle)) / divisor);
    right = f(Math.sin(f(t * angle)) / divisor);
  }
  if (negative) right = -right;
  const q = a.map((v, i) => f(f(v * left) + f(b[i] * right)));
  // 4984f4..498512 sums Y², Z², W², X², then uses one reciprocal.
  const norm = f(Math.sqrt(f(f(f(f(q[1] * q[1]) + f(q[2] * q[2])) + f(q[3] * q[3])) + f(q[0] * q[0]))));
  if (!(norm > 0)) return q;
  const reciprocal = f(1 / norm);
  return q.map(v => f(v * reciprocal));
}

function keysAt(motion, frame) {
  if (!motion?.keys?.length) return {a: [], b: [], fraction: 0};
  const count = motion.frameCount;
  const wrapped = ((frame % count) + count) % count, current = Math.floor(wrapped);
  return {a: motion.keys[current], b: motion.keys[(current + 1) % count], fraction: wrapped - current};
}

/** Blend source-space shapes and translations, and SLERP their rigid rotations.
 * The reversal flag belongs to the source motion's current key in the native
 * routine. It negates the rigid matrix; it is not a part-visibility flag. */
export function poseBlendedModel(data, source, sourceFrame, target, targetFrame, weight, output) {
  const sourceKeys = keysAt(source, sourceFrame), targetKeys = keysAt(target, targetFrame);
  let cursor = 0;
  for (let oi = 0; oi < data.objects.length; oi++) {
    const object = data.objects[oi];
    if (!object.groups.length) continue;
    const a = sourceKeys.a[oi] || IDENTITY_KEY, b = sourceKeys.b[oi] || a;
    const c = targetKeys.a[oi] || IDENTITY_KEY, d = targetKeys.b[oi] || c;
    const sa = sourceKeys.fraction, tb = targetKeys.fraction;
    const qSource = nativeSlerp(keyQuaternion(a), keyQuaternion(b), sa);
    const qTarget = nativeSlerp(keyQuaternion(c), keyQuaternion(d), tb);
    const [x, y, z, w] = nativeSlerp(qSource, qTarget, weight);
    const sign = a[1] & 128 ? -1 : 1;
    // Transpose of conventional quaternion rotation: the native uses row vectors.
    const m00 = sign * (1 - 2 * (y * y + z * z)), m01 = sign * 2 * (x * y + z * w), m02 = sign * 2 * (x * z - y * w);
    const m10 = sign * 2 * (x * y - z * w), m11 = sign * (1 - 2 * (x * x + z * z)), m12 = sign * 2 * (y * z + x * w);
    const m20 = sign * 2 * (x * z + y * w), m21 = sign * 2 * (y * z - x * w), m22 = sign * (1 - 2 * (x * x + y * y));
    const tx = lerp(lerp(a[5], b[5], sa), lerp(c[5], d[5], tb), weight);
    const ty = lerp(lerp(a[6], b[6], sa), lerp(c[6], d[6], tb), weight);
    const tz = lerp(lerp(a[7], b[7], sa), lerp(c[7], d[7], tb), weight);
    const ga = object.groups[vertexGroupIndex(a)], gb = object.groups[vertexGroupIndex(b)];
    const gc = object.groups[vertexGroupIndex(c)], gd = object.groups[vertexGroupIndex(d)];
    if (!ga || !gb || !gc || !gd) throw new RangeError(`Invalid animation group for ${object.name}`);
    for (let vi = 0; vi < object.vertexCount; vi++) {
      const px = lerp(lerp(ga[vi][0], gb[vi][0], sa), lerp(gc[vi][0], gd[vi][0], tb), weight);
      const py = lerp(lerp(ga[vi][1], gb[vi][1], sa), lerp(gc[vi][1], gd[vi][1], tb), weight);
      const pz = lerp(lerp(ga[vi][2], gb[vi][2], sa), lerp(gc[vi][2], gd[vi][2], tb), weight);
      output[cursor++] = tx + m00 * px + m01 * py + m02 * pz;
      output[cursor++] = tz + m20 * px + m21 * py + m22 * pz;
      output[cursor++] = -(ty + m10 * px + m11 * py + m12 * pz);
    }
  }
  return output;
}

export function poseModel(data, motion, frame, output) {
  return poseBlendedModel(data, motion, frame, motion, frame, 0, output);
}

/** PD093: proxy display poses are computed once per presented frame, not every
 * tick. The vertices and the geometry version follow when read or when
 * `flushPendingPoses` runs before drawing (PD113: not for a culled proxy or one
 * drawn from its world positions, which do not read this geometry). */
const pendingPoses = new Set();
export function flushPendingPoses() { for (const animation of pendingPoses) { const data = animation.mesh.userData; if (!data?.nativeCulled && !data?.nativeWorldOnly) animation.flushPose(); } }

export class ModelAnimation {
  constructor(data, mesh) {
    this.data = data; this.mesh = mesh;
    this.motion = data.motions[0]; this.frame = 0; this.pendingPose = null;
    this.storedVertices = new Float32Array(data.objects.reduce((n, o) => n + o.vertexCount * 3, 0));
    this.motions = new Map(data.motions.map(m => [m.name.toLowerCase(), m]));
    this.lastFrame = -1; this.lastPair = null; this.name = this.motion?.name;
  }
  get vertices() { if (this.pendingPose) this.flushPose(); return this.storedVertices; }
  set vertices(value) { this.discardPose(); this.storedVertices = value; }
  flushPose() {
    const pending = this.pendingPose; if (!pending) return;
    this.discardPose();
    poseBlendedModel(this.data, pending.motion, pending.sourceFrame, pending.motion, pending.targetFrame, pending.weight, this.storedVertices);
    this.copyGeometry(pending.attribute).needsUpdate = true;
  }
  discardPose() { if (this.pendingPose) { this.pendingPose = null; pendingPoses.delete(this); } }
  set(name, frame = 0) {
    const motion = this.motions.get(name.toLowerCase());
    if (!motion) return false;
    this.flushPose();
    this.motion = motion; this.name = motion.name; this.frame = frame; this.lastFrame = -1; this.lastPair = null; return true;
  }
  copyGeometry(attribute = this.mesh.geometry.getAttribute('position')) {
    const values = attribute.array, vertices = this.storedVertices;
    this.data.mesh.sourceIndices.forEach((v, i) => {
      values[i * 3] = vertices[v * 3]; values[i * 3 + 1] = vertices[v * 3 + 1]; values[i * 3 + 2] = vertices[v * 3 + 2];
    });
    return attribute;
  }
  updateGeometry() { this.copyGeometry().needsUpdate = true; }
  apply(frame = this.frame) {
    if (!this.motion) return;
    const wrapped = ((frame % this.motion.frameCount) + this.motion.frameCount) % this.motion.frameCount;
    if (wrapped === this.lastFrame) return;
    this.discardPose();
    this.lastFrame = wrapped; this.lastPair = null;
    poseModel(this.data, this.motion, wrapped, this.vertices);
    this.updateGeometry();
  }
  blend(sourceName, sourceFrame, targetName, targetFrame, weight) {
    const source = this.motions.get(sourceName.toLowerCase()), target = this.motions.get(targetName.toLowerCase());
    if (!source || !target) return;
    this.discardPose();
    poseBlendedModel(this.data, source, sourceFrame, target, targetFrame, weight, this.storedVertices);
    this.updateGeometry(); this.lastFrame = -1; this.lastPair = null;
  }
  /**4136d0 selects two integer keys before411d70 blends them. This is
   * separate from fractional film/hero motion frames and preserves source
   * reversal when an ordinary proxy runs backward or clamps an endpoint. */
  poseFrames(sourceFrame,targetFrame,weight) {
    if (!this.motion) return;
    const pair=this.lastPair;
    if(pair&&pair[0]===this.motion&&pair[1]===sourceFrame&&pair[2]===targetFrame&&pair[3]===weight)return;
    const attribute=this.mesh.geometry.getAttribute('position');
    this.pendingPose={motion:this.motion,sourceFrame,targetFrame,weight,attribute};pendingPoses.add(this);
    this.lastFrame=-1;this.lastPair=[this.motion,sourceFrame,targetFrame,weight];
  }
  interpolated(frame) { this.apply(frame); }
}
