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

export async function runCase({ script, frameLimit = 60 * 60 * 20, ini = {}, wide = null, saves = {}, gameDir = join(ROOT, 'public', 'game'),
  dataDir = join(ROOT, 'original-game', 'installed'), pakRead = null, route = null }) {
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
  const g = {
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
    present() { host.waitFrame(); },
    waitFrame() {
      frame++;
      host.clock.advance(1 / 60);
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
    else { status = 'fail'; error = (e instanceof CaseFail ? '' : 'crash: ') + e.message; }
  }
  if (errors.length && !error) error = errors.map((e) => e.join(' ')).join('; ');
  return { status, error, result, frames: frame, ms: Math.round(performance.now() - t0), scene: game.m ? g.scene : null,
    heap: host.heap.stats(), io: { ...io }, log: log.slice(-40), vfs };
}
