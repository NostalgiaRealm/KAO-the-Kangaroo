// The game's 2D in a mode wider than 4:3 (PD188): the HUD, text, logos and pictures keep their 4:3 shape.
//
//   What the original does (read: kao.exe 0x4938b0, 0x493ab0, 0x457bf0, 0x4479d0; every caller listed below)
//   - Its 2D goes through two primitives on the 640x480 layout: 0x4938b0(x, y, w, h: int, colour, texture, u0, v0,
//     u1, v1) and 0x493ab0 (the same as floats). Both multiply x and w by width/640, y and h by height/480. In a wide
//     mode (PD173) every bitmap is width/640 times wider and no higher, at a place stretched the same way.
//   - Text, 0x457bf0(text, x, y, sx, sy, align, ...), draws each letter through 0x493ab0 (from 0x457f0e).
//   - 0x4479d0(dest, width, height, source, 0, source width, source height) resamples a picture to the whole mode:
//     the loading picture (from 0x451ed0) and the splash pictures (0x4538e0); 0x44bbb0 copies it to the screen.
//
//   What this module does (host.hudShape), as the RedCat Spookkasteel recomp (hudShape) and the 1.x port's HUD
//   With s = (width/640) / (height/480) > 1, a quad's x and w are replaced for the call by P + (x - P)/s and w/s
//   and restored after it: on screen it has its 4:3 size, as far from the fixed point P as at 4:3. P is chosen by
//   the caller (return address): an edge for the HUD's groups (the 1.x port's anchors), the middle for the boss
//   icons, the quad's own middle for the logo, the bar's middle for a slider, and for text the point it is aligned
//   to. Untextured full-screen dims and fades, and callers not listed, are drawn as the game gives them (counted in
//   host.hudShapeStats.strangers). The two pictures are resampled at 4:3 into the middle, black at the sides. Game
//   state is not changed: only the arguments of a call, restored when it returns, and the picture buffer it fills.
const SCREEN_W = 0x632c88, SCREEN_H = 0x628c74;

// quads: return address -> fixed point P on the 640 layout ('own': the quad's middle; 'bar'/'knob': a slider)
const QUADS = new Map([
  [0x41abfe, 0],                                  // lives: Kao's head (0, 10)
  [0x41ac7a, 640], [0x41ad07, 640], [0x41ad92, 640], // glove (300, 410), coin (400, 426), flag (520, 410)
  [0x4540c5, 640], [0x45413e, 640],               // heart: backdrop and fill (582, 8)
  [0x493e84, 640],                                // a row of 40x40 icons from x 590 leftward, y 430
  [0x40f389, 320],                                // the boss's icons, centred
  [0x45a070, 'own'], [0x4588c5, 'own'],           // the menu logo 290x290 at (175, -60)
  [0x45945c, 'bar'], [0x45949a, 'knob'],          // a slider: bar, then knob (0x4593d0)
  [0x459b2d, 'bar'], [0x459b6e, 'knob'],          // the same inside the menu's draw 0x4594f0
]);
// untextured 640x480 dims and fades: they fill the screen
const FULL = new Set([0x449209, 0x449303, 0x4493fa, 0x44a4da, 0x453ec5]);
const GLYPH = 0x457f13;                           // a letter of 0x457bf0
// text: return address of 0x457bf0 -> P (others: the x they are aligned to)
const TEXTS = new Map([
  [0x41ac42, 0],                                  // the lives number
  [0x41acc3, 640], [0x41ad52, 640], [0x41addc, 640], // gloves, coins, flags
  [0x4520aa, 320], [0x4520e2, 320],               // the loading screen's texts: with its picture, in the middle
]);
const PICTURES = new Set([0x451fad, 0x453980]);   // loading picture, splash pictures

export function installHudShape(m, host) {
  const hooks = m.meta.hooks || {};
  if (!host.hudShape || !hooks.quad2di || !hooks.quad2df || !hooks.menutext || !hooks.picture2d) return;
  const u32 = m.u32, i32 = new Int32Array(u32.buffer), f32 = m.f32;
  const stats = host.hudShapeStats = { quads: 0, texts: 0, pictures: 0, strangers: new Map() };
  const stretch = () => {
    const w = u32[SCREEN_W >> 2], h = u32[SCREEN_H >> 2];
    return w && h ? (w * 480) / (640 * h) : 1;
  };
  let text = null, bar = 320;

  // the fixed point of a quad (x, w on the 640 layout) from its caller, or null: leave it
  const fixedPoint = (ret, x, w, esp) => {
    if (ret === GLYPH) return text;
    const p = QUADS.get(ret);
    if (p === undefined) {
      if (!FULL.has(ret)) stats.strangers.set(ret, (stats.strangers.get(ret) || 0) + 1);
      return null;
    }
    if (p === 'own') return x + w / 2;
    if (p === 'bar') return (bar = x + w / 2);
    if (p === 'knob') return bar;
    return p;
  };

  const quad = (name, int) => m.wrap(name, (esp, ecx, edx, eax, next) => {
    const s = stretch();
    if (!(s > 1.001)) return next(esp, ecx, edx, eax);
    const arr = int ? i32 : f32, xi = (esp + 4) >> 2, wi = (esp + 12) >> 2;
    const x = arr[xi], w = arr[wi], p = fixedPoint(u32[esp >> 2], x, w, esp);
    if (p === null) return next(esp, ecx, edx, eax);
    stats.quads++;
    const nx = p + (x - p) / s, nw = w / s;
    arr[xi] = int ? Math.round(nx) : nx;
    arr[wi] = int ? Math.max(1, Math.round(nw)) : nw;
    try { return next(esp, ecx, edx, eax); } finally { arr[xi] = x; arr[wi] = w; }
  });
  quad('quad2di', true);
  quad('quad2df', false);

  m.wrap('menutext', (esp, ecx, edx, eax, next) => {
    const outer = text, p = TEXTS.get(u32[esp >> 2]);
    text = p !== undefined ? p : i32[(esp + 8) >> 2];
    stats.texts++;
    try { return next(esp, ecx, edx, eax); } finally { text = outer; }
  });

  m.wrap('picture2d', (esp, ecx, edx, eax, next) => {
    const s = stretch();
    if (!(s > 1.001) || !PICTURES.has(u32[esp >> 2])) return next(esp, ecx, edx, eax);
    const a = (esp + 4) >> 2, dest = u32[a], width = u32[a + 1], height = u32[a + 2];
    const tw = Math.min(width, Math.round((height * 4) / 3)), left = (width - tw) >> 1;
    u32[a + 1] = tw;
    let r;
    try { r = next(esp, ecx, edx, eax); } finally { u32[a + 1] = width; }
    // rows of tw pixels, one after the other -> rows of width with tw in the middle; from the last row up, as each
    // row moves to a place at or after its own
    const px = dest >> 2;
    for (let y = height - 1; y >= 0; y--) {
      const from = px + y * tw, to = px + y * width;
      u32.copyWithin(to + left, from, from + tw);
      u32.fill(0, to, to + left);
      u32.fill(0, to + left + tw, to + width);
    }
    stats.pictures++;
    return r;
  });
}
