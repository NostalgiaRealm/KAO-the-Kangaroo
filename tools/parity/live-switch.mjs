// The live website switch of a release (AGENTS.md "Website upgrades"): before the upload, a returning player plays
// and saves on the live site and closes the browser, and an open tab stays on the world map; after the upload the open
// tab goes on without a reload (an unvisited level, fresh archive reads, a save) and the returning player reopens the
// same profile: the new build, the old save and settings, Continue, a new save, a relaunch.
//   node tools/parity/live-switch.mjs [--url https://games.nostalgiarealm.com/kao/] [--go file]
// Waits after the preparation until the file named by --go exists (create it after the upload). Normal play only: a
// few hundred requests, as one player makes. Disposable profiles in .local/parity/run/4183/profiles/LIVE-*.
import { existsSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { ROOT } from './driver.mjs';
import { browser, st, waitFor, press, files, parse, boot, newGame, toMap, saveSlot, cheat, enterLevel, versionOf } from './browser-cases.mjs';

const opt = (k, d) => { const i = process.argv.indexOf('--' + k); return i >= 0 ? process.argv[i + 1] : d; };
const URL_ = opt('url', 'https://games.nostalgiarealm.com/kao/');
const GO = opt('go', join(ROOT, '.local', 'parity', 'live-go'));
const OUT = join(ROOT, '.local', 'parity', process.argv.includes('--after') ? 'live-switch-after.json' : 'live-switch.json');
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const t = { id: 'LIVE', cleanup: [], note: (s) => console.log('note', s), fail: (s) => { throw new Error(s); } };
const out = { url: URL_, started: new Date().toISOString() };
const save = () => writeFileSync(OUT, JSON.stringify(out, null, 1));
const log = (...a) => console.log(new Date().toISOString().slice(11, 19), ...a);
const watch = (page) => { const rows = []; page.on('response', (r) => { if (/kao-data\/|\/game\//.test(r.url())) rows.push({ path: new URL(r.url()).pathname, status: r.status(), range: r.request().headers().range || null, cr: r.headers()['content-range'] || null }); }); return rows; };

// --after: only the returning player's part after the upload, on the profile the preparation left (settings unchecked)
const AFTER = process.argv.includes('--after');
try {
  // returning player: settings, new game, map, slot 1, browser closed
  if (!AFTER) { const { page, ctx } = await browser(t, 'return');
    await boot(page, URL_);
    out.returnOld = await versionOf(page);
    await page.evaluate(() => { const f = document.getElementById('options-form'); const set = (n, x) => { const e = f.elements.namedItem(n); if (e) e.value = String(x); }; set('renderScale', 1.5); set('msaa', 4); f.dispatchEvent(new Event('input', { bubbles: true })); });
    out.oldSettings = await page.evaluate(() => localStorage.getItem('kao-recomp:settings'));
    await newGame(page, true); await toMap(page, true); await saveSlot(page, 1, true);
    out.oldSave = await parse((await files(page))['kao1.sav']);
    await ctx.close(); log('returning player ready', out.returnOld); }
  // open tab: new game, map, left open
  if (!AFTER) {
  const tab = await browser(t, 'open');
  const rows = watch(tab.page);
  await boot(tab.page, URL_);
  out.tabOld = await versionOf(tab.page);
  await newGame(tab.page, true); await toMap(tab.page, true);
  log('open tab on the map', out.tabOld); save();
  writeFileSync(GO + '.ready', 'ready');
  while (!existsSync(GO)) await sleep(2000);
  log('after the upload');
  // the open tab: the unvisited level 3, its archive reads, back to the map, slot 2
  const mark = rows.length;
  await cheat(tab.page, 'AllLevels');
  const s = await enterLevel(tab.page, 2, true);
  out.tabLevel = s.scene;
  await sleep(4000);
  const fresh = rows.slice(mark);
  out.tabReads = { n: fresh.length, statuses: [...new Set(fresh.map((r) => r.status))], bad: fresh.filter((r) => r.status >= 400 || (r.range && r.status !== 206)).slice(0, 5), modules: [...new Set(fresh.filter((r) => /\/game\/[0-9a-f]{12}\//.test(r.path)).map((r) => r.path.split('/')[3]))] };
  if (!fresh.length) throw new Error('no archive reads in the open tab after the switch');
  if (out.tabReads.bad.length) throw new Error('bad reads after the switch: ' + JSON.stringify(out.tabReads.bad));
  await toMap(tab.page, true); await saveSlot(tab.page, 2, true);
  out.tabStillOld = (await versionOf(tab.page)) === out.tabOld;
  await tab.ctx.close(); log('open tab went on', JSON.stringify(out.tabReads));
  }
  // the returning player: same profile and URL
  { const { page, ctx } = await browser(t, 'return', { keep: true });
    await boot(page, URL_);
    out.returnNew = await versionOf(page);
    if (out.returnNew === out.returnOld) throw new Error('still the old build for the returning player');
    const f = await files(page);
    if (!f['kao1.sav']) throw new Error('kao1.sav lost');
    out.settings = await page.evaluate(() => window.__kao.renderer.picture);
    if (!AFTER && (out.settings.renderScale !== 1.5 || out.settings.msaa !== 4)) throw new Error('settings lost: ' + JSON.stringify(out.settings));
    await press(page, 'Enter', 120, 900);   // Continue
    await waitFor(page, (x) => x.map === 1 && x.menu === 0, 60000, 'world map after Continue');
    await cheat(page, 'AllLevels'); const s2 = await enterLevel(page, 3, true); out.returnLevel = s2.scene;
    await toMap(page, true); await saveSlot(page, 3, true);
    await ctx.close(); }
  { const { page, ctx } = await browser(t, 'return', { keep: true });
    await boot(page, URL_);
    const f = await files(page);
    out.relaunch = { version: await versionOf(page), saves: Object.keys(f).sort() };
    if (!f['kao3.sav'] || !f['kao1.sav']) throw new Error('saves lost after the relaunch');
    await ctx.close(); }
  out.status = 'pass';
} catch (e) { out.status = 'fail'; out.error = String(e && e.stack || e); }
for (const c of t.cleanup.reverse()) await c();
out.finished = new Date().toISOString(); save();
console.log(out.status, out.error || '');
process.exit(out.status === 'pass' ? 0 : 1);
