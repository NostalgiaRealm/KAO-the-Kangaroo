// A wide display mode with the original's vertical view (PD173, the 1.x port's widescreen handling).
//
//   What the original does (read: kao.exe 0x495230, 0x472040, 0x494f00, 0x4a5800)
//   - 0x495230(width, height, bpp, fov) sets the projection: centre width/2, height/2; focal lengths width*0.5 and
//     height*0.625 (fov 0), or both width / (2 tan(fov/2)). The near-plane clip in 0x494f00 uses the slopes at
//     0x5b45c0 (x) and 0x5b45c4 (y); 0x472040 sets the four view planes 0x57d6a8.. that 0x4a5800 culls objects with.
//   - So the horizontal view is fixed: a mode wider than 4:3 stretches the 4:3 picture sideways.
//
//   What this module does (host.wideMode)
//   After 0x495230, for a mode wider than 4:3 by e = (3 width) / (4 height): both focal lengths as for the 4:3 width
//   of that height (divided by e), the x clip slope divided by e and the two side planes turned out to e times their
//   slope. The vertical view is the original's; the sides show more. The 2D (menus, the counters) is placed by the
//   game itself, scaled to the mode's width (37 functions read 0x632c88), and stays as the game draws it.
const FOCAL_X = 0x5b45a0, FOCAL_Y = 0x5b45a4, CLIP_X = 0x5b45c0;
const SIDE_PLANES = [0x57d6c8, 0x57d6d8];   // (x, y, z, d) each

export function installWidescreen(m, host) {
  if (!host.wideMode || !m.meta.hooks || !m.meta.hooks.projection) return;
  const f = m.f32;
  m.wrap('projection', (esp, ecx, edx, eax, next) => {
    // read before the call: 0x495230 keeps its scratch values in its argument slots
    const w = m.u32[(esp + 4) >> 2], h = m.u32[(esp + 8) >> 2];
    const r = next(esp, ecx, edx, eax);
    const e = (3 * w) / (4 * h);
    if (!(e > 1.001 && e < 4)) return r;
    // fov 0: x only (y is height-based already); a fov: both were set from the width
    const fx = f[FOCAL_X >> 2], fy = f[FOCAL_Y >> 2];
    f[FOCAL_X >> 2] = fx / e;
    if (fy === fx) f[FOCAL_Y >> 2] = fx / e;
    f[CLIP_X >> 2] /= e;
    for (const p of SIDE_PLANES) {
      const a = f[p >> 2], b = -f[(p + 8) >> 2] * e, n = Math.hypot(a, b) || 1;
      f[p >> 2] = a / n; f[(p + 8) >> 2] = -b / n;
    }
    return r;
  });
}
