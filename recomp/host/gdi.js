// GDI as kao.exe uses it: a film frame (0x418810) and the LaserLock splash LLload.bmp (0x418922..0x418985) are a DIB
// made into a bitmap (CreateDIBitmap), selected into a memory DC and copied with StretchBlt onto a DirectDraw surface's
// DC (IDirectDrawSurface4::GetDC, dx6.js) or the window's. Bitmaps keep their pixels as 24-bit top-down RGB.

export function installGdi(m, host) {
  const { u8, u16, u32, i32 } = m;
  const G = 'GDI32.DLL!';
  const objects = new Map();   // handle -> { kind: 'dc', bitmap, surface } | { kind: 'bitmap', w, h, rgb }
  let next = 0x6100;
  const handle = (o) => { const h = next; next += 4; objects.set(h, o); return h; };
  host.gdi = { objects };
  /** A DC for a surface (dx6.js GetDC); released with releaseSurfaceDC. */
  host.surfaceDC = (surface) => handle({ kind: 'dc', surface, bitmap: null });
  host.releaseSurfaceDC = (h) => { const o = objects.get(h); objects.delete(h); return o; };

  const readDib = (pbih, bits) => {
    const w = i32[(pbih + 4) >> 2], hRaw = i32[(pbih + 8) >> 2], h = Math.abs(hRaw), bpp = u16[(pbih + 14) >> 1];
    const comp = u32[(pbih + 16) >> 2];
    const nColors = bpp <= 8 ? (u32[(pbih + 32) >> 2] || (1 << bpp)) : 0;
    const pal = pbih + u32[pbih >> 2];
    const stride = ((w * bpp + 31) >> 5) << 2;
    const rgb = new Uint8Array(w * h * 3);
    if (comp !== 0 && comp !== 3) { host.log('CreateDIBitmap: compression ' + comp + ' not supported'); return { w, h, rgb }; }
    for (let y = 0; y < h; y++) {
      const row = bits + (hRaw > 0 ? h - 1 - y : y) * stride;
      for (let x = 0; x < w; x++) {
        const d = (y * w + x) * 3;
        let r, g, b;
        if (bpp === 24 || bpp === 32) { const p = row + x * (bpp >> 3); b = u8[p]; g = u8[p + 1]; r = u8[p + 2]; }
        else if (bpp === 16) { const c = u16[(row + x * 2) >> 1]; r = ((c >> 10) & 31) * 255 / 31; g = ((c >> 5) & 31) * 255 / 31; b = (c & 31) * 255 / 31; }
        else {
          const idx = bpp === 8 ? u8[row + x] : bpp === 4 ? (u8[row + (x >> 1)] >> (x & 1 ? 0 : 4)) & 15 : (u8[row + (x >> 3)] >> (7 - (x & 7))) & 1;
          const p = pal + Math.min(idx, nColors - 1) * 4;
          b = u8[p]; g = u8[p + 1]; r = u8[p + 2];
        }
        rgb[d] = r; rgb[d + 1] = g; rgb[d + 2] = b;
      }
    }
    return { w, h, rgb };
  };

  m.api(G + 'CreateDIBitmap', 6, (hdc, pbih, init, bits, pbmi, usage) => {
    const b = init & 4 && bits ? readDib(pbmi || pbih, bits) : { w: i32[(pbih + 4) >> 2], h: Math.abs(i32[(pbih + 8) >> 2]), rgb: null };
    if (!b.rgb) b.rgb = new Uint8Array(b.w * b.h * 3);
    return handle({ kind: 'bitmap', ...b });
  });
  m.api(G + 'CreateCompatibleDC', 1, () => handle({ kind: 'dc', bitmap: null, surface: null }));
  m.api(G + 'SelectObject', 2, (hdc, h) => {
    const dc = objects.get(hdc), o = objects.get(h);
    if (!dc || !o || o.kind !== 'bitmap') return 0x6300;   // pens, brushes, fonts: a stock object back
    const prev = dc.bitmapHandle || 0x6300;
    dc.bitmap = o;
    dc.bitmapHandle = h;
    return prev;
  });
  m.api(G + 'DeleteDC', 1, (h) => { objects.delete(h); return 1; });
  m.api(G + 'DeleteObject', 1, (h) => { if (objects.get(h)?.kind === 'bitmap') objects.delete(h); return 1; });
  m.api(G + 'GetStockObject', 1, (n) => 0x6300 + n);
  m.api(G + 'StretchBlt', 11, (hd, xd, yd, wd, hgt, hs, xs, ys, ws, hsrc) => {
    const dst = objects.get(hd), src = objects.get(hs);
    if (!dst || !src || !src.bitmap || !dst.surface) return 1;   // the window DC (the splash before DirectDraw): not shown
    xd |= 0; yd |= 0; wd |= 0; hgt |= 0; xs |= 0; ys |= 0; ws |= 0; hsrc |= 0;
    const s = dst.surface, b = src.bitmap;
    const ptr = s.memory(), bpp = s.format.bits >> 3;
    const f = s.format;
    const pack = (r, g, bl) => {
      const ch = (v, mask) => { if (!mask) return 0; const sh = 31 - Math.clz32(mask & -mask), w = 32 - Math.clz32(mask >>> sh); return ((Math.round(v * ((1 << w) - 1) / 255)) << sh) >>> 0; };
      return (ch(r, f.r) | ch(g, f.g) | ch(bl, f.b) | (f.a ? f.a : 0)) >>> 0;
    };
    const x0 = Math.max(0, xd), x1 = Math.min(s.width, xd + wd), y0 = Math.max(0, yd), y1 = Math.min(s.height, yd + hgt);
    for (let y = y0; y < y1; y++) {
      const sy = ys + Math.floor(((y - yd) * hsrc) / hgt);
      if (sy < 0 || sy >= b.h) continue;
      for (let x = x0; x < x1; x++) {
        const sx = xs + Math.floor(((x - xd) * ws) / wd);
        if (sx < 0 || sx >= b.w) continue;
        const p = (sy * b.w + sx) * 3, c = pack(b.rgb[p], b.rgb[p + 1], b.rgb[p + 2]), o = ptr + y * s.pitch + x * bpp;
        if (bpp === 2) u16[o >> 1] = c; else if (bpp === 4) u32[o >> 2] = c; else u8[o] = c;
      }
    }
    s.changed();
    dst.dirty = dst.dirty ? { l: Math.min(dst.dirty.l, x0), t: Math.min(dst.dirty.t, y0), r: Math.max(dst.dirty.r, x1), b: Math.max(dst.dirty.b, y1) } : { l: x0, t: y0, r: x1, b: y1 };
    return 1;
  });
  m.api(G + 'SetBkMode', 2, () => 1);
  m.api(G + 'SetTextColor', 2, () => 0);
  m.api(G + 'TextOutA', 5, (hdc, x, y, p, n) => { host.log('TextOutA ' + JSON.stringify(m.cstr(p).slice(0, n))); return 1; });
}
