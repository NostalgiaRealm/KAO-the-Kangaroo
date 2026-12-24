#!/usr/bin/env node
// The game's memory while the picture changes shape (PD202, PD214): a window made larger or smaller, full screen, a phone
// turned, at any frame from the first. After every frame all blocks of the heap are walked: a write past a block's end
// shows in the next block's header at once, not only when the game frees it. Each run: logos and film skipped, the menu,
// New game, a level, back to the map, the level again or Exit, with slow frames in between.
//   node tools/recomp/check-modes.mjs [--runs 96] [--seed 1] [--jobs 16]
import { fileURLToPath } from 'node:url';
import { availableParallelism } from 'node:os';
import { Worker, isMainThread, parentPort, workerData } from 'node:worker_threads';
import { runCase } from '../parity/driver.mjs';
import { backToMap, choose, rows } from '../parity/cases.mjs';

const N = 0xFFFFFFFF;
/** null, or what is wrong with the heap (recomp/host/win32.js Heap). */
export function walk(h) {
  const u = h.m.u32; let p = h.base + 16, prev = N, last = 0, n = 0, free = 0; 
  if (h.bump === h.base) return null;
  for (;;) {
    const cap = u[(p - 16) >> 2], ps = u[(p - 8) >> 2], f = u[(p - 4) >> 2];
    if (!cap || cap & 15 || p + cap > h.bump || ps !== prev || f > 1) return { p: p.toString(16), n, cap, ps, prev, f, last: last.toString(16) };
    if (f) { free++; if (!h.bins[31 - Math.clz32(cap)].has(p)) return { p: p.toString(16), notInBin: cap }; }
    n++; last = p; prev = cap; if (p + cap === h.bump) break; p += cap + 16;
  }
  if (last !== h.last) return { last: last.toString(16), hlast: h.last.toString(16) };
  const binned = h.bins.reduce((a, b) => a + b.size, 0); if (binned !== free) return { binned, free };
  return null;
}

async function run(seed) {
  let r = seed * 7919 + 1, H = null, sk = false, changes = 0, mode = '', where = 'start', exited = false;
  const rnd = () => (r = (r * 1103515245 + 12345) & 0x7fffffff) / 0x7fffffff;
  const odd = () => (rnd() < 0.2 ? [640, 480] : rnd() < 0.6 ? [654 + 2 * Math.floor(rnd() * 330), 480] : [640, 488 + 2 * Math.floor(rnd() * 600)]);   // settings.js wideMode
  const wide = seed % 5 ? odd() : null;
  // as worker.js: when a mode may change, and a frame of more than 80 ms
  const onFrame = (ops) => { if (!H) return; if (H.pictureUp === 2) H.pictureUp = 1; else if (H.pictureUp && ops.some((o) => o[0] === 'draw')) H.pictureUp = 0; };
  const res = await runCase({ ini: wide ? { width: wide[0], height: wide[1] } : {}, wide, frameLimit: 20000, hostOptions: { textures32: true, fullRateEffects: true, responsive: true, onFrame }, script: function* (g) {
    H = g.host; H.skip.requested = () => sk;
    let next = 1 + Math.floor(rnd() * 12);
    const each = () => {
      const bad = walk(H.heap); if (bad) g.fail(`${where}, frame ${g.frame}, after ${mode || 'no change'}: ${JSON.stringify(bad)}`);
      const slow = rnd() < 0.01; g.step = slow ? 0.08 + rnd() : 0.008 + rnd() * 0.05; if (slow) H.clock.offsetUs += Math.round((g.step - 0.08) * 1e6);
      if (g.frame < next || g.map || H.pictureUp || H.skip.phase()) return;
      const [w, h] = odd(); next = g.frame + 5 + Math.floor(rnd() * 250);
      if (w !== H.screen.width || h !== H.screen.height) { if (!H.changeMode(w, h)) g.fail('changeMode refused'); changes++; mode = `${w}x${h} at ${g.frame}`; }
    };
    const inner = (function* () {
      for (let at = 0; !(g.menu && rows(g).includes('#StartGame#'));) {
        const p = H.skip.phase(); if (p === 1) sk = true; else if (p === 2 && g.frame > at) { at = g.frame + 40; yield* g.press('Escape', 3, 3); }
        yield;
      }
      where = 'menu'; yield* g.wait(Math.floor(rnd() * 90) + 5);
      if (seed % 3) {
        yield* choose(g, '#StartGame#'); yield* choose(g, '#NormalSkill#'); where = 'loading level 1';
        yield* g.waitFor(() => g.play && !g.menu && g.scene === 'level.01', 7200, 'level 1'); where = 'level 1'; yield* g.wait(60 + Math.floor(rnd() * 200));
        yield* backToMap(g); where = 'map'; yield* g.wait(60);
        yield* g.press('Enter', 4, 60); yield* g.waitFor(() => g.play && !g.menu && !g.map, 7200, 'level 1 from the map'); where = 'level 1 again'; yield* g.wait(120);
      } else { exited = true; yield* choose(g, '#Exit#'); where = 'exit'; yield* g.wait(600); g.fail('Exit did not end the game'); }
      return true;
    })();
    for (;;) { each(); const x = inner.next(); if (x.done) return x.value; yield; }
  } });
  const ok = exited ? /exited with 0/.test(res.error || '') : res.status === 'pass';
  return { seed, ok, changes, frames: res.frames, error: ok ? null : res.error };
}

if (!isMainThread) { parentPort.on('message', async (seed) => parentPort.postMessage(await run(seed).catch((e) => ({ seed, ok: false, error: String(e.stack || e) })))); }
else {
  const arg = (k, d) => { const i = process.argv.indexOf('--' + k); return i > 0 ? Number(process.argv[i + 1]) : d; };
  const runs = arg('runs', 96), first = arg('seed', 1), seeds = Array.from({ length: runs }, (_, i) => first + i), out = [];
  await Promise.all(Array.from({ length: Math.min(runs, arg('jobs', Math.max(1, availableParallelism() >> 1))) }, () => new Promise((done) => {
    const w = new Worker(fileURLToPath(import.meta.url)), more = () => (seeds.length ? w.postMessage(seeds.shift()) : w.terminate().then(done));
    w.on('message', (x) => { out.push(x); if (!x.ok) console.log('fail', x.seed, x.error); more(); }); w.on('error', (e) => { out.push({ ok: false }); console.log('fail', e.message); done(); }); more();
  })));
  const bad = out.filter((x) => !x.ok).length;
  console.log(`${out.length - bad} of ${runs} runs passed: ${out.reduce((n, x) => n + (x.changes || 0), 0)} changes of the picture's shape, ${out.reduce((n, x) => n + (x.frames || 0), 0)} frames`);
  process.exitCode = bad ? 1 : 0;
}
