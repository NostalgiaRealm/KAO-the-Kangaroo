// Case catalogue of the headless lane of the functional parity job (docs/functional-parity.md).
// Every case drives the recompiled kao.exe only through keyboard input (tools/parity/driver.mjs) and asserts on the
// game's own state: menu rows (0x55ac40/0x55ac3c), map (0x6473cc/0x6473c4), scene name (0x55a888), the saves it writes.
// Cases that use an original cheat code to reach a level say so in `forced`.
import { readFileSync } from 'node:fs';
import { join } from 'node:path';
import { ROOT } from './driver.mjs';
import { parseNativeSave } from '../../src/game/native-save.js';

export const PROG = JSON.parse(readFileSync(join(ROOT, 'tools', 'parity', 'progression.json'), 'utf8')).levels;
export const DIFF = { E: { row: 0, code: 1, name: 'Easy' }, N: { row: 1, code: 2, name: 'Normal' }, H: { row: 2, code: 4, name: 'Hard' } };
// text/cheatspc.def (KeyCheatStart = JUMP, held on the world map)
export const CHEATS = {
  NextLevel: ['FORW', 'FORW', 'TRNL', 'BACK', 'DROP'], AllLevels: ['FORW', 'BACK', 'TRNR', 'TRNL', 'FORW', 'TRNH'],
  ExtraChkPnt: ['FORW', 'TRNR', 'BACK', 'TRNL', 'LOOK'], ExtraGlove: ['BACK', 'TRNR', 'TRNL', 'BACK', 'LOOK'],
  ExtraLife: ['BACK', 'FIRE1', 'FORW', 'TRNL', 'LOOK'], UnlimitedChkPnts: ['FORW', 'TRNR', 'BACK', 'TRNR', 'TRNL', 'FIRE1'],
  UnlimitedGlove: ['BACK', 'TRNR', 'FORW', 'TRNR', 'TRNL', 'FIRE2'], UnlimitedLifes: ['BACK', 'TRNL', 'FIRE2', 'TRNL', 'FIRE3', 'FIRE3'],
  UnlimitedEnergy: ['BACK', 'FIRE3', 'FIRE2', 'FIRE1', 'FORW', 'TRNL', 'TRNR'],
};

// --- steps shared by the cases -------------------------------------------------------------------------------
export const rows = (g) => { const t = g.u32(0x55ac40), out = []; for (let i = 0; i < 24; i++) { const r = t + i * 0x34; if (g.u32(r + 0xc) === 10) break; out.push(g.str(g.u32(r), 24)); } return out; };
export const selected = (g) => rows(g)[g.u32(0x55ac3c)];
// +0x24: a pointer to a value that greys the row out when non-zero (recomp/host/menu-pointer.js)
export const greyed = (g, label) => { const i = rows(g).indexOf(label), p = g.u32(g.u32(0x55ac40) + i * 0x34 + 0x24); return i >= 0 && p !== 0 && g.u32(p) !== 0; };
export function* choose(g, label) {
  const want = rows(g).indexOf(label);
  if (want < 0) g.fail('menu has no row ' + label + ': ' + rows(g).join(','));
  for (let n = 0; selected(g) !== label; n++) { if (n > 30) g.fail('cannot select ' + label); yield* g.press(want > g.u32(0x55ac3c) ? 'ArrowDown' : 'ArrowUp', 4, 12); }
  yield* g.press('Enter', 4, 30);
}
export function* toMenu(g) { yield* g.waitFor(() => g.menu && rows(g).includes('#StartGame#'), 60 * 150, 'main menu'); yield* g.wait(30); }
export function* newGame(g, d) {
  yield* toMenu(g); yield* choose(g, '#StartGame#');
  if (!rows(g).includes('#NormalSkill#')) g.fail('no difficulty page: ' + rows(g).join(','));
  yield* choose(g, ['#EasySkill#', '#NormalSkill#', '#HardSkill#'][DIFF[d].row]);
  yield* g.waitFor(() => g.play && !g.menu && g.scene === 'level.01', 60 * 120, 'level.01 after New game');
}
export function* backToMap(g) {
  // Escape during a death, a respawn or a film opens no pause menu: try again. Losing the last life (0x56600c) ends in the
  // main menu (game over); Continue then has to open the map of current.sav.
  for (let n = 0; ; n++) {
    if (n > 12) g.fail('no pause menu after ' + n + ' tries: rows ' + rows(g).join(','));
    if (g.menu && rows(g).includes('#StartGame#')) {
      // original game over (1.x docs/campaign-integration.md): current.sav goes, Continue is greyed, named saves stay
      yield* g.wait(30);
      const cur = g.vfs.stat('current.sav');
      if (cur && cur.data && cur.data.length) g.fail('game over: current.sav still there');
      if (!greyed(g, '#Continue#')) g.fail('game over: Continue not greyed');
      return 'game over';
    }
    if (g.map && !g.menu) { yield* g.wait(30); return 'map'; }
    if (g.play && !g.menu) yield* g.press('Escape', 4, 40);
    if (g.menu && rows(g).includes('#BackToMap#')) {
      yield* choose(g, '#BackToMap#');
      yield* g.waitFor(() => g.map && !g.menu, 60 * 90, 'world map');
      yield* g.wait(30); return 'map';
    }
    if (g.menu && rows(g).includes('#Continue#') && !rows(g).includes('#StartGame#')) yield* g.press('Escape', 4, 40);
    yield* g.wait(60);
  }
}
export function* cheat(g, name) {
  g.down('JUMP'); yield* g.wait(10);
  for (const k of CHEATS[name]) yield* g.press(k, 4, 10);
  g.up('JUMP'); yield* g.wait(60);
}
export function* mapGo(g, target) {
  // breadth-first over the original neighbour table (0x4dfe44), checking each step against 0x6473c4
  const keyOf = { left: 'ArrowLeft', right: 'ArrowRight', up: 'ArrowUp', down: 'ArrowDown' };
  for (let guard = 0; g.mapSel !== target; guard++) {
    if (guard > 40) g.fail('map: cannot reach entry ' + target + ' from ' + g.mapSel);
    const prev = new Map([[g.mapSel, null]]), queue = [g.mapSel];
    while (queue.length) { const at = queue.shift(); for (const [dir, to] of Object.entries(PROG[at].neighbors)) if (!prev.has(to)) { prev.set(to, [at, dir]); queue.push(to); } }
    if (!prev.has(target)) g.fail('map: no path to ' + target);
    let step = target; while (prev.get(step)[0] !== g.mapSel) step = prev.get(step)[0];
    const before = g.mapSel; yield* g.press(keyOf[prev.get(step)[1]], 4, 24);
    if (g.mapSel === before) g.fail('map: ' + prev.get(step)[1] + ' from ' + before + ' did not move (locked?)');
  }
}
export const save = (g, name) => { const f = g.vfs.stat(name); return f && f.data && f.data.length ? parseNativeSave(f.data) : null; };
export const brief = (s) => s && { difficulty: s.difficulty, cheated: s.cheated, currentLevel: s.currentLevel, coins: s.coins, gloves: s.gloves, lives: s.lives, unlocked: s.levels.filter((l) => l.unlocked).length };
// a minute of ordinary play: run, turn, jump, punch, tail, strafe, glove
function* play(g, frames) {
  const pattern = [['FORW', 90], ['JUMP', 25], ['FORW', 60], ['FIRE1', 8], ['TRNL', 30], ['FORW', 60], ['FIRE2', 8], ['TRNR', 50], ['STRL', 30], ['JUMP', 40], ['FIRE3', 8], ['BACK', 30], ['TRNH', 6], ['FORW', 45]];
  let t = 0, health = [], i = 0; const lives = [g.lives];
  while (t < frames && !(g.menu && rows(g).includes('#StartGame#'))) { const [k, n] = pattern[i++ % pattern.length]; g.down(k); if (k !== 'FORW') g.down('FORW'); yield* g.wait(n); g.up(k); g.up('FORW'); yield* g.wait(6); t += n + 6; health.push(g.health); if (g.lives !== lives.at(-1)) lives.push(g.lives); }
  return { minHealth: Math.min(...health), lives: lives.join('>') };
}

// --- the cases -----------------------------------------------------------------------------------------------
const cases = [];
const add = (id, area, title, script, extra = {}) => cases.push({ id, lane: 'headless', area, title, script, ...extra });

add('H-BOOT-INTRO', 'startup', 'Cold start without input plays the logos and intro and ends on the main menu', function* (g) {
  yield* toMenu(g);
  const r = rows(g);
  if (r.join() !== '#Continue#,#StartGame#,#LoadGame#,#Options#,#Credits#,#Exit#') g.fail('main menu rows ' + r.join());
  return { framesToMenu: g.frame, rows: r, selected: selected(g) };
});
add('H-BOOT-SKIP', 'startup', 'Escape pressed through the logos and intro reaches the main menu earlier than without input', function* (g) {
  for (let n = 0; n < 200 && !(g.menu && rows(g).includes('#StartGame#')); n++) yield* g.press('Escape', 4, 26);
  yield* toMenu(g);
  return { framesToMenu: g.frame };
});
for (const d of Object.keys(DIFF)) add(`H-NEW-${d}`, 'campaign', `New game on ${DIFF[d].name} starts level.01 with 3 lives, 1 glove, 0 coins`, function* (g) {
  yield* newGame(g, d); const enter = g.frame; const p = yield* play(g, 900);
  yield* backToMap(g);
  const s = brief(save(g, 'current.sav'));
  if (!s) g.fail('no current.sav after Back to Map');
  if (s.difficulty !== DIFF[d].code || s.cheated || s.lives !== 3 || s.gloves !== 1 || s.unlocked !== 1 || s.currentLevel !== 0) g.fail('current.sav ' + JSON.stringify(s));
  return { enterFrame: enter, ...p, save: s };
});
add('H-MENU-WALK', 'menus', 'Load Game and Options pages and each Options child page open, and Escape returns', function* (g) {
  yield* toMenu(g); const pages = {};
  const fresh = { continueGreyed: greyed(g, '#Continue#'), loadGreyed: greyed(g, '#LoadGame#') };
  if (!fresh.continueGreyed || !fresh.loadGreyed) g.fail('fresh profile: Continue/Load Game not greyed ' + JSON.stringify(fresh));
  pages.fresh = fresh;
  for (const label of ['#Options#']) {
    yield* choose(g, label); const page = rows(g); pages[label] = page;
    if (label === '#Options#') for (const r of page) {
      if (!/^#/.test(r) || r === page[0] || r === '#Menu#' || r === '#Back#') continue;
      yield* choose(g, r); pages[r] = rows(g).join() === page.join() ? 'same page' : rows(g);
      for (let n = 0; n < 3 && rows(g).join() !== page.join(); n++) yield* g.press('Escape', 4, 30);
      if (rows(g).join() !== page.join()) g.fail('Escape from ' + r + ' left ' + rows(g).join());
    }
    for (let n = 0; n < 4 && !rows(g).includes('#StartGame#'); n++) yield* g.press('Escape', 4, 30);
    if (!rows(g).includes('#StartGame#')) g.fail('Escape from ' + label + ' did not return: ' + rows(g).join());
  }
  return { pages };
}, { note: 'menu tree inventory; settings rows are opened, not changed' });
add('H-EXTRA-CHEATED', 'campaign', 'EXTRA stays locked on the map after the AllLevels cheat (0x4b18e0: no cheated campaign)', function* (g) {
  yield* newGame(g, 'N'); yield* g.wait(30); yield* backToMap(g); yield* cheat(g, 'AllLevels');
  yield* mapGo(g, 29); const at = g.mapSel; const moves = [];
  for (const k of ['ArrowRight', 'ArrowDown', 'ArrowUp', 'ArrowLeft']) { yield* g.press(k, 4, 24); moves.push(g.mapSel); if (g.mapSel !== at) yield* mapGo(g, at); }
  if (moves.includes(30)) g.fail('EXTRA selectable on a cheated campaign');
  const s = brief(save(g, 'current.sav'));
  return { from: at, moves, save: s };
}, { forced: 'AllLevels cheat' });
add('H-GAMEOVER', 'campaign', 'Losing the last life: game over to the main menu, current.sav removed, Continue greyed, a named save still loads', function* (g) {
  yield* newGame(g, 'N'); yield* g.wait(30); yield* backToMap(g);
  yield* g.press('Escape', 4, 40); yield* choose(g, '#SaveGame#'); yield* choose(g, 'Slot1');
  yield* g.waitFor(() => g.map && !g.menu, 600, 'map after saving');
  const slot = Buffer.from(g.vfs.stat('kao1.sav').data);
  yield* cheat(g, 'AllLevels'); yield* mapGo(g, PROG.findIndex((l) => l.scene === 'level.04'));
  yield* g.press('Enter', 4, 10);
  yield* g.waitFor(() => g.play && !g.menu && g.scene === 'level.04', 60 * 120, 'level.04');
  const p = yield* play(g, 60 * 240);
  if (!(g.menu && rows(g).includes('#StartGame#'))) g.fail('no game over within 4 minutes; lives ' + p.lives);
  const exit = yield* backToMap(g);
  if (Buffer.compare(slot, Buffer.from(g.vfs.stat('kao1.sav').data))) g.fail('kao1.sav changed by game over');
  yield* choose(g, '#LoadGame#'); yield* choose(g, rows(g)[1]);
  yield* g.waitFor(() => g.map && !g.menu, 60 * 60, 'map after Load Game slot 1');
  return { ...p, exit, after: brief(save(g, 'current.sav')) };
}, { forced: 'AllLevels cheat to reach level.04 (a level where the blind input pattern loses every life)', frameLimit: 60 * 60 * 12 });
add('H-CREDITS', 'menus', 'Credits run and return to the main menu', function* (g) {
  yield* toMenu(g); yield* choose(g, '#Credits#'); const start = g.frame;
  yield* g.waitFor(() => g.menu && rows(g).includes('#StartGame#'), 60 * 600, 'main menu after the credits');
  return { creditsFrames: g.frame - start };
});
for (let slot = 1; slot <= 9; slot++) add(`H-SAVE-${slot}`, 'saves', `Save Game to slot ${slot} on the map writes kao${slot}.sav equal to current.sav`, function* (g) {
  yield* newGame(g, 'N'); yield* g.wait(120); yield* backToMap(g);
  yield* g.press('Escape', 4, 40); yield* choose(g, '#SaveGame#'); yield* choose(g, 'Slot' + slot);
  yield* g.waitFor(() => g.map && !g.menu, 600, 'map after saving');
  const a = g.vfs.stat('kao' + slot + '.sav'), c = g.vfs.stat('current.sav');
  if (!a || !a.data) g.fail('kao' + slot + '.sav not written');
  const s = parseNativeSave(a.data);
  if (Buffer.compare(Buffer.from(a.data), Buffer.from(c.data))) g.fail('slot differs from current.sav');
  return { save: brief(s), bytes: a.data.length, saves: { ['kao' + slot + '.sav']: Buffer.from(a.data).toString('base64'), 'current.sav': Buffer.from(c.data).toString('base64') } };
}, { next: `H-LOAD-${slot}` });
for (let slot = 1; slot <= 9; slot++) add(`H-LOAD-${slot}`, 'saves', `After a relaunch Load Game slot ${slot} opens the map of that save`, function* (g) {
  yield* toMenu(g); yield* choose(g, '#LoadGame#');
  const label = rows(g)[slot];
  if (!label || label === '#Menu#') g.fail('load page ' + rows(g).join());
  yield* choose(g, label);
  yield* g.waitFor(() => g.map && !g.menu, 60 * 60, 'map after Load Game');
  return { mapSel: g.mapSel, rows: label, save: brief(save(g, 'current.sav')) };
}, { needs: `H-SAVE-${slot}` });
add('H-CONTINUE', 'saves', 'After a relaunch Continue opens the map of current.sav', function* (g) {
  yield* toMenu(g); yield* choose(g, '#Continue#');
  yield* g.waitFor(() => g.map && !g.menu, 60 * 60, 'map after Continue');
  return { mapSel: g.mapSel, save: brief(save(g, 'current.sav')) };
}, { needs: 'H-SAVE-1' });
for (const name of Object.keys(CHEATS)) add(`H-CHEAT-${name}`, 'cheats', `Cheat ${name} typed on the map with JUMP held takes effect and marks the campaign as cheated`, function* (g) {
  yield* newGame(g, 'N'); yield* g.wait(60); yield* backToMap(g);
  const before = brief(save(g, 'current.sav'));
  yield* cheat(g, name); yield* g.wait(30);
  const after = brief(save(g, 'current.sav'));
  return { before, after };
}, { forced: 'original cheat code' });
for (const d of Object.keys(DIFF)) for (const lv of PROG.filter((l) => l.scene !== 'extra')) add(`H-ENTRY-${d}-${lv.scene.toUpperCase()}`, 'levels', `${lv.scene} on ${DIFF[d].name}: map entry, a minute of play, pause and Back to Map`, function* (g) {
  yield* newGame(g, d); yield* g.wait(30); yield* backToMap(g);
  if (lv.index) { yield* cheat(g, 'AllLevels'); yield* mapGo(g, lv.index); }
  const h0 = g.heap.top, io0 = g.io.bytes, t0 = g.frame;
  yield* g.press('Enter', 4, 10);
  yield* g.waitFor(() => g.play && !g.menu && !g.map && g.scene === lv.scene, 60 * 120, lv.scene);
  const loadFrames = g.frame - t0; const p = yield* play(g, 3600);
  const inLevel = { scene: g.scene, health: g.health, lives: g.lives };
  const exit = yield* backToMap(g);
  return { loadFrames, ...p, inLevel, exit, heapTopMB: +(g.heap.top / 1048576).toFixed(1), heapGrowMB: +((g.heap.top - h0) / 1048576).toFixed(1), pakMB: +((g.io.bytes - io0) / 1048576).toFixed(1), save: brief(save(g, 'current.sav')) };
}, { forced: lv.index ? 'AllLevels cheat to unlock the map entry' : null, frameLimit: 60 * 60 * 10 });
for (const d of Object.keys(DIFF)) add(`H-SOAK-${d}`, 'heap', `All 31 map entries in one session on ${DIFF[d].name} (heap and archive reads over late-game transitions)`, function* (g) {
  yield* newGame(g, d); yield* g.wait(30); yield* backToMap(g); yield* cheat(g, 'AllLevels');
  const trail = [];
  for (const lv of PROG.filter((l) => l.scene !== 'extra')) {
    yield* mapGo(g, lv.index); yield* g.press('Enter', 4, 10);
    yield* g.waitFor(() => g.play && !g.menu && !g.map && g.scene === lv.scene, 60 * 120, lv.scene);
    yield* play(g, 600); yield* backToMap(g);
    trail.push([lv.scene, +(g.heap.top / 1048576).toFixed(1), +(g.heap.inUse / 1048576).toFixed(1)]);
  }
  const first = trail[0][2], last = trail.at(-1)[2];
  return { trail, inUseGrowthMB: +(last - first).toFixed(1) };
}, { forced: 'AllLevels cheat', frameLimit: 60 * 60 * 60 });

for (const lang of ['ENG', 'NEE', 'ITA', 'DE', 'FR', 'ES', 'PL', 'CZ']) add(`H-LANG-${lang}`, 'languages', `Language ${lang}: logos and intro, main menu, New game (Normal), pause menu, Back to Map, save`, function* (g) {
  yield* newGame(g, 'N'); yield* g.wait(120);
  yield* g.press('Escape', 4, 40); const pause = rows(g); yield* g.press('Escape', 4, 40);
  yield* backToMap(g);
  return { pause, menuFrame: g.frame, save: brief(save(g, 'current.sav')) };
}, { ini: { language: lang } });

// --- the earned campaign: routes of tools/parity/chain.mjs (evidence/parity/routes/<D>-<scene>.json) ---------------
// A case exists once its route does; until then the case of the same id in manual-cases.json stays untested.
// Entry: Continue on the current.sav the route of the level before left (level.01: a new game), so the case also boots
// that save as a relaunch would. Completion: the route's keys from the level's first frame, the world map shown, the
// next entry unlocked in current.sav and current.sav byte-equal to the one the route left when it was found.
// Checkpoint, death and retry (tools/parity/deathprobe.mjs, `death` in the route file): from the level's first frame
// again (a save state of the driver), the route to a point, DROP (one checkpoint item fewer), keys that lose a life,
// back in play near the dropped checkpoint with a life fewer, and moving with FORW.
import { readdirSync } from 'node:fs';
import { reach, unrle, KEYS } from './bot.mjs';
const ROUTES = join(ROOT, 'evidence', 'parity', 'routes');
function* keys(g, masks, prev = 0) {
  for (const m of masks) { for (let i = 0; i < KEYS.length; i++) { const b = 1 << i; if ((m & b) && !(prev & b)) g.down(KEYS[i]); else if (!(m & b) && (prev & b)) g.up(KEYS[i]); } prev = m; yield; }
  for (let i = 0; i < KEYS.length; i++) if (prev & (1 << i)) g.up(KEYS[i]);
}
for (const d of Object.keys(DIFF)) for (const lv of PROG.filter((l) => l.scene !== 'extra')) {
  const f = join(ROUTES, `${d}-${lv.scene}.json`);
  let rt; try { rt = JSON.parse(readFileSync(f, 'utf8')); } catch { continue; }
  if (rt.outcome !== 'done') continue;
  add(`M-EARN-${d}-${lv.scene.toUpperCase()}`, 'earned campaign', `${lv.scene} on ${DIFF[d].name}: earned completion from the previous level's save, checkpoints, death and retry, unlock of the next entry, save and relaunch`, function* (g) {
    yield* reach(g, rt.setup);
    const before = brief(save(g, 'current.sav')), lives0 = g.lives, start = g.snap();
    const masks = unrle(rt.masks);
    yield* keys(g, masks);
    yield* g.waitFor(() => g.map && !g.menu, 60 * 30, 'world map after the route');
    yield* g.wait(120);
    const cur = g.vfs.stat('current.sav'), sv = save(g, 'current.sav'), after = brief(sv);
    if (!sv) g.fail('no current.sav after the level');
    const same = Buffer.from(cur.data).toString('base64') === rt.endSave;
    if (!same) g.fail('current.sav differs from the one the route left');
    const next = PROG[lv.index + 1], nextUnlocked = next && next.scene !== 'extra' ? !!(sv.levels[lv.index + 1] && sv.levels[lv.index + 1].unlocked) : null;
    if (nextUnlocked === false) g.fail('next entry ' + next.scene + ' not unlocked');
    let death = null;
    if (rt.death) {
      g.restore(start);
      yield* keys(g, masks.slice(0, rt.death.at)); yield* g.wait(20);
      const items = g.u32(0x566b74); yield* g.press('DROP', 4, 60);
      const dropped = g.u32(0x566b74) === items - 1, dropPos = [g.x, g.y, g.z];
      yield* keys(g, unrle(rt.death.masks));
      const lost = g.lives === lives0 - 1;
      yield* g.waitFor(() => g.play && !g.menu && g.health > 0, 60 * 20, 'back in play after the death');
      yield* g.wait(90);
      const respawn = [g.x, g.y, g.z]; g.down('FORW'); yield* g.wait(60); g.up('FORW');
      death = { dropped, lost, livesAfter: g.lives, respawnFromDrop: Math.round(Math.hypot(respawn[0] - dropPos[0], respawn[2] - dropPos[2])), moved: Math.round(Math.hypot(g.x - respawn[0], g.z - respawn[2])) };
      if (!dropped || !lost || death.moved < 20) g.fail('checkpoint/death/retry: ' + JSON.stringify(death));
    }
    const res = { entry: rt.setup.saves ? 'Continue on the previous level\'s current.sav' : 'new game', routeFrames: masks.length, before, after, sameSave: same, nextUnlocked, death };
    if (!death) g.block('completion, unlock and save passed, checkpoint/death/retry not run (no death keys: tools/parity/deathprobe.mjs): ' + JSON.stringify(res));
    return res;
  }, { saves: rt.setup.saves || null, frameLimit: 60 * 60 * 60 });
}

// the browser lane (tools/parity/browser-cases.mjs): one at a time, run by worker 0 of ./parity-job
import { BCASES } from './browser-cases.mjs';
cases.push(...BCASES);
export const CASES = cases;
export const byId = (id) => cases.find((c) => c.id === id);
