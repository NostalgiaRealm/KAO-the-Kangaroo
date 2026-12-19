// Shared pieces of the route tools of the functional parity job (docs/functional-parity.md "Routes"): goexplore.mjs,
// chain.mjs, deathprobe.mjs, route-guide.mjs and the M-EARN cases. A route is how its level is reached (setup) plus one
// key mask per frame from the level's first frame (KEYS, run-length coded), which the driver replays exactly. The hero
// is read at 0x56602c (x, y, z in the game's axes) and 0x56603a (its yaw); the keys are the original ones (kao.ini,
// tank controls).
import { choose, newGame, mapGo, toMenu, backToMap, cheat } from './cases.mjs';

export const KEYS = ['FORW', 'BACK', 'TRNL', 'TRNR', 'JUMP', 'FIRE1', 'FIRE2', 'STRL', 'STRR'];
const BIT = Object.fromEntries(KEYS.map((k, i) => [k, 1 << i]));
const TAU = Math.PI * 2;
const wrap = (a) => ((a % TAU) + TAU + Math.PI) % TAU - Math.PI;
// the hero's own yaw: the upper half of the word after its position (0x566038). 0x52485c, used before, follows it in
// level.01 but stays 0 in level.04. Calibrated by moving after turns in both levels: heading = yaw + pi.
export const heading = (g) => wrap((g.u32(0x566038) >>> 16) * TAU / 65536 + Math.PI);

/** Run-length masks: [[frames, mask], ...] <-> one mask per frame. */
export const rle = (masks) => { const out = []; for (const m of masks) { const l = out.at(-1); if (l && l[1] === m) l[0]++; else out.push([1, m]); } return out; };
export const unrle = (r) => { const out = []; for (const [n, m] of r) for (let k = 0; k < n; k++) out.push(m); return out; };

export function setKeys(g, mask, prev) {
  for (let i = 0; i < KEYS.length; i++) { const b = 1 << i; if ((mask & b) && !(prev & b)) g.down(KEYS[i]); else if (!(mask & b) && (prev & b)) g.up(KEYS[i]); }
}

/**
 * How the level is reached. setup: { scene, difficulty, saves?: {name: base64}, entry?: map index, unlock?: true }
 * unlock: a new game, back to the map, the original AllLevels cheat, then the entry: for finding a route without the
 * levels before it (chain.mjs then repairs it from the save the level before left).
 */
export function* reach(g, setup) {
  yield* g.press('Escape', 4, 60); yield* g.press('Escape', 4, 60);
  if (setup.unlock) {
    yield* newGame(g, setup.difficulty); yield* g.wait(60);
    if ((yield* backToMap(g)) !== 'map') g.fail('no map');
    yield* cheat(g, 'AllLevels'); yield* mapGo(g, setup.entry); yield* g.press('Enter', 4, 30);
  } else if (!setup.saves) { yield* newGame(g, setup.difficulty); }
  else {
    yield* toMenu(g); yield* choose(g, '#Continue#');
    yield* g.waitFor(() => g.map && !g.menu, 60 * 60, 'map after Continue'); yield* g.wait(30);
    yield* mapGo(g, setup.entry); yield* g.press('Enter', 4, 30);
  }
  yield* g.waitFor(() => g.play && !g.menu && !g.map && g.scene === setup.scene, 60 * 120, setup.scene);
}

export const savesOf = (setup) => setup.saves ? Object.fromEntries(Object.entries(setup.saves).map(([n, b]) => [n, new Uint8Array(Buffer.from(b, 'base64'))])) : {};
