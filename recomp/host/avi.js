// AVIFIL32 for the two start-up films, x-ray.avi and tate.avi (Cinepak 320x240 video, 16-bit PCM sound), as kao.exe
// uses them (0x418310 opens, 0x418810 shows a frame): AVIFileOpenA, AVIFileGetStream('vids'/'auds'),
// AVIStreamGetFrameOpen(video, NULL or BESTDISPLAYFMT at 32 bpp), AVIStreamInfoA, AVIStreamReadFormat/Length/Read of the
// sound (read whole), AVIStreamGetFrame(n) -> a packed DIB that 0x418810 hands to CreateDIBitmap. The files are read
// from the game folder and decoded here: RIFF/AVI with its idx1 index, and Cinepak (decodeCinepak below), so the frames
// are the original's bits. The DIB is 24-bit bottom-up BGR, what Windows' Cinepak decoder gives for a NULL format.

const AVIERR_FILEOPEN = 0x80044068 | 0;
const AVIERR_NODATA = 0x80044073 | 0;
const fourcc = (s) => s.charCodeAt(0) | (s.charCodeAt(1) << 8) | (s.charCodeAt(2) << 16) | (s.charCodeAt(3) << 24);
const FCC = (dv, o) => String.fromCharCode(dv.getUint8(o), dv.getUint8(o + 1), dv.getUint8(o + 2), dv.getUint8(o + 3));

/** RIFF AVI: streams (strh, strf) and the chunks of each, in file order (idx1, else the movi list). */
export function parseAvi(data) {
  const dv = new DataView(data.buffer, data.byteOffset, data.byteLength);
  if (FCC(dv, 0) !== 'RIFF' || FCC(dv, 8) !== 'AVI ') throw new Error('not an AVI file');
  const streams = [];
  let moviStart = -1, moviEnd = -1, idx1 = null;
  const walk = (start, end) => {
    let o = start;
    while (o + 8 <= end) {
      const id = FCC(dv, o), size = dv.getUint32(o + 4, true);
      if (id === 'LIST') {
        const kind = FCC(dv, o + 8);
        if (kind === 'movi') { moviStart = o + 8; moviEnd = o + 8 + size; }
        else walk(o + 12, o + 8 + size);
      } else if (id === 'strh') {
        streams.push({
          type: FCC(dv, o + 8), handler: FCC(dv, o + 12), flags: dv.getUint32(o + 16, true), priority: dv.getUint16(o + 20, true),
          language: dv.getUint16(o + 22, true), initialFrames: dv.getUint32(o + 24, true), scale: dv.getUint32(o + 28, true),
          rate: dv.getUint32(o + 32, true), start: dv.getUint32(o + 36, true), length: dv.getUint32(o + 40, true),
          bufferSize: dv.getUint32(o + 44, true), quality: dv.getUint32(o + 48, true), sampleSize: dv.getUint32(o + 52, true),
          frame: [dv.getInt16(o + 56, true), dv.getInt16(o + 58, true), dv.getInt16(o + 60, true), dv.getInt16(o + 62, true)],
          chunks: [],
        });
      } else if (id === 'strf') {
        streams[streams.length - 1].format = data.slice(o + 8, o + 8 + size);
      } else if (id === 'idx1') {
        idx1 = [o + 8, size];
      }
      o += 8 + size + (size & 1);
    }
  };
  walk(12, Math.min(data.length, 8 + dv.getUint32(4, true)));
  if (idx1) {
    const [p, n] = idx1;
    // idx1 offsets are relative to the 'movi' fourcc (or absolute in some writers: check the first)
    const first = dv.getUint32(p + 8, true);
    const base = FCC(dv, first) === FCC(dv, p) || first >= moviStart ? 0 : moviStart;
    for (let k = 0; k + 16 <= n; k += 16) {
      const id = FCC(dv, p + k), flags = dv.getUint32(p + k + 4, true), off = base + dv.getUint32(p + k + 8, true), size = dv.getUint32(p + k + 12, true);
      const s = parseInt(id.slice(0, 2), 10);
      if (!streams[s] || id.slice(2) === 'pc') continue;
      streams[s].chunks.push({ offset: off + 8, size, key: (flags & 0x10) !== 0 });
    }
  } else {
    const scan = (start, end) => {
      let o = start;
      while (o + 8 <= end) {
        const id = FCC(dv, o), size = dv.getUint32(o + 4, true);
        if (id === 'LIST') scan(o + 12, o + 8 + size);
        else { const s = parseInt(id.slice(0, 2), 10); if (streams[s]) streams[s].chunks.push({ offset: o + 8, size, key: true }); }
        o += 8 + size + (size & 1);
      }
    };
    scan(moviStart + 4, moviEnd);
  }
  return { data, streams };
}

const clip = (v) => (v < 0 ? 0 : v > 255 ? 255 : v);

/** A Cinepak decoder (the format of Radius' "Compact Video", as libavcodec's cinepak.c reads it). Pixels persist between
 * frames (inter frames skip blocks); rgb is width*height*3, top-down RGB. */
export class Cinepak {
  constructor(width, height) {
    this.width = width;
    this.height = height;
    this.rgb = new Uint8Array(width * height * 3);
    this.strips = [];
  }

  strip(k) {
    if (!this.strips[k]) this.strips[k] = { v4: new Uint8Array(256 * 12), v1: new Uint8Array(256 * 12) };
    return this.strips[k];
  }

  decode(d) {
    if (d.length < 10) return;
    const flags = d[0];
    const n = (d[8] << 8) | d[9];
    let o = 10, y0 = 0;
    const end = d.length;
    for (let i = 0; i < n; i++) {
      if (o + 12 > end) return;
      const s = this.strip(i);
      let y1 = (d[o + 4] << 8) | d[o + 5], y2;
      if (!y1) { y1 = y0; y2 = y0 + ((d[o + 8] << 8) | d[o + 9]); } else y2 = (d[o + 8] << 8) | d[o + 9];
      const x1 = (d[o + 6] << 8) | d[o + 7], x2 = (d[o + 10] << 8) | d[o + 11];
      let size = ((d[o + 1] << 16) | (d[o + 2] << 8) | d[o + 3]) - 12;
      o += 12;
      if (size < 0) return;
      size = Math.min(size, end - o);
      if (i > 0 && !(flags & 1)) {
        const p = this.strips[i - 1];
        s.v4.set(p.v4);
        s.v1.set(p.v1);
      }
      this.decodeStrip(s, d, o, o + size, x1, y1, x2, y2);
      o += size;
      y0 = y2;
    }
  }

  decodeStrip(s, d, o, end, x1, y1, x2, y2) {
    while (o + 4 <= end) {
      const id = d[o];
      let size = ((d[o + 1] << 16) | (d[o + 2] << 8) | d[o + 3]) - 4;
      o += 4;
      size = Math.min(size, end - o);
      if (id >= 0x20 && id <= 0x27) this.codebook(id & 2 ? s.v1 : s.v4, id, d, o, o + size);
      else if (id >= 0x30 && id <= 0x32) { this.vectors(s, id, d, o, o + size, x1, y1, x2, y2); return; }
      o += size;
    }
  }

  // each entry: four pixels (top-left, top-right, bottom-left, bottom-right) as RGB
  codebook(cb, id, d, o, end) {
    const n = id & 4 ? 4 : 6;
    const selective = id & 1;
    let flag = 0, mask = 0;
    for (let i = 0; i < 256; i++) {
      if (selective && !(mask >>>= 1)) {
        if (o + 4 > end) break;
        flag = ((d[o] << 24) | (d[o + 1] << 16) | (d[o + 2] << 8) | d[o + 3]) >>> 0;
        o += 4;
        mask = 0x80000000;
      }
      if (!selective || flag & mask) {
        if (o + n > end) break;
        const e = i * 12;
        if (n === 6) {
          const u = (d[o + 4] << 24) >> 24, v = (d[o + 5] << 24) >> 24;
          const du = Math.trunc(u / 2);
          for (let k = 0; k < 4; k++) {
            const y = d[o + k];
            cb[e + k * 3] = clip(y + v * 2);
            cb[e + k * 3 + 1] = clip(y - du - v);
            cb[e + k * 3 + 2] = clip(y + u * 2);
          }
        } else {
          for (let k = 0; k < 4; k++) cb[e + k * 3] = cb[e + k * 3 + 1] = cb[e + k * 3 + 2] = d[o + k];
        }
        o += n;
      }
    }
  }

  put(x, y, cb, e) {
    if (x >= this.width || y >= this.height) return;
    const p = (y * this.width + x) * 3;
    this.rgb[p] = cb[e]; this.rgb[p + 1] = cb[e + 1]; this.rgb[p + 2] = cb[e + 2];
  }

  vectors(s, id, d, o, end, x1, y1, x2, y2) {
    let flag = 0, mask = 0;
    for (let y = y1; y < y2; y += 4) {
      for (let x = x1; x < x2; x += 4) {
        if (id & 1 && !(mask >>>= 1)) {
          if (o + 4 > end) return;
          flag = ((d[o] << 24) | (d[o + 1] << 16) | (d[o + 2] << 8) | d[o + 3]) >>> 0;
          o += 4;
          mask = 0x80000000;
        }
        if (!(id & 1) || flag & mask) {
          if (!(id & 2) && !(mask >>>= 1)) {
            if (o + 4 > end) return;
            flag = ((d[o] << 24) | (d[o + 1] << 16) | (d[o + 2] << 8) | d[o + 3]) >>> 0;
            o += 4;
            mask = 0x80000000;
          }
          if (id & 2 || (~flag & mask) >>> 0) {
            if (o >= end) return;
            const e = d[o++] * 12;   // V1: each of the entry's four pixels fills a 2x2 quarter of the block
            for (let q = 0; q < 4; q++) {
              const qx = x + (q & 1) * 2, qy = y + (q >> 1) * 2;
              this.put(qx, qy, s.v1, e + q * 3); this.put(qx + 1, qy, s.v1, e + q * 3);
              this.put(qx, qy + 1, s.v1, e + q * 3); this.put(qx + 1, qy + 1, s.v1, e + q * 3);
            }
          } else if (flag & mask) {
            if (o + 4 > end) return;
            for (let q = 0; q < 4; q++) {   // V4: one entry per 2x2 quarter
              const e = d[o++] * 12;
              const qx = x + (q & 1) * 2, qy = y + (q >> 1) * 2;
              this.put(qx, qy, s.v4, e); this.put(qx + 1, qy, s.v4, e + 3);
              this.put(qx, qy + 1, s.v4, e + 6); this.put(qx + 1, qy + 1, s.v4, e + 9);
            }
          }
        }
      }
    }
  }
}

export function installAvi(m, host) {
  const { u8, u16, u32 } = m;
  const heap = host.heap;
  const F = 'AVIFIL32.DLL!';
  const objects = new Map();   // handle -> file, stream or frame getter
  let next = 0xA000;
  const handle = (o) => { const h = next; next += 16; objects.set(h, o); return h; };
  const get = (h) => objects.get(h);

  m.api(F + 'AVIFileInit', 0, () => 0);
  m.api(F + 'AVIFileExit', 0, () => 0);
  m.api(F + 'AVIFileOpenA', 4, (pOut, pName) => {
    const name = m.cstr(pName);
    const data = host.vfs.read(name);
    u32[pOut >> 2] = 0;
    if (!data) { host.log('AVIFileOpenA ' + name + ': not found'); return AVIERR_FILEOPEN; }
    let avi;
    try { avi = parseAvi(data); } catch (e) { host.log('AVIFileOpenA ' + name + ': ' + e.message); return AVIERR_FILEOPEN; }
    avi.name = name;
    u32[pOut >> 2] = handle({ kind: 'file', avi });
    return 0;
  });
  m.api(F + 'AVIFileGetStream', 4, (hFile, pOut, type, n) => {
    const f = get(hFile);
    const want = type ? String.fromCharCode(type & 0xFF, (type >> 8) & 0xFF, (type >> 16) & 0xFF, type >>> 24) : null;
    const list = f.avi.streams.filter((s) => !want || s.type === want);
    const s = list[n];
    u32[pOut >> 2] = 0;
    if (!s) return AVIERR_NODATA;
    u32[pOut >> 2] = handle({ kind: 'stream', avi: f.avi, s });
    return 0;
  });
  m.api(F + 'AVIStreamRelease', 1, () => 0);
  m.api(F + 'AVIStreamStart', 1, (h) => get(h).s.start);
  m.api(F + 'AVIStreamLength', 1, (h) => {
    const s = get(h).s;
    if (s.type === 'auds') return Math.floor(s.chunks.reduce((n, c) => n + c.size, 0) / Math.max(1, s.sampleSize || blockAlign(s)));
    return s.length;
  });
  const blockAlign = (s) => (s.format && s.format.length >= 14 ? s.format[12] | (s.format[13] << 8) : 4);
  m.api(F + 'AVIStreamInfoA', 3, (h, p, size) => {
    const s = get(h).s;
    u8.fill(0, p, p + size);
    u32[p >> 2] = fourcc(s.type);
    u32[(p + 4) >> 2] = fourcc(s.handler.replace(/\0/g, ' '));
    u32[(p + 8) >> 2] = s.flags;
    u16[(p + 0x10) >> 1] = s.priority;
    u16[(p + 0x12) >> 1] = s.language;
    u32[(p + 0x14) >> 2] = s.scale;
    u32[(p + 0x18) >> 2] = s.rate;
    u32[(p + 0x1C) >> 2] = s.start;
    u32[(p + 0x20) >> 2] = s.length;
    u32[(p + 0x24) >> 2] = s.initialFrames;
    u32[(p + 0x28) >> 2] = s.bufferSize;
    u32[(p + 0x2C) >> 2] = s.quality;
    u32[(p + 0x30) >> 2] = s.sampleSize;
    for (let k = 0; k < 4; k++) m.i32[(p + 0x34 + k * 4) >> 2] = s.frame[k];
    if (size >= 0x8C) m.writeCStr(p + 0x4C, s.type === 'vids' ? 'video' : 'audio', 64);
    return 0;
  });
  m.api(F + 'AVIStreamReadFormat', 4, (h, pos, p, pSize) => {
    const s = get(h).s;
    const fmt = s.format || new Uint8Array(0);
    if (p) u8.set(fmt.subarray(0, Math.min(fmt.length, u32[pSize >> 2])), p);
    u32[pSize >> 2] = fmt.length;
    return 0;
  });
  // the sound, read whole (0x4184d6): samples from start, copied into buf
  m.api(F + 'AVIStreamRead', 7, (h, start, n, buf, size, pBytes, pSamples) => {
    const { avi, s } = get(h);
    const ba = Math.max(1, s.sampleSize || blockAlign(s));
    let skip = start * ba, want = Math.min(n * ba, buf ? size : n * ba), done = 0;
    for (const c of s.chunks) {
      if (done >= want) break;
      if (skip >= c.size) { skip -= c.size; continue; }
      const k = Math.min(c.size - skip, want - done);
      if (buf) u8.set(avi.data.subarray(c.offset + skip, c.offset + skip + k), buf + done);
      done += k;
      skip = 0;
    }
    if (pBytes) u32[pBytes >> 2] = done;
    if (pSamples) u32[pSamples >> 2] = Math.floor(done / ba);
    return 0;
  });
  m.api(F + 'AVIStreamGetFrameOpen', 2, (h, pWanted) => {
    const { avi, s } = get(h);
    const fmt = new DataView(s.format.buffer, s.format.byteOffset, s.format.byteLength);
    const w = fmt.getInt32(4, true), hgt = Math.abs(fmt.getInt32(8, true));
    // NULL: the decoder's own format, 24-bit; BESTDISPLAYFMT (1) on a 32-bit screen: 32-bit
    const bits = pWanted === 1 && host.screen.bits === 32 ? 32 : 24;
    const stride = ((w * bits >> 3) + 3) & ~3;
    const dib = heap.alloc(40 + stride * hgt, true);
    u32[dib >> 2] = 40;
    m.i32[(dib + 4) >> 2] = w;
    m.i32[(dib + 8) >> 2] = hgt;
    u16[(dib + 12) >> 1] = 1;
    u16[(dib + 14) >> 1] = bits;
    u32[(dib + 20) >> 2] = stride * hgt;
    return handle({ kind: 'frames', avi, s, w, h: hgt, bits, stride, dib, codec: new Cinepak(w, hgt), at: -1 });
  });
  m.api(F + 'AVIStreamGetFrame', 2, (h, n) => {
    const g = get(h);
    if (!g || n < 0 || n >= g.s.chunks.length) return 0;
    if (n !== g.at) {
      // from the key frame at or before n (or on from the frame shown) up to n
      let k = n;
      while (k > 0 && !g.s.chunks[k].key) k--;
      if (g.at >= k && g.at < n) k = g.at + 1;
      for (; k <= n; k++) {
        const c = g.s.chunks[k];
        if (c.size) g.codec.decode(g.avi.data.subarray(c.offset, c.offset + c.size));
      }
      g.at = n;
      const rgb = g.codec.rgb, bpp = g.bits >> 3;
      for (let y = 0; y < g.h; y++) {
        const row = g.dib + 40 + (g.h - 1 - y) * g.stride;
        for (let x = 0; x < g.w; x++) {
          const sp = (y * g.w + x) * 3, d = row + x * bpp;
          u8[d] = rgb[sp + 2]; u8[d + 1] = rgb[sp + 1]; u8[d + 2] = rgb[sp];
        }
      }
    }
    return g.dib;
  });
  m.api(F + 'AVIStreamGetFrameClose', 1, () => 0);
}
