// DirectDraw and Direct3D of DirectX 6 for rdx6f.dll, KAO's renderer (IDirectDraw4, IDirectDrawSurface4, IDirect3D3,
// IDirect3DDevice3, IDirect3DViewport3, IDirect3DTexture2, IDirectDrawGammaControl). Surfaces keep their pixels in
// game memory as in DirectDraw (Lock gives the game a pointer into it). Everything that changes the picture goes to
// a frame recorder (host.frame, recorder.js) in order: 2D fills and blits to the screen, screen writes through Lock,
// clears, 3D draws with the render state they were made with; Flip hands the frame to the renderer and waits for the
// next (host.present). Interface layouts: ddraw.h and d3d.h of the DirectX 6 SDK.

const S_OK = 0;
const E_NOINTERFACE = 0x80004002 | 0;
const DDERR_NOTFOUND = 0x887600FF | 0;
const DDERR_INVALIDPARAMS = 0x80070057 | 0;
const DDENUMRET_OK = 1;

// First dwords of the GUIDs rdx6f.dll asks for (its table at 0x100180b0..0x10018520)
const IID = {
  IUnknown: 0x00000000,
  IDirectDraw: 0x6C14DB80, IDirectDraw2: 0xB3A6F3E0, IDirectDraw4: 0x9C59509A,
  IDirectDrawSurface: 0x6C14DB81, IDirectDrawSurface2: 0x57805885, IDirectDrawSurface3: 0xDA044E00, IDirectDrawSurface4: 0x0B2B8630,
  IDirectDrawGammaControl: 0x69C11C3E, IDirectDrawColorControl: 0x4B9F0EE0,
  IDirect3D: 0x3BBA0080, IDirect3D2: 0x6AAE1EC1, IDirect3D3: 0xBB223240,
  IDirect3DHALDevice: 0x84E63DE0, IDirect3DRGBDevice: 0xA4665C60, IDirect3DMMXDevice: 0x881949A1, IDirect3DRefDevice: 0x50936643,
  IDirect3DRampDevice: 0xF2086B20, IDirect3DDevice3: 0xB0AB3B60, IDirect3DTexture: 0x2CDCD9E0, IDirect3DTexture2: 0x93281502,
  IDirect3DViewport3: 0xB0AB3B61,
};

// DDSCAPS
const CAPS = {
  BACKBUFFER: 0x4, COMPLEX: 0x8, FLIP: 0x10, FRONTBUFFER: 0x20, OFFSCREENPLAIN: 0x40, PRIMARYSURFACE: 0x200,
  SYSTEMMEMORY: 0x800, TEXTURE: 0x1000, D3DDEVICE: 0x2000, VIDEOMEMORY: 0x4000, ZBUFFER: 0x20000, MIPMAP: 0x400000,
  LOCALVIDMEM: 0x10000000,
};

export const FORMATS = {
  RGB565: { flags: 0x40, bits: 16, r: 0xF800, g: 0x07E0, b: 0x001F, a: 0 },
  RGB555: { flags: 0x40, bits: 16, r: 0x7C00, g: 0x03E0, b: 0x001F, a: 0 },
  ARGB1555: { flags: 0x41, bits: 16, r: 0x7C00, g: 0x03E0, b: 0x001F, a: 0x8000 },
  ARGB4444: { flags: 0x41, bits: 16, r: 0x0F00, g: 0x00F0, b: 0x000F, a: 0xF000 },
  RGB888X: { flags: 0x40, bits: 32, r: 0xFF0000, g: 0xFF00, b: 0xFF, a: 0 },
  ARGB8888: { flags: 0x41, bits: 32, r: 0xFF0000, g: 0xFF00, b: 0xFF, a: 0xFF000000 },
  Z16: { flags: 0x400, bits: 16, r: 0, g: 0xFFFF, b: 0, a: 0 },
};

function slots(count, entries) {
  const out = new Array(count).fill(null);
  for (const [k, name, n, fn] of entries) out[k] = [name, n, fn];
  return out;
}

export function installDx6(m, host) {
  const { u8, u16, u32, i32, f32 } = m;
  const heap = host.heap;
  const log = (s) => host.log(s);
  const frame = () => host.frame;
  const objects = m.objects;
  const addRef = (self) => ++self.s.refs;
  const release = (self) => {
    const s = self.s;
    s.refs--;
    if (s.refs <= 0 && s.onFree) s.onFree();
    return Math.max(s.refs, 0);
  };

  // One COM object per interface of a state object: self.s is the shared state, s.faces[iface] its pointer.
  const face = (iface, s) => {
    if (!s.faces) s.faces = {};
    if (s.faces[iface]) return s.faces[iface];
    const f = { s };
    m.newObject(iface, f);
    s.faces[iface] = f.addr;
    return f.addr;
  };
  const out = (p, v) => { u32[p >> 2] = v; return S_OK; };

  // --- pixel formats ------------------------------------------------------------------
  const writePixelFormat = (p, f) => {
    u32[p >> 2] = 32;
    u32[(p + 4) >> 2] = f.flags;
    u32[(p + 8) >> 2] = 0;
    u32[(p + 12) >> 2] = f.bits;
    u32[(p + 16) >> 2] = f.r;
    u32[(p + 20) >> 2] = f.g;
    u32[(p + 24) >> 2] = f.b;
    u32[(p + 28) >> 2] = f.a;
  };
  const readPixelFormat = (p) => {
    const f = { flags: u32[(p + 4) >> 2], bits: u32[(p + 12) >> 2], r: u32[(p + 16) >> 2], g: u32[(p + 20) >> 2], b: u32[(p + 24) >> 2], a: u32[(p + 28) >> 2] };
    for (const k of Object.keys(FORMATS)) {
      const g = FORMATS[k];
      if (g.bits === f.bits && g.r === f.r && g.g === f.g && g.b === f.b && g.a === f.a && (g.flags & 0x400) === (f.flags & 0x400)) return g;
    }
    f.flags &= 0xFFFFF;
    return f;
  };
  const screenFormat = () => (host.screen.bits === 32 ? FORMATS.RGB888X : FORMATS.RGB565);

  // --- surfaces -----------------------------------------------------------------------
  let nextSurfaceId = 1;
  const surfaces = new Map();   // id -> state
  host.surfaces = surfaces;
  class Surface {
    constructor(d) {
      Object.assign(this, d);
      this.id = nextSurfaceId++;
      this.refs = 1;
      this.ptr = 0;
      this.pitch = 0;
      this.colorKey = null;       // { lo, hi } source color key (DDCKEY_SRCBLT)
      this.attached = [];
      this.generation = 1;        // bumped on every change of its pixels
      this.gamma = null;
      surfaces.set(this.id, this);
    }
    memory() {
      if (!this.ptr) {
        this.pitch = (this.width * (this.format.bits >> 3) + 3) & ~3;
        this.ptr = heap.alloc(Math.max(4, this.pitch * this.height), true);
      }
      return this.ptr;
    }
    pixels() {
      const p = this.memory();
      return u8.subarray(p, p + this.pitch * this.height);
    }
    changed() { this.generation++; }
    free() {
      if (this.ptr) heap.release(this.ptr);
      this.ptr = 0;
      surfaces.delete(this.id);
      if (frame()) frame().freeTexture(this.id);
    }
  }
  const newSurface = (d) => {
    const s = new Surface(d);
    s.onFree = () => {
      s.free();
      for (const a of Object.values(s.faces || {})) objects.delete(a);
      for (const a of s.attached) if (a.ownedByChain) { a.refs = 0; a.onFree(); }
    };
    return s;
  };
  const surfaceOf = (addr) => {
    const f = objects.get(addr);
    return f && f.s instanceof Surface ? f.s : null;
  };

  const writeSurfaceDesc = (s, p, v2 = true) => {
    const size = v2 ? 0x7C : 0x6C;
    u8.fill(0, p + 4, p + size);
    u32[p >> 2] = size;
    s.memory();
    u32[(p + 4) >> 2] = 0x1 | 0x2 | 0x4 | 0x8 | 0x1000 | (s.mipCount ? 0x20000 : 0) | (s.backCount ? 0x20 : 0);   // CAPS HEIGHT WIDTH PITCH PIXELFORMAT
    u32[(p + 8) >> 2] = s.height;
    u32[(p + 12) >> 2] = s.width;
    u32[(p + 16) >> 2] = s.pitch;
    u32[(p + 0x14) >> 2] = s.backCount || 0;
    u32[(p + 0x18) >> 2] = s.mipCount || 0;
    if (s.colorKey) { u32[(p + 0x40) >> 2] = s.colorKey.lo; u32[(p + 0x44) >> 2] = s.colorKey.hi; u32[(p + 4) >> 2] |= 0x10000; }
    writePixelFormat(p + 0x48, s.format);
    u32[(p + 0x68) >> 2] = s.caps;
    if (v2) u32[(p + 0x6C) >> 2] = s.caps2 || 0;
  };

  const createSurface = (dd, pDesc, pOut) => {
    const flags = u32[(pDesc + 4) >> 2];
    let caps = u32[(pDesc + 0x68) >> 2];
    const caps2 = u32[pDesc >> 2] >= 0x7C ? u32[(pDesc + 0x6C) >> 2] : 0;
    const scr = host.screen;
    const primary = (caps & CAPS.PRIMARYSURFACE) !== 0;
    const width = !primary && flags & 4 ? u32[(pDesc + 0xC) >> 2] : scr.width;
    const height = !primary && flags & 2 ? u32[(pDesc + 8) >> 2] : scr.height;
    let format = flags & 0x1000 ? readPixelFormat(pDesc + 0x48) : screenFormat();
    if (caps & CAPS.ZBUFFER) format = flags & 0x1000 ? format : FORMATS.Z16;
    if (!(caps & (CAPS.SYSTEMMEMORY | CAPS.VIDEOMEMORY))) caps |= CAPS.VIDEOMEMORY | CAPS.LOCALVIDMEM;
    const s = newSurface({ width, height, format, caps, caps2, primary, zbuffer: (caps & CAPS.ZBUFFER) !== 0, texture: (caps & CAPS.TEXTURE) !== 0 });
    if (flags & 0x10000) s.colorKey = { lo: u32[(pDesc + 0x40) >> 2], hi: u32[(pDesc + 0x44) >> 2] };
    if (primary) {
      s.caps |= CAPS.FRONTBUFFER | CAPS.VIDEOMEMORY | CAPS.LOCALVIDMEM;
      host.primary = s;
      const n = flags & 0x20 ? u32[(pDesc + 0x14) >> 2] : 0;
      s.backCount = n;
      let prev = s;
      for (let k = 0; k < n; k++) {
        const b = newSurface({ width, height, format, caps: (caps & ~(CAPS.PRIMARYSURFACE | CAPS.FRONTBUFFER)) | CAPS.BACKBUFFER | CAPS.VIDEOMEMORY | CAPS.LOCALVIDMEM, primary: false, back: true, ownedByChain: true });
        prev.attached.push(b);
        b.chain = s;
        prev = b;
        if (k === 0) host.backBuffer = b;
      }
      if (n) prev.attached.push(s);   // the chain is circular, as in DirectDraw
      log('DirectDraw: primary surface ' + width + 'x' + height + ' ' + format.bits + ' bpp, ' + n + ' back buffer(s)');
    }
    if (flags & 0x20000 && caps & CAPS.MIPMAP) {
      const levels = u32[(pDesc + 0x18) >> 2];
      s.mipCount = levels;
      let cur = s;
      for (let k = 1; k < levels; k++) {
        const lev = newSurface({ width: Math.max(1, width >> k), height: Math.max(1, height >> k), format, caps: caps & ~CAPS.COMPLEX, texture: s.texture, mipOf: s, mipLevel: k, ownedByChain: true });
        lev.colorKey = s.colorKey;
        cur.attached.push(lev);
        cur = lev;
      }
    }
    u32[pOut >> 2] = face('IDirectDrawSurface4', s);
    return S_OK;
  };

  // --- 2D ----------------------------------------------------------------------------
  const readRect = (p, s) => (p ? { l: i32[p >> 2], t: i32[(p + 4) >> 2], r: i32[(p + 8) >> 2], b: i32[(p + 12) >> 2] } : { l: 0, t: 0, r: s.width, b: s.height });
  const clipRect = (r, s) => ({ l: Math.max(0, r.l), t: Math.max(0, r.t), r: Math.min(s.width, r.r), b: Math.min(s.height, r.b) });
  const isScreen = (s) => s.primary || s.back;
  const fillRect = (dst, r, color) => {
    r = clipRect(r, dst);
    if (r.r <= r.l || r.b <= r.t) return;
    const p = dst.memory();
    const bpp = dst.format.bits >> 3;
    for (let y = r.t; y < r.b; y++) {
      const row = p + y * dst.pitch;
      if (bpp === 2) u16.fill(color & 0xFFFF, (row + r.l * 2) >> 1, (row + r.r * 2) >> 1);
      else if (bpp === 4) u32.fill(color >>> 0, (row + r.l * 4) >> 2, (row + r.r * 4) >> 2);
      else u8.fill(color & 0xFF, row + r.l, row + r.r);
    }
    dst.changed();
  };
  const copyRect = (dst, dr, src, sr, keyed) => {
    const dp = dst.memory();
    const sp = src.memory();
    const dw = dr.r - dr.l, dh = dr.b - dr.t, sw = sr.r - sr.l, sh = sr.b - sr.t;
    if (dw <= 0 || dh <= 0 || sw <= 0 || sh <= 0) return;
    const bpp = dst.format.bits >> 3;
    if (bpp !== src.format.bits >> 3) { log('Blt between formats ' + src.format.bits + ' -> ' + dst.format.bits + ' bpp skipped'); return; }
    const key = keyed && src.colorKey ? src.colorKey.lo >>> 0 : -1;
    for (let y = 0; y < dh; y++) {
      const ty = dr.t + y;
      if (ty < 0 || ty >= dst.height) continue;
      const sy = sr.t + Math.floor((y * sh) / dh);
      if (dw === sw && key < 0) {
        const l = Math.max(0, -dr.l), rr = Math.min(dw, dst.width - dr.l);
        if (rr > l) u8.copyWithin(dp + ty * dst.pitch + (dr.l + l) * bpp, sp + sy * src.pitch + (sr.l + l) * bpp, sp + sy * src.pitch + (sr.l + rr) * bpp);
        continue;
      }
      for (let x = 0; x < dw; x++) {
        const tx = dr.l + x;
        if (tx < 0 || tx >= dst.width) continue;
        const sx = sr.l + Math.floor((x * sw) / dw);
        const so = sp + sy * src.pitch + sx * bpp, d = dp + ty * dst.pitch + tx * bpp;
        if (bpp === 2) { const c = u16[so >> 1]; if (c !== key) u16[d >> 1] = c; }
        else if (bpp === 4) { const c = u32[so >> 2]; if (c !== key) u32[d >> 2] = c; }
        else { const c = u8[so]; if (c !== key) u8[d] = c; }
      }
    }
    dst.changed();
  };
  const blt = (self, pDst, srcAddr, pSrc, flags, pFx) => {
    const dst = self.s;
    const dr = readRect(pDst, dst);
    if (host.traceBlt) host.log(`Blt flags ${(flags >>> 0).toString(16)} dst ${dst.id} z=${dst.zbuffer} src ${srcAddr ? surfaceOf(srcAddr)?.id : 0} rect ${JSON.stringify(dr)}`);
    if (flags & 0x400) {           // DDBLT_COLORFILL
      const color = u32[(pFx + 0x50) >> 2];
      fillRect(dst, dr, color);
      if (isScreen(dst) && frame()) frame().screenFill(dst, clipRect(dr, dst), color);
      return S_OK;
    }
    if (flags & 0x2000000) {       // DDBLT_DEPTHFILL (rdx6f clears its Z buffer so every frame, fill depth 0)
      if (frame()) frame().clear(dst.zbuffer ? 2 : 0, 0, (u32[(pFx + 0x50) >> 2] & 0xFFFF) / 0xFFFF, null);
      return S_OK;
    }
    const src = srcAddr ? surfaceOf(srcAddr) : null;
    if (!src) return S_OK;
    const sr = readRect(pSrc, src);
    const keyed = (flags & 0x8000) !== 0;   // DDBLT_KEYSRC
    copyRect(dst, dr, src, sr, keyed);
    if (isScreen(dst) && frame()) frame().screenBlit(dst, dr, src, sr, keyed);
    return S_OK;
  };
  const bltFast = (self, x, y, srcAddr, pSrc, trans) => {
    const dst = self.s;
    const src = surfaceOf(srcAddr);
    if (!src) return DDERR_INVALIDPARAMS;
    const sr = readRect(pSrc, src);
    const dr = { l: x | 0, t: y | 0, r: (x | 0) + sr.r - sr.l, b: (y | 0) + sr.b - sr.t };
    const keyed = (trans & 1) !== 0;        // DDBLTFAST_SRCCOLORKEY
    copyRect(dst, dr, src, sr, keyed);
    if (isScreen(dst) && frame()) frame().screenBlit(dst, dr, src, sr, keyed);
    return S_OK;
  };
  const present = (s) => {
    if (frame()) frame().present();
    if (host.present) host.present();
  };

  const locks = new Map();
  const lock = (self, pRect, p, flags) => {
    const s = self.s;
    const ptr = s.memory();
    writeSurfaceDesc(s, p, u32[p >> 2] >= 0x7C);
    const r = pRect ? readRect(pRect, s) : null;
    u32[(p + 0x24) >> 2] = r ? ptr + r.t * s.pitch + r.l * (s.format.bits >> 3) : ptr;
    u32[(p + 4) >> 2] |= 0x800;   // LPSURFACE
    locks.set(s.id, { r, readOnly: (flags & 0x10) !== 0 });
    // a screen the game reads back gets the last presented picture first (frame.readBack), as far as the renderer has it
    if (isScreen(s) && host.readScreen) host.readScreen(s);
    return S_OK;
  };
  const unlock = (self) => {
    const s = self.s;
    const l = locks.get(s.id);
    locks.delete(s.id);
    if (l && l.readOnly) return S_OK;
    s.changed();
    if (isScreen(s) && frame()) frame().screenWritten(s, l && l.r ? clipRect(l.r, s) : { l: 0, t: 0, r: s.width, b: s.height });
    return S_OK;
  };

  const surfaceMethods = [
    [0, 'QueryInterface', 2, (self, riid, pOut) => {
      const id = u32[riid >> 2];
      const s = self.s;
      if (id === IID.IDirect3DTexture2 || id === IID.IDirect3DTexture) { s.refs++; return out(pOut, face('IDirect3DTexture2', s)); }
      if (id === IID.IDirectDrawGammaControl) { s.refs++; return out(pOut, face('IDirectDrawGammaControl', s)); }
      if (id === IID.IDirectDrawSurface4 || id === IID.IDirectDrawSurface || id === IID.IDirectDrawSurface2 || id === IID.IDirectDrawSurface3 || id === IID.IUnknown) {
        s.refs++;
        return out(pOut, face('IDirectDrawSurface4', s));
      }
      log('Surface QueryInterface ' + id.toString(16) + ': no');
      u32[pOut >> 2] = 0;
      return E_NOINTERFACE;
    }],
    [1, 'AddRef', 0, addRef],
    [2, 'Release', 0, release],
    [3, 'AddAttachedSurface', 1, (self, a) => {
      const z = surfaceOf(a);
      if (z) { self.s.attached.push(z); z.refs++; if (z.zbuffer) self.s.zbuf = z; }
      return S_OK;
    }],
    [5, 'Blt', 5, blt],
    [7, 'BltFast', 5, bltFast],
    [8, 'DeleteAttachedSurface', 2, (self, flags, a) => {
      const z = surfaceOf(a);
      if (z) { self.s.attached = self.s.attached.filter((x) => x !== z); if (self.s.zbuf === z) self.s.zbuf = null; }
      return S_OK;
    }],
    [9, 'EnumAttachedSurfaces', 2, (self, ctx, cb) => {
      for (const a of self.s.attached) {
        if (a === self.s.chain) continue;
        a.refs++;
        const p = heap.alloc(0x7C, true);
        writeSurfaceDesc(a, p);
        const r = m.call(cb, [face('IDirectDrawSurface4', a), p, ctx]);
        heap.release(p);
        if (!r) break;
      }
      return S_OK;
    }],
    [11, 'Flip', 2, (self) => {
      const s = self.s;
      const back = s.attached.find((a) => a.back);
      if (back) {
        s.memory();
        back.memory();
        [s.ptr, back.ptr] = [back.ptr, s.ptr];
        s.changed();
        back.changed();
      }
      present(s);
      return S_OK;
    }],
    [12, 'GetAttachedSurface', 2, (self, pCaps, pOut) => {
      const want = u32[pCaps >> 2];
      const a = self.s.attached.find((x) => (x.caps & want) === want && x !== self.s.chain) || self.s.attached.find((x) => (x.caps & want) === want);
      if (!a) { u32[pOut >> 2] = 0; return DDERR_NOTFOUND; }
      a.refs++;
      return out(pOut, face('IDirectDrawSurface4', a));
    }],
    [13, 'GetBltStatus', 1, () => S_OK],
    [14, 'GetCaps', 1, (self, p) => {
      u32[p >> 2] = self.s.caps;
      u32[(p + 4) >> 2] = self.s.caps2 || 0;
      u32[(p + 8) >> 2] = 0;
      u32[(p + 12) >> 2] = 0;
      return S_OK;
    }],
    [16, 'GetColorKey', 2, (self, flags, p) => {
      if (!self.s.colorKey) return 0x88760137 | 0;   // DDERR_NOCOLORKEY
      u32[p >> 2] = self.s.colorKey.lo;
      u32[(p + 4) >> 2] = self.s.colorKey.hi;
      return S_OK;
    }],
    [17, 'GetDC', 1, (self, pDC) => out(pDC, host.surfaceDC(self.s))],
    [18, 'GetFlipStatus', 1, () => S_OK],
    [21, 'GetPixelFormat', 1, (self, p) => { writePixelFormat(p, self.s.format); return S_OK; }],
    [22, 'GetSurfaceDesc', 1, (self, p) => { writeSurfaceDesc(self.s, p, u32[p >> 2] >= 0x7C); return S_OK; }],
    [24, 'IsLost', 0, () => S_OK],
    [25, 'Lock', 4, lock],
    [26, 'ReleaseDC', 1, (self, h) => {
      // what GDI drew on a screen (a film frame, StretchBlt in gdi.js) goes to the renderer like a Lock write
      const dc = host.releaseSurfaceDC(h);
      if (dc && dc.dirty && isScreen(self.s) && frame()) frame().screenWritten(self.s, dc.dirty);
      return S_OK;
    }],
    [27, 'Restore', 0, () => S_OK],
    [28, 'SetClipper', 1, () => S_OK],
    [29, 'SetColorKey', 2, (self, flags, p) => {
      if (flags & 0x8) self.s.colorKey = p ? { lo: u32[p >> 2], hi: u32[(p + 4) >> 2] } : null;   // DDCKEY_SRCBLT
      self.s.changed();
      return S_OK;
    }],
    [31, 'SetPalette', 1, () => S_OK],
    [32, 'Unlock', 1, unlock],
    [36, 'GetDDInterface', 1, (self, p) => out(p, host.ddraw.faces.IDirectDraw4)],
    [37, 'PageLock', 1, () => S_OK],
    [38, 'PageUnlock', 1, () => S_OK],
    [43, 'GetUniquenessValue', 1, (self, p) => out(p, self.s.generation)],
    [44, 'ChangeUniquenessValue', 0, (self) => { self.s.changed(); return S_OK; }],
  ];
  m.defineInterface('IDirectDrawSurface4', slots(45, surfaceMethods));

  // Brightness (the options menu): the primary surface's gamma ramp, applied by the renderer to the presented picture
  m.defineInterface('IDirectDrawGammaControl', slots(5, [
    [0, 'QueryInterface', 2, (self, riid, pOut) => { u32[pOut >> 2] = 0; return E_NOINTERFACE; }],
    [1, 'AddRef', 0, addRef],
    [2, 'Release', 0, release],
    [3, 'GetGammaRamp', 2, (self, flags, p) => {
      const g = self.s.gamma || identityRamp();
      u16.set(g, p >> 1);
      return S_OK;
    }],
    [4, 'SetGammaRamp', 2, (self, flags, p) => {
      self.s.gamma = u16.slice(p >> 1, (p >> 1) + 768);
      if (host.onGamma) host.onGamma(self.s.gamma);
      return S_OK;
    }],
  ]));
  const identityRamp = () => {
    const g = new Uint16Array(768);
    for (let k = 0; k < 256; k++) g[k] = g[k + 256] = g[k + 512] = k * 257;
    return g;
  };

  // --- textures -----------------------------------------------------------------------
  m.defineInterface('IDirect3DTexture2', slots(6, [
    [0, 'QueryInterface', 2, (self, riid, pOut) => surfaceMethods[0][3](self, riid, pOut)],
    [1, 'AddRef', 0, addRef],
    [2, 'Release', 0, release],
    [3, 'GetHandle', 2, (self, dev, p) => out(p, self.s.id)],
    [4, 'PaletteChanged', 2, () => S_OK],
    [5, 'Load', 1, (self, srcAddr) => {
      // copies a (system memory) texture and its mip levels into this one
      let dst = self.s;
      let src = surfaceOf(srcAddr);
      while (dst && src) {
        if (dst.width === src.width && dst.height === src.height && dst.format.bits === src.format.bits) {
          dst.pixels().set(src.pixels());
          dst.colorKey = src.colorKey || dst.colorKey;
          dst.changed();
        } else log('Texture Load size/format mismatch ' + src.width + 'x' + src.height + ' -> ' + dst.width + 'x' + dst.height);
        dst = dst.attached.find((a) => a.mipOf);
        src = src.attached.find((a) => a.mipOf);
      }
      return S_OK;
    }],
  ]));

  // --- DirectDraw --------------------------------------------------------------------
  // host.wideMode [w, h] (PD173): one more mode, the window's shape
  const MODES = [[640, 480], [800, 600], [1024, 768], ...(host.wideMode ? [host.wideMode] : [])];
  const ddState = { refs: 1 };
  host.ddraw = ddState;
  const ddQuery = (self, riid, pOut) => {
    const id = u32[riid >> 2];
    const name = { [IID.IDirectDraw]: 'IDirectDraw', [IID.IDirectDraw2]: 'IDirectDraw4', [IID.IDirectDraw4]: 'IDirectDraw4', [IID.IDirect3D3]: 'IDirect3D3', [IID.IDirect3D2]: null, [IID.IUnknown]: 'IDirectDraw' }[id];
    if (!name) { log('DirectDraw QueryInterface ' + id.toString(16) + ': no'); u32[pOut >> 2] = 0; return E_NOINTERFACE; }
    ddState.refs++;
    return out(pOut, face(name, d3dIfaceState(name)));
  };
  const d3dState = { refs: 1 };
  const d3dIfaceState = (name) => (name === 'IDirect3D3' ? d3dState : ddState);
  const writeCaps = (p) => {
    const size = u32[p >> 2] || 0x17C;
    u8.fill(0, p + 4, p + size);
    // DDCAPS_3D BLT BLTCOLORFILL BLTDEPTHFILL BLTSTRETCH COLORKEY CANBLTSYSMEM
    u32[(p + 4) >> 2] = 0x1 | 0x40 | 0x4000000 | 0x10000000 | 0x200 | 0x400000 | 0x80000000;
    u32[(p + 8) >> 2] = 0x80000 | 0x200 | 0x20000;   // CAPS2: WIDESURFACES, NOPAGELOCKREQUIRED, PRIMARYGAMMA
    u32[(p + 0xC) >> 2] = 0x200;                      // CKEYCAPS: SRCBLT
    u32[(p + 0x10) >> 2] = 0x20000 | 0x40000 | 0x2000000 | 0x4000000;   // FX: stretch x/y
    u32[(p + 0x38) >> 2] = 0x400 | 0x200;            // Z depths 16, 24
    u32[(p + 0x3C) >> 2] = 32 << 20;                 // dwVidMemTotal
    u32[(p + 0x40) >> 2] = 28 << 20;                 // dwVidMemFree
    u32[(p + 0x84) >> 2] = CAPS.TEXTURE | CAPS.D3DDEVICE | CAPS.ZBUFFER | CAPS.FLIP | CAPS.PRIMARYSURFACE | CAPS.OFFSCREENPLAIN | CAPS.MIPMAP | CAPS.VIDEOMEMORY | CAPS.LOCALVIDMEM;
    if (size >= 0x17C) u32[(p + 0x16C) >> 2] = u32[(p + 0x84) >> 2];
  };
  const ddMethods = (v4) => [
    [0, 'QueryInterface', 2, ddQuery],
    [1, 'AddRef', 0, addRef],
    [2, 'Release', 0, release],
    [3, 'Compact', 0, () => S_OK],
    [4, 'CreateClipper', 3, (self, flags, pOut) => out(pOut, face('IDirectDrawClipper', { refs: 1 }))],
    [5, 'CreatePalette', 4, (self, flags, entries, pOut) => out(pOut, face('IDirectDrawPalette', { refs: 1 }))],
    [6, 'CreateSurface', 3, createSurface],
    [8, 'EnumDisplayModes', 4, (self, flags, pDesc, ctx, cb) => {
      const p = heap.alloc(0x7C, true);
      for (const bits of [16, 32]) {
        for (const [w, h] of MODES) {
          u8.fill(0, p, p + 0x7C);
          u32[p >> 2] = v4 ? 0x7C : 0x6C;
          u32[(p + 4) >> 2] = 0x1000 | 0x2 | 0x4 | 0x8 | 0x40000;   // PIXELFORMAT HEIGHT WIDTH PITCH REFRESHRATE
          u32[(p + 8) >> 2] = h;
          u32[(p + 12) >> 2] = w;
          u32[(p + 16) >> 2] = w * (bits >> 3);
          u32[(p + 0x18) >> 2] = 60;
          writePixelFormat(p + 0x48, bits === 32 ? FORMATS.RGB888X : FORMATS.RGB565);
          if (!m.call(cb, [p, ctx])) { heap.release(p); return S_OK; }
        }
      }
      heap.release(p);
      return S_OK;
    }],
    [10, 'FlipToGDISurface', 0, () => S_OK],
    [11, 'GetCaps', 2, (self, hal, hel) => { if (hal) writeCaps(hal); if (hel) writeCaps(hel); return S_OK; }],
    [12, 'GetDisplayMode', 1, (self, p) => {
      const fmt = screenFormat();
      u8.fill(0, p + 4, p + (u32[p >> 2] || 0x7C));
      u32[(p + 4) >> 2] = 0x1000 | 0x2 | 0x4 | 0x8 | 0x40000;
      u32[(p + 8) >> 2] = host.screen.height;
      u32[(p + 12) >> 2] = host.screen.width;
      u32[(p + 16) >> 2] = host.screen.width * (fmt.bits >> 3);
      u32[(p + 0x18) >> 2] = 60;
      writePixelFormat(p + 0x48, fmt);
      return S_OK;
    }],
    [13, 'GetFourCCCodes', 2, (self, pn) => { if (pn) u32[pn >> 2] = 0; return S_OK; }],
    [15, 'GetMonitorFrequency', 1, (self, p) => out(p, 60)],
    [17, 'GetVerticalBlankStatus', 1, (self, p) => out(p, 1)],
    [19, 'RestoreDisplayMode', 0, () => S_OK],
    [20, 'SetCooperativeLevel', 2, () => S_OK],
    [21, 'SetDisplayMode', v4 ? 5 : 3, (self, w, h, bits) => {
      host.screen.width = w;
      host.screen.height = h;
      host.screen.bits = bits;
      log('DirectDraw: display mode ' + w + 'x' + h + 'x' + bits);
      if (host.onDisplayMode) host.onDisplayMode(w, h, bits);
      return S_OK;
    }],
    [22, 'WaitForVerticalBlank', 2, () => S_OK],
    ...(v4 ? [
      [23, 'GetAvailableVidMem', 3, (self, pCaps, pTotal, pFree) => { if (pTotal) u32[pTotal >> 2] = 32 << 20; if (pFree) u32[pFree >> 2] = 28 << 20; return S_OK; }],
      [25, 'RestoreAllSurfaces', 0, () => S_OK],
      [26, 'TestCooperativeLevel', 0, () => S_OK],
      [27, 'GetDeviceIdentifier', 2, (self, p) => {
        // A generic accelerator: vendor and device 0, so rdx6f.dll takes none of its card-specific paths
        // ("D3D: Direct3D accelerator").
        u8.fill(0, p, p + 0x438);
        m.writeCStr(p, 'kao-recomp.drv');
        m.writeCStr(p + 512, 'KAO recompiled: WebGL 2');
        return S_OK;
      }],
    ] : []),
  ];
  m.defineInterface('IDirectDraw', slots(23, ddMethods(false)));
  m.defineInterface('IDirectDraw4', slots(28, ddMethods(true)));
  m.defineInterface('IDirectDrawClipper', slots(9, [[1, 'AddRef', 0, addRef], [2, 'Release', 0, release], [7, 'SetHWnd', 2, () => S_OK], [6, 'SetClipList', 2, () => S_OK]]));
  m.defineInterface('IDirectDrawPalette', slots(7, [[1, 'AddRef', 0, addRef], [2, 'Release', 0, release], [6, 'SetEntries', 4, () => S_OK]]));

  m.api('DDRAW.DLL!DirectDrawEnumerateA', 2, (cb, ctx) => {
    const desc = m.lowAlloc(32);
    m.writeCStr(desc, 'Primary Display Driver');
    const name = m.lowAlloc(16);
    m.writeCStr(name, 'display');
    m.call(cb, [0, desc, name, ctx]);
    return S_OK;
  });
  m.api('DDRAW.DLL!DirectDrawCreate', 3, (guid, pOut) => {
    ddState.refs++;
    return out(pOut, face('IDirectDraw', ddState));
  });

  // --- Direct3D ----------------------------------------------------------------------
  // A hardware device as a TNT2-class card of 2000 reports it (rasterization only, no transform and lighting), and the
  // software RGB device. rdx6f.dll picks by kao.ini RDevice (0: the first it accepts).
  const writeDeviceDesc = (p, hw) => {
    u8.fill(0, p, p + 0xFC);
    u32[p >> 2] = 0xFC;
    if (!hw) return;
    u32[(p + 4) >> 2] = 0x7FF;
    u32[(p + 8) >> 2] = 2;                                    // D3DCOLOR_RGB
    u32[(p + 0xC) >> 2] = 0x1 | 0x10 | 0x40 | 0x200 | 0x400 | 0x800 | 0x1000 | 0x2000 | 0x80000;
    u32[(p + 0x10) >> 2] = 8; u32[(p + 0x14) >> 2] = 1;      // transform caps: clip
    u32[(p + 0x18) >> 2] = 1;                                 // bClipping
    u32[(p + 0x1C) >> 2] = 16; u32[(p + 0x20) >> 2] = 7; u32[(p + 0x24) >> 2] = 1; u32[(p + 0x28) >> 2] = 8;
    for (const base of [0x2C, 0x64]) {
      u32[(p + base) >> 2] = 56;
      u32[(p + base + 4) >> 2] = 0x2 | 0x10 | 0x20 | 0x40;                 // misc: MASKZ, CULLNONE/CW/CCW
      u32[(p + base + 8) >> 2] = 0x1 | 0x10 | 0x80 | 0x100 | 0x2000 | 0x4000 | 0x10000 | 0x100000 | 0x200000;   // raster
      u32[(p + base + 12) >> 2] = 0xFF;                                     // z compare
      u32[(p + base + 16) >> 2] = 0x1FFF;                                   // src blend
      u32[(p + base + 20) >> 2] = 0x1FFF;                                   // dest blend
      u32[(p + base + 24) >> 2] = 0xFF;                                     // alpha compare
      u32[(p + base + 28) >> 2] = 0x1 | 0x8 | 0x200 | 0x4000 | 0x80000;     // shade
      u32[(p + base + 32) >> 2] = 0x1 | 0x2 | 0x4 | 0x8;                    // texture: perspective, pow2, alpha, transparency
      u32[(p + base + 36) >> 2] = 0x3F | 0x100 | 0x200 | 0x10000 | 0x20000 | 0x1000000 | 0x2000000;
      u32[(p + base + 40) >> 2] = 0xFF;                                     // texture blend
      u32[(p + base + 44) >> 2] = 0x1F;                                     // address
    }
    u32[(p + 0x9C) >> 2] = 0x400 | 0x100;         // render depths 16, 32
    u32[(p + 0xA0) >> 2] = 0x400 | 0x200;         // z depths 16, 24
    u32[(p + 0xA8) >> 2] = 65535;
    u32[(p + 0xAC) >> 2] = 1; u32[(p + 0xB0) >> 2] = 1;
    u32[(p + 0xB4) >> 2] = 2048; u32[(p + 0xB8) >> 2] = 2048;
    u32[(p + 0xCC) >> 2] = 2048; u32[(p + 0xD0) >> 2] = 2048; u32[(p + 0xD4) >> 2] = 1;
    u32[(p + 0xF0) >> 2] = 2;                     // FVF: two texture coordinate sets
    u32[(p + 0xF4) >> 2] = 0x00FFFFFF;            // texture ops
    u16[(p + 0xF8) >> 1] = 2; u16[(p + 0xFA) >> 1] = 2;
  };
  const enumDevices = (cb, ctx) => {
    const guid = m.lowAlloc(16);
    const hw = heap.alloc(0xFC, true), sw = heap.alloc(0xFC, true);
    const devs = [[IID.IDirect3DHALDevice, 'Direct3D HAL', 'Direct3D HAL', true], [IID.IDirect3DRGBDevice, 'RGB Emulation', 'RGB Emulation', false]];
    for (const [id, desc, name, isHw] of devs) {
      u8.fill(0, guid, guid + 16);
      u32[guid >> 2] = id;
      const pd = heap.alloc(64, true), pn = heap.alloc(64, true);
      m.writeCStr(pd, desc);
      m.writeCStr(pn, name);
      writeDeviceDesc(hw, isHw);
      writeDeviceDesc(sw, !isHw);
      const r = m.call(cb, [guid, pd, pn, hw, sw, ctx]);
      heap.release(pd); heap.release(pn);
      if (!r) break;
    }
    heap.release(hw); heap.release(sw);
    return S_OK;
  };
  const viewports = new Set();
  m.defineInterface('IDirect3D3', slots(12, [
    [0, 'QueryInterface', 2, ddQuery],
    [1, 'AddRef', 0, addRef],
    [2, 'Release', 0, release],
    [3, 'EnumDevices', 2, (self, cb, ctx) => enumDevices(cb, ctx)],
    [6, 'CreateViewport', 2, (self, pOut) => {
      const v = { refs: 1, x: 0, y: 0, w: host.screen.width, h: host.screen.height, minZ: 0, maxZ: 1 };
      viewports.add(v);
      return out(pOut, face('IDirect3DViewport3', v));
    }],
    [8, 'CreateDevice', 4, (self, guid, surf, pOut) => {
      const target = surfaceOf(surf);
      const dev = newDevice(target, u32[guid >> 2]);
      log('Direct3D: CreateDevice ' + (u32[guid >> 2] >>> 0).toString(16) + ' on ' + (target ? target.width + 'x' + target.height : '?'));
      return out(pOut, face('IDirect3DDevice3', dev));
    }],
    [10, 'EnumZBufferFormats', 3, (self, riid, cb, ctx) => {
      const p = heap.alloc(32, true);
      for (const bits of [16, 24]) {
        u8.fill(0, p, p + 32);
        u32[p >> 2] = 32; u32[(p + 4) >> 2] = 0x400; u32[(p + 12) >> 2] = bits;
        u32[(p + 20) >> 2] = bits === 16 ? 0xFFFF : 0xFFFFFF;
        if (!m.call(cb, [p, ctx])) break;
      }
      heap.release(p);
      return S_OK;
    }],
    [11, 'EvictManagedTextures', 0, () => S_OK],
  ]));

  // --- viewports ----------------------------------------------------------------------
  m.defineInterface('IDirect3DViewport3', slots(21, [
    [0, 'QueryInterface', 2, (self, riid, pOut) => { u32[pOut >> 2] = 0; return E_NOINTERFACE; }],
    [1, 'AddRef', 0, addRef],
    [2, 'Release', 0, release],
    [4, 'GetViewport', 1, (self, p) => readBackViewport(self.s, p)],
    [5, 'SetViewport', 1, (self, p) => setViewport(self.s, p)],
    [8, 'SetBackground', 1, () => S_OK],
    [12, 'Clear', 3, (self, n, rects, flags) => { if (frame()) frame().clear(flags & 3, 0, 1, viewRect(self.s)); return S_OK; }],
    [16, 'GetViewport2', 1, (self, p) => readBackViewport(self.s, p)],
    [17, 'SetViewport2', 1, (self, p) => setViewport(self.s, p)],
    [20, 'Clear2', 6, (self, n, pRects, flags, color, z) => {
      const zf = new Float32Array(new Uint32Array([z]).buffer)[0];
      const rects = [];
      for (let k = 0; k < n; k++) rects.push(readRect(pRects + k * 16, { width: host.screen.width, height: host.screen.height }));
      if (frame()) frame().clear(flags & 3, color >>> 0, zf, rects.length ? rects : [viewRect(self.s)]);
      return S_OK;
    }],
  ]));
  // PD202: a new mode while the game runs (recomp/host/widescreen.js): the screen's surfaces (front, back, the Z
  // buffer of the old size) get memory of the new size, their pixels gone as after a mode change; viewports of the
  // old full size take the new one
  host.resizeScreen = (w, h) => {
    const ow = host.screen.width, oh = host.screen.height;
    host.screen.width = w; host.screen.height = h;
    for (const s of surfaces.values()) {
      if (!(s.primary || s.back || (s.zbuffer && s.width === ow && s.height === oh))) continue;
      if (s.ptr) heap.release(s.ptr);
      s.ptr = 0; s.pitch = 0; s.width = w; s.height = h; s.changed();
    }
    for (const v of viewports) {
      if (v.x !== 0 || v.y !== 0 || v.w !== ow || v.h !== oh) continue;
      v.w = w; v.h = h;
      if (v.device && v.device.viewport === v && frame()) frame().viewport(v);
    }
  };
  const viewRect = (v) => ({ l: v.x, t: v.y, r: v.x + v.w, b: v.y + v.h });
  const setViewport = (v, p) => {
    v.x = u32[(p + 4) >> 2]; v.y = u32[(p + 8) >> 2]; v.w = u32[(p + 12) >> 2]; v.h = u32[(p + 16) >> 2];
    v.minZ = f32[(p + 36) >> 2]; v.maxZ = f32[(p + 40) >> 2];
    if (!(v.maxZ > v.minZ)) { v.minZ = 0; v.maxZ = 1; }
    if (v.device && v.device.viewport === v && frame()) frame().viewport(v);
    return S_OK;
  };
  const readBackViewport = (v, p) => {
    u32[(p + 4) >> 2] = v.x; u32[(p + 8) >> 2] = v.y; u32[(p + 12) >> 2] = v.w; u32[(p + 16) >> 2] = v.h;
    f32[(p + 36) >> 2] = v.minZ; f32[(p + 40) >> 2] = v.maxZ;
    return S_OK;
  };

  // --- the device ---------------------------------------------------------------------
  // host.textures32 (PD169): opaque textures in 32 bits, so rdx6 keeps the art's 8 bits per channel (it picks a 16-bit
  // format whenever one is listed). The formats with alpha stay the 16-bit ones: with ARGB8888 the alpha textures (font,
  // labels, 3 at the menu) arrived empty (alpha 0, headless), so the game fills those for 16-bit layouts only.
  const TEXTURE_FORMATS = host.textures32 ? [FORMATS.RGB888X, FORMATS.ARGB1555, FORMATS.ARGB4444] : [FORMATS.RGB565, FORMATS.ARGB1555, FORMATS.ARGB4444, FORMATS.ARGB8888, FORMATS.RGB888X];
  const newDevice = (target, guid) => {
    const dev = { refs: 1, target, guid, viewports: [], viewport: null, rs: new Map(), tss: [new Map(), new Map()], tex: [null, null], inScene: false };
    host.device = dev;
    return dev;
  };
  const decodeFvf = (fvf) => {
    const pos = fvf & 0xE;
    let size = pos === 2 ? 12 : pos === 4 ? 16 : pos >= 6 ? 12 + (pos - 4) / 2 * 4 : 0;
    const o = { fvf, rhw: pos === 4, pos: 0 };
    if (fvf & 0x10) { o.normal = size; size += 12; }
    if (fvf & 0x40) { o.diffuse = size; size += 4; }
    if (fvf & 0x80) { o.specular = size; size += 4; }
    o.uv = size;
    o.texCount = (fvf >> 8) & 0xF;
    size += o.texCount * 8;
    o.size = size;
    return o;
  };
  const fvfCache = new Map();
  const fvfOf = (fvf) => { let d = fvfCache.get(fvf); if (!d) fvfCache.set(fvf, (d = decodeFvf(fvf))); return d; };
  const draw = (dev, prim, fvf, pVerts, nVerts, pIdx, nIdx) => {
    const f = frame();
    if (!f || !nVerts) return S_OK;
    const d = fvfOf(fvf);
    f.draw(dev, prim, d, u8.slice(pVerts, pVerts + d.size * nVerts), nVerts, pIdx ? u16.slice(pIdx >> 1, (pIdx >> 1) + nIdx) : null);
    return S_OK;
  };
  m.defineInterface('IDirect3DDevice3', slots(42, [
    [0, 'QueryInterface', 2, (self, riid, pOut) => { u32[pOut >> 2] = 0; return E_NOINTERFACE; }],
    [1, 'AddRef', 0, addRef],
    [2, 'Release', 0, release],
    [3, 'GetCaps', 2, (self, hal, hel) => {
      const hw = self.s.guid === IID.IDirect3DHALDevice;
      if (hal) writeDeviceDesc(hal, hw);
      if (hel) writeDeviceDesc(hel, !hw);
      return S_OK;
    }],
    [4, 'GetStats', 1, () => S_OK],
    [5, 'AddViewport', 1, (self, v) => { const vp = objects.get(v).s; vp.device = self.s; self.s.viewports.push(vp); return S_OK; }],
    [6, 'DeleteViewport', 1, (self, v) => { const vp = objects.get(v).s; self.s.viewports = self.s.viewports.filter((x) => x !== vp); return S_OK; }],
    [8, 'EnumTextureFormats', 2, (self, cb, ctx) => {
      const p = heap.alloc(32, true);
      for (const fmt of TEXTURE_FORMATS) {
        writePixelFormat(p, fmt);
        if (!m.call(cb, [p, ctx])) break;
      }
      heap.release(p);
      return S_OK;
    }],
    [9, 'BeginScene', 0, (self) => { self.s.inScene = true; if (frame()) frame().beginScene(self.s); return S_OK; }],
    [10, 'EndScene', 0, (self) => { self.s.inScene = false; if (frame()) frame().endScene(self.s); return S_OK; }],
    [11, 'GetDirect3D', 1, (self, p) => { d3dState.refs++; return out(p, face('IDirect3D3', d3dState)); }],
    [12, 'SetCurrentViewport', 1, (self, v) => { self.s.viewport = objects.get(v).s; if (frame()) frame().viewport(self.s.viewport); return S_OK; }],
    [13, 'GetCurrentViewport', 1, (self, p) => out(p, self.s.viewport ? self.s.viewport.faces.IDirect3DViewport3 : 0)],
    [14, 'SetRenderTarget', 2, (self, s) => { self.s.target = surfaceOf(s); return S_OK; }],
    [15, 'GetRenderTarget', 1, (self, p) => { self.s.target.refs++; return out(p, face('IDirectDrawSurface4', self.s.target)); }],
    [21, 'GetRenderState', 2, (self, st, p) => out(p, self.s.rs.get(st) ?? defaultRenderState(st))],
    [22, 'SetRenderState', 2, (self, st, v) => { self.s.rs.set(st, v >>> 0); if (frame()) frame().renderState(st, v >>> 0); return S_OK; }],
    [23, 'GetLightState', 2, (self, st, p) => out(p, 0)],
    [24, 'SetLightState', 2, () => S_OK],
    [25, 'SetTransform', 2, (self, type, p) => { if (frame()) frame().transform(type, f32.slice(p >> 2, (p >> 2) + 16)); return S_OK; }],
    [26, 'GetTransform', 2, (self, type, p) => { f32.fill(0, p >> 2, (p >> 2) + 16); for (let k = 0; k < 4; k++) f32[(p >> 2) + k * 5] = 1; return S_OK; }],
    [28, 'DrawPrimitive', 5, (self, prim, fvf, pVerts, n) => draw(self.s, prim, fvf, pVerts, n, 0, 0)],
    [29, 'DrawIndexedPrimitive', 7, (self, prim, fvf, pVerts, nv, pIdx, ni) => draw(self.s, prim, fvf, pVerts, nv, pIdx, ni)],
    [30, 'SetClipStatus', 1, () => S_OK],
    [31, 'GetClipStatus', 1, (self, p) => { u8.fill(0, p, p + 24); return S_OK; }],
    [37, 'GetTexture', 2, (self, stage, p) => { const t = self.s.tex[stage]; if (t) t.refs++; return out(p, t ? face('IDirect3DTexture2', t) : 0); }],
    [38, 'SetTexture', 2, (self, stage, t) => {
      const s = t ? objects.get(t).s : null;
      self.s.tex[stage] = s;
      if (frame()) frame().texture(stage, s);
      return S_OK;
    }],
    [39, 'GetTextureStageState', 3, (self, stage, type, p) => out(p, self.s.tss[stage]?.get(type) ?? defaultStageState(stage, type))],
    [40, 'SetTextureStageState', 3, (self, stage, type, v) => {
      if (self.s.tss[stage]) self.s.tss[stage].set(type, v >>> 0);
      if (frame()) frame().stageState(stage, type, v >>> 0);
      return S_OK;
    }],
    [41, 'ValidateDevice', 1, (self, p) => out(p, 1)],
  ]));
  // d3dtypes.h defaults of the states the renderer reads back
  const defaultRenderState = (st) => ({ 7: 1, 8: 3, 9: 2, 14: 1, 19: 2, 20: 1, 22: 3, 23: 4, 25: 8, 26: 1 }[st] ?? 0);
  const defaultStageState = (stage, type) => ({ 1: stage ? 1 : 4, 2: 2, 3: 1, 4: stage ? 1 : 2, 5: 2, 6: 1, 11: stage, 12: 1, 13: 1, 16: 2, 17: 1, 18: 1 }[type] ?? 0);
}
