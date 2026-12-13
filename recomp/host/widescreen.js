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
const FOCAL_X = 0x5b45a0, FOCAL_Y = 0x5b45a4, CLIP_X = 0x5b45c0, CLIP_Y = 0x5b45c4;
const SIDE_PLANES = [0x57d6c8, 0x57d6d8];   // (x, y, z, d) each
const Y_PLANES = [0x57d6a8, 0x57d6b8];
const CROP = /^menu$/i;                      // scenes shown as built: cropped in a tall mode

export function installWidescreen(m, host) {
  if (!host.wideMode || !m.meta.hooks || !m.meta.hooks.projection) return;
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
