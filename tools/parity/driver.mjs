// Headless driver for the recompiled kao.exe (public/game/kao.wasm) used by the functional parity job.
// The game runs on the fixed 1/60 s clock of tools/recomp/run-headless.mjs, so a script of key presses replays exactly.
// A case is a generator: it runs once per presented frame and yields to let the game draw the next one.
//   import { runCase } from './driver.mjs';
//   await runCase({ script: function* (g) { yield* g.waitFor(() => g.menu, 900); yield* g.press('Enter'); } });
import { readFileSync, readdirSync, statSync, openSync, readSync } from 'node:fs';
import { join, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';
import { Vfs } from '../../recomp/host/vfs.js';
import { Game } from '../../recomp/host/kao.js';
import { defaultIni } from '../../recomp/host/config.js';
import { KEYS } from '../../recomp/web/keys.js';
import { IN } from '../../recomp/web/shared.js';
import { routeCheck, DEADZONE_INDEX, ROUTE_FORMAT } from '../../recomp/web/record.js';

export const ROOT = join(dirname(fileURLToPath(import.meta.url)), '..', '..');
// default original bindings (kao.set, read_me_eng.rtf)
export const ACTION = { FORW: 'ArrowUp', BACK: 'ArrowDown', TRNL: 'ArrowLeft', TRNR: 'ArrowRight', TRNH: 'ShiftLeft', DROP: 'Enter',
  LOOK: 'Numpad0', FIRE1: 'ControlLeft', FIRE2: 'AltLeft', FIRE3: 'ShiftRight', STRL: 'KeyZ', STRR: 'KeyX', JUMP: 'Space', HOME: 'Home' };

class Stop extends Error {}
export class CaseFail extends Error {}
/** Part of a case could not run (its inputs are missing): status 'blocked', with what did run in the message. */
export class CaseBlocked extends CaseFail {}

export async function runCase({ script, frameLimit = 60 * 60 * 20, ini = {}, wide = null, saves = {}, gameDir = join(ROOT, 'public', 'game'),
  dataDir = join(ROOT, 'original-game', 'installed'), pakRead = null, route = null, step = 1 / 60, hostOptions = {} }) {
  // step: the clock's seconds per drawn frame (g.step changes it; a function of the frame number for uneven times)
  // route (recomp/web/record.js): a game recorded in the browser, replayed frame for frame; its kao.ini, host options and
  // starting saves replace the defaults, and its checks every 60 frames must match
  if (route && route.format !== ROUTE_FORMAT) throw new Error('not a ' + ROUTE_FORMAT + ' route');
  if (route) saves = { ...Object.fromEntries(Object.entries(route.saves || {}).map(([n, b]) => [n, new Uint8Array(Buffer.from(b, 'base64'))])), ...saves };
  const meta = JSON.parse(readFileSync(join(gameDir, 'kao.meta.json'), 'utf8'));
  const codeMap = new Uint8Array(readFileSync(join(gameDir, 'kao.codemap.bin')));
  const vfs = new Vfs();
  const io = { reads: 0, bytes: 0, failed: 0 };
  for (const name of readdirSync(dataDir)) {
    const p = join(dataDir, name);
    if (!statSync(p).isFile() || /\.(exe|dll|com|pif|sp)$/i.test(name)) continue;
    if (name.toLowerCase() === 'kao.pak') {
      const fd = openSync(p, 'r');
      vfs.addRanged(name, statSync(p).size, (pos, n, u8, dst) => {
        io.reads++; io.bytes += n;
        if (pakRead) return pakRead(pos, n, u8, dst, (a, b, c, d) => readSync(fd, c, d, b, a));
        return readSync(fd, u8, dst, n, pos);
      });
    } else vfs.addLazy(name, statSync(p).size, () => new Uint8Array(readFileSync(p)));
  }
  vfs.add('kao.ini', new TextEncoder().encode(route ? route.ini : defaultIni({ bpp: 32, ...ini })));
  for (const [name, bytes] of Object.entries(saves)) vfs.add(name, bytes);
  const discData = join(ROOT, 'original-game', 'disc', 'data');
  for (const name of readdirSync(discData)) vfs.addLazy('D:\\DATA\\' + name, statSync(join(discData, name)).size, () => new Uint8Array(readFileSync(join(discData, name))));

  const vk = new Set(), dik = new Set();
  const log = [], errors = [];
  let frame = 0, it = null, game = null, result = null;
  const latch = new Int32Array(IN.SIZE + 1);
  let ev = 0, ck = 0;
  // save states (g.snap): shallow copies of the host objects the game's memory refers to
  const copyOf = (o) => { const v = {}; for (const k of Object.keys(o)) v[k] = Array.isArray(o[k]) ? o[k].slice() : o[k]; return v; };
  const jsState = () => {
    const objs = new Set();
    for (const o of game.m.objects.values()) { objs.add(o); if (o.s && typeof o.s === 'object') objs.add(o.s); if (o.pcm) objs.add(o.pcm); }
    if (host.surfaces) for (const o of host.surfaces.values()) { objs.add(o); if (o.faces) objs.add(o.faces); }
    for (const o of [...objs]) if (o.faces) objs.add(o.faces);
    return { copies: [...objs].map((o) => [o, copyOf(o)]), objects: [...game.m.objects], buffers: host.dsound ? [...host.dsound.buffers] : null, surfaces: host.surfaces ? [...host.surfaces] : null };
  };
  const setJsState = (js) => {
    for (const [o, v] of js.copies) { for (const k of Object.keys(o)) if (!(k in v)) delete o[k]; for (const k of Object.keys(v)) o[k] = Array.isArray(v[k]) ? v[k].slice() : v[k]; }
    game.m.objects.clear(); for (const [a, o] of js.objects) game.m.objects.set(a, o);
    if (js.buffers) { host.dsound.buffers.clear(); for (const b of js.buffers) host.dsound.buffers.add(b); }
    if (js.surfaces) { host.surfaces.clear(); for (const [id, o] of js.surfaces) host.surfaces.set(id, o); }
  };
  const g = {
    step,
    get host() { return host; },
    get frame() { return frame; },
    get m() { return game.m; },
    u32: (a) => game.m.u32[a >> 2] >>> 0,
    f32: (a) => game.m.f32[a >> 2],
    str(a, n = 32) { const u8 = game.m.u8; let s = ''; for (let k = 0; k < n && u8[a + k]; k++) s += String.fromCharCode(u8[a + k]); return s; },
    get menu() { return g.u32(0x557d40) !== 0; },
    get play() { return g.u32(0x55b07c) !== 0; },
    get map() { return g.u32(0x6473cc) !== 0; },
    get mapSel() { return g.u32(0x6473c4); },
    get scene() { return g.str(0x55a888).toLowerCase(); },
    get health() { return g.u32(0x55a8fc); },
    get lives() { return g.u32(0x56600c); },        // 3>2>1>0 then game over (found 2026-12-19, H-ENTRY-N-LEVEL.04)
    get heap() { return host.heap.stats(); },
    get x() { return g.f32(0x56602c); }, get y() { return g.f32(0x566030); }, get z() { return g.f32(0x566034); },
    route: route && { frames: route.frames, get done() { return frame >= route.frames; } },
    io, vfs, log, errors,
    note(k, v) { log.push([frame, k, v]); },
    down(code) { const [v, d] = KEYS[ACTION[code] || code]; vk.add(v); dik.add(d); },
    up(code) { const [v, d] = KEYS[ACTION[code] || code]; vk.delete(v); dik.delete(d); },
    *wait(n) { for (let k = 0; k < n; k++) yield; },
    *press(code, hold = 4, after = 8) { g.down(code); yield* g.wait(hold); g.up(code); yield* g.wait(after); },
    *waitFor(pred, limit, what = 'condition') {
      for (let k = 0; k < limit; k++) { if (pred()) return k; yield; }
      throw new CaseFail('timeout after ' + limit + ' frames waiting for ' + what + ' (scene ' + g.scene + ', menu ' + g.menu + ', map ' + g.map + ', play ' + g.play + ')');
    },
    fail(msg) { throw new CaseFail(msg); },
    block(msg) { throw new CaseBlocked(msg); },
    // Save states for the route search (goexplore.mjs) and the M-EARN cases, taken at a present: the wasm memory (whole,
    // or the 4 KiB pages that differ from a base state), its exported globals (the x86 registers that cross calls),
    // the clock, the held keys, the heap allocator's lists, the low-memory bump and shallow copies of the host objects
    // the memory points at (COM objects, their shared state, sound sample blocks, the surface table). Not complete:
    // wasm locals of the functions below the present stay those of the running game, and host modules outside these
    // keep their JS state. Checked: a restored state replays the same 1800 frames bit for bit (hero, lives, scene),
    // and every route is replayed from a cold start before it counts.
    snap(base = null) {
      const ex = game.m.exports, globals = {};
      // with a base state (a full one of the same run): only the 4 KiB pages that differ from it
      let mem, pages = null;
      if (base) {
        const buf = game.m.mem.buffer, was = base.mem, n = buf.byteLength >> 12;
        pages = [];
        for (let p = 0; p < n; p++) {
          const a = p << 12, now = Buffer.from(buf, a, 4096);
          if (a + 4096 > was.length || !now.equals(Buffer.from(was.buffer, was.byteOffset + a, 4096))) pages.push([a, new Uint8Array(buf, a, 4096).slice()]);
        }
      } else mem = new Uint8Array(game.m.mem.buffer).slice();
      for (const k of Object.keys(ex)) if (k.startsWith('g_')) globals[k] = ex[k].value;
      const h = host.heap, c = host.clock;
      return { mem, base, pages, size: game.m.mem.buffer.byteLength, globals, frame, vk: [...vk], dik: [...dik],
        clock: { us: c.us, queries: c.queries, polls: c.polls, tickUs: c.tickUs, offsetUs: c.offsetUs, frozenUs: c.frozenUs },
        heap: { bump: h.bump, last: h.last, pageBump: h.pageBump, bytesInUse: h.bytesInUse, bins: h.bins.map((b) => [...b]), pageSizes: [...h.pageSizes], freePages: [...h.freePages] },
        // host JS state that game memory points at: COM objects (sound buffers, surfaces, come and go during play), their
        // shared state (dx6 s), the sound sample blocks (pcm) and the surface table, each as a shallow copy (arrays copied),
        // the tables themselves and the low-memory bump the objects are allocated from
        js: jsState(), lowBump: game.m.lowBump };
    },
    restore(st) {
      const full = st.base ? st.base.mem : st.mem, size = st.size || full.length;
      if (size > game.m.mem.buffer.byteLength) game.m.mem.grow((size - game.m.mem.buffer.byteLength) / 65536);
      // only the pages that differ from the state are written (native compares: a restore costs a few ms, not a 200 MB copy)
      const buf = game.m.mem.buffer, n = buf.byteLength >> 12, delta = new Map(st.pages || []);
      for (let p = 0; p < n; p++) {
        const a = p << 12, cur = Buffer.from(buf, a, 4096);
        const want = delta.get(a) || (a + 4096 <= full.length ? full.subarray(a, a + 4096) : null);
        if (want) { if (!cur.equals(want)) cur.set(want); } else cur.fill(0);
      }
      const ex = game.m.exports; for (const [k, v] of Object.entries(st.globals)) ex[k].value = v;
      Object.assign(host.clock, st.clock);
      const h = host.heap; Object.assign(h, { bump: st.heap.bump, last: st.heap.last, pageBump: st.heap.pageBump, bytesInUse: st.heap.bytesInUse });
      h.bins = st.heap.bins.map((b) => new Set(b)); h.pageSizes = new Map(st.heap.pageSizes); h.freePages = [...st.heap.freePages];
      setJsState(st.js); game.m.lowBump = st.lowBump;
      for (const c of [...vk]) if (!st.vk.includes(c)) vk.delete(c); for (const c of st.vk) vk.add(c);
      for (const c of [...dik]) if (!st.dik.includes(c)) dik.delete(c); for (const c of st.dik) dik.add(c);
      frame = st.frame;
    },
    done(r) { result = r ?? true; throw new Stop(); },
  };
  const host = {
    vfs, render: null, audio: null,
    input: { mouseX: 320, mouseY: 240, mouseButtons: 0, keyDown: (k) => vk.has(k), dikDown: (k) => dik.has(k), takeMouseDelta: () => null, setMouse() {} },
    screen: { width: ini.width || 640, height: ini.height || 480, bits: 32 },
    fixedDate: Date.UTC(2000, 9, 9, 12),
    wideMode: wide, hudShape: true,
    onMessageBox: (c, t) => errors.push(['messagebox', frame, c + ' | ' + t]),
    onStdout: () => {}, log: (s) => log.push([frame, 'host', s]),
    onFrame() {},
    ...(route ? { textures32: !!route.host.textures32, hudShape: !!route.host.hudShape, fullRateEffects: !!route.host.fullRateEffects } : {}),
    ...hostOptions,
    present() { host.waitFrame(); },
    waitFrame() {
      frame++;
      { const dt = typeof g.step === 'function' ? g.step(frame) : g.step; host.clock.advance(dt); if (host.steadyMenu) host.steadyMenu(dt * 1000); }
      if (host.runThreads) host.runThreads();
      if (route) {
        while (ev < route.events.length && route.events[ev][0] === frame) { const [, i, v] = route.events[ev++]; latch[i] = v; }
        if (ck < route.checks.length && route.checks[ck][0] === frame) {
          const want = route.checks[ck++], got = routeCheck(game.m, frame);
          if (want.join() !== got.join()) throw new CaseFail('route desync at frame ' + frame + ': recorded ' + want.join(' ') + ', replayed ' + got.join(' '));
        }
      }
      if (frame >= frameLimit) throw new CaseFail('frame limit ' + frameLimit + ' reached');
      const r = it.next();
      if (r.done) { result = r.value ?? true; throw new Stop(); }
    },
  };
  if (route) host.input = {
    keyDown: (k) => latch[IN.VK + (k & 0xFF)] !== 0, dikDown: (k) => latch[IN.DIK + (k & 0xFF)] !== 0,
    joyAxis: (k) => latch[k ? IN.JOY_Y : IN.JOY_X], joyButton: (k) => latch[IN.JOY_BUTTONS + k] !== 0, deadzone: () => latch[DEADZONE_INDEX],
    mouseX: 320, mouseY: 240, mouseButtons: 0, takeMouseDelta: () => null, setMouse() {},
  };
  game = new Game(meta, host);
  host.game = game;
  await game.instantiate(new WebAssembly.Module(readFileSync(join(gameDir, 'kao.wasm'))), codeMap);
  game.m.onUnimplemented = (name) => { throw new Error('host function not implemented: ' + name); };
  it = script(g);
  const t0 = performance.now();
  let status = 'pass', error = null;
  try { const code = game.run(); status = 'fail'; error = 'game exited with ' + code + ' before the case finished'; }
  catch (e) {
    if (e instanceof Stop) status = errors.length ? 'fail' : 'pass';
    else if (e instanceof CaseBlocked) { status = 'blocked'; error = e.message; }
    else { status = 'fail'; error = (e instanceof CaseFail ? '' : 'crash: ') + e.message; if (process.env.PARITY_STACK) console.error(e.stack); }
  }
  if (errors.length && !error) error = errors.map((e) => e.join(' ')).join('; ');
  return { status, error, result, frames: frame, ms: Math.round(performance.now() - t0), scene: game.m ? g.scene : null,
    heap: host.heap.stats(), io: { ...io }, log: log.slice(-40), vfs };
}
