// DirectSound for rcskspel.dat, after the RedCat Spookkasteel host (source/host/dsound.js there): play state and
// positions run on the race's clock (host.clock), so GetStatus ends a sound when its samples are over whether or
// not anything is heard, in the browser and in Node alike.
//
// What the game does with it (static reading, docs/host.md): its sound library (dxdraw Sound.cpp, 0x4b3910..
// 0x4b5400) opens the default device, sets the primary buffer to PCM and plays it looping, and keeps 60 slots of
// secondary buffers (flags 0xE8: volume, pan and frequency control, in software). A WAV is loaded with
// Lock(0, size, FROMWRITECURSOR) on a new, stopped buffer (0x4b4ab0), so the write cursor is the start; a sound that
// is playing when it is asked for again is duplicated (0x4b3ef0); eviction stops and releases the oldest slot,
// which may be an original whose duplicates still play (0x4b4310). GetStatus (only bit 0) decides which slots are
// free. The 3D buffer code is never reached (slot +0x34 is never written): the game pans and attenuates itself.
// Every failure is fatal to it (0x4afee0), so nothing here refuses: values out of range are clamped.
//
//   host.audio (optional), the sink: { data(id, bytes, fmt), alias(id, ofId), play(id, loop, offsetBytes), stop(id),
//     volume(id, hundredthsDb), pan(id, hundredthsDb), frequency(id, hz), free(id) }

const S_OK = 0;

function slots(count, entries) {
  const out = new Array(count).fill(null);
  for (const [k, name, n, fn] of entries) out[k] = [name, n, fn];
  return out;
}

export function installDsound(m, host) {
  const { u8, u16, u32, i32 } = m;
  const heap = host.heap;
  const sink = () => host.audio;
  const BUF = 'IDirectSoundBuffer';
  // the sound's clock: in the browser host.soundUs() (source/web/worker.js), the game's clock less the time the page held
  // the sound, so a one-shot effect that a focus pause held on the page ends in the game where it ends there (dshow.js)
  const nowMs = () => (host.soundUs ? host.soundUs() : host.clock.us) / 1000;
  let nextId = 1;
  const ds = host.dsound = { buffers: new Set(), plays: 0 };

  const bytesPerSec = (b) => Math.max(1, b.frequency * b.blockAlign);
  /** Play position in bytes; a one-shot sound past its end has stopped. */
  const position = (b) => {
    if (!b.playing) return b.pos;
    if (b.held !== undefined) return b.held;
    const adv = Math.floor((nowMs() - b.startMs) * bytesPerSec(b) / 1000);
    const p = b.startPos + adv - (adv % b.blockAlign);
    if (b.loop) return b.size ? p % b.size : 0;
    if (p >= b.size) { b.playing = false; b.pos = 0; return 0; }
    return p;
  };
  /** A change of rate while playing: the position so far is kept, the rest goes at the new rate. */
  const rebase = (b) => { if (b.playing) { b.startPos = position(b); b.startMs = nowMs(); } };
  const tell = (b) => { if (sink() && !b.primary) { sink().volume(b.id, b.volume); sink().pan(b.id, b.pan); sink().frequency(b.id, b.frequency); } };
  const clamp = (v, lo, hi) => Math.max(lo, Math.min(hi, v));
  ds.position = position;
  // Free flight (source/host/free-flight.js) holds the sound effects, as the JS reconstruction pauses its effects
  // context while it flies (driving-view.js:336-345, :413): every playing buffer stops where it is (held) and goes on
  // from there when the hold ends; one the game starts meanwhile waits at its start. The game still sees them playing at
  // that position (GetStatus, GetCurrentPosition), so it frees no slot. The music (dshow.js) goes on.
  ds.holding = false;
  ds.hold = (on) => {
    if (on === ds.holding) return;
    ds.holding = on;
    for (const b of ds.buffers) {
      if (b.primary) continue;
      if (on) {
        const p = position(b);
        if (b.playing) { b.held = p; if (sink()) sink().stop(b.id); }
      } else if (b.held !== undefined) {
        const p = b.held;
        b.held = undefined;
        if (b.playing) { b.startPos = p; b.startMs = nowMs(); if (sink()) sink().play(b.id, b.loop, p); }
      }
    }
  };

  // IDirectSoundNotify (KAO's music stream, 0x4065d0: two positions, 20000 and 60000, on one event): the host checks the
  // play cursor of every buffer with positions between frames (ds.pollNotify) and sets the event of each position passed.
  m.defineInterface('IDirectSoundNotify', slots(4, [
    [0, 'QueryInterface', 2, (self, riid, pOut) => { u32[pOut >> 2] = 0; return 0x80004002 | 0; }],
    [1, 'AddRef', 0, (self) => ++self.refs],
    [2, 'Release', 0, (self) => --self.refs],
    [3, 'SetNotificationPositions', 2, (self, n, p) => {
      const b = self.buffer;
      b.notify = [];
      for (let k = 0; k < n; k++) b.notify.push({ offset: u32[(p + k * 8) >> 2], event: u32[(p + k * 8 + 4) >> 2] });
      b.lastNotifyPos = position(b);
      // a ring the game refills while it plays (the music): read as the play cursor passes it (ds.pumpStreams)
      if (!b.stream) { b.stream = true; b.streamPos = position(b); if (sink()) sink().stop(b.id); }
      return S_OK;
    }],
  ]));
  // The streams' samples the play cursor passed since the last call, from the game's memory as a sound card reads them,
  // one message per buffer and frame (sink().stream); the page queues them back to back. The pieces of one call carry
  // the same number (PD189): the page starts them together (the music's two rings are its left and right).
  let pump = 0;
  ds.pumpStreams = () => {
    pump = (pump + 1) | 0;
    for (const b of ds.buffers) {
      if (!b.stream || !b.ptr || !b.size) continue;
      const now = position(b);
      if (!b.playing) { b.streamPos = now; continue; }
      let from = b.streamPos ?? now;
      b.streamPos = now;
      let n = (now - from + b.size) % b.size;
      if (!n || !sink() || !sink().stream) continue;
      const out = new Uint8Array(n);
      let k = 0;
      while (k < n) { const c = Math.min(n - k, b.size - from); out.set(u8.subarray(b.ptr + from, b.ptr + from + c), k); k += c; from = (from + c) % b.size; }
      sink().stream(b.id, out, { channels: b.channels, rate: b.frequency || b.baseFrequency, bits: b.bits }, b.volume, b.pan, pump);
    }
  };
  ds.pollNotify = () => {
    for (const b of ds.buffers) {
      if (!b.notify || !b.notify.length) continue;
      const was = b.lastNotifyPos ?? 0;
      const now = position(b);
      b.lastNotifyPos = now;
      if (!b.playing) {
        for (const n of b.notify) if (n.offset === 0xFFFFFFFF && b.wasPlaying) host.setEvent(n.event);
        b.wasPlaying = false;
        continue;
      }
      b.wasPlaying = true;
      for (const n of b.notify) {
        if (n.offset === 0xFFFFFFFF) continue;
        const passed = now >= was ? n.offset >= was && n.offset < now : n.offset >= was || n.offset < now;
        if (passed) host.setEvent(n.event);
      }
    }
  };
  m.defineInterface(BUF, slots(21, [
    [0, 'QueryInterface', 2, (self, riid, pOut) => {
      if (u32[riid >> 2] === 0xB0210783) {
        if (!self.notifyObj) { self.notifyObj = { buffer: self }; m.newObject('IDirectSoundNotify', self.notifyObj); }
        self.notifyObj.refs++;
        u32[pOut >> 2] = self.notifyObj.addr;
        return S_OK;
      }
      u32[pOut >> 2] = 0;
      return 0x80004002 | 0;
    }],
    [1, 'AddRef', 0, (self) => ++self.refs],
    [2, 'Release', 0, (self) => {
      if (--self.refs > 0) return self.refs;
      if (sink() && !self.primary) sink().free(self.id);
      // the samples are shared with duplicates: freed with the last of them
      if (self.pcm && --self.pcm.refs === 0 && self.pcm.ptr) heap.release(self.pcm.ptr);
      ds.buffers.delete(self);
      m.objects.delete(self.addr);
      return 0;
    }],
    [3, 'GetCaps', 1, (self, p) => { u32[(p + 4) >> 2] = self.flags; u32[(p + 8) >> 2] = self.size; u32[(p + 12) >> 2] = 0; u32[(p + 16) >> 2] = 0; return S_OK; }],
    [4, 'GetCurrentPosition', 2, (self, pPlay, pWrite) => {
      const p = position(self);
      if (pPlay) u32[pPlay >> 2] = p;
      if (pWrite) u32[pWrite >> 2] = self.playing && self.size ? (p + self.blockAlign * 512) % self.size : p;
      return S_OK;
    }],
    [5, 'GetFormat', 3, (self, p, n, pWritten) => {
      if (p && n >= 16) {
        u16[p >> 1] = 1; u16[(p + 2) >> 1] = self.channels; u32[(p + 4) >> 2] = self.baseFrequency;
        u32[(p + 8) >> 2] = self.baseFrequency * self.blockAlign; u16[(p + 12) >> 1] = self.blockAlign; u16[(p + 14) >> 1] = self.bits;
        if (n >= 18) u16[(p + 16) >> 1] = 0;
      }
      if (pWritten) u32[pWritten >> 2] = 18;
      return S_OK;
    }],
    [6, 'GetVolume', 1, (self, p) => { i32[p >> 2] = self.volume; return S_OK; }],
    [7, 'GetPan', 1, (self, p) => { i32[p >> 2] = self.pan; return S_OK; }],
    // scale: a buffer loaded at its file's rate instead of the rate the game asked for (effect-rate.js, PD172); the
    // game's frequencies are for the rate it asked for
    [8, 'GetFrequency', 1, (self, p) => { u32[p >> 2] = Math.round(self.frequency / (self.scale || 1)); return S_OK; }],
    [9, 'GetStatus', 1, (self, p) => { position(self); u32[p >> 2] = self.playing ? (self.loop ? 5 : 1) : 0; return S_OK; }],
    [10, 'Initialize', 2, () => S_OK],
    [11, 'Lock', 7, (self, off, size, p1, n1, p2, n2, flags) => {
      if (self.primary || !self.ptr) { u32[p1 >> 2] = 0; u32[n1 >> 2] = 0; if (p2) u32[p2 >> 2] = 0; if (n2) u32[n2 >> 2] = 0; return S_OK; }
      if (flags & 2) { off = 0; size = self.size; }                                    // DSBLOCK_ENTIREBUFFER
      // DSBLOCK_FROMWRITECURSOR: a stopped buffer's write cursor is its play position (0 for a new one)
      else if (flags & 1) off = self.playing && self.size ? (position(self) + self.blockAlign * 512) % self.size : self.pos;
      size = Math.min(size, self.size);
      off = self.size ? off % self.size : 0;
      const first = Math.min(size, self.size - off);
      u32[p1 >> 2] = self.ptr + off; u32[n1 >> 2] = first;
      if (p2) u32[p2 >> 2] = size > first ? self.ptr : 0;
      if (n2) u32[n2 >> 2] = size - first;
      return S_OK;
    }],
    [12, 'Play', 3, (self, r1, pri, flags) => {
      if (self.primary) return S_OK;
      self.startPos = position(self);
      self.loop = (flags & 1) !== 0;
      self.playing = true;
      self.startMs = nowMs();
      ds.plays++;
      // a stream (re)starts where it is put: nothing before it is read, no position before it notified (PD185)
      if (self.stream) self.streamPos = self.startPos;
      if (self.notify) self.lastNotifyPos = self.startPos;
      if (ds.holding) { self.held = self.startPos; return S_OK; }
      if (sink() && !self.stream) sink().play(self.id, self.loop, self.startPos);
      return S_OK;
    }],
    [13, 'SetCurrentPosition', 1, (self, pos) => {
      self.pos = clamp(pos - (pos % self.blockAlign), 0, Math.max(0, self.size - self.blockAlign));
      if (self.stream) self.streamPos = self.pos;
      if (self.notify) self.lastNotifyPos = self.pos;
      if (self.playing && self.held !== undefined) self.held = self.pos;
      else if (self.playing) { self.startPos = self.pos; self.startMs = nowMs(); if (sink() && !self.stream) sink().play(self.id, self.loop, self.startPos); }
      return S_OK;
    }],
    [14, 'SetFormat', 1, () => S_OK],
    [15, 'SetVolume', 1, (self, v) => {
      if (self.primary) return S_OK;
      self.volume = clamp(v | 0, -10000, 0);
      if (sink()) sink().volume(self.id, self.volume);
      return S_OK;
    }],
    [16, 'SetPan', 1, (self, v) => {
      if (self.primary) return S_OK;
      self.pan = clamp(v | 0, -10000, 10000);
      if (sink()) sink().pan(self.id, self.pan);
      return S_OK;
    }],
    [17, 'SetFrequency', 1, (self, v) => {
      if (self.primary) return S_OK;
      v >>>= 0;
      rebase(self);
      self.frequency = v === 0 ? self.baseFrequency : clamp(Math.round(v * (self.scale || 1)), 100, 200000);       // 0: the buffer's own rate
      if (sink()) sink().frequency(self.id, self.frequency);
      return S_OK;
    }],
    [18, 'Stop', 0, (self) => {
      if (self.primary) return S_OK;
      self.pos = position(self);
      self.playing = false;
      self.held = undefined;
      if (sink()) sink().stop(self.id);
      return S_OK;
    }],
    [19, 'Unlock', 4, (self) => {
      // A looping buffer the game refills while it plays is a ring too. KAO's music is two mono rings of 80,000 bytes,
      // panned left and right (0x4065d0, 0x406b00); the thread 0x406d70 refills both, but only the first has notify
      // positions. Played as a plain loop the right ring would repeat its first 0.9 s for as long as the music runs.
      if (!self.primary && !self.stream && self.playing && self.loop && self.told) {
        self.stream = true;
        self.streamPos = position(self);
        if (sink()) sink().stop(self.id);
        return S_OK;
      }
      if (sink() && !self.primary && self.ptr && !self.stream) { sink().data(self.id, u8.slice(self.ptr, self.ptr + self.size), { channels: self.channels, rate: self.baseFrequency, bits: self.bits }); self.told = true; }
      return S_OK;
    }],
    [20, 'Restore', 0, () => S_OK],
  ]));

  const newBuffer = (b) => {
    b.id = nextId++;
    b.volume = b.volume || 0; b.pan = b.pan || 0; b.pos = 0; b.playing = false; b.loop = false;
    m.newObject(BUF, b);
    ds.buffers.add(b);
    return b;
  };
  m.defineInterface('IDirectSound', slots(11, [
    [0, 'QueryInterface', 2, (self, riid, pOut) => { u32[pOut >> 2] = 0; return 0x80004002 | 0; }],
    [1, 'AddRef', 0, (self) => ++self.refs],
    [2, 'Release', 0, (self) => Math.max(--self.refs, 0)],
    [3, 'CreateSoundBuffer', 3, (self, pDesc, pOut) => {
      const flags = u32[(pDesc + 4) >> 2];
      const b = { flags, primary: (flags & 1) !== 0, ptr: 0, size: 0, channels: 2, bits: 16, blockAlign: 4, baseFrequency: 22050, frequency: 22050, pcm: null };
      const fmt = u32[(pDesc + 16) >> 2];
      if (fmt) {
        b.channels = u16[(fmt + 2) >> 1]; b.baseFrequency = u32[(fmt + 4) >> 2]; b.frequency = b.baseFrequency;
        b.blockAlign = u16[(fmt + 12) >> 1] || 1; b.bits = u16[(fmt + 14) >> 1];
      }
      if (!b.primary) {
        if (host.nextBufferScale) { b.scale = host.nextBufferScale; host.nextBufferScale = 0; }
        b.size = u32[(pDesc + 8) >> 2];
        b.ptr = heap.alloc(Math.max(4, b.size), true);
        b.pcm = { ptr: b.ptr, refs: 1 };
      }
      newBuffer(b);
      u32[pOut >> 2] = b.addr;
      return S_OK;
    }],
    [4, 'GetCaps', 1, (self, p) => {
      const size = u32[p >> 2];
      u8.fill(0, p + 4, p + size);
      u32[(p + 4) >> 2] = 0x0F1F;      // primary and secondary, mono/stereo, 8/16 bit, continuous rate
      u32[(p + 8) >> 2] = 100; u32[(p + 12) >> 2] = 100000; u32[(p + 16) >> 2] = 1;
      return S_OK;
    }],
    [5, 'DuplicateSoundBuffer', 2, (self, src, pOut) => {
      const s = m.objects.get(src);
      const b = newBuffer({ flags: s.flags, primary: false, ptr: s.ptr, size: s.size, channels: s.channels, bits: s.bits, blockAlign: s.blockAlign, baseFrequency: s.baseFrequency, frequency: s.frequency, scale: s.scale, volume: s.volume, pan: s.pan, pcm: s.pcm });
      if (b.pcm) b.pcm.refs++;
      // a duplicate plays its original's memory: the sink shares the samples it has of it
      if (sink() && b.ptr) {
        if (s.told && sink().alias) sink().alias(b.id, s.id);
        else sink().data(b.id, u8.slice(b.ptr, b.ptr + b.size), { channels: b.channels, rate: b.baseFrequency, bits: b.bits });
        b.told = true;
      }
      tell(b);
      u32[pOut >> 2] = b.addr;
      return S_OK;
    }],
    [6, 'SetCooperativeLevel', 2, () => S_OK],
    [7, 'Compact', 0, () => S_OK],
    [8, 'GetSpeakerConfig', 1, (self, p) => { u32[p >> 2] = 4; return S_OK; }],
    [9, 'SetSpeakerConfig', 1, () => S_OK],
    [10, 'Initialize', 1, () => S_OK],
  ]));
  ds.root = {};
  m.newObject('IDirectSound', ds.root);
  // The enumeration callback (0x4b3aa0) only looks for SB16.VXD; the default device is opened either way.
  // a new DirectSound object has one reference (Windows): the game's Release at its end (0x49c8a0) must return 0,
  // or it reports "Couldnt release DirectSound object !"; the buffers hold none on it
  let created = false;
  const create = (guid, pOut) => {
    ds.root.refs = created ? ds.root.refs + 1 : 1;
    created = true;
    u32[pOut >> 2] = ds.root.addr;
    return S_OK;
  };
  // kao.exe imports DSOUND by ordinal: #1 DirectSoundCreate, #2 DirectSoundEnumerateA (dsound.def)
  // As Windows lists them: the Primary Sound Driver (no GUID), then the card. kao.exe keeps the list and creates the
  // device kao.ini's SDevice names (the launcher writes 1: the card), so both must be there.
  const enumerate = (cb, ctx) => {
    const guid = m.lowAlloc(16);
    for (let k = 0; k < 4; k++) u32[(guid >> 2) + k] = [0xBD6DD71A, 0x11D03E7E, 0x0A00C9A9, 0x20D01EC9][k];
    const devices = [[0, 'Primary Sound Driver', ''], [guid, 'Web Audio', 'webaudio.vxd']];
    for (const [g, desc, mod] of devices) {
      const d = m.lowAlloc(desc.length + 1), n = m.lowAlloc(mod.length + 1);
      m.writeCStr(d, desc); m.writeCStr(n, mod);
      if (!m.call(cb, [g, d, n, ctx])) break;
    }
    return S_OK;
  };
  for (const [name, n, fn] of [['DirectSoundEnumerateA', 2, enumerate], ['DirectSoundCreate', 3, create], ['#2', 2, enumerate], ['#1', 3, create]]) m.api('DSOUND.DLL!' + name, n, fn);
}
