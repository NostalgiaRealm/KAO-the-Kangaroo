#!/usr/bin/env node
// Headless checks of what the page asks of the game's host: the vibration events (PD206), the language while the game
// runs (PD207), the corrected Polish texts (PD208) and the menu row's flash at the display's rate (PD205).
//   node tools/recomp/check-host-features.mjs [--json out.json]       the cases run side by side, one thread each
import { writeFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { Worker, isMainThread, parentPort, workerData } from 'node:worker_threads';
import { runCase } from '../parity/driver.mjs';
import { newGame, toMenu, choose, rows, backToMap, cheat, mapGo, PROG } from '../parity/cases.mjs';

// every pulse the game asks for, and what each drawn frame would send
const watch = (g, seen) => { const w = g.host.rumble.take(); if (w) { const e = seen[w.event] ||= { n: 0, first: g.frame, ms: w.ms, strength: +w.strength.toFixed(2), hz: w.hz }; e.n++; e.last = g.frame; } return w; };
function* flash(g, label) { // presses Enter on a row: the time until the page changes
  const t = () => g.host.clock.us / 1000, want = rows(g).indexOf(label), was = g.u32(0x55ac40);
  while (g.u32(0x55ac3c) !== want) yield* g.press('ArrowDown', 6, 20);
  const t0 = t(); g.down('Enter'); let n = 0;
  while (g.u32(0x55ac40) === was && n++ < 2000) yield;
  g.up('Enter'); return Math.round(t() - t0);
}
const text = (g) => [...new Set(g.drawn)].join(' / ');   // what the menu drew with 0x457bf0(text, x, y, ...) in a frame

const CASES = {
  language: function* (g) {
    g.drawn = []; const m = g.m;
    m.wrap('menutext', (esp, c, d, a, next) => { const p = m.u32[(esp + 4) >> 2]; let s = ''; for (let k = 0; k < 64 && m.u8[p + k]; k++) s += String.fromCharCode(m.u8[p + k]); g.drawn.push(s); return next(esp, c, d, a); });
    yield* toMenu(g);
    const out = {};
    for (const l of ['ENG', 'NEE', 'DE', 'FR', 'ES', 'ITA', 'PL', 'ENG']) {
      if (!g.host.setLanguage(l)) g.fail('setLanguage ' + l);
      yield* g.wait(3); g.drawn.length = 0; yield* g.wait(1);
      out[l + (out[l] ? '2' : '')] = text(g);
    }
    if (g.host.setLanguage('XX')) g.fail('an unknown language was taken');
    if (out.ENG !== out.ENG2) g.fail('back to English: ' + out.ENG2);
    if (new Set(Object.values(out)).size !== 7) g.fail('languages not all different: ' + JSON.stringify(out));
    // in a level: the same game goes on in another language
    yield* newGame(g, 'N'); g.down('FORW'); yield* g.wait(120); const at = [g.x, g.y, g.z, g.health, g.lives].join();
    g.up('FORW'); g.host.setLanguage('NEE');
    if (at !== [g.x, g.y, g.z, g.health, g.lives].join()) g.fail('the hero moved with the language');
    yield* g.wait(120); yield* g.press('Escape', 4, 40); g.drawn.length = 0; yield* g.wait(1);
    out.pausedNEE = text(g); out.scene = g.scene;
    return out;
  },
  polish: function* (g) {
    yield* toMenu(g); const h = g.host; let seen = null;
    g.m.wrap('textopen', (esp, c, d, a, next) => { const denis = /denis/i.test(g.str(g.m.u32[(esp + 4) >> 2], 64)), r = next(esp, c, d, a); const p = g.m.u32[(c + 8) >> 2], n = g.m.u32[(c + 12) >> 2]; if (denis) seen = Buffer.from(g.m.u8.slice(p, p + n)); return r; });
    h.setLanguage('PL'); yield* g.wait(5);
    const s = new TextDecoder('windows-1250').decode(seen);
    const got = ['DŹWIĘK', 'BIZNES X-RAY', 'DODATKOWA|GRAFIKA', 'GŁÓWNI PRODUCENCI', 'BIZNES TITUS', 'KIEROWNIK|KONTROLI JAKOŚCI', 'KONTROLA JAKOŚCI'].filter((t) => !s.includes('"' + t + '"'));
    if (got.length) g.fail('Polish texts missing: ' + got.join(', '));
    return { bytes: seen.length };
  },
  ...Object.fromEntries([8, 15, 60, 125, 240].map((hz) => ['flash' + hz, function* (g) {
    yield* toMenu(g); g.step = 1 / hz; yield* g.wait(20);
    return { options: yield* flash(g, '#Options#') };
  }])),
  // a press the game sees for one frame only (what PD213 leaves of a short tap) chooses the row, at any rate
  ...Object.fromEntries([8, 60].map((hz) => ['tap' + hz, function* (g) {
    yield* toMenu(g); g.step = 1 / hz; yield* g.wait(20); const want = rows(g).indexOf('#Options#'), was = g.u32(0x55ac40);
    while (g.u32(0x55ac3c) !== want) yield* g.press('ArrowDown', 1, 20);
    yield* g.press('Enter', 1, 60);
    if (g.u32(0x55ac40) === was) g.fail('the press was not taken');
    return { page: g.u32(0x55ac40) };
  }])),
  quiet: function* (g) { // nothing happens to the hero: nothing vibrates; then a jump and a punch in the air
    yield* newGame(g, 'N'); const seen = {}; g.host.rumble.take();
    for (let i = 0; i < 240; i++) { watch(g, seen); yield; }
    for (const k of ['JUMP', 'FIRE1', 'FIRE2']) { g.down(k); for (let i = 0; i < 8; i++) { watch(g, seen); yield; } g.up(k); for (let i = 0; i < 80; i++) { watch(g, seen); yield; } }
    if (Object.keys(seen).length) g.fail('vibration without a cause: ' + JSON.stringify(seen));
    return seen;
  },
  hurt: function* (g) { // the original's own damage routine, as an enemy calls it
    yield* newGame(g, 'N'); yield* g.wait(300); g.host.rumble.take(); const was = g.u32(0x4daad0);
    g.m.call(0x463570, [5]); const w = g.host.rumble.take();
    if (!w || w.event !== 'hurt' || g.u32(0x4daad0) !== was - 5) g.fail('damage 5: ' + JSON.stringify(w) + ' health ' + was + '>' + g.u32(0x4daad0));
    yield* g.wait(200); g.m.call(0x463570, [0]); if (g.host.rumble.take()) g.fail('damage 0 vibrated');
    yield* g.wait(200); g.m.call(0x463570, [100]); const dead = g.host.rumble.take(); if (dead) g.fail('the last hit vibrated: ' + JSON.stringify(dead));
    return w;
  },
  // the snowboard's landing and riding, the stun: the routines as the game calls them are not reached by the short
  // plays below, so their state words are set and the original routine is called (forced)
  forced: function* (g) {
    yield* newGame(g, 'N'); yield* g.wait(300); g.host.rumble.take(); const u = g.m.u32, out = {};
    const keep = [0x566044, 0x5aaf88, 0x566040, 0x557d3c].map((a) => [a, u[a >> 2]]);
    u[0x566044 >> 2] = u[0x565934 >> 2]; u[0x5aaf88 >> 2] = 0; u[0x566040 >> 2] = 0;
    g.m.call(0x40256d, []); const w = g.host.rumble.take(); out.stunned = w;
    for (const [a, v] of keep) u[a >> 2] = v;
    if (!w || w.event !== 'stunned' || w.ms !== 250) g.fail('stun: ' + JSON.stringify(w));
    g.m.call(0x40256d, []); if (g.host.rumble.take()) g.fail('the particle scheduler vibrated without a stun');
    return out;
  },
};
// every level through the original's AllLevels cheat, half a minute of ordinary play each: which events come
const WANT = (process.env.KAO_LEVELS || '').split(',').filter(Boolean).map(Number);
const list = WANT.length ? WANT : PROG.map((_, i) => i).filter((i) => i > 0 && i < 30);   // 30, the extra level, opens only after the finale
for (const i of list) CASES['level' + i] = function* (g) {
  yield* newGame(g, 'E'); yield* backToMap(g); yield* cheat(g, 'AllLevels'); yield* mapGo(g, i); yield* g.press('Enter', 4, 60);
  yield* g.waitFor(() => g.play && !g.map && !g.menu, 60 * 60, 'level ' + i);
  const seen = {}, health = g.u32(0x4daad0); g.host.rumble.take();
  const pattern = [['FORW', 120], ['TRNL', 25], ['JUMP', 30], ['FIRE1', 8], ['FORW', 90], ['TRNR', 40], ['FIRE2', 8], ['FORW', 150]];
  for (let k = 0, t = 0; t < 1800 && g.play && !g.menu; k++) { const [key, n] = pattern[k % pattern.length]; g.down(key); g.down('FORW'); for (let j = 0; j < n; j++, t++) { watch(g, seen); yield; } g.up(key); g.up('FORW'); }
  return { scene: g.scene, health: health + '>' + g.u32(0x4daad0), seen };
};

if (!isMainThread) {
  const r = await runCase({ script: CASES[workerData], frameLimit: 60 * 60 * 6 });
  parentPort.postMessage({ name: workerData, status: r.status, error: r.error, result: r.result, frames: r.frames });
} else {
  const names = (process.env.KAO_CASES || '').split(',').filter(Boolean); if (!names.length) names.push(...Object.keys(CASES));
  const runs = []; let next = 0;
  const lane = async () => { while (next < names.length) { const name = names[next++]; runs.push(await new Promise((ok) => { const w = new Worker(fileURLToPath(import.meta.url), { workerData: name }); w.on('message', ok); w.on('error', (e) => ok({ name, status: 'fail', error: String(e) })); })); } };
  await Promise.all(Array.from({ length: Number(process.env.KAO_LANES || 14) }, lane));
  runs.sort((a, b) => names.indexOf(a.name) - names.indexOf(b.name));
  for (const r of runs) console.log(r.status.padEnd(5), r.name.padEnd(9), r.error || '', JSON.stringify(r.result));
  // against 60 fps: within 40 ms, or two frames where a frame takes longer
  const f = runs.filter((r) => /^flash/.test(r.name)).map((r) => ({ hz: Number(r.name.slice(5)), ms: r.result && r.result.options })), at60 = f.find((x) => x.hz === 60)?.ms;
  if (f.some((x) => !(Math.abs(x.ms - at60) <= Math.max(40, 2000 / x.hz)))) { console.log('fail  the menu flash depends on the rate:', f.map((x) => x.ms).join(' ')); process.exitCode = 1; }
  const out = process.argv.indexOf('--json'); if (out > 0) writeFileSync(process.argv[out + 1], JSON.stringify(runs, null, 1));
  if (runs.some((r) => r.status !== 'pass')) process.exitCode = 1;
}
