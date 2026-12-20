// Go-Explore route search (Ecoffet et al.; for 3D game testing: Lu, Georgescu, Verwey 2022) with the driver's save
// states: node tools/parity/goexplore.mjs <scene> <E|N|H> [--unlock entry | --saves file --entry n] [--out file]
//   [--seed n] [--minutes m]
// It needs no map of the level and no end zone. The archive holds one state per cell: the coins collected
// (0x566080), the hero's place in 200-unit squares and 150-unit layers (0x56602c). Each round picks a cell (mostly one
// with the most coins, the least tried first), restores it and plays a stretch: toward the nearest coins it has not
// taken (the coins mark the way through a level) or a random point, with jumps, punches and pauses at random.
// Every new cell it passes is kept with its state and the keys from the level's start. The level is done when the
// game shows the world map; the keys are the route (replayed from a cold start by routes.mjs).
import { writeFileSync, readFileSync, mkdirSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { runCase } from './driver.mjs';
import { reach, rle, unrle, savesOf, heading, KEYS } from './bot.mjs';
import { sceneData } from './nav.mjs';
import { existsSync } from 'node:fs';

const argv = process.argv.slice(2);
const opt = (k, d) => { const i = argv.indexOf('--' + k); return i >= 0 ? argv[i + 1] : d; };
const [scene, difficulty] = argv;
const setup = { scene, difficulty };
if (opt('saves')) { setup.saves = JSON.parse(readFileSync(opt('saves'), 'utf8')); setup.entry = Number(opt('entry')); }
if (opt('unlock')) { setup.unlock = true; setup.entry = Number(opt('unlock')); }
const out = opt('out', join(dirname(fileURLToPath(import.meta.url)), '..', '..', '.local', 'parity', 'bot', `${difficulty}-${scene}.json`));
const MINUTES = Number(opt('minutes', 40)), MAXCELLS = Number(opt('cells', 200));
let rng = Number(opt('seed', 11)) >>> 0 || 11; const rand = () => ((rng = (rng * 1664525 + 1013904223) >>> 0) / 4294967296);
const log = (...a) => console.log(new Date().toISOString().slice(11, 19), scene, difficulty, ...a);
const BIT = Object.fromEntries(KEYS.map((k, i) => [k, 1 << i]));
const TAU = Math.PI * 2, wrap = (a) => ((a % TAU) + TAU + Math.PI) % TAU - Math.PI;
const COIN = 0x566080;
// bosses: accepted hits (0x41e690 counts them at 0x523860 against the difficulty's 0x4cf1a0, set by 0x41d470) are the progress
const BOSS = /^boss/.test(scene), HITS = 0x523860;

// coins of this difficulty (bns! difficulty bits 1 Easy, 2 Normal, 4 Hard), in the game's axes
const dbit = { E: 1, N: 2, H: 4 }[difficulty];
const coins = sceneData(scene).bonuses.filter((b) => b.difficulty & dbit).map((b) => [b.position[0], b.position[1], -b.position[2]]);
// a guide (guide.mjs, from a classic trace), when there is one: progress is then the guide point reached, not coins
// guides/<scene>.route.json (the path of a route this search found, written below) before guides/<scene>.json (classic trace)
const guideDir = join(dirname(fileURLToPath(import.meta.url)), 'guides');
const guideFile = opt('guide') || [join(guideDir, scene + '.route.json'), join(guideDir, scene + '.json')].find((f) => existsSync(f));
const guide = guideFile && !opt('noguide') ? JSON.parse(readFileSync(guideFile, 'utf8')).points : [];
let path = null;
const t0 = Date.now();

const r = await runCase({ saves: savesOf(setup), frameLimit: 2e9, script: function* (g) {
  yield* reach(g, setup);
  const lives0 = g.lives, base = g.snap();
  let rounds = 0, done = null, bestCoins = g.u32(COIN), bestProg = 0;
  // cells: 200-unit squares and 150-unit layers; near the frontier (the best guide point less 6) 60 and 50, so the
  // stepping stones there (a platform at the right moment, a ledge) are kept apart (Go-Explore's finer cells)
  const cellOf = (gi) => {
    const near = guide.length && gi >= Math.floor(bestProg / 100) - 6, q = near ? 60 : guide.length ? 200 : 100, h = near ? 50 : guide.length ? 150 : 75;
    return `${guide.length && gi < guide.length ? Math.floor(gi / 2) : BOSS ? 'h' + g.u32(HITS) : 'c' + g.u32(COIN)}:${q}:${Math.floor(g.x / q)}:${Math.floor(g.z / q)}:${Math.floor(g.y / h)}`;
  };
  const archive = new Map();
  const advance = (gi) => { for (let k = gi; k < Math.min(guide.length, gi + 12); k++) { const w = guide[k]; if (Math.hypot(w[0] - g.x, w[2] - g.z) < 80 && Math.abs(w[1] - g.y) < 120) gi = k + 1; } return gi; };
  const gi0 = advance(0);
  archive.set(cellOf(gi0), { st: base, masks: [], taken: [], coins: g.u32(COIN), gi: gi0, prog: guide.length ? gi0 * 100 + g.u32(COIN) : BOSS ? g.u32(HITS) * 1000 + g.u32(COIN) : g.u32(COIN), tries: 0, lastMask: 0 });
  const ends = { 'at once': 0, death: 0, menu: 0 }, deaths = [];
  const setKeys = (mask, prev) => { for (let i = 0; i < KEYS.length; i++) { const b = 1 << i; if ((mask & b) && !(prev & b)) g.down(KEYS[i]); else if (!(mask & b) && (prev & b)) g.up(KEYS[i]); } };
  const commit = (q) => {
    archive.set(q.k, q.c);
    if (q.c.coins > bestCoins) bestCoins = q.c.coins;
    if (q.c.prog > bestProg) bestProg = q.c.prog;
    // too many states: the ones furthest behind give up theirs
    const withSt = [...archive.values()].filter((c) => c.st);
    if (withSt.length > MAXCELLS) { withSt.sort((a, b) => a.prog - b.prog || b.tries - a.tries); for (const c of withSt.slice(0, withSt.length - MAXCELLS)) c.st = null; }
  };
  const choose = () => {
    const cells = [...archive.values()].filter((c) => c.st);
    const top = Math.max(...cells.map((c) => c.prog));
    const pool = rand() < 0.65 ? cells.filter((c) => c.prog >= top - (guide.length ? 400 : BOSS ? 999 : 1)) : cells;
    let best = null, bw = -1;
    for (const c of pool) { const w = rand() / Math.sqrt(1 + c.tries); if (w > bw) { bw = w; best = c; } }
    return best;
  };
  // --from route.json: that route's keys first (the same level at another difficulty, or entered from an earned save).
  // Its cells go into the archive as far as it stays alive; where it fails the search goes on from them. A route
  // that still ends the level is the result as it is.
  if (opt('from')) {
    const seed = JSON.parse(readFileSync(opt('from'), 'utf8')), seedMasks = unrle(seed.masks);
    // a finished route of another setting is cut where it stops following the guide; a best cell of this setting
    // (a .top.json, outcome partial) is replayed whole: it is the frontier the search had reached
    const cut = seed.outcome !== 'partial';
    let prev = 0, gi = gi0, pending = [], f = 0, moved = 0;
    const taken = new Set();
    for (; f < seedMasks.length; f++) {
      if (g.map && !g.menu) break;
      if (g.lives < lives0 || (g.menu && !g.play)) break;
      setKeys(seedMasks[f], prev); prev = seedMasks[f]; yield;
      if (guide.length) { const was = gi; gi = advance(gi); if (gi !== was) moved = f; }
      if (cut && f - moved > 300) break;   // off the path it was made on: the search starts from the cells before this
      if (f % 10 === 9 && g.play && !g.menu && g.lives >= lives0) {
        pending = pending.filter((q) => { if (f - q.f < 90) return true; commit(q); return false; });
        const k = cellOf(gi);
        if (!archive.has(k) && !pending.some((q) => q.k === k))
          pending.push({ k, f, c: { st: g.snap(base), masks: seedMasks.slice(0, f + 1), taken: [...taken], coins: g.u32(COIN), gi, pos: [g.x | 0, g.y | 0, g.z | 0], prog: guide.length ? gi * 100 + g.u32(COIN) : BOSS ? g.u32(HITS) * 1000 + g.u32(COIN) : g.u32(COIN), tries: 0, lastMask: prev } });
      }
    }
    setKeys(0, prev);
    if (g.map && !g.menu) done = { masks: seedMasks.slice(0, f) };
    log(`--from: ${done ? 'ends the level as it is' : 'off at frame ' + f + ' of ' + seedMasks.length + ', guide ' + gi}`);
  }
  while (!done && Date.now() - t0 < MINUTES * 60000) {
    rounds++;
    const cell = choose(); cell.tries++;
    g.restore(cell.st);
    let prev = cell.lastMask, taken = new Set(cell.taken), count = g.u32(COIN), gi = cell.gi;
    const follow = guide.length && rand() < 0.8, guideJumps = rand() < 0.7, ahead = 1 + Math.floor(rand() * (rand() < 0.5 ? 4 : 10));
    const ms = [];
    let pending = []; const trail = [];
    const L = 60 + Math.floor(rand() * 150), mode = rand();
    const brake = rand() < 0.2 ? 12 + Math.floor(rand() * 40) : 0, strafe = rand() < 0.15;
    // a leap when the guide jumps within the next points to a point 120+ units away (pillars, floes)
    let leap = null;
    if (follow && rand() < 0.3) {
      const j = guide.slice(gi, gi + 4).findIndex((w) => w[3] & 1);
      if (j >= 0) { const to = guide.slice(gi + j + 1, gi + j + 10).find((w) => Math.hypot(w[0] - g.x, w[2] - g.z) > 120); if (to) leap = { to, phase: 0, t: 0, run: Math.floor(rand() * 14), hold: 8 + Math.floor(rand() * 22) }; }
    }
    let target = null, jumpLeft = 0, punchLeft = 0, kick = rand() < 0.3 ? 1 : 0, pause = rand() < 0.3 ? Math.floor(rand() * (rand() < 0.5 ? 40 : 150)) : 0, lastPos = [g.x, g.z], bias = (rand() - 0.5) * (rand() < 0.3 ? 2 : 0.4);
    const pickTarget = () => {
      if (follow && gi < guide.length) return guide[Math.min(guide.length - 1, gi + ahead)];
      if (mode < 0.7) {
        let bt = null, bd = Infinity;
        coins.forEach((c, i) => { if (taken.has(i)) return; const d = Math.hypot(c[0] - g.x, c[2] - g.z) + Math.abs(c[1] - g.y) * 1.5; if (d < bd) { bd = d; bt = c; } });
        if (bt) return bt;
      }
      const a = rand() * TAU, d = 200 + rand() * 600; return [g.x + Math.sin(a) * d, g.y, g.z + Math.cos(a) * d];
    };
    target = pickTarget();
    for (let f = 0; f < L; f++) {
      if (g.map && !g.menu) { done = { masks: cell.masks.concat(ms) }; break; }
      if (g.lives < lives0 || (g.menu && !g.play)) {
        ends[f === 0 ? 'at once' : g.lives < lives0 ? 'death' : 'menu']++;
        // where deaths happen (the place 60 frames before the life was gone): deathprobe.mjs steers there after a DROP
        if (g.lives < lives0 && deaths.length < 64 && trail.length) deaths.push(trail[Math.max(0, trail.length - 6)]);
        break;
      }
      if (f % 10 === 0) { trail.push([g.x | 0, g.y | 0, g.z | 0]); if (trail.length > 12) trail.shift(); }
      let mask = 0;
      if (g.play && !g.menu) {
        if (pause > 0) pause--;
        else if (leap && leap.phase < 3) {
          // a leap (a gap to the next platform): face the point on the spot, a short run-up, then a long jump
          const err = wrap(Math.atan2(leap.to[0] - g.x, leap.to[2] - g.z) - heading(g));
          if (leap.phase === 0) { if (Math.abs(err) > 0.03 && leap.t++ < 90) mask |= err < 0 ? BIT.TRNL : BIT.TRNR; else { leap.phase = 1; leap.t = 0; } }
          if (leap.phase === 1) { mask |= BIT.FORW; if (leap.t++ >= leap.run) { leap.phase = 2; leap.t = 0; } }
          if (leap.phase === 2) { mask |= BIT.FORW | BIT.JUMP; if (Math.abs(err) > 0.05) mask |= err < 0 ? BIT.TRNL : BIT.TRNR; if (leap.t++ >= leap.hold) leap.phase = 3; }
        }
        else {
          const err = wrap(Math.atan2(target[0] - g.x, target[2] - g.z) + bias - heading(g));
          if (Math.abs(err) > 0.12) mask |= err < 0 ? BIT.TRNL : BIT.TRNR;
          if (Math.abs(err) < 0.9 && !(brake && f % brake < 8)) mask |= BIT.FORW;
          if (brake && f % brake < 8) mask |= BIT.BACK;            // brake (vehicles, slides)
          if (strafe && Math.abs(err) > 0.05) mask |= err < 0 ? BIT.STRL : BIT.STRR;
          if (f % 30 === 29) { if (Math.hypot(g.x - lastPos[0], g.z - lastPos[1]) < 20 && (mask & BIT.FORW)) jumpLeft = 6 + Math.floor(rand() * 20); lastPos = [g.x, g.z]; }
          if (jumpLeft === 0 && rand() < 1 / 45) jumpLeft = 4 + Math.floor(rand() * 22);
          if (target[1] - g.y > 60 && jumpLeft === 0 && rand() < 0.1 && Math.hypot(target[0] - g.x, target[2] - g.z) < 250) jumpLeft = 20;
          if (follow && guideJumps && jumpLeft === 0 && guide.slice(gi, gi + 2).some((w) => w[3] & 1)) jumpLeft = 8 + Math.floor(rand() * 18);
          if (jumpLeft > 0) { mask |= BIT.JUMP; jumpLeft--; }
          if (rand() < (BOSS ? 1 / 15 : 1 / 60)) punchLeft = 1 + Math.floor(rand() * 6);
          if (follow && punchLeft === 0 && guide.slice(Math.max(0, gi - 1), gi + 3).some((w) => w[3] & 2) && rand() < 0.08) punchLeft = 4 + Math.floor(rand() * 12);
          if (punchLeft > 0) { mask |= rand() < kick ? BIT.FIRE2 : BIT.FIRE1; punchLeft--; }
          if (Math.hypot(target[0] - g.x, target[2] - g.z) < 40) target = pickTarget();
        }
      }
      setKeys(mask, prev); prev = mask; ms.push(mask);
      yield;
      if (guide.length) { const was = gi; gi = advance(gi); if (follow && gi !== was) target = pickTarget(); }
      const now = g.u32(COIN);
      if (now > count) {   // a coin: the nearest one is taken
        let bi = -1, bd = Infinity; coins.forEach((c, i) => { if (taken.has(i)) return; const d = Math.hypot(c[0] - g.x, c[1] - g.y, c[2] - g.z); if (d < bd) { bd = d; bi = i; } });
        if (bi >= 0 && bd < 200) taken.add(bi);
        count = now; if (target && !coins.includes(target)) {} target = pickTarget();
      }
      if (f % 10 === 9 && g.play && !g.menu && g.lives >= lives0) {
        // a cell is kept only when the run is still alive 90 frames later: a state taken in a fall is lost anyway
        pending = pending.filter((q) => { if (f - q.f < 90) return true; commit(q); return false; });
        const k = cellOf(gi), have = archive.get(k), len = cell.masks.length + ms.length;
        if ((!have || (have.st && len < have.masks.length * 0.8)) && !pending.some((q) => q.k === k))
          pending.push({ k, f, c: { st: g.snap(base), masks: cell.masks.concat(ms), taken: [...taken], coins: now, gi, pos: [g.x | 0, g.y | 0, g.z | 0], prog: guide.length ? gi * 100 + now : BOSS ? g.u32(HITS) * 1000 + now : now, tries: have ? have.tries : 0, lastMask: prev } });
      }
    }
    setKeys(0, prev);
    if (rounds % 200 === 0) { const top = [...archive.values()].reduce((a, c) => (c.prog > a.prog ? c : a));
      writeFileSync(out.replace(/\.json$/, '.top.json'), JSON.stringify({ format: 'kao-bot-route-1', scene, difficulty, setup, outcome: 'partial', gi: top.gi, pos: top.pos, frames: top.masks.length, masks: rle(top.masks) }));
      log(`best cell at guide ${top.gi} [${top.pos}] (next ${JSON.stringify(guide[top.gi] || null)}), tried ${top.tries}`); }
    if (rounds % 200 === 0) log(`round ${rounds}: ${archive.size} cells, most coins ${bestCoins}/${coins.length}, guide ${Math.floor(bestProg / 100)}/${guide.length}, ends ${JSON.stringify(ends)}, lives ${g.lives}/${lives0}, ${Math.round((Date.now() - t0) / 1000)} s`);
  }
  if (done) {
    // the route again from the level's first frame, its path kept as a guide (a point every 45 units, jumps flagged)
    g.restore(base);
    path = []; let prev = 0, last = null;
    for (const m of done.masks) {
      setKeys(m, prev); prev = m; yield;
      const p = [Math.round(g.x * 10) / 10, Math.round(g.y * 10) / 10, Math.round(g.z * 10) / 10, m & BIT.JUMP ? 1 : 0];
      if (!last || Math.hypot(p[0] - last[0], p[2] - last[2]) >= 45 || Math.abs(p[1] - last[1]) >= 60) { path.push(p); last = p; } else if (p[3]) last[3] = 1;
    }
    setKeys(0, prev);
    for (let k = 0; k < 900 && !(g.map && !g.menu); k++) yield;
    if (!(g.map && !g.menu)) { path = null; done = null; log('the route does not end the level when played again from its start'); }
    else yield* g.wait(120);
  }
  const cur = g.vfs.stat('current.sav');
  g.done({ deaths, outcome: done ? 'done' : 'unfinished', masks: rle(done ? done.masks : []), frames: done ? done.masks.length : 0, rounds, cells: archive.size, bestCoins, coins: coins.length,
    endSave: done && cur && cur.data ? Buffer.from(cur.data).toString('base64') : null });
} });
const res = r.result || { outcome: 'error', error: r.error };
mkdirSync(dirname(out), { recursive: true });
writeFileSync(out, JSON.stringify({ format: 'kao-bot-route-1', method: 'goexplore', scene, difficulty, setup, built: new Date().toISOString(), seconds: Math.round((Date.now() - t0) / 1000), ...res }));
if (path && res.outcome === 'done') writeFileSync(join(guideDir, scene + '.route.json'), JSON.stringify({ scene, source: `goexplore.mjs route ${difficulty} ${setup.unlock ? 'entered with AllLevels' : setup.saves ? 'from a save' : 'new game'}, ${res.frames} frames: the hero's path, game axes`, points: path }));
log(`${(res.outcome || 'error').toUpperCase()}: ${res.frames} frames, ${res.rounds} rounds, ${res.cells} cells, coins ${res.bestCoins}/${res.coins}, ${Math.round((Date.now() - t0) / 1000)} s${r.error ? ' (' + r.error + ')' : ''}`);
