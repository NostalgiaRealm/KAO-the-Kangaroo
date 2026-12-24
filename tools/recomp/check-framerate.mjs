#!/usr/bin/env node
// PD205: the same timed inputs in level.01 at different frame rates, on the headless driver's clock. Each run starts a
// new game the same way at 60 frames a second, waits for the hero, then plays the route at its own rate. The hero's
// position, health and lives and the game's tick count are compared at equal play time.
//   node tools/recomp/check-framerate.mjs [--json out.json]
import { writeFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { Worker, isMainThread, parentPort, workerData } from 'node:worker_threads';
import { runCase } from '../parity/driver.mjs';
import { newGame } from '../parity/cases.mjs';

const T = 0.008;
let seed = 7;
const rnd = () => (seed = (seed * 1103515245 + 12345) & 0x7fffffff) / 0x7fffffff;
// seconds per drawn frame; 'tick' runs draw whole ticks, so that inputs arrive at the same tick in each
const RATES = {
  '31.25 (4 ticks)': () => 4 * T, '62.5 (2 ticks)': () => 2 * T, '125 (1 tick)': () => T,
  30: () => 1 / 30, 60: () => 1 / 60, 90: () => 1 / 90, 120: () => 1 / 120, 144: () => 1 / 144, 240: () => 1 / 240,
  'uneven 5-40 ms, one 250 ms': (n) => (n === 200 ? 0.25 : 0.005 + 0.035 * rnd()),
};
// [from, to] in ms of play, key: run, turn, jump, punch, tail, step sideways
const ROUTE = [[320, 2880, 'FORW'], [1280, 1600, 'JUMP'], [2880, 3520, 'TRNL'], [3520, 5120, 'FORW'], [4160, 4480, 'JUMP'], [5440, 5568, 'FIRE1'],
  [6400, 6528, 'FIRE2'], [7040, 7680, 'TRNR'], [7680, 9600, 'FORW'], [8320, 8640, 'JUMP'], [10240, 10880, 'STRL'], [11200, 12160, 'BACK']];
const MARKS = [1600, 3200, 4800, 6400, 8000, 9600, 11200, 12800];

if (!isMainThread) {
  const name = workerData, step = RATES[name];
  const r = await runCase({ script: function* (g) {
    yield* newGame(g, 'N');
    // on a whole number of ticks and of key reads (every 4 ticks), after the arrival
    const clock = () => g.host.clock.us / 1000;
    g.step = 1 / 60; yield* g.wait(240);
    g.step = () => { const t = clock(), next = (Math.floor(t / 32) + 1) * 32; return (next - t) / 1000; };
    yield; yield;
    const t0 = clock(), tick0 = g.u32(0x557d3c), flash = [];
    let n = 0, moved = 0, last = '', gaps = 0;
    g.step = () => step(++n);
    const held = new Set(), marks = [], left = [...MARKS];
    while (left.length) {
      const t = clock() - t0;
      if (t >= left[0] - 0.01) { left.shift(); marks.push({ t: Math.round(t), ticks: g.u32(0x557d3c) - tick0, x: +g.x.toFixed(2), y: +g.y.toFixed(2), z: +g.z.toFixed(2), health: g.u32(0x4daad0), lives: g.lives }); }
      for (const [k, [a, b, key]] of ROUTE.entries()) {
        const on = t >= a - 0.01 && t < b - 0.01;
        if (on && !held.has(k)) { held.add(k); g.down(key); } else if (!on && held.has(k)) { held.delete(k); g.up(key); }
      }
      const at = [g.x, g.y, g.z].join();   // different pictures while running: the hero's place changes between frames
      if (t > 640 && t < 1200) { gaps++; if (at !== last) moved++; }
      last = at;
      yield;
    }
    const played = clock() - t0, frames = n;
    // the menu row's flash: frames and time from Enter to the row's action
    g.step = () => step(++n);
    yield* g.press('Escape', 6, 60);
    const m0 = clock(); g.down('Enter'); let guard = 0;
    while (g.menu && guard++ < 3000) yield;
    g.up('Enter');
    return { fps: +(frames / (played / 1000)).toFixed(1), marks, distinct: moved / gaps, menuMs: Math.round(clock() - m0) };
  } });
  parentPort.postMessage({ name, ...r, vfs: undefined, log: undefined });
} else {
  const names = Object.keys(RATES);
  const runs = await Promise.all(names.map((name) => new Promise((ok, no) => { const w = new Worker(fileURLToPath(import.meta.url), { workerData: name }); w.on('message', ok); w.on('error', no); })));
  const by = Object.fromEntries(runs.map((r) => [r.name, r]));
  const ref = by['62.5 (2 ticks)'];
  let bad = 0;
  const dist = (a, b) => Math.hypot(a.x - b.x, a.y - b.y, a.z - b.z);
  for (const name of names) {
    const r = by[name];
    if (r.status !== 'pass') { console.log(name.padEnd(28), r.status, r.error); bad++; continue; }
    const d = r.result.marks.map((k, i) => +dist(k, ref.result.marks[i]).toFixed(1)), dt = r.result.marks.map((k, i) => k.ticks - ref.result.marks[i].ticks);
    const same = r.result.marks.every((k, i) => k.health === ref.result.marks[i].health && k.lives === ref.result.marks[i].lives);
    r.off = d; r.ticksOff = dt;
    console.log(name.padEnd(28), String(r.result.fps).padStart(6), 'fps  moved', (r.result.distinct * 100).toFixed(0) + ' %', ' off', d.join(' '), ' ticks', dt.join(' '), ' menu', r.result.menuMs, 'ms', same ? '' : 'HEALTH/LIVES DIFFER');
  }
  const out = process.argv.indexOf('--json');
  if (out > 0) writeFileSync(process.argv[out + 1], JSON.stringify({ route: ROUTE, reference: ref.name, runs }, null, 1));
  process.exit(bad ? 1 : 0);
}
