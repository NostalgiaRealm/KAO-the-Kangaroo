#!/usr/bin/env node
// The language chooser (PD209) in real browsers: every language by mouse, keyboard, touch and controller, its game text
// and page text, a change in the settings during play and back, the remembered choice, and the pictures for the record.
// Usage: node tools/recomp/check-chooser.mjs [--out dir] [--browsers chromium,firefox,webkit]   (needs dist/site)
import { mkdirSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { launchBrowser, serveSite, sleep, until, fakePad } from './browser-kit.mjs';
import { LANGS } from '../../recomp/web/text.js';

const arg = (k, d) => { const i = process.argv.indexOf('--' + k); return i > 0 ? process.argv[i + 1] : d; };
const OUT = arg('out', 'dist/chooser-check'), BROWSERS = arg('browsers', 'chromium,firefox,webkit').split(',');
mkdirSync(OUT, { recursive: true });
const srv = await serveSite(), results = [];
const ok = (name, detail) => { results.push({ name, ok: true, detail }); console.log('pass', name, detail ? JSON.stringify(detail) : ''); };
const bad = (name, e) => { results.push({ name, ok: false, detail: String(e.message || e) }); console.log('FAIL', name, e.message || e); process.exitCode = 1; };
const must = (c, s) => { if (!c) throw new Error(s); };
// the first row of the game's menu as its font draws it cannot be read from the page: the worker's own language word,
// the table's file requests and the page's texts are
const chosenState = (page) => page.evaluate(() => ({ lang: document.documentElement.lang, saved: JSON.parse(localStorage.getItem('kao-recomp:settings') || '{}').language, start: !!document.getElementById('start') }));
async function open(b, o = {}) {
  const c = await b.newContext({ viewport: { width: 1280, height: 720 }, ...o });
  const page = await c.newPage(), errors = [];
  page.on('pageerror', (e) => errors.push(e.message));
  page.on('console', (m) => { if (m.type() === 'error' || /crash|MessageBox/.test(m.text())) errors.push(m.text()); });
  await fakePad(page);
  await page.goto(srv.url);
  await page.waitForSelector('#start.art', { timeout: 20000 });
  return { c, page, errors };
}
const toMenu = async (page) => {
  await until(page, (s) => s.frames > 5, 60000, 'first picture');
  for (let k = 0; k < 40; k++) { const s = await until(page, () => true, 1000, 'state'); if (s.menu) return; if (s.phase) { await page.keyboard.press('KeyE'); } await sleep(700); }
  throw new Error('no menu');
};

const lanes = [];
for (const name of BROWSERS) lanes.push((async () => {
  const b = await launchBrowser(name);
  // each language by another means; all of them in Chromium, a sample elsewhere
  const ways = { ENG: 'mouse', NEE: 'keyboard', DE: 'touch', FR: 'controller', ES: 'mouse', ITA: 'keyboard', PL: 'touch' };
  const langs = name === 'chromium' ? Object.keys(ways) : ['NEE', 'FR', 'PL'];
  await Promise.all(langs.map(async (lang) => {
    const way = ways[lang], id = `${name} ${lang} ${way}`;
    try {
      const touch = way === 'touch' && name !== 'firefox';
      const { c, page, errors } = await open(b, { locale: 'en-GB', hasTouch: touch });
      const before = await page.evaluate(() => performance.getEntriesByType('resource').map((r) => r.name).filter((n) => /kao-data|\/game\//.test(n)));
      must(!before.length, 'game files before the choice: ' + before);
      const q = `.ch-oval[data-lang=${lang}]`;
      must(await page.getAttribute(q, 'aria-label') === LANGS[lang].name, 'label');
      must(await page.getAttribute(q, 'lang') === LANGS[lang].tag, 'lang');
      if (way === 'mouse') { await page.hover(q); must(await page.evaluate((s) => document.querySelector(s).classList.contains('lit'), q), 'hover does not light'); await page.click(q); }
      else if (way === 'touch') { if (touch) await page.tap(q); else await page.click(q); }
      else {
        const path = { NEE: ['ArrowDown'], FR: ['ArrowRight'], ITA: ['ArrowRight', 'ArrowDown', 'ArrowDown'] }[lang];
        await sleep(way === 'controller' ? 800 : 0);   // a button counts once the page has seen it up
        for (const k of path) { if (way === 'keyboard') await page.keyboard.press(k); else await page.evaluate((i) => window.__pad(i), { ArrowRight: 15, ArrowDown: 13 }[k]); await sleep(150); }
        const at = await page.evaluate(() => document.activeElement.dataset.lang);
        must(at === lang, `focus at ${at}`);
        if (way === 'keyboard') await page.keyboard.press('Enter'); else await page.evaluate(() => window.__pad(0));
      }
      await toMenu(page);
      const s = await chosenState(page);
      must(!s.start && s.saved === lang && s.lang === LANGS[lang].tag, JSON.stringify(s));
      await sleep(400);
      await page.screenshot({ path: join(OUT, `menu-${name}-${lang}.png`) });
      if (lang === 'NEE') {
        // live: another language and back in the settings, in the running game
        for (const to of ['PL', 'ES', 'NEE']) {
          await page.click('#options-open');
          await page.selectOption('#options-form [name=language]', to);
          await page.click('#options-close');
          await sleep(700);
          must((await chosenState(page)).lang === LANGS[to].tag, 'page text ' + to);
          await page.screenshot({ path: join(OUT, `live-${name}-${to}.png`) });
        }
        await page.reload(); await page.waitForSelector('#start.art');
        must(await page.evaluate(() => document.activeElement.dataset.lang) === 'NEE', 'the last choice has no focus');
      }
      must(!errors.length, errors.join(' | '));
      ok(id);
      await c.close();
    } catch (e) { bad(id, e); }
  }));
  if (name === 'chromium') {
    const views = [['desktop', 1280, 720, 1, false], ['phone-landscape', 800, 360, 2, true], ['phone-portrait', 390, 844, 2, true], ['small-portrait', 320, 568, 2, true], ['tablet', 820, 1100, 1, true]];
    await Promise.all(views.map(async ([n, width, height, deviceScaleFactor, hasTouch]) => {
      try {
        const { c, page } = await open(b, { viewport: { width, height }, deviceScaleFactor, hasTouch, isMobile: hasTouch, locale: 'nl-NL' });
        const boxes = await page.$$eval('.ch-oval', (l) => l.map((e) => { const r = e.getBoundingClientRect(); return [r.left, r.top, r.right, r.bottom, r.width, r.height].map(Math.round); }));
        for (const r of boxes) must(r[0] >= 0 && r[1] >= 0 && r[2] <= width && r[3] <= height && r[5] >= 40, `oval ${r}`);
        await sleep(400);
        await page.screenshot({ path: join(OUT, `chooser-${n}.png`) });
        if (n === 'desktop') { const q = await page.$('.ch-oval[data-lang=ES]'); const r = await q.boundingBox(); await page.mouse.move(r.x + 40, r.y + r.height / 2); await sleep(300); await page.mouse.down(); await page.screenshot({ path: join(OUT, 'chooser-pressed.png') }); await page.mouse.up(); await sleep(130); await page.screenshot({ path: join(OUT, 'chooser-punch.png') }); }
        ok('layout ' + n); await c.close();
      } catch (e) { bad('layout ' + n, e); }
    }));
  }
  await b.close();
})().catch((e) => bad(name, e)));
await Promise.all(lanes);
srv.stop();
writeFileSync(join(OUT, 'results.json'), JSON.stringify(results, null, 1));
console.log(`${results.filter((r) => r.ok).length} of ${results.length} passed`);
process.exit();
