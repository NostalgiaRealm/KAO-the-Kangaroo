// A display mode of the screen's shape with the original's view (PD173 wide, PD200 tall; the 1.x port's handling).
//
//   What the original does (read: kao.exe 0x495230, 0x472040, 0x494f00, 0x4a5800)
//   - 0x495230(width, height, bpp, fov) sets the projection: centre width/2, height/2; focal lengths width*0.5 and
//     height*0.625 (fov 0), or both width / (2 tan(fov/2)). The near-plane clip in 0x494f00 marks a point outside when
//     |x * 0x5b45c0| or |y * 0x5b45c4| exceeds z (1.0 and 1.25 for fov 0, tan(fov/2) both otherwise); 0x472040 (called
//     at its end) sets the four view planes 0x57d6a8.. that 0x4a5800 culls objects with: y/z = +-0.8, x/z = +-1.
//   - So the horizontal view is fixed: a mode wider than 4:3 stretches the 4:3 picture sideways, and with fov 0 a mode
//     taller than 4:3 stretches it upwards.
//
//   What this module does (host.wideMode), with e = (3 width) / (4 height)
//   - e > 1 (wide): both focal lengths as for the 4:3 width of that height (divided by e), the x clip slope divided by
//     e and the two side planes turned out to e times their slope. The vertical view is the original's; the sides
//     show more.
//   - e < 1 (tall, PD200): the horizontal view is the original's and more shows above and below: with fov 0 the focal
//     y times e (with a fov both follow the width already), the y clip slope times e, the two y planes turned out to
//     1/e times their slope. The menu scene (world/menu) instead keeps the original vertical view and crops the sides
//     (the same change as a wide mode, with e < 1), as the 1.x port's PD099: more of it shows the unfinished edge of
//     its water. The scene's name comes from the loader 0x45b0b0 (hook sceneload).
//   The 2D (menus, the counters) is placed by recomp/host/hud-shape.js (PD188, PD200).
//
//   A new mode while the game runs (PD202, host.changeMode, from the worker at a present): the original writes its size
//   globals (0x632c88, 0x628c74) only in 0x495230, whose callers all pass the renderer's size (rdx6f 0x10025cc0 and
//   0x10025cc8, read through 0x5ccd58/0x5ccd5c); its other users read them when they draw. So: rdx6f's two words, the
//   host's screen surfaces and viewports (dx6.js resizeScreen), the loading picture's buffer 0x522d70 (allocated once
//   at the start's size by 0x418fa0, freed by 0x418fe0) again at the new size, then 0x495230 with the new size, the
//   bits it keeps (0x632c98) and the fov it keeps (0x4de830), then 0x439440 with the value it keeps (0x52863c): it
//   sets the polygon clipper's bounds (0x5265b8.., the screen less 0.25) from the size, once at the start (0x44c1e0,
//   which also calls 0x495230 and 0x418fa0), so without it the picture is cut off at the old size.
const FOCAL_X = 0x5b45a0, FOCAL_Y = 0x5b45a4, CLIP_X = 0x5b45c0, CLIP_Y = 0x5b45c4;
const SIDE_PLANES = [0x57d6c8, 0x57d6d8];   // (x, y, z, d) each
const Y_PLANES = [0x57d6a8, 0x57d6b8];
const CROP = /^menu$/i;                      // scenes shown as built: cropped in a tall mode
const RDX = 0x660000 - 0x10000000;           // rdx6f.dll's relocation (build.py MODULES)
const RDX_W = 0x10025cc0 + RDX, RDX_H = 0x10025cc8 + RDX;
const SCREEN_W = 0x632c88, SCREEN_H = 0x628c74, BITS = 0x632c98, FOV = 0x4de830, LOADING = 0x522d70;
// 0x418fa0, 0x418fe0 and 0x439440 through their jump thunks, the entries the recompiled module has for them
// the world map: its picture, the levels' table (0x1c, 0x18, 0x20: their pictures) and count, 0x4ad790 and 0x49a740 (free)
const MAP_PICTURE = 0x6473c8, MAP_TABLE = 0x645250, MAP_STRIDE = 0x110, MAP_COUNT = 0x6473c0, MAP_PARTS = [6, 7, 8];
const MAP_BUILD = 0x402b94, FREE = 0x402c8e;
const LOADING_ALLOC = 0x402766, LOADING_FREE = 0x401564, PROJECTION = 0x495230, CLIP_SETUP = 0x4027ca, CLIP_ARG = 0x52863c;

export function installWidescreen(m, host) {
  if (!(host.wideMode || host.responsive) || !m.meta.hooks || !m.meta.hooks.projection) return;
  host.changeMode = (w, h) => {
    const u32 = m.u32;
    // the renderer's words hold the mode the host set, or this is not the build it was read from
    if (!host.resizeScreen || u32[RDX_W >> 2] !== host.screen.width || u32[RDX_H >> 2] !== host.screen.height) return false;
    u32[RDX_W >> 2] = w; u32[RDX_H >> 2] = h;
    host.resizeScreen(w, h);
    if (u32[SCREEN_W >> 2]) m.call(PROJECTION, [w, h, u32[BITS >> 2], u32[FOV >> 2] & 0xFFFF]);
    m.call(CLIP_SETUP, [u32[CLIP_ARG >> 2]]);
    // last: 0x418fa0 takes the size from 0x632c88 and 0x628c74, which only the projection writes (PD214)
    if (u32[LOADING >> 2]) { m.call(LOADING_FREE); m.call(LOADING_ALLOC); }
    return true;
  };
  // PD214: the world map's pictures are made once at the start (0x4ad790, at the size of then) and drawn with the current
  // size (0x4ae130, 0x4addf0): in another mode the map was skewed and its level pictures were written past its end. Made
  // again when the map is drawn in another size than it has; what the table keeps of each level stays.
  if (m.meta.hooks.mapbuild && m.meta.hooks.mapdraw) {
    let made = 0;
    const size = () => (m.u32[SCREEN_W >> 2] << 16) | m.u32[SCREEN_H >> 2];
    m.wrap('mapbuild', (esp, ecx, edx, eax, next) => { made = size(); return next(esp, ecx, edx, eax); });
    m.wrap('mapdraw', (esp, ecx, edx, eax, next) => {
      const u32 = m.u32, n = u32[MAP_COUNT >> 2];
      if (made && made !== size() && n && u32[MAP_PICTURE >> 2]) {
        const at = (i) => (MAP_TABLE + i * MAP_STRIDE) >> 2, kept = [];
        for (let i = 0; i < n; i++) {
          kept.push(u32.slice(at(i), at(i) + MAP_STRIDE / 4));
          for (const slot of MAP_PARTS) m.call(FREE, [kept[i][slot], 0, 0]);
        }
        m.call(FREE, [u32[MAP_PICTURE >> 2], 0, 0]);
        u32[MAP_PICTURE >> 2] = 0; u32[MAP_COUNT >> 2] = 0;
        m.call(MAP_BUILD);
        // the first words are the build's: rectangle, the look now in the map, unlocked (kept), the three pictures
        kept.forEach((k, i) => { m.u32[at(i) + 5] = k[5]; m.u32.set(k.subarray(9), at(i) + 9); });
      }
      return next(esp, ecx, edx, eax);
    });
  }
  const f = m.f32;
  host.scene = '';
  if (m.meta.hooks.sceneload) m.wrap('sceneload', (esp, ecx, edx, eax, next) => {
    host.scene = m.cstr(m.u32[(esp + 4) >> 2]);
    return next(esp, ecx, edx, eax);
  });
  // plane p turned so its slope (component c over z) is k times what it was
  const turn = (p, c, k) => {
    const a = f[(p + c) >> 2], b = -f[(p + 8) >> 2] * k, n = Math.hypot(a, b) || 1;
    f[(p + c) >> 2] = a / n; f[(p + 8) >> 2] = -b / n;
  };
  m.wrap('projection', (esp, ecx, edx, eax, next) => {
    // read before the call: 0x495230 keeps its scratch values in its argument slots
    const w = m.u32[(esp + 4) >> 2], h = m.u32[(esp + 8) >> 2];
    const r = next(esp, ecx, edx, eax);
    const e = (3 * w) / (4 * h);
    if (!(e > 0.2 && e < 8) || Math.abs(e - 1) < 0.001) return r;
    const fx = f[FOCAL_X >> 2], fy = f[FOCAL_Y >> 2];
    if (e > 1 || CROP.test(host.scene)) {
      // fov 0: x only (y is height-based already); a fov: both were set from the width
      f[FOCAL_X >> 2] = fx / e;
      if (fy === fx) f[FOCAL_Y >> 2] = fx / e;
      f[CLIP_X >> 2] /= e;
      for (const p of SIDE_PLANES) turn(p, 0, e);
    } else {
      if (fy !== fx) f[FOCAL_Y >> 2] = fy * e;
      f[CLIP_Y >> 2] *= e;
      for (const p of Y_PLANES) turn(p, 4, 1 / e);
    }
    return r;
  });
}
