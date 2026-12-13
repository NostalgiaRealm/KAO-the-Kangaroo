// Records which parts of kao.pak each scene reads, for the page's read-ahead (PD196, PD198, recomp/web/pak.js).
// Run through tools/recomp/pak-scenes-all.mjs, which runs this hook in both modes:
// - route (default): the start, the intro (left with Escape after 150 frames), the main menu, New game on Normal
//   (level 1), back to the map through the pause menu, then every map level in turn (entered from the map with all
//   levels unlocked in memory: test only, STAY frames, back to the map). Writes recomp/web/pak-scenes.json.
// - fresh (PAK_SCENES_LEVEL=i, PAK_SCENES_SAVE=a save): a new start with that save as current.sav, Continue to the
//   map, all levels unlocked in memory, map index i entered, STAY frames; prints FRESH {index, count, reads}: the
//   members read after Enter (their offsets, first read first). The game keeps sounds and models it has loaded, so on
//   the route a level does not read again what an earlier level loaded; entered from a new start it does. The route
//   merges these reads (PAK_SCENES_FRESH: a file of them) into the level's scene.
// pak-scenes.json:
//   { size, page, boot: runs, newGame: { after, runs }, map: [trigger, ...], scenes: [{ name, trigger, runs }] }
//   page   the read-ahead's page size in bytes; runs: [[first page, count], ...], pages up to GAP apart joined, in the
//          order the scene first needs them
//   boot   read at the start, with the intro and the menu that always follow it
//   newGame { after, runs }: the scene New game enters (the first one begun after Normal is chosen), fetched when the
//          game begins the intro film (after: the trigger of movies\intro), so that it loads while the intro plays and
//          does not compete with the start and the logo films
//   map    per world-map index (0x6473c4): the trigger of the scene entering it begins (the first one begun after
//          Enter, or the one still current when none is); the page fetches that scene while the selection rests there
//   scenes a scene begins where the game first reads a member of a scene folder (world\level.NN, bonus.NN, boss.NN,
//          extra, menu, movies\<film>) other than the current scene's; it holds everything read until the next one.
//          trigger: that member's byte offset: when the game starts reading there, the page fetches the scene's runs
//          in parallel. Scenes with the same trigger (a level entered twice) are merged, and a map level's scene
//          takes in its fresh reads (first, in their order); a level's scene ends with its bonus stage's folder.
// The route only drives the game; it does not decide where scenes begin.
// Every member the game opens it reads whole (measured on this route), so a scene's runs are its members' pages.
import { openSync, readSync, fstatSync, writeFileSync, readFileSync } from 'node:fs';
import { join, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';

const ROOT = join(dirname(fileURLToPath(import.meta.url)), '..', '..');
const PAGE = 64 * 1024;
const GAP = 4;                       // pages
const STAY = Number(process.env.STAY || 300);

function members(path) {
  const fd = openSync(path, 'r'), size = fstatSync(fd).size;
  const foot = Buffer.alloc(12); readSync(fd, foot, 0, 12, size - 12);
  const count = foot.readUInt32LE(0), table = foot.readUInt32LE(4);
  const t = Buffer.alloc(count * 88); readSync(fd, t, 0, t.length, table);
  const list = [];
  for (let i = 0; i < count; i++) {
    const o = i * 88;
    list.push({ name: t.toString('latin1', o, o + 80).replace(/\0[\s\S]*$/, ''), off: t.readUInt32LE(o + 80), len: t.readUInt32LE(o + 84) });
  }
  list.sort((a, b) => a.off - b.off);
  return { size, table, list };
}

export default function (host) {
  if (process.env.PAK_SCENES_LEVEL !== undefined) return fresh(host, Number(process.env.PAK_SCENES_LEVEL));
  const pak = members(join(ROOT, 'original-game', 'installed', 'kao.pak'));
  const find = (pos) => {
    let lo = 0, hi = pak.list.length - 1;
    while (lo < hi) { const mid = (lo + hi + 1) >> 1; if (pak.list[mid].off <= pos) lo = mid; else hi = mid - 1; }
    const m = pak.list[lo];
    return pos >= m.off && pos < m.off + m.len ? m : null;
  };
  // per scene: members in first-read order; the table and footer reads (at the start) go to the boot scene
  const scenes = [];
  let scene = null;
  const begin = (name) => { scene = { name, members: [], seen: new Set(), extra: [], frame: n }; scenes.push(scene); console.log('SCENE', name, 'frame', n); };
  const folder = (m) => { const x = /^world\\(level\.\d+|bonus\.\d+|boss\.\d+|extra|menu|movies\\[^\\]+)\\/i.exec(m.name); return x ? x[1].toLowerCase() : null; };
  const file = host.vfs.files.get('kao.pak');
  const read = file.rangeRead;
  file.rangeRead = (pos, len, u8, dst) => {
    const m = find(pos);
    if (m) { const f = folder(m); if (f && f !== scene.name) begin(f); if (!scene.seen.has(m)) { scene.seen.add(m); scene.members.push(m); } } else scene.extra.push([pos, len]);
    return read(pos, len, u8, dst);
  };

  const runsOf = (list, extra = []) => {
    const pages = [], have = new Set();
    const add = (from, len) => { for (let p = Math.floor(from / PAGE); p <= Math.floor((from + Math.max(len, 1) - 1) / PAGE); p++) if (!have.has(p)) { have.add(p); pages.push(p); } };
    for (const [pos, len] of extra) add(pos, len);
    for (const m of list) add(m.off, m.len);
    // one request costs a round trip: pages up to GAP apart are joined into one run (the pages between come along), and
    // the runs go in the order the scene first needs one of their pages
    const when = new Map(pages.map((p, i) => [p, i]));
    const runs = [];
    for (const p of [...pages].sort((a, b) => a - b)) {
      const r = runs[runs.length - 1];
      if (r && p - (r[0] + r[1]) <= GAP) { r[1] = p - r[0] + 1; r[2] = Math.min(r[2], when.get(p)); } else runs.push([p, 1, when.get(p)]);
    }
    return runs.sort((a, b) => a[2] - b[2]).map(([first, count]) => [first, count]);
  };
  const finish = () => {
    const boot = scenes.filter((s) => ['boot', 'movies\\intro', 'menu'].includes(s.name));
    const out = { size: pak.size, page: PAGE, boot: runsOf(boot.flatMap((s) => s.members), boot.flatMap((s) => s.extra)), scenes: [] };
    const byTrigger = new Map();
    for (const s of scenes) {
      if (s.name === 'boot') continue;
      const t = s.members[0].off;
      if (!byTrigger.has(t)) byTrigger.set(t, { name: s.name, trigger: t, list: [] });
      const e = byTrigger.get(t);
      for (const m of s.members) if (!e.list.includes(m)) e.list.push(m);
    }
    out.map = entered.map((f, i) => {
      // the first scene begun after this Enter and before the next; none: the one still current (the same level again)
      const until = entered[i + 1] ?? Infinity, real = scenes.filter((x) => x.name !== 'boot');
      const sc = real.find((x) => x.frame >= f && x.frame < until) || real.filter((x) => x.frame < f).at(-1);
      if (!sc) { console.log('NO SCENE for map index', i); process.exit(1); }
      return sc.members[0].off;
    });
    const freshReads = process.env.PAK_SCENES_FRESH ? JSON.parse(readFileSync(process.env.PAK_SCENES_FRESH, 'utf8')) : {};
    let added = 0;
    out.map.forEach((t, i) => {
      const r = freshReads[i];
      if (!r) { console.log('NO FRESH READS for map index', i); return; }
      const e = byTrigger.get(t), first = r.map((off) => find(off)).filter(Boolean);
      const merged = [...new Set([...first, ...e.list])];
      added += merged.length - e.list.length;
      e.list = merged;
    });
    console.log('FRESH members added', added);
    // a level's bonus stage (world\bonus.NN, entered from inside level NN: the folders are numbered alike and lie just
    // before their level in the archive; the route enters none) comes last in the level's list: small, and then
    // present when the stage is entered
    let bonus = 0;
    for (const e of byTrigger.values()) {
      const x = /^level\.(\d+)$/.exec(e.name);
      if (!x || e.list.length < 2) continue;
      const own = pak.list.filter((m) => m.name.toLowerCase().startsWith(`world\\bonus.${x[1]}\\`) && !e.list.includes(m));
      e.list.push(...own); bonus += own.length;
    }
    console.log('BONUS members added', bonus);
    for (const e of byTrigger.values()) out.scenes.push({ name: e.name, trigger: e.trigger, runs: runsOf(e.list) });
    const ng = scenes.find((s) => s.name !== 'boot' && s.frame >= normalAt);
    const ngOut = ng && out.scenes.find((e) => e.trigger === ng.members[0].off);
    if (!ngOut) { console.log('NO NEW GAME SCENE'); process.exit(1); }
    const intro = out.scenes.find((e) => e.name === 'movies\\intro');
    if (!intro) { console.log('NO INTRO SCENE'); process.exit(1); }
    out.newGame = { after: intro.trigger, runs: ngOut.runs };
    console.log('MAP', out.map.map((t) => out.scenes.find((x) => x.trigger === t).name).join(' '));
    console.log('NEW GAME', ngOut.name);
    const file = join(ROOT, 'recomp', 'web', 'pak-scenes.json');
    writeFileSync(file, JSON.stringify(out) + '\n');
    const pages = (r) => r.reduce((a, x) => a + x[1], 0);
    console.log('WROTE', file, 'boot pages', pages(out.boot), 'scenes', out.scenes.length,
      out.scenes.map((s) => `${s.name}:${pages(s.runs)}`).join(' '));
    process.exit(0);
  };

  const entered = [];
  let normalAt = Infinity, n = 0, filmAt = -1, step = 'boot', at = 0, li = 0, count = 0;
  const keys = new Map();
  const press = (k, from, len = 6) => keys.set(k, [from, from + len]);
  const dik = host.input.dikDown;
  host.input.dikDown = (k) => { const w = keys.get(k); return (w && n >= w[0] && n < w[1]) || dik(k); };
  begin('boot');
  const wf = host.waitFrame.bind(host);
  host.waitFrame = function () {
    n++;
    const u32 = host.game.m.u32, menu = u32[0x557d40 >> 2], map = u32[0x6473cc >> 2];
    const film = host.skip.phase() === 2;
    if (step === 'boot' && film) { step = 'intro'; filmAt = n; }
    if (step === 'intro' && n === filmAt + 150) press(1, n, 15);                    // Escape ends the intro
    if (step === 'intro' && menu && !film) { step = 'menu'; at = n; press(0x1c, n + 120); }   // New game
    if (step === 'menu' && n === at + 240) { press(0x1c, n); normalAt = n; }        // Normal
    if (step === 'menu' && !menu && !map && n > at + 250) { step = 'level'; at = n; }
    if (step === 'level' && n === at + STAY) press(1, n);                            // pause
    if (step === 'level' && n === at + STAY + 60) { press(0xd0, n + 0, 4); press(0xd0, n + 20, 4); press(0x1c, n + 50); }   // back to map
    if (step === 'level' && n > at + STAY + 100 && map && !menu) { step = 'map'; at = n; count = Math.min(u32[0x6473c0 >> 2], 31); }
    if (step === 'map' && n === at + 120) {
      if (li >= count) { finish(); return wf(); }
      for (let j = 0; j < count; j++) u32[(0x645250 + j * 0x110 + 0x14) >> 2] = 1;   // test only: every level open
      u32[0x6473c4 >> 2] = li;
      press(0x1c, n + 2); step = 'entering'; at = n; entered[li] = n + 2; li++;
    }
    if (step === 'entering' && !map && !menu && n > at + 30) { step = 'level'; at = n; }
    if (step === 'entering' && n > at + 3000) { console.log('NO ENTRY level', li - 1); finish(); }
    return wf();
  };
}

// fresh mode (see the top)
function fresh(host, index) {
  host.vfs.add('current.sav', new Uint8Array(readFileSync(process.env.PAK_SCENES_SAVE)));
  let n = 0, step = 'boot', at = 0, filmAt = -1, enterAt = 0, count = 0;
  const keys = new Map();
  const press = (k, from, len = 6) => keys.set(k, [from, from + len]);
  const dik = host.input.dikDown;
  host.input.dikDown = (k) => { const w = keys.get(k); return (w && n >= w[0] && n < w[1]) || dik(k); };
  const pak = members(join(ROOT, 'original-game', 'installed', 'kao.pak'));
  const starts = new Set(pak.list.map((m) => m.off));
  const file = host.vfs.files.get('kao.pak'), read = file.rangeRead, reads = [];
  file.rangeRead = (pos, len, u8, dst) => { if (step === 'enter' && starts.has(pos) && !reads.includes(pos)) reads.push(pos); return read(pos, len, u8, dst); };
  const wf = host.waitFrame.bind(host);
  host.waitFrame = function () {
    n++;
    const u32 = host.game.m.u32, menu = u32[0x557d40 >> 2], map = u32[0x6473cc >> 2];
    if (host.skip.phase() === 2 && filmAt < 0) filmAt = n;
    if (filmAt > 0 && n === filmAt + 150) press(1, n, 15);                                       // Escape ends the intro
    if (step === 'boot' && menu && filmAt > 0 && n > filmAt + 200) { step = 'menu'; at = n; press(0x1c, n + 120); }   // Continue
    if (step === 'menu' && map && !menu && n > at + 300) { step = 'map'; at = n; }
    if (step === 'map' && n === at + 120) {
      count = Math.min(u32[0x6473c0 >> 2], 31);
      if (index >= count) { console.log('FRESH ' + JSON.stringify({ index, count, reads: null })); process.exit(0); }
      for (let j = 0; j < count; j++) u32[(0x645250 + j * 0x110 + 0x14) >> 2] = 1;              // test only: every level open
      u32[0x6473c4 >> 2] = index; press(0x1c, n + 2); step = 'enter'; enterAt = n;
    }
    if (step === 'enter' && n === enterAt + STAY) { console.log('FRESH ' + JSON.stringify({ index, count, reads })); process.exit(0); }
    if (n > 20000) { console.log('FRESH ' + JSON.stringify({ index, count, reads: null, stuck: step })); process.exit(1); }
    return wf();
  };
}
