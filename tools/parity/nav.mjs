// Navigation grid for the route bot (tools/parity/bot.mjs): the level's walkable surfaces from its collision faces
// (the 1.x converter's scene JSON, public/assets/scenes/<scene>.json of the main checkout), as 2.5D cells of CELL units
// with one or more floor heights each, linked by walks and jumps, and a distance field to the level's end zone.
// Coordinates: the JSON keeps the converter's axes (z mirrored); the game's own are (x, y, -z) (0x56602c, measured).
import { readFileSync, existsSync } from 'node:fs';
import { join } from 'node:path';
import { ROOT } from './driver.mjs';

export const CELL = 32;
const STEP = 36, JUMP_UP = 120, DROP = 700, JUMP_GAP = 6;   // units: a walk's step, a jump's rise, a fall, gap in cells

export function sceneData(scene) {
  for (const dir of [process.env.KAO_ASSETS, join(ROOT, 'public', 'assets'), join(ROOT, '..', 'KAO the Kangaroo', 'public', 'assets')]) {
    if (dir && existsSync(join(dir, 'scenes', scene + '.json'))) return JSON.parse(readFileSync(join(dir, 'scenes', scene + '.json'), 'utf8'));
  }
  throw new Error('no scene data for ' + scene + ' (set KAO_ASSETS to a public/assets folder of the 1.x converter)');
}

export function buildNav(scene, { endZones = null } = {}) {
  const d = sceneData(scene);
  const cells = new Map();   // key "i,j" -> [{ y, bad }]
  const key = (i, j) => i + ',' + j;
  const add = (x, y, z, bad) => {
    const i = Math.floor(x / CELL), j = Math.floor(z / CELL), k = key(i, j);
    let l = cells.get(k); if (!l) cells.set(k, l = []);
    const e = l.find((v) => Math.abs(v.y - y) < 24);
    if (e) { if (y > e.y) e.y = y; e.bad = e.bad || bad; } else l.push({ y, bad });
  };
  for (const c of d.collisions) {
    if (c.kind !== 'static') continue;
    const P = c.positions, bad = c.damage > 0;
    for (let t = 0; t < c.indices.length / 3; t++) {
      const pl = c.planes[t]; if (!pl || pl[1] < 0.55) continue;
      const v = [0, 1, 2].map((k) => { const n = c.indices[t * 3 + k] * 3; return [P[n], P[n + 1], -P[n + 2]]; });
      const e1 = v[1].map((x, k) => x - v[0][k]), e2 = v[2].map((x, k) => x - v[0][k]);
      const len = Math.max(Math.hypot(e1[0], e1[2]), Math.hypot(e2[0], e2[2]));
      const n = Math.max(1, Math.ceil(len / (CELL / 2)));
      for (let a = 0; a <= n; a++) for (let b = 0; b <= n - a; b++) {
        const u = a / n, w = b / n;
        add(v[0][0] + e1[0] * u + e2[0] * w, v[0][1] + e1[1] * u + e2[1] * w, v[0][2] + e1[2] * u + e2[2] * w, bad);
      }
    }
  }
  // nodes
  const nodes = [];
  for (const [k, l] of cells) { const [i, j] = k.split(',').map(Number); for (const v of l) { v.id = nodes.length; nodes.push({ id: v.id, i, j, y: v.y, bad: v.bad, x: (i + 0.5) * CELL, z: (j + 0.5) * CELL }); } }
  const at = (i, j) => cells.get(key(i, j)) || [];
  // links: walks to the 8 neighbours within a step, falls, and straight jumps over gaps up to JUMP_GAP cells
  const links = nodes.map(() => []);
  const dirs = [[1, 0], [-1, 0], [0, 1], [0, -1], [1, 1], [1, -1], [-1, 1], [-1, -1]];
  for (const n of nodes) {
    if (n.bad) continue;
    for (const [di, dj] of dirs) {
      const step = Math.hypot(di, dj) * CELL;
      for (const m of at(n.i + di, n.j + dj)) {
        if (m.bad) continue;
        const dy = m.y - n.y;
        if (dy <= STEP && dy >= -STEP) links[n.id].push([m.id, step, 0]);
        else if (dy < -STEP && dy >= -DROP) links[n.id].push([m.id, step + 20, 0]);
        else if (dy > STEP && dy <= JUMP_UP) links[n.id].push([m.id, step + 80, 1]);
      }
      // a gap: the next cells in this direction hold no floor near this height
      for (let s = 2; s <= JUMP_GAP; s++) {
        const cand = at(n.i + di * s, n.j + dj * s).filter((m) => !nodes[m.id].bad && m.y - n.y <= JUMP_UP && m.y - n.y >= -DROP);
        if (!cand.length) continue;
        const between = [];
        for (let r = 1; r < s; r++) between.push(at(n.i + di * r, n.j + dj * r).some((m) => Math.abs(m.y - n.y) <= STEP * 2 && !nodes[m.id].bad));
        if (between.every(Boolean)) break;   // a floor all the way: the walk covers it
        for (const m of cand) links[n.id].push([m.id, Math.hypot(di, dj) * CELL * s * 1.5 + 120, 1]);
        break;
      }
    }
  }
  // the end: cells inside the end zones (game axes)
  const zones = (d.zones || []).filter((z) => endZones ? endZones.includes(z.name) : /^zone_(the_)?end/.test(z.name));
  const goal = nodes.filter((n) => zones.some((z) => n.x >= z.min[0] - CELL && n.x <= z.max[0] + CELL && -n.z >= z.min[2] - CELL && -n.z <= z.max[2] + CELL && n.y >= z.min[1] - 200 && n.y <= z.max[1] + 50));
  // distance field (Dijkstra backwards)
  const back = nodes.map(() => []);
  links.forEach((l, a) => { for (const [b, c, j] of l) back[b].push([a, c, j]); });
  const dist = new Float64Array(nodes.length).fill(Infinity);
  const heap = [];
  const push = (id, dd) => { heap.push([dd, id]); let i = heap.length - 1; while (i > 0) { const p = (i - 1) >> 1; if (heap[p][0] <= heap[i][0]) break; [heap[p], heap[i]] = [heap[i], heap[p]]; i = p; } };
  const pop = () => { const top = heap[0], last = heap.pop(); if (heap.length) { heap[0] = last; let i = 0; for (;;) { const l = 2 * i + 1, r = l + 1; let m = i; if (l < heap.length && heap[l][0] < heap[m][0]) m = l; if (r < heap.length && heap[r][0] < heap[m][0]) m = r; if (m === i) break; [heap[m], heap[i]] = [heap[i], heap[m]]; i = m; } } return top; };
  for (const n of goal) { dist[n.id] = 0; push(n.id, 0); }
  while (heap.length) { const [dd, id] = pop(); if (dd > dist[id]) continue; for (const [a, c] of back[id]) if (dd + c < dist[a]) { dist[a] = dd + c; push(a, dd + c); } }
  return { scene, d, nodes, links, dist, goal, cells, at, zones };
}

/** The node under a position (game axes): the highest floor at or below y + 40 in its cell, else the nearest. */
export function nodeAt(nav, x, y, z) {
  const i = Math.floor(x / CELL), j = Math.floor(z / CELL);
  let best = null;
  for (let r = 0; r <= 3 && !best; r++) for (let di = -r; di <= r; di++) for (let dj = -r; dj <= r; dj++) {
    for (const v of nav.at(i + di, j + dj)) {
      const n = nav.nodes[v.id]; if (n.y > y + 60) continue;
      const s = (y - n.y) + Math.hypot(di, dj) * CELL * 2;
      if (!best || s < best.s) best = { s, id: v.id };
    }
  }
  return best ? best.id : -1;
}

/** Follows the field downhill from a node; returns the path of node ids (at most n) and whether it holds a jump. */
export function pathFrom(nav, id, n = 12) {
  const out = [id], jumps = [];
  for (let k = 0; k < n; k++) {
    let best = null;
    for (const [b, c, j] of nav.links[id]) if (nav.dist[b] + c <= nav.dist[id] + 1e-6 && (!best || nav.dist[b] < nav.dist[best[0]])) best = [b, j];
    if (!best) break;
    id = best[0]; out.push(id); jumps.push(best[1]);
  }
  return { ids: out, jumps };
}
