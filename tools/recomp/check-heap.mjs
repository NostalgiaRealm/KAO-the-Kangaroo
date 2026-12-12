#!/usr/bin/env node
// Check of the game's heap (recomp/host/win32.js Heap, PD194): 40 rounds of 3,000 allocations of mixed sizes (some
// zeroed, some reallocated), 97 % freed after each round. Fails on misalignment, overlap, lost or unzeroed data, or a
// top that keeps climbing; at the end everything is freed and the heap must be empty again.
// Usage: node tools/recomp/check-heap.mjs
import { Heap } from '../../recomp/host/win32.js';
const buf = new ArrayBuffer(64 << 20), m = { u8: new Uint8Array(buf), u32: new Uint32Array(buf) };
const h = new Heap(m, 0x10000, 64 << 20);
let seed = 12345; const rnd = () => ((seed = (seed * 1103515245 + 12345) >>> 0) / 4294967296);
const live = new Map();   // p -> [size, tag]
let ops = 0, maxTop = 0;
const check = () => {
  const sorted = [...live].sort((a, b) => a[0] - b[0]);
  for (let i = 1; i < sorted.length; i++) { const [p, [s]] = sorted[i - 1]; if (p + s > sorted[i][0] - 16) throw new Error('overlap at op ' + ops); }
  for (const [p, [s, tag]] of live) for (let k = 0; k < s; k += 97) if (m.u8[p + k] !== tag) throw new Error('corrupt at op ' + ops);
};
for (let round = 0; round < 40; round++) {
  // a "level": many sizes allocated, most freed, a few kept
  for (let i = 0; i < 3000; i++) {
    const size = rnd() < 0.1 ? Math.floor(rnd() * 60000) : Math.floor(rnd() * 3000);
    const zero = rnd() < 0.3;
    const p = h.alloc(size, zero); ops++;
    if (p & 15) throw new Error('align');
    if (zero) for (let k = 0; k < size; k += 61) if (m.u8[p + k]) throw new Error('not zeroed');
    const tag = (ops * 7) & 255; m.u8.fill(tag, p, p + size); live.set(p, [size, tag]);
    if (rnd() < 0.05 && live.size) { const [q, [s, t]] = [...live][Math.floor(rnd() * live.size)]; const ns = Math.floor(rnd() * 5000); const r = h.realloc(q, ns); live.delete(q); for (let k = 0; k < Math.min(s, ns); k += 53) if (m.u8[r + k] !== t) throw new Error('realloc lost data'); m.u8.fill(t, r, r + ns); live.set(r, [ns, t]); }
  }
  for (const p of [...live.keys()]) if (rnd() < 0.97) { h.release(p); live.delete(p); }
  check();
  maxTop = Math.max(maxTop, h.stats().top);
}
const st = h.stats(); let inUse = 0; for (const [p] of live) inUse += h.cap(p);
console.log(JSON.stringify({ ops, live: live.size, top: (st.top / 1048576).toFixed(1), maxTop: (maxTop / 1048576).toFixed(1), inUse: (st.inUse / 1048576).toFixed(2), counted: (inUse / 1048576).toFixed(2), free: (st.free / 1048576).toFixed(1) }));
for (const p of [...live.keys()]) h.release(p);
console.log('all freed: top', h.stats().top, 'inUse', h.stats().inUse, 'free', h.stats().free);
if (maxTop > 32 << 20) throw new Error('the top climbed to ' + maxTop);
if (h.stats().top || h.stats().inUse || h.stats().free) throw new Error('not empty after freeing everything');
console.log('heap check ok');
