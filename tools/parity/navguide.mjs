// A guide for a level without a classic trace: node tools/parity/navguide.mjs <scene> [--out file]
// The level's walkable floors (nav.mjs: collision faces as 2.5D cells, walks, drops, jumps up to 200, gaps up to 7
// cells, moving platforms at their keys) plus long links between floors up to 600 units apart and 250 up, which stand
// for what the floors cannot show (a platform's whole path, a vehicle, a swing, a ledge grab) and cost four times their
// length and 1500 more, so the plan uses them only where the floors leave no way. Dijkstra from the spawn to the end
// zone (zone_the_end, zone_finish, ...); the path every 45 units is the guide, jump flags on jumps and long links.
// goexplore.mjs follows it like a classic trace: where it is wrong the search still has the coins and its own cells.
import { writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { buildNav, nodeAt, sceneData } from './nav.mjs';

const scene = process.argv[2];
const opt = (k, d) => { const i = process.argv.indexOf('--' + k); return i >= 0 ? process.argv[i + 1] : d; };
const d = sceneData(scene);
const endZones = d.zones.filter((z) => /^zone_(the_end|finish|fnish|end)$/.test(z.name)).map((z) => z.name);
const nav = buildNav(scene, { endZones });
const { nodes, links } = nav;
const goal = new Set(nav.goal.map((n) => n.id));
if (!goal.size) { console.log(scene, 'no floor in the end zone', endZones); process.exit(1); }
const [sx, sy, sz] = d.spawn.position;
let start = nodeAt(nav, sx, sy, -sz);
if (start < 0) { let bd = Infinity; for (const n of nodes) { const dd = Math.hypot(n.x - sx, n.y - sy, n.z + sz); if (dd < bd) { bd = dd; start = n.id; } } }

// one representative node per 64-unit square and 48-unit layer, for the long links
const B = 64, reps = new Map();
for (const n of nodes) {
  const k = Math.floor(n.x / B) + ',' + Math.floor(n.z / B);
  let l = reps.get(k); if (!l) reps.set(k, l = []);
  if (!l.some((m) => Math.abs(nodes[m].y - n.y) < 48)) l.push(n.id);
}
const isRep = new Uint8Array(nodes.length); for (const l of reps.values()) for (const id of l) isRep[id] = 1;
const R = Number(opt('reach', 600)), UP = Number(opt('up', 250)), RB = Math.ceil(R / B);   // wider (--reach, --up) where the floors leave bigger holes
function* longLinks(n) {
  const bi = Math.floor(n.x / B), bj = Math.floor(n.z / B);
  for (let i = bi - RB; i <= bi + RB; i++) for (let j = bj - RB; j <= bj + RB; j++) {
    const l = reps.get(i + ',' + j); if (!l) continue;
    for (const id of l) {
      const m = nodes[id], hd = Math.hypot(m.x - n.x, m.z - n.z);
      if (id === n.id || hd > R || hd < B || m.y - n.y > UP || n.y - m.y > 900) continue;
      yield [id, 4 * Math.hypot(hd, m.y - n.y) + 1500];
    }
  }
}

// Dijkstra from the spawn; the walk graph's own links plus, from representatives, the long ones
const dist = new Float64Array(nodes.length).fill(Infinity), from = new Int32Array(nodes.length).fill(-1), how = new Uint8Array(nodes.length);
const heap = [];
const push = (id, dd) => { heap.push([dd, id]); let i = heap.length - 1; while (i > 0) { const p = (i - 1) >> 1; if (heap[p][0] <= heap[i][0]) break; [heap[p], heap[i]] = [heap[i], heap[p]]; i = p; } };
const pop = () => { const top = heap[0], last = heap.pop(); if (heap.length) { heap[0] = last; let i = 0; for (;;) { const l = 2 * i + 1, r = l + 1; let m = i; if (l < heap.length && heap[l][0] < heap[m][0]) m = l; if (r < heap.length && heap[r][0] < heap[m][0]) m = r; if (m === i) break; [heap[m], heap[i]] = [heap[i], heap[m]]; i = m; } } return top; };
dist[start] = 0; push(start, 0);
let end = -1;
while (heap.length) {
  const [dd, id] = pop(); if (dd > dist[id]) continue;
  if (goal.has(id)) { end = id; break; }
  for (const [b, c, j] of links[id]) if (dd + c < dist[b]) { dist[b] = dd + c; from[b] = id; how[b] = j ? 1 : 0; push(b, dd + c); }
  if (isRep[id]) for (const [b, c] of longLinks(nodes[id])) if (dd + c < dist[b]) { dist[b] = dd + c; from[b] = id; how[b] = 2; push(b, dd + c); }
}
if (end < 0) { console.log(scene, 'no way to the end zone even with long links'); process.exit(1); }
const ids = []; for (let id = end; id >= 0; id = from[id]) ids.push(id); ids.reverse();
const pts = []; let last = null, longs = 0;
for (const id of ids) {
  const n = nodes[id], p = [Math.round(n.x), Math.round(n.y), Math.round(n.z), how[id] ? 1 : 0];
  if (how[id] === 2) longs++;
  if (!last || Math.hypot(p[0] - last[0], p[2] - last[2]) >= 45 || Math.abs(p[1] - last[1]) >= 60 || p[3]) { pts.push(p); last = p; }
}
const out = opt('out', join(dirname(fileURLToPath(import.meta.url)), 'guides', scene + '.json'));
writeFileSync(out, JSON.stringify({ scene, source: `navguide.mjs: planned on the level's collision floors from the spawn to ${endZones.join('/')} (no classic trace), ${longs} long links standing for what the floors do not show`, points: pts }));
console.log(scene, pts.length, 'points,', longs, 'long links, cost', Math.round(dist[end]), '->', out);
