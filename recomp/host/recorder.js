// The frame recorder between dx6.js and a renderer (recomp/render/gl-renderer.js): everything that changes the picture
// between two presents, in order, as plain data that can be posted to the render worker. Textures go to the renderer
// once per change of their pixels (surface generation), converted to RGBA8 with the source color key as alpha 0.
//
// Ops (arrays, first element the kind):
//   ['rs', state, value]                     render state (D3DRENDERSTATETYPE)
//   ['tss', stage, type, value]              texture stage state
//   ['tex', stage, id]                       current texture (0: none)
//   ['upload', id, width, height, rgba, keyed, levels, inv1]   texture pixels; levels: [[w, h, rgba], ...] mip levels after the first;
//                                                        inv1: ARGB1555, rdx6's keyed format (alpha 1 = the key; gl-renderer PD178)
//   ['free', id]
//   ['vp', x, y, w, h, minZ, maxZ]           viewport
//   ['xf', type, Float32Array(16)]           transform (untransformed vertices only)
//   ['clear', flags, rgba, z, rects]         flags 1 target, 2 z
//   ['draw', prim, rhw, verts, count, indices]   verts: Float32Array, VERTEX_FLOATS per vertex (see below)
//   ['fill', rect, rgba]                     2D color fill of the screen
//   ['blit', srcId, dstRect, srcRect, keyed] 2D copy of a surface (uploaded like a texture) to the screen
//   ['pixels', rect, rgba]                   the screen's pixels in rect as the game wrote them through Lock
// A vertex: x y z rhw diffuse specular u0 v0 u1 v1 (diffuse/specular are D3DCOLOR bits in a float slot) nx ny nz.
export const VERTEX_FLOATS = 13;

export function toRGBA(s, x0 = 0, y0 = 0, w = s.width, h = s.height, mem = null) {
  const f = s.format;
  const out = new Uint8Array(w * h * 4);
  const bpp = f.bits >> 3;
  const src = mem || s.pixels();
  const key = s.colorKey && s.texture ? s.colorKey.lo >>> 0 : -1;
  const shiftOf = (mask) => (mask ? 31 - Math.clz32(mask & -mask) : 0);
  const widthOf = (mask) => (mask ? 32 - Math.clz32(mask >>> shiftOf(mask)) : 0);
  const ch = [f.r, f.g, f.b, f.a].map((mask) => ({ mask: mask >>> 0, shift: shiftOf(mask >>> 0), max: mask ? (2 ** widthOf(mask >>> 0)) - 1 : 0 }));
  const dv = new DataView(src.buffer, src.byteOffset, src.byteLength);
  for (let y = 0; y < h; y++) {
    const row = (y0 + y) * s.pitch + x0 * bpp;
    for (let x = 0; x < w; x++) {
      const o = row + x * bpp;
      const c = bpp === 2 ? dv.getUint16(o, true) : bpp === 4 ? dv.getUint32(o, true) : src[o];
      const d = (y * w + x) * 4;
      for (let k = 0; k < 3; k++) {
        const q = ch[k];
        out[d + k] = q.max ? Math.round((((c & q.mask) >>> q.shift) * 255) / q.max) : 0;
      }
      const a = ch[3];
      out[d + 3] = c === key ? 0 : a.max ? Math.round((((c & a.mask) >>> a.shift) * 255) / a.max) : 255;
    }
  }
  return out;
}

const COLOR = new Uint32Array(1);
const COLOR_F = new Float32Array(COLOR.buffer);

export class FrameRecorder {
  constructor(host) {
    this.host = host;
    this.ops = [];
    this.sent = new Map();     // surface id -> generation the renderer has
    this.stats = { draws: 0, tris: 0, uploads: 0, blits: 0, fills: 0, writes: 0, clears: 0 };
    this.tex = [null, null];
  }

  renderState(st, v) { this.ops.push(['rs', st, v]); }
  stageState(stage, type, v) { this.ops.push(['tss', stage, type, v]); }
  transform(type, mat) { this.ops.push(['xf', type, mat]); }
  viewport(v) { this.ops.push(['vp', v.x, v.y, v.w, v.h, v.minZ, v.maxZ]); }
  beginScene() {}
  endScene() {}

  ensure(s) {
    if (this.sent.get(s.id) === s.generation) return;
    const levels = [];
    for (let l = s.attached.find((a) => a.mipOf); l; l = l.attached.find((a) => a.mipOf)) levels.push([l.width, l.height, toRGBA(l)]);
    const inv1 = s.format.bits === 16 && (s.format.a >>> 0) === 0x8000;
    this.ops.push(['upload', s.id, s.width, s.height, toRGBA(s), !!(s.colorKey && s.texture), levels, inv1]);
    this.sent.set(s.id, s.generation);
    this.stats.uploads++;
  }

  texture(stage, s) {
    this.tex[stage] = s;
    if (s) this.ensure(s);
    this.ops.push(['tex', stage, s ? s.id : 0]);
  }

  freeTexture(id) {
    if (this.sent.delete(id)) this.ops.push(['free', id]);
  }

  clear(flags, color, z, rects) {
    this.stats.clears++;
    this.ops.push(['clear', flags, color >>> 0, z, rects]);
  }

  draw(dev, prim, d, bytes, n, idx) {
    for (const t of this.tex) if (t) this.ensure(t);
    const dv = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
    const v = new Float32Array(n * VERTEX_FLOATS);
    const vu = new Uint32Array(v.buffer);
    for (let k = 0; k < n; k++) {
      const o = k * d.size, w = k * VERTEX_FLOATS;
      v[w] = dv.getFloat32(o, true);
      v[w + 1] = dv.getFloat32(o + 4, true);
      v[w + 2] = dv.getFloat32(o + 8, true);
      v[w + 3] = d.rhw ? dv.getFloat32(o + 12, true) : 1;
      vu[w + 4] = d.diffuse !== undefined ? dv.getUint32(o + d.diffuse, true) : 0xFFFFFFFF;
      vu[w + 5] = d.specular !== undefined ? dv.getUint32(o + d.specular, true) : 0xFF000000;
      if (d.texCount > 0) { v[w + 6] = dv.getFloat32(o + d.uv, true); v[w + 7] = dv.getFloat32(o + d.uv + 4, true); }
      if (d.texCount > 1) { v[w + 8] = dv.getFloat32(o + d.uv + 8, true); v[w + 9] = dv.getFloat32(o + d.uv + 12, true); }
      if (d.normal !== undefined) {
        v[w + 10] = dv.getFloat32(o + d.normal, true);
        v[w + 11] = dv.getFloat32(o + d.normal + 4, true);
        v[w + 12] = dv.getFloat32(o + d.normal + 8, true);
      }
    }
    const tris = idx ? (prim === 4 ? idx.length / 3 : Math.max(0, idx.length - 2)) : (prim === 4 ? n / 3 : Math.max(0, n - 2));
    this.stats.draws++;
    this.stats.tris += tris;
    this.ops.push(['draw', prim, d.rhw, v, n, idx]);
  }

  screenFill(dst, r, color) {
    this.stats.fills++;
    COLOR[0] = color;
    const px = toRGBA({ format: dst.format, pitch: dst.format.bits >> 3, width: 1, height: 1, texture: false }, 0, 0, 1, 1, new Uint8Array(COLOR.buffer));
    this.ops.push(['fill', r, (px[0] | (px[1] << 8) | (px[2] << 16) | (px[3] << 24)) >>> 0]);
    return COLOR_F;
  }

  screenBlit(dst, dr, src, sr, keyed) {
    this.stats.blits++;
    this.ensure(src);
    this.ops.push(['blit', src.id, dr, sr, keyed]);
  }

  screenWritten(s, r) {
    this.stats.writes++;
    if (r.r <= r.l || r.b <= r.t) return;
    this.ops.push(['pixels', r, toRGBA(s, r.l, r.t, r.r - r.l, r.b - r.t)]);
  }

  present() {
    const ops = this.ops;
    this.ops = [];
    if (this.host.onFrame) this.host.onFrame(ops);
  }
}
