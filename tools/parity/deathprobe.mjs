// Checkpoint, death and retry for an earned route: node tools/parity/deathprobe.mjs <route.json> [--rounds n]
// Replays the route to a point in the level (a quarter, then half, then three quarters of its frames), drops a
// checkpoint with the original DROP key (the hero's checkpoint items, 0x566b74, one fewer) and from there tries random
// input (restored save states, driver.mjs) until a life is lost (0x56600c). It keeps the first death: where the route
// stopped (frame), the keys after the drop, where the checkpoint was dropped, where the hero is back in play and that
// it moves again with FORW. Written into the route file as `death`; the M-EARN case (cases.mjs) replays it.
import { readFileSync, writeFileSync } from 'node:fs';
import { runCase } from './driver.mjs';
import { reach, unrle, rle, savesOf, KEYS, heading } from './bot.mjs';

const file = process.argv[2];
const opt = (k, d) => { const i = process.argv.indexOf('--' + k); return i >= 0 ? process.argv[i + 1] : d; };
const ROUNDS = Number(opt('rounds', 400));
const rt = JSON.parse(readFileSync(file, 'utf8'));
// where heroes died while goexplore.mjs searched this level (any difficulty): the probe steers there after the DROP
import { readdirSync } from 'node:fs';
import { join, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';
const botDir = join(dirname(fileURLToPath(import.meta.url)), '..', '..', '.local', 'parity', 'bot');
const spots = [];
for (const n of readdirSync(botDir)) if (n.endsWith(`-${rt.scene}.json`)) { try { spots.push(...(JSON.parse(readFileSync(join(botDir, n), 'utf8')).deaths || [])); } catch {} }
spots.push(...(rt.deaths || []));
// --spot x,y,z (game axes): a place known from elsewhere (a classic trace's lost life)
if (opt('spot')) spots.unshift(opt('spot').split(',').map(Number));
const masks = unrle(rt.masks);
const BIT = Object.fromEntries(KEYS.map((k, i) => [k, 1 << i]));
const CHK = 0x566b74;
let rng = 99; const rand = () => ((rng = (rng * 1664525 + 1013904223) >>> 0) / 4294967296);
const TAU = Math.PI * 2, wrap = (a) => ((a % TAU) + TAU + Math.PI) % TAU - Math.PI;

const r = await runCase({ saves: savesOf(rt.setup), frameLimit: 2e9, script: function* (g) {
  yield* reach(g, rt.setup);
  const setKeys = (m, p) => { for (let i = 0; i < KEYS.length; i++) { const b = 1 << i; if ((m & b) && !(p & b)) g.down(KEYS[i]); else if (!(m & b) && (p & b)) g.up(KEYS[i]); } };
  const lives0 = g.lives, start = g.snap();
  // the route's path, to find the frame nearest each known death spot
  const path = []; { let prev = 0; for (let f = 0; f < masks.length; f++) { setKeys(masks[f], prev); prev = masks[f]; yield; if (f % 10 === 0) path.push([f, g.x, g.y, g.z]); } setKeys(0, prev); }
  const tries = spots.map((d) => { let best = null, bd = Infinity; for (const p of path) { const dd = Math.hypot(p[1] - d[0], p[3] - d[2]); if (dd < bd && p[0] > 60) { bd = dd; best = p[0]; } } return { at: best, spot: d, dist: bd }; })
    .filter((t) => t.at !== null && t.dist < 1500).sort((a, b) => a.dist - b.dist).slice(0, 4);
  const plan = tries.length ? tries : [0.25, 0.5, 0.75].map((part) => ({ at: Math.floor(masks.length * part), spot: null }));
  for (const { at, spot } of plan) {
    // each try from the level's first frame: the case replays exactly route[0..at], 20 frames, DROP, the death keys
    g.restore(start);
    let prev = 0;
    for (let f = 0; f < at; f++) { setKeys(masks[f], prev); prev = masks[f]; yield; }
    setKeys(0, prev); prev = 0;
    yield* g.wait(20);
    if (!g.play || g.menu || g.map || g.lives !== lives0) continue;
    const items = g.u32(CHK);
    yield* g.press('DROP', 4, 60);
    const dropped = g.u32(CHK) === items - 1, dropPos = [g.x, g.y, g.z];
    const st = g.snap();
    for (let k = 0; k < ROUNDS; k++) {
      g.restore(st);
      const ms = []; let p = 0, target = null, jumpLeft = 0;
      for (let t = 0; t < 600; t++) {
        if (g.lives < lives0) break;
        if (!target || t % 90 === 0) {
          if (spot && rand() < 0.8) target = [spot[0] + (rand() - 0.5) * 150, spot[2] + (rand() - 0.5) * 150];
          else { const a = rand() * TAU, d = 200 + rand() * 1200; target = [g.x + Math.sin(a) * d, g.z + Math.cos(a) * d]; }
        }
        let m = 0;
        if (g.play && !g.menu) {
          const err = wrap(Math.atan2(target[0] - g.x, target[1] - g.z) - heading(g));
          if (Math.abs(err) > 0.15) m |= err < 0 ? BIT.TRNL : BIT.TRNR;
          if (Math.abs(err) < 1) m |= BIT.FORW;
          if (jumpLeft === 0 && rand() < 1 / 30) jumpLeft = 5 + Math.floor(rand() * 20);
          if (jumpLeft > 0) { m |= BIT.JUMP; jumpLeft--; }
        }
        setKeys(m, p); p = m; ms.push(m); yield;
      }
      setKeys(0, p);
      if (g.lives < lives0 && dropped) {   // a death without a placed checkpoint proves nothing about the checkpoint
        // back in play after the death, then a second of FORW: where it is and that it moves
        let back = 0; for (; back < 60 * 20 && !(g.play && !g.menu && g.health > 0 && g.lives === lives0 - 1 && Math.hypot(g.x - dropPos[0], g.z - dropPos[2]) < 4000); back++) yield;
        yield* g.wait(90);
        const respawn = [g.x, g.y, g.z];
        g.down('FORW'); yield* g.wait(60); g.up('FORW');
        const moved = Math.hypot(g.x - respawn[0], g.z - respawn[2]);
        g.done({ at, spot, dropped, items, dropPos: dropPos.map(Math.round), masks: rle(ms), deathFrames: ms.length, livesAfter: g.lives, respawn: respawn.map(Math.round), respawnFromDrop: Math.round(Math.hypot(respawn[0] - dropPos[0], respawn[2] - dropPos[2])), moved: Math.round(moved), rounds: k + 1 });
        return;
      }
    }
  }
  g.done(null);
} });
if (!r.result || typeof r.result !== 'object' || !Array.isArray(r.result.masks)) { console.log('no death found', r.error || ''); process.exit(1); }
rt.death = r.result;
writeFileSync(file, JSON.stringify(rt));
console.log(rt.scene, rt.difficulty, JSON.stringify({ ...r.result, masks: undefined }));
