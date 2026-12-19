// The path of a route as a guide: node tools/parity/route-guide.mjs <route.json>
// Plays the route (bot.mjs attempt, the driver's exact replay) and keeps the hero's position every 45 units, with the
// jump (1) and attack (2) flags of its keys, as tools/parity/guides/<scene>.route.json, which goexplore.mjs prefers to a
// classic trace: the next search of the level (another difficulty, or entered from an earned save) follows it.
import { readFileSync, writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { runCase } from './driver.mjs';
import { reach, unrle, savesOf, KEYS } from './bot.mjs';

const rt = JSON.parse(readFileSync(process.argv[2], 'utf8'));
const BIT = Object.fromEntries(KEYS.map((k, i) => [k, 1 << i]));
const r = await runCase({ saves: savesOf(rt.setup), script: function* (g) {
  yield* reach(g, rt.setup);
  const path = []; let prev = 0, last = null;
  for (const m of unrle(rt.masks)) {
    for (let i = 0; i < KEYS.length; i++) { const b = 1 << i; if ((m & b) && !(prev & b)) g.down(KEYS[i]); else if (!(m & b) && (prev & b)) g.up(KEYS[i]); }
    prev = m; yield;
    const p = [Math.round(g.x * 10) / 10, Math.round(g.y * 10) / 10, Math.round(g.z * 10) / 10, (m & BIT.JUMP ? 1 : 0) | (m & (BIT.FIRE1 | BIT.FIRE2) ? 2 : 0)];
    if (!last || Math.hypot(p[0] - last[0], p[2] - last[2]) >= 45 || Math.abs(p[1] - last[1]) >= 60) { path.push(p); last = p; } else last[3] |= p[3];
  }
  for (let k = 0; k < 900 && !(g.map && !g.menu); k++) yield;
  g.done({ path, done: g.map && !g.menu });
} });
if (!r.result || !r.result.done) { console.log('the route does not end the level', r.error || ''); process.exit(1); }
const out = join(dirname(fileURLToPath(import.meta.url)), 'guides', rt.scene + '.route.json');
writeFileSync(out, JSON.stringify({ scene: rt.scene, source: `${process.argv[2].split('/').pop()} (${rt.difficulty}, ${rt.frames} frames): the hero's path, game axes`, points: r.result.path }));
console.log(rt.scene, r.result.path.length, 'points ->', out);
