// Game thread: one run of the recompiled kao.exe (recomp/host/kao.js) from its entry to ExitProcess. It blocks where the
// original blocks: a Flip waits for the display's next frame (at most 125 a second, PD205; the original's Flip waits for the
// vertical blank), Sleep sleeps. The game's clock is real time (timeGetTime and rdtsc read it), so the game paces itself as on
// Windows. Files come from the server as the game reads them: kao.pak (250 MB) by byte ranges into pages the page
// fetches ahead in parallel (recomp/web/pak.js, PD196) or, when a page is missing, by a synchronous request (allowed
// in a worker), the rest whole on first read. Frames go to the page as recorder ops (recomp/host/recorder.js),
// sound as batches for the page's sink (recomp/web/audio.js).
//
// Page -> worker: { t: 'start', ctrl, input, base, game, language, files, saves }   base: the site; game: its folder of the module   files: { game: { name: size }, disc: { ... } };
//   saves: { name: bytes } the game wrote before (kept by the page in IndexedDB)
// Worker -> page: { t: 'frame', ops, width, height }, { t: 'audio', list }, { t: 'log', s }, { t: 'messagebox', caption,
//   text }, { t: 'exit', code }, { t: 'crash', message, stack }, { t: 'registry', key, value }, { t: 'save', path, data },
//   { t: 'delete', path }
import { Game } from '../host/kao.js';
import { Vfs } from '../host/vfs.js';
import { defaultIni } from '../host/config.js';
import { CTRL, IN, agePresses } from './shared.js';
import { pakReader } from './pak.js';
import { gateFetch, gateGetSync, openGate } from './net.js';
import { LANGUAGES } from '../host/language.js';
import { TICK_MS } from '../host/pacing.js';
import { startRecording } from './record.js';
import pakScenes from './pak-scenes.json';

const post = (msg, transfer) => self.postMessage(msg, transfer || []);
let gate = null;   // net.js, shared with the page (PD210)
const nap = new Int32Array(new SharedArrayBuffer(4));
const sleep = (ms) => { if (ms > 0) Atomics.wait(nap, 0, 0, ms); };

// PD197: time the game thread spent waiting for files (synchronous requests, kao.pak pages on their way), which the
// PD171 catch-up limit leaves to the game as the original's disk reads were
let ioMs = 0;

// PD210: through the gate; a server without byte ranges sends a whole file, kept for the next reads of it
const wholes = new Map();
function syncGet(url, size, from, to) {
  if (wholes.has(url)) return wholes.get(url).subarray(from, to + 1);
  const t = performance.now();
  try {
    const r = gateGetSync(gate, url, size, from, to);
    if (r.whole && from !== undefined) wholes.set(url, r.whole);
    return r.bytes;
  } finally { ioMs += performance.now() - t; }
}

/** A file read by byte ranges through a cache of 256 KB pages (at most 96 MB kept). */
function rangedReader(url, size) {
  const PAGE = 256 * 1024, MAX = 384;
  const pages = new Map();
  const page = (n) => {
    let p = pages.get(n);
    if (p) { pages.delete(n); pages.set(n, p); return p; }
    p = syncGet(url, size, n * PAGE, Math.min(size, (n + 1) * PAGE) - 1);
    pages.set(n, p);
    if (pages.size > MAX) pages.delete(pages.keys().next().value);
    return p;
  };
  return (pos, n, u8, dst) => {
    let done = 0;
    n = Math.max(0, Math.min(n, size - pos));
    while (done < n) {
      const at = pos + done, p = page(Math.floor(at / PAGE)), o = at % PAGE, k = Math.min(n - done, p.length - o);
      u8.set(p.subarray(o, o + k), dst + done);
      done += k;
    }
    return done;
  };
}

async function start(d) {
  gate = openGate(new Int32Array(d.gate), d.epoch, (m) => post({ t: 'net', ...m }));
  const { base } = d, moduleDir = base + (d.game || 'game/');
  const ctrl = new Int32Array(d.ctrl), input = new Int32Array(d.input), aged = new Uint8Array(IN.SIZE);
  const lists = gateFetch(gate, moduleDir + 'kao.meta.json', (r) => r.json());
  const [meta, codeMap, wasm] = await Promise.all([
    lists,
    // one that ends early shows only by its size
    gateFetch(gate, moduleDir + 'kao.codemap.bin', async (r) => {
      const b = new Uint8Array(await r.arrayBuffer());
      if (b.length < (await lists).codeMapBytes) throw new TypeError('incomplete download');
      return b;
    }),
    // not compiled while it arrives (compileStreaming): Firefox gives no answer at all when a program ends early
    gateFetch(gate, moduleDir + 'kao.wasm', (r) => r.arrayBuffer().then((b) => WebAssembly.compile(b))),
  ]);

  const vfs = new Vfs();
  let pak = null;
  for (const [name, size] of Object.entries(d.files.game)) {
    const url = base + 'kao-data/game/' + encodeURIComponent(name);
    // kao.pak: shared pages the page fetches ahead, several at a time (PD196); other large files as before
    if (name.toLowerCase() === 'kao.pak') vfs.addRanged(name, size, pak = pakReader({ url, size, packed: d.files.pack && /^http/.test(base) && { ...d.files.pack, url: base + 'kao-data/pak/' + d.files.pack.file }, get: (a, b) => syncGet(url, size, a, b), post, holding: () => gate.shut() || gate.wait() > 0, scenes: pakScenes, onWait: (ms) => { ioMs += ms; } }));
    else if (size > 8 * 1024 * 1024) vfs.addRanged(name, size, rangedReader(url, size));
    else vfs.addLazy(name, size, () => syncGet(url, size));
  }
  for (const [name, size] of Object.entries(d.files.disc)) vfs.addLazy('D:\\DATA\\' + name, size, () => syncGet(base + 'kao-data/disc/' + encodeURIComponent(name), size));
  // the page's choices (recomp/web/settings.js): 32 bits (PD169) and the camera-relative mode unless tank controls (PD168)
  const o = d.options || {};
  // a recording (record.js) plays in 640x480: the wide modes change the projection, so what the game computes
  const ini = defaultIni({
    language: d.language || 'ENG',
    bpp: o.fullColour === false ? 16 : 32,
    extra: o.controls === 'tank' ? [] : [' CameraRelativeControll = 1', ''],
    ...(o.wide && !d.record ? { width: o.wide[0], height: o.wide[1] } : {}),
  });
  vfs.add('kao.ini', new TextEncoder().encode(ini));
  // the saves the page kept (current.sav, kao1..9.sav, kao.set: the game folder's files the game writes), and what the
  // game writes or deletes of them goes back to the page
  const SAVED = /^(current|kao[1-9])\.sav$|^kao\.set$/;
  for (const [name, bytes] of Object.entries(d.saves || {})) vfs.add(name, new Uint8Array(bytes));
  vfs.onWrite = (path, data) => { if (SAVED.test(path)) post({ t: 'save', path, data: data.slice() }); };
  const remove = vfs.remove.bind(vfs);
  vfs.remove = (path) => { remove(path); const n = path.toLowerCase(); if (SAVED.test(n)) post({ t: 'delete', path: n }); };

  const audioQ = [], transfers = [];
  const flushAudio = () => { if (audioQ.length) post({ t: 'audio', list: audioQ.splice(0) }, transfers.splice(0)); };
  const audio = {
    data: (id, bytes, fmt) => { audioQ.push({ t: 'data', id, bytes, fmt }); transfers.push(bytes.buffer); },
    alias: (id, of) => audioQ.push({ t: 'alias', id, of }),
    play: (id, loop, offset) => audioQ.push({ t: 'play', id, loop, offset }),
    stop: (id) => audioQ.push({ t: 'stop', id }),
    volume: (id, v) => audioQ.push({ t: 'volume', id, v }),
    pan: (id, v) => audioQ.push({ t: 'pan', id, v }),
    frequency: (id, hz) => audioQ.push({ t: 'frequency', id, hz }),
    free: (id) => audioQ.push({ t: 'free', id }),
    stream: (id, bytes, fmt, v, p, s) => { audioQ.push({ t: 'stream', id, bytes, fmt, v, p, s }); transfers.push(bytes.buffer); },
  };

  const t0 = performance.now();
  const CATCH_UP_MS = 80;
  let langNow = 1 + LANGUAGES.indexOf(d.language || 'ENG');
  let modeWant = 0, modeSince = 0, next = 0, vsync = 0, deaf = 0, idles = 0, held = 0, lastPresent = 0, ioAtPresent = 0, mapSel = -1, mapSince = 0, levelIndex = -1, nextFetched = false, playSince = 0;
  const host = {
    vfs, audio,
    screen: { width: 640, height: 480, bits: 16 },
    textures32: (d.options || {}).fullColour !== false,          // PD169
    wideMode: (d.options || {}).wide || null,                     // PD173
    responsive: !!(d.options || {}).responsive,                   // PD202: the mode follows the page
    hudShape: (d.options || {}).hudShape !== false,               // PD188
    // PD200: the page's lines for the HUD in a tall picture (shares of its height)
    hudTop: () => Atomics.load(ctrl, CTRL.HUDTOP) / 10000,
    hudBottom: () => { const v = Atomics.load(ctrl, CTRL.HUDBOTTOM); return v > 0 ? v / 10000 : 1; },
    // PD177: the page's pointer on the 640x480 layout, new positions and clicks only
    pointer: (() => {
      let moves = 0, clicks = 0;
      const at = () => ({ x: Atomics.load(ctrl, CTRL.PX) / 16, y: Atomics.load(ctrl, CTRL.PY) / 16 });
      return {
        moved: () => { const n = Atomics.load(ctrl, CTRL.MOVES); if (n === moves) return null; moves = n; return at(); },
        clicked: () => { const n = Atomics.load(ctrl, CTRL.CLICKS); if (n === clicks) return null; clicks = n; return at(); },
      };
    })(),
    fullRateEffects: (d.options || {}).fullRateEffects !== false, // PD172
    input: {
      keyDown: (vk) => Atomics.load(input, IN.VK + (vk & 0xFF)) !== 0,
      dikDown: (k) => Atomics.load(input, IN.DIK + (k & 0xFF)) !== 0,
      joyAxis: (k) => Atomics.load(input, k ? IN.JOY_Y : IN.JOY_X),
      joyButton: (k) => Atomics.load(input, IN.JOY_BUTTONS + k) !== 0,
      deadzone: () => Atomics.load(ctrl, CTRL.DEADZONE),
      mouseX: 320, mouseY: 240, mouseButtons: 0,
      takeMouseDelta: () => null,
      setMouse() {},
    },
    onMessageBox: (caption, text) => post({ t: 'messagebox', caption, text }),
    onStdout: (s) => post({ t: 'log', s }),
    log: (s) => post({ t: 'log', s }),
    onRegistryWrite: (key, value) => post({ t: 'registry', key, value }),
    onGamma: (ramp) => post({ t: 'gamma', ramp: ramp.slice() }),
    sleep: (ms) => sleep(Math.max(1, ms)),
    // the message loop finds nothing to do while the game waits for its next frame time: a nap now and then
    onIdle: () => { if ((++idles & 63) === 0) sleep(1); },
    onFrame: (ops) => {
      const transfer = [];
      for (const o of ops) {
        if (o[0] === 'draw') { transfer.push(o[3].buffer); if (o[5]) transfer.push(o[5].buffer); }
        else if (o[0] === 'upload') { transfer.push(o[4].buffer); for (const l of o[6]) transfer.push(l[2].buffer); }
        else if (o[0] === 'pixels') transfer.push(o[2].buffer);
      }
      // PD202: a loading or splash picture counts as shown until a frame draws 3D without a new one
      if (host.pictureUp === 2) host.pictureUp = 1;
      else if (host.pictureUp && ops.some((o) => o[0] === 'draw')) host.pictureUp = 0;
      post({ t: 'frame', ops, width: host.screen.width, height: host.screen.height }, [...new Set(transfer)]);
      Atomics.add(ctrl, CTRL.SENT, 1);
    },
    present: () => host.waitFrame(),
    // PD205: until the display's next picture. The page counts them (CTRL.VSYNC); a frame that took longer than one is
    // not held up further. Displays faster than the program's own ceiling (a tick of 8 ms per picture) get a picture
    // per tick. A page whose counter stands still (a covered window) goes on at 60 a second.
    pace: () => {
      const now = performance.now();
      if (rec) { next = next && now - next < 100 ? next + 1000 / 60 : now + 1000 / 60; sleep(next - now); }   // its clock moves a sixtieth per picture
      else if (Atomics.load(ctrl, CTRL.HZ) > 10000 / TICK_MS + 10) {
        // the program waits for its next tick by itself; what draws without ticks (the films' loop) gets 6 ms at least
        sleep(next + 6 - now);
        next = performance.now();
      } else {
        if (Atomics.load(ctrl, CTRL.VSYNC) === vsync) {
          if (deaf >= 3) { next = next && now - next < 100 ? next + 1000 / 60 : now + 1000 / 60; sleep(next - now); }
          else deaf = Atomics.wait(ctrl, CTRL.VSYNC, vsync, 60) === 'timed-out' ? deaf + 1 : 0;
        } else deaf = 0;
        vsync = Atomics.load(ctrl, CTRL.VSYNC);
      }
    },
    waitFrame: () => {
      flushAudio();
      idles = 0;
      // at most two frames ahead of the page; none while the page is hidden, and the time hidden does not count for the
      // game (PD170: held, its clock stands still)
      let hiddenSince = 0;
      while (Atomics.load(ctrl, CTRL.SENT) - Atomics.load(ctrl, CTRL.FRAMES) > 2 || Atomics.load(ctrl, CTRL.PAUSED)) {
        if (Atomics.load(ctrl, CTRL.DEAD)) throw new Error('the page stopped drawing');
        if (!hiddenSince && Atomics.load(ctrl, CTRL.PAUSED)) hiddenSince = performance.now();
        Atomics.wait(ctrl, CTRL.FRAMES, Atomics.load(ctrl, CTRL.FRAMES), 50);
      }
      if (hiddenSince) held += performance.now() - hiddenSince;
      Atomics.store(ctrl, CTRL.PHASE, host.skip ? host.skip.phase() : 0);
      // PD202: the page's shape asks for another mode: changed once the ask has stood a sixth of a second, while the game shows
      // no picture made for the old one (the world map's, a loading or splash picture) and plays no logo or film
      if (host.changeMode) {
        const want = Atomics.load(ctrl, CTRL.MODE);
        if (want !== modeWant) { modeWant = want; modeSince = performance.now(); }
        else if (want && performance.now() - modeSince >= 160) {
          const w = want >>> 16, h = want & 0xFFFF;
          if ((w !== host.screen.width || h !== host.screen.height) && !game.m.u32[0x6473cc >> 2] && !host.pictureUp
            && !(host.skip && host.skip.phase())) {
            if (host.changeMode(w, h)) post({ t: 'log', s: 'mode ' + w + 'x' + h });
            else host.changeMode = null;   // not the build these addresses were read from
          }
        }
      }
      Atomics.store(ctrl, CTRL.MENU, game.m.u32[0x557d40 >> 2] ? 1 : 0);
      Atomics.store(ctrl, CTRL.PLAY, game.m.u32[0x55b07c >> 2] ? 1 : 0);   // a level's hero is loaded
      Atomics.store(ctrl, CTRL.MAP, game.m.u32[0x6473cc >> 2] ? 1 : 0);   // the world map is up
      // for checks (tools/parity/browser-cases.mjs): the map's selection, the menu's row, the scene's first 8 letters
      Atomics.store(ctrl, CTRL.MAPSEL, game.m.u32[0x6473c4 >> 2] | 0);
      Atomics.store(ctrl, CTRL.ROW, game.m.u32[0x55ac3c >> 2] | 0);
      Atomics.store(ctrl, CTRL.SCENE, game.m.u32[0x55a888 >> 2] | 0);
      Atomics.store(ctrl, CTRL.SCENE + 1, game.m.u32[0x55a88c >> 2] | 0);
      // PD198: the level selected on the world map (0x6473c4), once the selection rests there a third of a second, is fetched
      // before Enter; 10 s into a level (New game: map index 0), the map's next level, so that it is there when this
      // one is finished (a map selection replaces it)
      if (pak && pak.mapSelected) {
        const u32 = game.m.u32, sel = u32[0x6473cc >> 2] && !u32[0x557d40 >> 2] ? u32[0x6473c4 >> 2] : -1;
        if (sel !== mapSel) {
          if (sel < 0 && mapSel >= 0) { levelIndex = mapSel; nextFetched = false; }
          mapSel = sel; mapSince = performance.now();
        } else if (sel >= 0 && mapSince && performance.now() - mapSince >= 330) { mapSince = 0; pak.mapSelected(sel); }
        if (u32[0x55b07c >> 2] && !u32[0x6473cc >> 2] && !u32[0x557d40 >> 2]) {
          if (!playSince) playSince = performance.now();
          else if (!nextFetched && performance.now() - playSince >= 10000) { nextFetched = true; pak.mapSelected(Math.max(levelIndex, 0) + 1); }
        } else playSince = 0;
      }
      // a skip of the logos (recomp/host/skip.js) is not paced: the original plays them out as fast as it can
      const fast = host.skip && host.skip.fast();
      if (!fast) host.pace();
      // PD171: at most 80 ms of the game's time per frame (the 1.x port's PD087). kao.exe 0x44aad0 runs every 8 ms tick
      // that has passed since its last frame; a device that cannot keep up then runs slower instead of falling further
      // behind. Only the game's clock (timeGetTime, the counters) skips the rest; the sound clock keeps real time.
      // PD197: time spent waiting for files does not count as running (a scene loading over the network, seconds on a
      // phone). Dropped, it put the game's clock that far behind the sound clock (clock.us, real time: dsound.js), and
      // the intro, and a level after a stalled load, then spent seconds per frame reading the clock, each wait again
      // cut to 80 ms (measured; the routine that compares them is not established). Kept, a stall runs its ticks at
      // once, as a slow disk did on Windows.
      const t = performance.now() - t0 - held, ran = t - lastPresent - (ioMs - ioAtPresent);
      if (lastPresent && !fast && !rec && ran > CATCH_UP_MS) clock.offsetUs += Math.round((ran - CATCH_UP_MS) * 1000);
      if (host.steadyMenu && !rec) host.steadyMenu(Math.min(ran, CATCH_UP_MS));
      lastPresent = t; ioAtPresent = ioMs;
      // PD206: the frame's vibration pulse, if any
      const pulse = host.rumble && host.rumble.take();
      if (pulse) post({ t: 'rumble', pulse });
      // PD207: another language from the settings, once the game has its menu font
      const lang = Atomics.load(ctrl, CTRL.LANG);
      if (lang && lang !== langNow && !rec && host.setLanguage && host.setLanguage(LANGUAGES[lang - 1])) langNow = lang;
      if (host.menuPointerFrame) host.menuPointerFrame();
      agePresses(input, aged);
      if (rec) rec.frame(game);
      else if (host.runThreads) host.runThreads();
      flushAudio();
    },
  };
  // ?record (record.js): the driver's fixed clock and latched input, every input change kept for a replay
  const rec = d.record ? startRecording(host, { ctrl, input, ini, saves: d.saves, module: d.game || 'game/', language: d.language || 'ENG', post }) : null;
  const game = new Game(meta, host);
  // the game's clock is real time since the start (milliseconds and the counters read it)
  const clock = game.clock;
  // While the logos are skipped (recomp/host/skip.js) the clock runs FAST times faster; it never goes back.
  const FAST = 100;
  let ahead = 0, lastReal = 0;
  if (!rec) clock.query = function query() {
    const real = performance.now() - t0 - held;
    if (host.skip && host.skip.fast()) ahead += (real - lastReal) * (FAST - 1);
    lastReal = real;
    this.us = Math.max(this.us, Math.round((real + ahead) * 1000));
    return this.us;
  };
  if (!rec) clock.realNow = () => performance.now();
  await game.instantiate(wasm, codeMap);
  if (!rec) host.skip.requested = () => Atomics.load(ctrl, CTRL.SKIP) !== 0;
  if (game.unbound.length) post({ t: 'log', s: 'unbound imports: ' + game.unbound.join(' ') });
  game.m.onUnimplemented = (name) => { throw new Error('Host function not implemented: ' + name); };
  const code = game.run();
  flushAudio();
  post({ t: 'exit', code });
}

self.onmessage = (e) => {
  if (e.data.t !== 'start') return;
  start(e.data).catch((err) => post({ t: 'crash', message: String(err && err.message ? err.message : err), stack: err && err.stack }));
};
post({ t: 'up' });   // the script is here (main.js newWorker)
