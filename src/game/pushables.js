import { Matrix4 } from 'three';
import {nativeAdd,nativeMultiply} from './native-float.js';

/** Recovered translation/rollback portion of pushing: 0x4acfd0 and0x466de0.
 * begin() requires an original-compatible acquired face/direction; proximity
 * or visual bounds alone are deliberately not treated as a push contact. */
export class NativePushables {
  constructor(data, { isCollidable = r => !(r.flags & 0x20), isBlocked = () => false, onUpdate = () => {} } = {}) {
    this.records = new Map(); this.active = null;
    this.isCollidable = isCollidable; this.isBlocked = isBlocked; this.onUpdate = onUpdate;
    for (const part of data.collisions || []) if (part.kind === 'pushable') {
      const r = { id: part.sourceOffset, name: part.name, flags: part.flags, part,
        offset: [0, 0, 0], appliedOffset: [1, 1, 1], bounds: null,
        matrix: new Matrix4(), previousMatrix: new Matrix4() };
      this.records.set(r.id, r); this.apply(r);
    }
  }
  apply(r) {
    // The source only regenerates vertices, bounds and planes when an offset
    // component differs by more than float32(0.0001).
    if (!r.offset.some((v, i) => Math.abs(v - r.appliedOffset[i]) > Math.fround(.0001))) return false;
    r.previousMatrix.copy(r.matrix); r.matrix.makeTranslation(...r.offset); r.appliedOffset = [...r.offset];
    const p = r.part.positions, min = [Infinity, Infinity, Infinity], max = [-Infinity, -Infinity, -Infinity];
    for (let i = 0; i < p.length; i++) { const axis = i % 3, value = Math.fround(p[i] + r.offset[axis]); min[axis] = Math.min(min[axis], value); max[axis] = Math.max(max[axis], value); }
    r.bounds = { min, max }; this.onUpdate(r); return true;
  }
  begin(id, playerOrigin, direction) {
    const r = this.records.get(id); if (!r || !this.isCollidable(r)) return false;
    this.active = { id, origin: [...playerOrigin], direction: [...direction], baseOffset: [...r.offset], progress: 0 };
    return true;
  }
  release() { this.active = null; }
  advance(playerPosition, { testOnly = false } = {}) {
    const a = this.active; if (!a) return 0;
    const r = this.records.get(a.id);
    if (!this.isCollidable(r)) { this.release(); return 0; }
    //466dfe-466e28 and466e48-466e91 round every FSUB/FMUL/FADD.
    const progress = nativeAdd(nativeMultiply(a.direction[2], Math.fround(playerPosition[2] - a.origin[2])), nativeMultiply(a.direction[0], Math.fround(playerPosition[0] - a.origin[0])));
    if (progress < a.progress) return 1;
    const previous = [...r.offset];
    r.offset = a.direction.map((v, i) => nativeAdd(nativeMultiply(v, progress), a.baseOffset[i])); this.apply(r);
    const blocked = this.isBlocked(r) ? 1 : 0;
    if (!blocked && !testOnly) { a.progress = progress; return 0; }
    r.offset = previous; this.apply(r); return blocked;
  }
  capture() { return { offsets: [...this.records].map(([id, r]) => [id, [...r.offset]]), active: structuredClone(this.active) }; }
  restore(snapshot) {
    for (const [id, offset] of snapshot.offsets) { const r = this.records.get(id); if (r) { r.offset = [...offset]; this.apply(r); r.previousMatrix.copy(r.matrix); } }
    this.active = structuredClone(snapshot.active);
  }
}
