// Corrections of original defects that the 1.x port made (PD178), as narrow wraps of the functions concerned. Each
// changes only the defective value; everything else runs as the original computes it.
//
// Sky sprites (1.x: docs/native-moon-sky.md). 0x4a2190(sprite) writes the sprite's quad: indices +0x80..+0x8c, U at
// +0x90..+0x9c, V at +0xa0..+0xac (floats). Corner 3 (bottom left) gets U 255, V 0, the same as corner 1, so the
// second triangle shows the wrong half of the sun, moon or nebula bitmap. Corrected: corner 3 (0, 255).
//
// Character reflections (1.x: docs/native-reflections.md). Records at 0x52b2f8 (stride 0x190, count 0x53eb78):
// +0x74 the projected vertices, +0x78 the mirrored ones (0x20 bytes each, RGB at +0x1c). 0x43c040 projects the
// mirror through 0x494f00 (the call at 0x43c275), which writes +0x00..+0x18 only; 0x413f60 then draws the mirror with
// whatever bytes the heap block held at +0x1c. Corrected: after that call, each mirrored vertex takes the RGB the
// lighting just wrote into the same vertex of the projected buffer.
//
// Proxy reflections (1.x: docs/native-reflections.md). 0x4aa480 projects a deformed or activated proxy into +0x3c
// and, over a reflective floor (+0x90), its mirror into +0x40, then draws "the mirror" with 0x46d8f0 (calls at
// 0x4aa669, 0x4aa6c7), which only ever reads +0x3c: the normal geometry is drawn twice and the reflection is missing.
// Corrected: for those two calls 0x46d8f0 gets the mirror at +0x3c, and the culling it sets (render state 4 through
// *0x5ccda8, 2) is turned the other way, 3, as the original's own mirrored draws do (0x413f60).
// Particles (1.x: docs/native-enemy-particles.md, native-vehicle-effects.md, native-anvil-particles.md,
// native-stun-particles.md, native-ring-particles.md). Groups at 0x58d5a8 + 0xe0 i: +0x00 live count, +0x14 particles
// (0x60 each, the billboard or mesh at +0x54), +0x18 in use, +0x84 lifetime, +0x88 age. The generic constructor
// 0x4794d0(group, capacity, count, descriptor by value at esp+0x10.., update thunk at esp+0x78, init thunk at esp+0x7c)
// sets +0x84 and +0x88 to 0 and runs the init callback per particle.
// - Class4 (update 0x47b1c0, thunk 0x401168): its constructors 0x4764e0, 0x477a10 and 0x47b500 set the lifetime 100
//   before 0x4794d0 sets it to 0, so the first update removes the effect unseen. Corrected: 100 after 0x4794d0.
// - Class28 (anvil, update 0x485540, thunk 0x402aef): 0x41de70 leaves descriptor +0x38, +0x3c, +0x40 as stack bytes,
//   which the init 0x485400 turns into the first positions and sizes. Corrected as 1.x: those fields 0 (the first pose
//   is then not finite) and a billboard is not drawn (bit 0 of +0x3f, which 0x4973e0 tests) while its position or
//   size is not finite; the original update rebuilds them from defined values.
// - Class45 (stun stars, update thunk 0x402d47): the init 0x48e7d0 reads particle +0x0c (index) and +0x48 (age) of a
//   fresh malloc block before anything writes them. Corrected: both 0 for the init during 0x4794d0.
// - Class35 (snowboard, update 0x48a170): with no vehicle (0x578de0 = 0) it uses a local it set only with one, a stack
//   leftover, for the marks, the sound and the ribbon. Corrected as 1.x: that update does only its first step (0x474910
//   through 0x402a77) until the selector removes the effect.
// - Class11 (ring, update 0x47e730): equal heights (+0x2c, +0x38) make the mesh scale +0x20 not finite; no shipped case
//   is known. Corrected: such a mesh is not drawn (bit 0 of +0x6d, which 0x497730 tests).
// Dynamic lights (1.x PD006, docs/native-light-pool.md). 128 slots of 0xa0 at 0x63d4b0 (+0x34 on, +0x28 radius,
// +0x9c allocated). The free 0x499eb0 clears only +0x9c; the light pass 0x499720 looks at +0x34 alone, so a freed slot
// keeps lighting, and a reused one lights with the old owner's position and radius until the new owner sets them.
// Corrected: a freed slot is off with radius 0 (0x499a60 skips radius 0; 0x499e10 turns it on again at reuse).
//
// Glove path (1.x, docs/native-glove-launch.md). 0x465cb0 writes the flight's duration to 0x565938 from a = |x|
// (0x565904) and b = sqrt(y^2 + z^2) (0x565900): an arc length with ln((r - a) a) and ln((r + b) b), r = sqrt(a^2 + b^2),
// times 0.05, truncated, times 4, at least 5. At a = 0, b = 0 or b/a below about 1e-8 the logarithms are not finite and
// every such flight takes 5 ticks. Corrected for those cases only: the finite limit (a + b) or the same length through
// asinh, with the original's quantization and minimum.
//
// The tick wait on a stopped timer (PD183, an original defect found in testing the recompiled port, not a 1.x one).
// 0x44aad0, while 0x632cb4 is 0, runs the menu input 0x4485b0 on the first frame after a reset (0x557d3c = 0) and then
// waits for the next 8 ms tick: do t = 0x4a4cb0() - [0x557d3c] while t < 1 (the call at 0x44b2b1). "Continue"
// (0x449b50) sets 0x632cb4 and stops the timer (0x4a4d50: 0x628bd0 = 1), so an Enter newly pressed in that very frame
// leaves the wait reading the stopped value forever: the game freezes. Corrected: called from that wait while the timer
// is stopped and its stopped value has no tick left (it would never change), 0x4a4cb0 returns [0x557d3c] + 1, one tick; the loop then ends as on any frame (0x557d00 ticks, or
// 0x632cb4 set at a fourth tick), and later frames skip the block as the original intends.
const TIMER_STOPPED = 0x628bd0, TIMER_FROZEN = 0x628bd4, TICK_WAIT_RET = 0x44b2b6, TICKS_DONE = 0x557d3c;
const LIGHTS = 0x63d4b0, LIGHT_SIZE = 0xa0;
const GLOVE_ON = 0x566218, GLOVE_TICKS = 0x565938, GLOVE_A = 0x565904, GLOVE_B = 0x565900;

const CLASS4_UPDATE = 0x401168, CLASS28_UPDATE = 0x402aef, CLASS45_UPDATE = 0x402d47;
const VEHICLE = 0x578de0, CLASS35_FIRST = 0x402a77;

const SKY_UV_U3 = 0x9c, SKY_UV_V3 = 0xac;
const REC = 0x52b2f8, REC_STRIDE = 0x190, REC_COUNT = 0x53eb78;
const MIRROR_CALL_RET = 0x43c27a;
const PROXY_MIRROR_RETS = new Set([0x4aa66e, 0x4aa6cc]);
const SET_STATE = 0x5ccda8;

export function installDefectFixes(m, host) {
  const h = m.meta.hooks || {};
  const u32 = m.u32;
  // how often each correction changed something (checks: host.defectStats)
  const stats = host.defectStats = {};
  const hit = (k) => { stats[k] = (stats[k] || 0) + 1; };
  if (h.skyquad) {
    m.wrap('skyquad', (esp, ecx, edx, eax, next) => {
      const p = u32[(esp + 4) >> 2];          // before the body: it keeps a temporary in this slot
      const r = next(esp, ecx, edx, eax);
      u32[(p + SKY_UV_U3) >> 2] = 0;
      m.f32[(p + SKY_UV_V3) >> 2] = 255;
      hit('sky');
      return r;
    });
  }
  if (h.project) {
    m.wrap('project', (esp, ecx, edx, eax, next) => {
      if (u32[esp >> 2] !== MIRROR_CALL_RET) return next(esp, ecx, edx, eax);
      const dst = u32[(esp + 4) >> 2], n = u32[(esp + 16) >> 2];
      const r = next(esp, ecx, edx, eax);
      const count = Math.min(u32[REC_COUNT >> 2], 4096);
      for (let i = 0; i < count; i++) {
        const rec = REC + i * REC_STRIDE;
        if (u32[(rec + 0x78) >> 2] !== dst) continue;
        const src = u32[(rec + 0x74) >> 2];
        if (src && n < 65536) hit('reflectionRGB');
        if (src && n < 65536) for (let k = 0; k < n; k++) u32[(dst + k * 0x20 + 0x1c) >> 2] = u32[(src + k * 0x20 + 0x1c) >> 2];
        break;
      }
      return r;
    });
  }
  const f32 = m.f32;
  const finite = (...a) => a.every((p) => Number.isFinite(f32[p >> 2]));
  let initStars = false;
  if (h.pgroup) {
    m.wrap('pgroup', (esp, ecx, edx, eax, next) => {
      const group = u32[(esp + 4) >> 2], upd = u32[(esp + 0x78) >> 2];
      if (upd === CLASS28_UPDATE) u32[(esp + 0x48) >> 2] = u32[(esp + 0x4c) >> 2] = u32[(esp + 0x50) >> 2] = 0;
      initStars = upd === CLASS45_UPDATE;
      let r;
      try { r = next(esp, ecx, edx, eax); } finally { initStars = false; }
      if (upd === CLASS4_UPDATE) { u32[(group + 0x84) >> 2] = 100; hit('class4'); }
      if (upd === CLASS28_UPDATE) hit('class28');
      return r;
    });
  }
  if (h.starsinit) {
    m.wrap('starsinit', (esp, ecx, edx, eax, next) => {
      if (initStars) { hit('class45'); const p = u32[(esp + 4) >> 2]; u32[(p + 0x0c) >> 2] = 0; u32[(p + 0x48) >> 2] = 0; }
      return next(esp, ecx, edx, eax);
    });
  }
  if (h.snowboard) {
    m.wrap('snowboard', (esp, ecx, edx, eax, next) => {
      if (u32[VEHICLE >> 2] !== 0) return next(esp, ecx, edx, eax);
      hit('class35');
      m.call(CLASS35_FIRST, []);
      return eax;
    });
  }
  const hiddenBillboards = new Set();
  if (h.anvilupdate) {
    m.wrap('anvilupdate', (esp, ecx, edx, eax, next) => {
      const group = u32[(esp + 4) >> 2];
      const r = next(esp, ecx, edx, eax);
      if (!u32[(group + 0x18) >> 2]) return r;
      const parts = u32[(group + 0x14) >> 2], n = Math.min(u32[group >> 2], 4096);
      for (let i = 0; i < n; i++) {
        const bb = u32[(parts + i * 0x60 + 0x54) >> 2];
        if (!bb) continue;
        if (!finite(bb + 0xc, bb + 0x10, bb + 0x14, bb + 0x1c, bb + 0x20)) { m.u8[bb + 0x3f] &= ~1; hiddenBillboards.add(bb); hit('class28hidden'); }
        else if (hiddenBillboards.delete(bb)) m.u8[bb + 0x3f] |= 1;
      }
      return r;
    });
  }
  const hiddenMeshes = new Set();
  if (h.ringupdate) {
    m.wrap('ringupdate', (esp, ecx, edx, eax, next) => {
      const group = u32[(esp + 4) >> 2];
      const r = next(esp, ecx, edx, eax);
      if (!u32[(group + 0x18) >> 2]) return r;
      const mesh = u32[(u32[(group + 0x14) >> 2] + 0x54) >> 2];
      if (!mesh) return r;
      if (!finite(mesh + 0x20)) { m.u8[mesh + 0x6d] &= ~1; hiddenMeshes.add(mesh); hit('class11hidden'); }
      else if (hiddenMeshes.delete(mesh)) m.u8[mesh + 0x6d] |= 1;
      return r;
    });
  }
  if (h.lightfree) {
    m.wrap('lightfree', (esp, ecx, edx, eax, next) => {
      const i = m.i32[(esp + 4) >> 2];
      const r = next(esp, ecx, edx, eax);
      if (i >= 0 && i < 0x80) { const sl = LIGHTS + i * LIGHT_SIZE; u32[(sl + 0x34) >> 2] = 0; f32[(sl + 0x28) >> 2] = 0; hit('lightfree'); }
      return r;
    });
  }
  if (h.glovepath) {
    m.wrap('glovepath', (esp, ecx, edx, eax, next) => {
      const on = u32[GLOVE_ON >> 2], d = m.i32[GLOVE_TICKS >> 2], pa = u32[GLOVE_A >> 2], pb = u32[GLOVE_B >> 2];
      const r = next(esp, ecx, edx, eax);
      const launched = u32[GLOVE_ON >> 2] === 1 && (on === 0 || m.i32[GLOVE_TICKS >> 2] !== d || u32[GLOVE_A >> 2] !== pa || u32[GLOVE_B >> 2] !== pb);
      if (!launched) return r;
      const a = f32[GLOVE_A >> 2], b = f32[GLOVE_B >> 2];
      if (!(Number.isFinite(a) && Number.isFinite(b))) return r;
      const s2 = Math.pow(b, 2) + Math.pow(a, 2);
      if (!(a === 0 || b === 0 || !(Math.sqrt(s2) > a))) return r;   // the original's result is finite: kept
      const L = a === 0 || b === 0 ? a + b
        : (a ** 3 + b ** 3) / s2 + ((a * a * b * b) / (s2 * Math.sqrt(s2))) * (Math.asinh(b / a) + Math.asinh(a / b));
      if (Number.isFinite(L)) { m.i32[GLOVE_TICKS >> 2] = Math.max(5, Math.trunc(L * 0.05) * 4); hit('glove'); }
      return r;
    });
  }
  if (h.proxydraw) {
    let orig = 0;
    const flip = m.makeThunk('cullflip', 0, (esp) => {
      let state = u32[(esp + 4) >> 2], v = u32[(esp + 8) >> 2];
      if (state === 4 && (v === 2 || v === 3)) v = 5 - v;
      return m.call(orig, [state, v]);
    });
    m.wrap('proxydraw', (esp, ecx, edx, eax, next) => {
      if (!PROXY_MIRROR_RETS.has(u32[esp >> 2])) return next(esp, ecx, edx, eax);
      const p = u32[(esp + 4) >> 2], a = u32[(p + 0x3c) >> 2], b = u32[(p + 0x40) >> 2];
      if (!b) return next(esp, ecx, edx, eax);
      orig = u32[SET_STATE >> 2];
      hit('proxyMirror');
      u32[(p + 0x3c) >> 2] = b; u32[(p + 0x40) >> 2] = a; u32[SET_STATE >> 2] = flip;
      try { return next(esp, ecx, edx, eax); } finally {
        u32[(p + 0x3c) >> 2] = a; u32[(p + 0x40) >> 2] = b; u32[SET_STATE >> 2] = orig;
      }
    });
  }
  if (h.timer) {
    m.wrap('timer', (esp, ecx, edx, eax, next) => {
      const v = next(esp, ecx, edx, eax);
      if (u32[esp >> 2] !== TICK_WAIT_RET || !(u32[TIMER_STOPPED >> 2] || u32[TIMER_FROZEN >> 2])) return v;
      const done = u32[TICKS_DONE >> 2] | 0;
      if ((v | 0) - done >= 1) return v;   // ticks still pending before the stop: the wait ends by itself
      hit('tickWait');
      return (done + 1) | 0;
    });
  }
}
