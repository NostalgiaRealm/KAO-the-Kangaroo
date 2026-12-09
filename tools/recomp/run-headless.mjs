#!/usr/bin/env node
// Runs the recompiled KAO without a browser against original-game/installed/: boot checks, the files it reads, what
// it draws per frame. Stops after --frames presents (default 300).
//   node tools/recomp/run-headless.mjs [--frames 300] [--trace-api] [--keys "120:13,200:13"] [--shots DIR --shot-every N]
import { readFileSync, readdirSync, statSync, writeFileSync, mkdirSync } from 'node:fs';
import { join, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';
import { Vfs } from '../../recomp/host/vfs.js';
import { Game } from '../../recomp/host/kao.js';
import { defaultIni } from '../../recomp/host/config.js';

const ROOT = join(dirname(fileURLToPath(import.meta.url)), '..', '..');
const opt = (name, def) => {
  const k = process.argv.indexOf('--' + name);
  return k < 0 ? def : process.argv[k + 1];
};
const flag = (name) => process.argv.includes('--' + name);
const dataDir = opt('data', join(ROOT, 'original-game', 'installed'));
const gameDir = opt('game', join(ROOT, 'public', 'game'));
const frames = Number(opt('frames', 300));

const meta = JSON.parse(readFileSync(join(gameDir, 'kao.meta.json'), 'utf8'));
const codeMap = new Uint8Array(readFileSync(join(gameDir, 'kao.codemap.bin')));
const vfs = new Vfs();
for (const name of readdirSync(dataDir)) {
  const p = join(dataDir, name);
  if (!statSync(p).isFile() || /\.(exe|dll|com|pif|sp)$/i.test(name)) continue;
  if (name.toLowerCase() === 'kao.pak') {
    const fd = (await import('node:fs')).openSync(p, 'r');
    const fs = await import('node:fs');
    vfs.addRanged(name, statSync(p).size, (pos, n, u8, dst) => fs.readSync(fd, u8, dst, n, pos));
  } else vfs.addLazy(name, statSync(p).size, () => new Uint8Array(readFileSync(p)));
}
// --ini '{"bpp":32,"width":854}': other kao.ini values (recomp/host/config.js defaultIni)
vfs.add('kao.ini', new TextEncoder().encode(defaultIni(JSON.parse(opt('ini', '{}')))));
// The disc in drive D: (GetDriveTypeA: DRIVE_CDROM). 0x495f40 checks <drive>\DATA\kao.dat (its size is 0x29a).
const discData = join(ROOT, 'original-game', 'disc', 'data');
for (const name of readdirSync(discData)) vfs.addLazy('D:\\DATA\\' + name, statSync(join(discData, name)).size, () => new Uint8Array(readFileSync(join(discData, name))));

class Stop extends Error {}
const stats = { presents: 0 };
const keyPlan = (opt('keys', '') || '').split(',').filter(Boolean).map((s) => s.split(':').map(Number));
const keys = new Set();
const filesRead = new Set();
vfs.onRead = (p) => filesRead.add(p);
const host = {
  vfs, render: null, audio: null,
  input: { mouseX: 320, mouseY: 240, mouseButtons: 0, keyDown: (vk) => keys.has(vk), dikDown: (k) => keys.has(k), takeMouseDelta: () => null, setMouse() {} },
  screen: { width: 640, height: 480, bits: 16 },
  fixedDate: Date.UTC(2000, 9, 9, 12),
  textures32: flag('textures32'),
  fullRateEffects: flag('full-rate-effects'),
  wideMode: opt('wide') ? opt('wide').split('x').map(Number) : null,
  hudShape: !flag('no-hud-shape'),
  onMessageBox: (c, t) => {
    console.log('MessageBox:', c, '|', t);
    // --peek 649480,64812c: dwords to print when a message box comes up
    for (const a of (opt('peek', '') || '').split(',').filter(Boolean)) console.log('  [' + a + '] =', (game.m.u32[parseInt(a, 16) >> 2] >>> 0).toString(16));
  },
  onStdout: (t) => process.stdout.write('[stdout] ' + t),
  log: (s) => console.log('[host] ' + s),
  onFrame(ops) {
    stats.ops = (stats.ops || 0) + ops.length;
  },
  present() { host.waitFrame(); },
  waitFrame() {
    stats.presents++;
    const every = Number(opt('every', 0));
    if (every && stats.presents % every === 0) { console.log('frame', stats.presents, 'clock', host.clock.ms(), JSON.stringify(host.frame.stats)); for (const k in host.frame.stats) host.frame.stats[k] = 0; }
    host.clock.advance(1 / 60);
    for (const [f, vk] of keyPlan) { if (f === stats.presents) keys.add(vk); if (f + Number(opt('hold', 3)) === stats.presents) keys.delete(vk); }
    if (host.runThreads) host.runThreads();
    if (stats.presents >= frames) throw new Stop();
  },
};
// --hook FILE.mjs: a module whose default export(host) adds instrumentation
if (opt('hook', null)) (await import(opt('hook'))).default(host);
const game = new Game(meta, host);
host.game = game;   // for --hook modules (game.m: memory)
await game.instantiate(new WebAssembly.Module(readFileSync(join(gameDir, 'kao.wasm'))), codeMap);
console.log('unbound imports:', game.unbound.join(', ') || 'none');
const m = game.m;
const lenient = flag('lenient');
m.onUnimplemented = (name) => {
  if (lenient) { console.log('UNIMPLEMENTED (returning 0):', name); return 0; }
  throw new Error('Host function not implemented: ' + name);
};
m.onTrace = (addr, esp, eax, ecx, edx) => console.log('trace', addr.toString(16), 'esp', esp.toString(16), 'args', [1, 2, 3, 4].map((k) => (m.u32[(esp + 4 * k) >> 2] >>> 0).toString(16)).join(' '));
{
  const names = m.thunkNames;
  const before = m.traceApi;
  m.traceApi = (id) => { if (host.apiCount && names[id]) host.apiCount[names[id]] = (host.apiCount[names[id]] || 0) + 1; if (before) before(id); };
}
if (flag('trace-api')) {
  const names = m.thunkNames;
  m.traceApi = (id) => { if (names[id]) process.stdout.write('api ' + names[id] + '\n'); };
}
const t0 = performance.now();
try {
  const code = game.run();
  console.log('EXIT', code);
} catch (e) {
  if (e instanceof Stop) console.log('stopped after', stats.presents, 'presents');
  else {
    console.log('FAILED:', e.message);
    console.log((e.stack || '').split('\n').slice(0, 10).join('\n'));
    process.exitCode = 1;
  }
}
console.log('ms', (performance.now() - t0).toFixed(0), JSON.stringify(stats), JSON.stringify(host.frame.stats));
const out = join(ROOT, 'evidence', 'recomp', 'headless');
mkdirSync(out, { recursive: true });
writeFileSync(join(out, 'files-read.txt'), [...filesRead].sort().join('\n') + '\n');
