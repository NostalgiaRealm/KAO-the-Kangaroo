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
// The world map (read: 0x4ad790, 0x4addf0, 0x4ae130). 0x4ad790 resamples three 768x576 pictures to the mode: the map
// (kept as 0x6473c8) and two other looks of it. For each level it keeps a rectangle in screen pixels at
// 0x645250 + 0x110 i (x, y, w, h) and copies the three pictures' part there to +0x1c (map), +0x18 and +0x20, freeing
// the two others; 0x4addf0 copies a level's part back into the map (pitch: the mode's width), 0x4ae130 copies the map
// to the screen and writes its numbers (0x457bf0) over it.
const MAP_PICTURES = new Map([[0x4ad8b2, 0x1c], [0x4ad968, 0x18], [0x4ada1d, 0x20]]);   // call -> the level parts' slot
const MAP_TABLE = 0x645250, MAP_STRIDE = 0x110, MAP_COUNT = 0x6473c0;

export function installHudShape(m, host) {
  const hooks = m.meta.hooks || {};
  if (!host.hudShape || !hooks.quad2di || !hooks.quad2df || !hooks.menutext || !hooks.picture2d) return;
  const u32 = m.u32, i32 = new Int32Array(u32.buffer), f32 = m.f32;
  const stats = host.hudShapeStats = { quads: 0, texts: 0, pictures: 0, strangers: new Map() };
  const stretch = () => {
    const w = u32[SCREEN_W >> 2], h = u32[SCREEN_H >> 2];
    return w && h ? (w * 480) / (640 * h) : 1;
  };
  let text = null, bar = 320, onMap = 0;
  const mapCopies = new Map();   // a map picture's slot -> { pixels (its 4:3 copy), width, left, tw }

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
    // on the map its numbers go with the picture, in the middle
    text = onMap ? 320 : p !== undefined ? p : i32[(esp + 8) >> 2];
    stats.texts++;
    try { return next(esp, ecx, edx, eax); } finally { text = outer; }
  });

  m.wrap('picture2d', (esp, ecx, edx, eax, next) => {
    const s = stretch();
    const ret = u32[esp >> 2];
    if (!(s > 1.001) || !(PICTURES.has(ret) || MAP_PICTURES.has(ret))) return next(esp, ecx, edx, eax);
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
    if (MAP_PICTURES.has(ret)) mapCopies.set(MAP_PICTURES.get(ret), { pixels: u32.slice(px, px + width * height), width, left, tw });
    stats.pictures++;
    return r;
  });

  // The map's pictures are 4:3 in the middle (above): each level's rectangle is moved there and its three parts are
  // taken again from the pictures, as 0x4ad790 took them from the stretched ones. The pointer (menu-pointer.js) reads
  // the same rectangles.
  if (hooks.mapbuild) m.wrap('mapbuild', (esp, ecx, edx, eax, next) => {
    mapCopies.clear();
    const r = next(esp, ecx, edx, eax);
    if (mapCopies.size === 3) {
      const n = Math.min(u32[MAP_COUNT >> 2], 31);
      for (let i = 0; i < n; i++) {
        const t = (MAP_TABLE + i * MAP_STRIDE) >> 2, x = u32[t], y = u32[t + 1], w = u32[t + 2], h = u32[t + 3];
        const { width, left, tw } = mapCopies.get(0x1c);
        const x0 = left + Math.round((x * tw) / width), x1 = left + Math.round(((x + w) * tw) / width), nw = Math.max(1, x1 - x0);
        for (const [slot, pic] of mapCopies) {
          const part = u32[t + slot / 4] >> 2;
          if (!part) continue;
          for (let row = 0; row < h; row++) u32.set(pic.pixels.subarray((y + row) * width + x0, (y + row) * width + x0 + nw), part + row * nw);
        }
        u32[t] = x0; u32[t + 2] = nw;
      }
      stats.mapLevels = n;
    }
    mapCopies.clear();
    return r;
  });
  if (hooks.mapdraw) m.wrap('mapdraw', (esp, ecx, edx, eax, next) => {
    onMap++;
    try { return next(esp, ecx, edx, eax); } finally { onMap--; }
  });
}
