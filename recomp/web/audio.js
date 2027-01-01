// Web Audio on the page for the game worker's sound (source/host/dsound.js, dshow.js), after the RedCat Spookkasteel
// port's sink (source/web/audio.js there). The worker sends batches of plain messages:
//   effects: { t: 'data', id, bytes, fmt: { channels, rate, bits } }, { t: 'alias', id, of } (a DirectSound duplicate
//     plays its original's samples), { t: 'play', id, loop, offset }, { t: 'stop', id }, { t: 'volume', id, v },
//     { t: 'pan', id, v }, { t: 'frequency', id, hz }, { t: 'free', id }
//   music (the DirectShow graph of rclemu%02d.dat, an MP3): { t: 'music-open', name, bytes }, { t: 'music-run', offset }
//     (seconds), { t: 'music-pause' }, { t: 'music-stop' }, { t: 'music-volume', v }
// Volumes and pans are DirectSound values: hundredths of a decibel of attenuation (IBasicAudio's volume too).
// When a sound starts, when it ends and where the music is are decided in the worker, on the race's clock.
// One sink serves every race of the page (source/race-runner.js): reset() at the end of a race stops every sound
// and the music and lets go of every buffer and node; the AudioContext stays.
export function createAudioSink() {
  const AC = window.AudioContext || window.webkitAudioContext;
  let ctx = null, master = null, analyser = null, musicTap = null, effectsTap = null;
  const bufs = new Map();      // id -> { pcm: { bytes, fmt, buffer } (shared by duplicates), fmt, gain, panL, panR, src, volume, pan, hz }
  // the page's own level over the game's (Options: master volume) and the mute of a skip (skip.js)
  let level0 = 1, muted = false;
  const applyMaster = () => { if (master) master.gain.value = muted ? 0 : level0; };
  const dbGain = (hundredths) => (hundredths <= -10000 ? 0 : Math.pow(10, hundredths / 2000));
  const ensure = () => {
    if (!ctx) {
      ctx = new AC();
      master = ctx.createGain();
      applyMaster();
      analyser = ctx.createAnalyser();
      analyser.fftSize = 2048;
      master.connect(analyser);
      analyser.connect(ctx.destination);
      // for checks: the music and the effects apart (they pass through unchanged), tools/check-audio.mjs
      musicTap = ctx.createAnalyser();
      effectsTap = ctx.createAnalyser();
      musicTap.fftSize = effectsTap.fftSize = 2048;
      musicTap.connect(master);
      effectsTap.connect(master);
    }
    return ctx;
  };
  /** The samples as a buffer Web Audio can play, made at the first play; the bytes are let go then. */
  const decoded = (pcm) => {
    if (pcm.buffer || !pcm.bytes) return pcm.buffer;
    const { channels, rate, bits } = pcm.fmt, bytes = pcm.bytes;
    pcm.bytes = null;
    const frames = Math.floor(bytes.length / (channels * (bits >> 3)));
    if (!frames) return null;
    const buf = ensure().createBuffer(channels, frames, Math.max(3000, Math.min(rate, 192000)));
    const dv = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
    for (let c = 0; c < channels; c++) {
      const out = buf.getChannelData(c);
      if (bits === 16) for (let k = 0; k < frames; k++) out[k] = dv.getInt16((k * channels + c) * 2, true) / 32768;
      else for (let k = 0; k < frames; k++) out[k] = (bytes[k * channels + c] - 128) / 128;
    }
    decodedCount++;
    return (pcm.buffer = buf);
  };
  const get = (id) => { let b = bufs.get(id); if (!b) { b = { volume: 0, pan: 0, hz: 0 }; bufs.set(id, b); } return b; };
  // DirectSound's pan attenuates one channel: positive pans to the right by turning the left down
  const applyPan = (b) => {
    if (!b.panL) return;
    b.panL.gain.value = b.pan > 0 ? dbGain(-b.pan) : 1;
    b.panR.gain.value = b.pan < 0 ? dbGain(b.pan) : 1;
  };
  // a gain, split to two pan gains and merged again, into a tap: an effect's or a stream's
  const panGraph = (g, channels, tap) => {
    g.gain = ctx.createGain();
    const split = ctx.createChannelSplitter(2), merge = ctx.createChannelMerger(2);
    g.panL = ctx.createGain(); g.panR = ctx.createGain();
    g.gain.connect(split);
    split.connect(g.panL, 0); split.connect(g.panR, channels > 1 ? 1 : 0);
    g.panL.connect(merge, 0, 0); g.panR.connect(merge, 0, 1);
    merge.connect(tap);
    return g;
  };

  // The streams (PD189): one clock for all of them. The pieces of one pump (msg.s) start at the same time, so the
  // music's left and right rings stay together. The clock starts again (0.4 s ahead, PD215) only when it ran dry: there the
  // sound breaks anyway, so of what the same batch brings only the newest 0.55 s is kept (the rest, from its start, is
  // left out: after a stall of the game the part the cursor passed meanwhile, or pieces a busy page received late).
  // Queued sound is never played over: more than a second ahead, a pump's pieces are left out.
  // Music that starts after a stop gets the whole lead too, not what is left of the music before it (fresh).
  const streams = new Map();   // id -> { gain, panL, panR, pan }: a graph of its own, to the music tap
  const clock = { next: 0, pump: null, at: 0, off: 0, dur: 0, cut: 0, fresh: false };
  const LEAD = 0.4, KEEP = 0.55, DRY = 0.03, AHEAD = 1.0;
  const dry = () => !clock.next || clock.next < ctx.currentTime + DRY;
  /** Before a batch: at a restart, how much of its stream sound to leave out from the start. */
  const planCut = (list) => {
    clock.cut = 0;
    if (!ctx || muted || !dry()) return;
    const pumps = new Map();
    for (const m of list) {
      if (m.t !== 'stream') continue;
      const f = m.fmt, d = Math.floor(m.bytes.length / (f.channels * (f.bits >> 3))) / f.rate;
      pumps.set(m.s, Math.max(pumps.get(m.s) || 0, d));
    }
    let total = 0;
    for (const d of pumps.values()) total += d;
    clock.cut = Math.max(0, LEAD + total - KEEP);
  };
  /** Where a piece of dur seconds of pump starts: { at, off } (off: seconds left out of its start), or null. */
  const streamAt = (pump, dur) => {
    if (pump !== undefined && pump === clock.pump) {
      if (clock.at < 0) return null;                  // the pump was left out
      clock.dur = Math.max(clock.dur, dur); clock.next = clock.at + clock.dur - clock.off;
      return { at: clock.at, off: clock.off };
    }
    const now = ctx.currentTime;
    clock.pump = pump; clock.dur = dur; clock.off = 0;
    if (clock.cut >= dur) { clock.cut -= dur; clock.at = -1; return null; }
    if (clock.cut > 0) { clock.off = clock.cut; clock.cut = 0; }
    let at = clock.next;
    if (!at || at < now + (clock.fresh ? LEAD : DRY)) at = now + LEAD;
    clock.fresh = false;
    if (at > now + AHEAD) { clock.at = -1; return null; }
    clock.at = at;
    clock.next = at + dur - clock.off;
    return { at, off: clock.off };
  };
  const stop = (b) => { if (b.src) { try { b.src.stop(); } catch (e) { /* already stopped */ } b.src.disconnect(); b.src = null; } };
  let decodedCount = 0;      // PCM buffers made (for checks: freed again by reset)

  // the music: one track at a time, decoded when it arrives; a run asked for before that starts when it is ready
  // (at, from: the context time it started and the track's place then, for checks: state().music.position)
  const tune = { buffer: null, decoding: null, src: null, gain: null, volume: 0, want: null, name: '', at: 0, from: 0 };
  const tuneStop = () => { if (tune.src) { try { tune.src.stop(); } catch (e) { /* stopped */ } tune.src.disconnect(); tune.src = null; } };
  const tuneStart = (offset) => {
    tuneStop();
    if (!tune.buffer) return;
    if (!tune.gain) { tune.gain = ctx.createGain(); tune.gain.connect(musicTap); }
    tune.gain.gain.value = dbGain(tune.volume);
    const src = ctx.createBufferSource();
    src.buffer = tune.buffer;
    src.connect(tune.gain);
    tune.from = Math.max(0, Math.min(offset, tune.buffer.duration));
    src.start(0, tune.from);
    tune.at = ctx.currentTime;
    tune.src = src;
  };

  const handlers = {
    data: (msg) => { const b = get(msg.id); b.fmt = msg.fmt; b.pcm = { bytes: msg.bytes, fmt: msg.fmt, buffer: null }; },
    alias: (msg) => { const of = bufs.get(msg.of); if (!of || !of.pcm) return; const b = get(msg.id); b.fmt = of.fmt; b.pcm = of.pcm; },
    play: (msg) => {
      const b = get(msg.id);
      if (!b.pcm) return;
      ensure();
      const buffer = decoded(b.pcm);
      if (!buffer) return;
      stop(b);
      if (!b.gain) panGraph(b, b.fmt.channels, effectsTap);
      applyPan(b);
      b.gain.gain.value = dbGain(b.volume);
      const src = ctx.createBufferSource();
      src.buffer = buffer;
      src.loop = !!msg.loop;
      src.playbackRate.value = b.hz ? b.hz / b.fmt.rate : 1;
      src.connect(b.gain);
      const frame = b.fmt.channels * (b.fmt.bits >> 3);
      src.start(0, ((msg.offset || 0) / frame) / b.fmt.rate);
      src.onended = () => { if (b.src === src) b.src = null; };
      b.src = src;
    },
    // a stream (the music ring, dsound.js pumpStreams): its pieces back to back, LEAD behind the game
    stream: (msg) => {
      ensure();
      const { channels, rate, bits } = msg.fmt, bytes = msg.bytes;
      const frames = Math.floor(bytes.length / (channels * (bits >> 3)));
      // while the page holds the sound back (a skip of the logos, which runs the game's clock 100 times faster) the
      // pieces come far faster than real time: dropped, so none of them is heard overlapped afterwards
      if (muted) { clock.next = 0; clock.pump = null; return; }
      if (!frames) return;
      const when = streamAt(msg.s, frames / rate);
      if (!when) return;
      // its own pan, as the buffer's (the music's two mono rings are panned full left and full right)
      let b = streams.get(msg.id);
      if (!b) streams.set(msg.id, (b = panGraph({ pan: 0 }, channels, musicTap)));
      b.gain.gain.value = dbGain(msg.v ?? 0);
      if (msg.p !== undefined) { b.pan = msg.p; applyPan(b); }
      const buf = ctx.createBuffer(channels, frames, rate);
      const dv = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
      for (let c = 0; c < channels; c++) {
        const out = buf.getChannelData(c);
        if (bits === 16) for (let k = 0; k < frames; k++) out[k] = dv.getInt16((k * channels + c) * 2, true) / 32768;
        else for (let k = 0; k < frames; k++) out[k] = (bytes[k * channels + c] - 128) / 128;
      }
      const src = ctx.createBufferSource();
      src.buffer = buf;
      src.connect(b.gain);
      src.start(when.at, when.off);
    },
    stop: (msg) => { if (streams.has(msg.id)) clock.fresh = true; stop(get(msg.id)); },
    volume: (msg) => { const b = get(msg.id); b.volume = msg.v; if (b.gain) b.gain.gain.value = dbGain(b.volume); },
    pan: (msg) => { const b = get(msg.id); b.pan = msg.v; applyPan(b); },
    frequency: (msg) => { const b = get(msg.id); b.hz = msg.hz; if (b.src && b.fmt) b.src.playbackRate.value = msg.hz / b.fmt.rate; },
    free: (msg) => {
      const b = bufs.get(msg.id); if (b) { stop(b); bufs.delete(msg.id); }
      const g = streams.get(msg.id); if (g) { for (const n of [g.gain, g.panL, g.panR]) n.disconnect(); streams.delete(msg.id); }
    },
    'music-open': (msg) => {
      ensure();
      tuneStop();
      tune.buffer = null;
      tune.name = msg.name;
      const job = tune.decoding = ctx.decodeAudioData(msg.bytes.buffer).then((buf) => {
        if (tune.decoding !== job) return;
        tune.buffer = buf;
        tune.decoding = null;
        if (tune.want) tuneStart(tune.want.offset + (ctx.currentTime - tune.want.at));
      }).catch((e) => console.warn('music', msg.name, e));
    },
    'music-run': (msg) => { ensure(); if (tune.buffer) tuneStart(msg.offset); else tune.want = { offset: msg.offset, at: ctx.currentTime }; },
    'music-pause': () => { tune.want = null; tuneStop(); },
    'music-stop': () => { tune.want = null; tuneStop(); },
    'music-volume': (msg) => { tune.volume = msg.v; if (tune.gain) tune.gain.gain.value = dbGain(msg.v); },
  };
  const level = new Float32Array(2048);
  /** The end of a race: every sound and the music stopped, every buffer and node let go. */
  const reset = () => {
    for (const b of bufs.values()) {
      stop(b);
      for (const n of [b.gain, b.panL, b.panR]) if (n) n.disconnect();
      b.gain = b.panL = b.panR = null;
      if (b.pcm) { b.pcm.bytes = null; b.pcm.buffer = null; b.pcm = null; }
    }
    bufs.clear();
    for (const g of streams.values()) for (const n of [g.gain, g.panL, g.panR]) n.disconnect();
    streams.clear();
    clock.next = 0; clock.pump = null;
    decodedCount = 0;
    tuneStop();
    if (tune.gain) { tune.gain.disconnect(); tune.gain = null; }
    tune.buffer = null; tune.decoding = null; tune.want = null; tune.name = ''; tune.volume = 0;
  };
  return {
    handle: (list) => { planCut(list); for (const msg of list) { const h = handlers[msg.t]; if (h) h(msg); } },
    reset,
    resume: () => { ensure(); if (ctx.state === 'suspended') ctx.resume().catch(() => {}); },
    suspend: () => { if (ctx && ctx.state === 'running') ctx.suspend().catch(() => {}); },
    /** 'none' before the first sound, else the AudioContext's state ('suspended' until the browser allows sound). */
    contextState: () => (ctx ? ctx.state : 'none'),
    mute: (on) => { muted = !!on; applyMaster(); },
    setVolume: (v) => { level0 = Math.max(0, Math.min(1, v)); applyMaster(); },
    /**
     * For checks: what sounds now, and the loudness (RMS of the last 2048 samples) of the output (rms), of the music
     * alone (musicRms) and of the effects alone, the engine among them (effectsRms).
     */
    state: () => {
      const rmsOf = (node) => {
        if (!node) return 0;
        let sum = 0;
        node.getFloatTimeDomainData(level);
        for (const v of level) sum += v * v;
        return Math.sqrt(sum / level.length);
      };
      return { context: ctx ? ctx.state : 'none', effects: [...bufs.values()].filter((b) => b.src).length, buffers: bufs.size, decoded: [...bufs.values()].filter((b) => b.pcm && b.pcm.buffer).length,
        // the track's place in seconds: its context's time stands still while it is suspended (a focus pause), as the
        // game's sound clock does then (worker.js soundUs, dshow.js)
        decodedTotal: decodedCount, music: { name: tune.name, playing: !!tune.src, loaded: !!tune.buffer, volume: tune.volume, position: tune.src ? +(tune.from + ctx.currentTime - tune.at).toFixed(3) : null },
        rms: rmsOf(analyser), musicRms: rmsOf(musicTap), effectsRms: rmsOf(effectsTap) };
    },
  };
}
