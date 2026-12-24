#!/usr/bin/env node
// The page's own functions in a real browser (PD205, PD206, PD210, PD211): skipping, F9, the settings in every language,
// the FPS counter, the pace on displays of 30 to 240 Hz and the controller's vibration.
// Usage: node tools/recomp/check-page.mjs [--browser chromium|firefox|webkit] [--cases a,b] [--json out]   (needs dist/site)
import { readFileSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { ROOT, fakePad, key, launchBrowser, newGame, pick, serveSite, sleep, state, toMenu, until } from './browser-kit.mjs';
import { LANGS, textKeys } from '../../recomp/web/text.js';

const arg = (k, d) => { const i = process.argv.indexOf('--' + k); return i > 0 ? process.argv[i + 1] : d; };
const NAME = arg('browser', 'chromium');
const LEVELS = JSON.parse(readFileSync(join(ROOT, 'tools/parity/progression.json'), 'utf8')).levels;
const must = (c, s) => { if (!c) throw new Error(typeof s === 'string' ? s : JSON.stringify(s)); };
const srv = await serveSite(), browser = await launchBrowser(NAME);
// the pictures of a headless browser are shown 60 times a second unless its limiter is off (Chromium only)
const fast = NAME === 'chromium' ? await launchBrowser(NAME, { args: ['--disable-frame-rate-limit', '--disable-gpu-vsync'] }) : null;
async function open(o = {}, { settings, seen = false, init, unlimited = false } = {}) {
  const c = await (unlimited ? fast : browser).newContext({ viewport: { width: 1280, height: 720 }, locale: 'en-GB', ...o }), page = await c.newPage();
  page.errors = [];
  page.on('pageerror', (e) => page.errors.push(e.message));
  page.on('console', (m) => { if (/crash|MessageBox/.test(m.text())) page.errors.push(m.text()); });
  await fakePad(page);
  await page.addInitScript(([s, l]) => { if (s && !localStorage.getItem('kao-recomp:settings')) localStorage.setItem('kao-recomp:settings', JSON.stringify(s)); if (l) localStorage.setItem('kao-recomp:logos-seen', '1'); }, [settings, seen]);
  if (init) await page.addInitScript(init.fn, init.arg);
  await page.goto(srv.url);
  return page;
}
// Escape leaves a browser's full screen before it reaches the page
const windowed = (page) => page.evaluate(() => document.fullscreenElement && document.exitFullscreen()).then(() => sleep(300));
const start = async (page, lang = 'ENG') => { await page.waitForSelector('#start'); await page.click(`.ch-oval[data-lang=${lang}]`); };
const vis = (page, q) => page.evaluate((s) => { const e = document.querySelector(s); if (!e) return false; const r = e.getBoundingClientRect(); return getComputedStyle(e).visibility !== 'hidden' && r.width > 0 && r.height > 0; }, q);

const CASES = {};
// each way to skip: the logos, then the film, each by its own single press; nothing of the press reaches the menu after
const WAYS = {
  E: async (p) => { await p.keyboard.press('KeyE', { delay: 60 }); },
  square: (p) => p.evaluate(() => window.__pad(2)),
  tap: (p) => (p.touchy ? p.tap('#screen', { position: { x: 640, y: 400 } }) : p.mouse.click(640, 400)),
  button: (p) => p.click('#skip-button'),
};
// PD213: a press that comes and goes while the game is busy with one frame (here: held still) still counts once
CASES.short = async () => {
  const page = await open();
  await toMenu(page, 'ENG'); await sleep(1000);
  const hold = (v) => page.evaluate((x) => { const c = window.__kao.ctrl; Atomics.store(c, 2, x); Atomics.notify(c, 0); }, v);   // CTRL.PAUSED
  const busy = async (press) => { await hold(1); await sleep(300); await press(); await sleep(300); await hold(0); await sleep(1200); };
  const row = async () => (await state(page)).row, r0 = await row(), out = {};
  await busy(() => page.keyboard.press('ArrowDown', { delay: 30 })); out.keyboard = await row();
  must(out.keyboard === r0 + 1 || out.keyboard === r0 + 2, `keyboard: row ${r0} > ${out.keyboard}`);
  await busy(() => page.evaluate(() => window.__pad(12, 60))); out.pad = await row();
  must(out.pad === r0, `controller: row ${out.keyboard} > ${out.pad}`);
  while (await row() > 1) await key(page, 'ArrowUp', 100, 300);
  while (await row() < 1) await key(page, 'ArrowDown', 100, 300);
  // Jump on New Game, down and up in one go; then one ordinary Enter must start the level from the difficulty page
  await busy(() => page.evaluate(() => { const b = document.querySelector('#touch [data-button="0"]'); for (const t of ['pointerdown', 'pointerup']) b.dispatchEvent(new PointerEvent(t, { pointerId: 7, bubbles: true, cancelable: true })); }));
  await key(page, 'Enter', 120, 900);
  await until(page, (q) => q.play === 1 && q.menu === 0, 60000, 'touch: the level after Jump and one Enter');
  return { page, ...out };
};
const skipCase = (way, mode) => async () => {
  const touchy = way === 'tap' && NAME !== 'firefox';
  const page = await open(touchy ? { hasTouch: true } : {}, { settings: mode === 'off' ? { skipButton: false } : null });
  page.touchy = touchy;
  await start(page);
  await until(page, (s) => s.phase === 1 && s.frames > 5, 60000, 'the logos');
  if (mode === 'F9') await page.keyboard.press('F9');
  const shown = await vis(page, '#skip');
  must(shown === !mode, `the button is ${shown ? 'shown' : 'hidden'} (${mode || 'default'})`);
  await sleep(300);
  const t0 = Date.now();
  await WAYS[way](page);
  await until(page, (s) => s.phase === 2, 15000, 'the intro after the logos');
  const logos = Date.now() - t0;
  await sleep(1500);
  must((await state(page)).phase === 2, 'the press that skipped the logos skipped the intro too');
  if (mode === 'F9') must(!(await vis(page, '#skip')), 'F9: the button came back with the next film');
  const t1 = Date.now(), input = await page.evaluate(() => Atomics.load(window.__kao.ctrl, 12));
  await WAYS[way](page);
  await until(page, (s) => s.menu === 1, 15000, 'the menu after the intro');
  const film = Date.now() - t1;
  must(!(await vis(page, '#skip')), 'the button stays after the film');
  if (mode === 'F9') { await page.keyboard.press('F9'); must(!(await vis(page, '#skip')) && await vis(page, '#options-open'), 'F9 back: a skip button for an ended film, or no ⚙'); }
  await sleep(1000);
  const s = await state(page), clicks = await page.evaluate(() => Atomics.load(window.__kao.ctrl, 12));
  must(s.menu === 1 && s.play === 0 && clicks === input, { reachedMenu: s, clicks });
  return { page, logosMs: logos, filmMs: film };
};
for (const w of Object.keys(WAYS)) CASES['skip-' + w] = skipCase(w);
for (const w of ['E', 'square', 'tap']) { CASES[`skip-${w}-off`] = skipCase(w, 'off'); CASES[`skip-${w}-F9`] = skipCase(w, 'F9'); }
CASES['skip-held'] = async () => {   // a key and a controller button held down through both
  const page = await open();
  await start(page);
  await until(page, (s) => s.phase === 1 && s.frames > 5, 60000, 'the logos');
  await page.keyboard.down('KeyE');
  await until(page, (s) => s.phase === 2, 15000, 'the intro');
  for (let k = 0; k < 10; k++) { await page.keyboard.down('KeyE'); await sleep(200); }   // the key's repeats
  must((await state(page)).phase === 2, 'a held E skipped the intro');
  await page.keyboard.up('KeyE');
  const p = page.evaluate(() => window.__pad(2, 2500));
  await until(page, (s) => s.menu === 1, 15000, 'the menu');
  await sleep(1200);
  const punch = await page.evaluate(() => Atomics.load(window.__kao.input, 0x11));   // Control, the punch: Square's key
  must(!punch, 'the held Square is a punch in the game');
  await p;
  return { page };
};

CASES.overlays = async () => {
  const page = await open({ hasTouch: true, viewport: { width: 844, height: 390 } }, { settings: { fps: true, touch: 'on' }, seen: true });
  await toMenu(page, 'NEE'); await newGame(page); await windowed(page);
  const all = ['#touch .tc-jump', '#fps'], out = {};
  for (const q of all) must(await vis(page, q), q + ' is not shown');
  const clear = await page.evaluate(() => { const f = document.getElementById('fps').getBoundingClientRect(); return [...document.querySelectorAll('#touch button, #touch .tc-stick')].filter((e) => { const r = e.getBoundingClientRect(); return r.width && r.left < f.right && f.left < r.right && r.top < f.bottom && f.top < r.bottom; }).map((e) => e.className); });
  must(!clear.length, 'the FPS counter covers ' + clear);
  out.fps = await page.textContent('#fps');
  must(/^\d+ FPS$/.test(out.fps), out.fps);
  const before = await page.evaluate(() => localStorage.getItem('kao-recomp:settings'));
  await page.keyboard.down('F9'); await sleep(200); await page.keyboard.down('F9'); await page.keyboard.down('F9');   // held: once
  const inGame = await page.evaluate(() => [Atomics.load(window.__kao.input, 0x78), Atomics.load(window.__kao.input, 256 + 0x43)]);
  await page.keyboard.up('F9');
  must(!inGame[0] && !inGame[1], 'F9 reached the game');
  for (const q of all) must(!(await vis(page, q)), q + ' is shown with F9');
  must(await page.evaluate(() => !document.elementFromPoint(780, 330)?.closest('#touch')), 'a hidden button still takes the touch');
  await page.setViewportSize({ width: 390, height: 844 }); await sleep(1200);
  await key(page, 'Escape'); await until(page, (s) => s.menu === 1, 8000, 'the pause menu');
  for (const q of [...all, '#options-open']) must(!(await vis(page, q)), q + ' came back with a resize or a menu');
  await page.keyboard.press('F9');
  for (const q of [...all, '#options-open']) must(await vis(page, q), q + ' is not back');
  must(before === await page.evaluate(() => localStorage.getItem('kao-recomp:settings')), 'F9 changed a setting');
  // back without a keyboard: three fingers, or Select + Start; a second time opens the settings
  const pad = () => page.evaluate(() => { window.__pad(8); return window.__pad(9); });
  await page.keyboard.press('F9'); await pad(); await sleep(300);
  must(await vis(page, '#options-open') && !(await vis(page, '#options')), 'Select + Start does not bring the buttons back');
  await pad(); await sleep(400);
  must(await vis(page, '#options'), 'Select + Start does not open the settings');
  await page.evaluate(() => window.__pad(1)); await sleep(300);
  must(!(await vis(page, '#options')), 'B does not close the settings');
  if (NAME === 'chromium') {
    const cdp = await page.context().newCDPSession(page), three = async () => { await cdp.send('Input.dispatchTouchEvent', { type: 'touchStart', touchPoints: [[100, 400], [200, 400], [300, 400]].map(([x, y], id) => ({ x, y, id })) }); await cdp.send('Input.dispatchTouchEvent', { type: 'touchEnd', touchPoints: [] }); await sleep(400); };
    await page.keyboard.press('F9'); await three();
    must(await vis(page, '#options-open'), 'three fingers do not bring the buttons back');
    await three(); must(await vis(page, '#options'), 'three fingers do not open the settings');
    // F9 with the settings open closes them; the focus goes back to the game
    await page.keyboard.press('F9'); await sleep(300);
    must(!(await vis(page, '#options')) && await page.evaluate(() => document.activeElement === document.body), 'F9 with the settings open');
    await page.keyboard.press('F9');
  }
  const s = await state(page); must(s.play === 1, 'the level is gone');
  return { page, ...out };
};

CASES.settings = async () => {
  const page = await open({}, { seen: true });
  for (const [k, row] of textKeys()) must(row.length === 7 && row.every(Boolean), 'not seven texts: ' + k);
  await toMenu(page, 'ENG'); await newGame(page); await windowed(page);
  const at = (await state(page)).scene;
  await page.keyboard.press('F10');
  const seen = {};
  for (const l of Object.keys(LANGS)) {
    await page.selectOption('#options-form [name=language]', l); await sleep(120);
    seen[l] = await page.evaluate(() => ({ h: document.querySelector('#options h2').textContent, info: document.getElementById('picture-info').textContent, all: [...document.querySelectorAll('#options [data-text]')].map((e) => e.textContent), wide: document.getElementById('options').scrollWidth - document.getElementById('options').clientWidth }));
    must(seen[l].all.every(Boolean), l + ': an empty label'); must(seen[l].wide <= 0, l + ': the dialog scrolls sideways');
  }
  must(new Set(Object.values(seen).map((s) => s.all.join())).size === 7, 'languages alike');
  // each switch at once and kept
  const set = (n, v) => page.evaluate(([n, v]) => { const f = document.querySelector(`#options-form [name=${n}]`); if (f.type === 'checkbox') f.checked = v; else f.value = v; f.dispatchEvent(new Event('input', { bubbles: true })); }, [n, v]);
  await set('fps', true); await sleep(200); must(await vis(page, '#fps') || await page.evaluate(() => !document.getElementById('fps').hidden), 'FPS counter');
  await set('skipButton', false); await set('vibration', false); await set('fps', false);
  must(await page.evaluate(() => document.getElementById('fps').hidden), 'the counter stays');
  await set('fps', true);
  await page.click('#options-close');
  await until(page, (s) => s.play === 1, 3000, 'the level'); must((await state(page)).scene === at, 'another scene');
  await page.reload(); await page.waitForSelector('#start.art');
  const kept = await page.evaluate(() => JSON.parse(localStorage.getItem('kao-recomp:settings')));
  must(kept.language === 'PL' && kept.skipButton === false && kept.fps === true && kept.vibration === false, kept);
  return { page, titles: Object.values(seen).map((s) => s.h), info: seen.NEE.info };
};

// the pace on a display of another rate: the page's animation clock replaced by a timer of that rate (simulated)
for (const hz of fast ? [30, 60, 90, 120, 144] : [30, 60]) CASES['rate-' + hz] = async () => {
  const page = await open({ viewport: { width: 640, height: 480 } }, { seen: true, settings: { fps: true }, unlimited: hz > 60, init: hz === 60 ? null : { arg: hz, fn: (rate) => {
    let id = 0, next = performance.now(); const jobs = new Map(), ch = new MessageChannel();
    ch.port1.onmessage = () => { const now = performance.now(); if (now >= next) { next = Math.max(next + 1000 / rate, now - 50); const run = [...jobs.values()]; jobs.clear(); for (const f of run) f(now); } if (jobs.size) (next - now > 5 ? setTimeout(() => ch.port2.postMessage(0), 1) : ch.port2.postMessage(0)); };
    window.requestAnimationFrame = (f) => { jobs.set(++id, f); if (jobs.size === 1) ch.port2.postMessage(0); return id; };
    window.cancelAnimationFrame = (k) => jobs.delete(k);
  } } });
  await toMenu(page, 'ENG'); await newGame(page); await windowed(page);
  const a = await state(page), t0 = await page.evaluate(() => performance.now());
  await page.keyboard.down('ArrowUp'); await sleep(4000); await page.keyboard.up('ArrowUp');
  const b = await state(page), t1 = await page.evaluate(() => performance.now()), fps = ((b.frames - a.frames) * 1000) / (t1 - t0);
  const want = Math.min(hz, 125), counter = parseInt(await page.textContent('#fps'), 10);
  const r = { page, measuredHz: b.hz / 10, fps: +fps.toFixed(1), counter };
  must(fps > want * 0.9 && fps < want * 1.06, `${fps.toFixed(1)} pictures a second on ${hz} Hz (${b.hz / 10} measured)`);
  must(Math.abs(counter - fps) < want * 0.12, 'the counter shows ' + counter);
  return r;
};

CASES.vibration = async () => {
  const page = await open({}, { seen: true });
  await toMenu(page, 'ENG'); await newGame(page); await windowed(page);
  const rum = () => page.evaluate(() => window.__rumbles.splice(0));
  must(!(await rum()).length, 'vibration in the menus');
  const quiet = async () => { await key(page, 'Space'); await key(page, 'ControlLeft'); await sleep(500); return rum(); };
  must(!(await quiet()).length, 'a jump or a punch in the air vibrates');
  const pulse = (o = {}) => page.evaluate((q) => window.__kao.vibration.play({ event: 'hurt', strength: 5 / 7, hz: 15, ms: 333, ...q }), o);
  await pulse(); let r = await rum();
  must(r.length === 1 && Math.abs(r[0].strongMagnitude - 5 / 7) < 0.01 && r[0].duration === 333, r);
  await sleep(500); await pulse(); must((await rum()).length === 1, 'a second hit');
  // the pause menu ends an effect that runs, and nothing starts under it
  await sleep(500); await pulse({ event: 'beam-held', ms: 5000 }); await rum(); await key(page, 'Escape', 120, 700);
  r = await rum(); must(r.length === 1 && r[0].reset, { pause: r });
  await pulse(); must(!(await rum()).length, 'vibration in the pause menu');
  await key(page, 'Escape', 120, 700); must(!(await rum()).length, 'an old effect came back after the pause');
  await until(page, (s) => s.menu === 0, 5000, 'play');
  // focus lost, the pad taken away, another pad
  await pulse({ event: 'beam-held', ms: 5000 }); await rum(); await page.evaluate(() => window.dispatchEvent(new Event('blur')));
  r = await rum(); must(r.some((x) => x.reset), { blur: r });
  await until(page, (s) => s.menu === 1, 5000, 'the pause of a lost focus'); await sleep(500); await key(page, 'Escape', 120, 900); await until(page, (s) => s.menu === 0, 5000, 'play again');
  await page.evaluate(() => { window.__old = window.__pads[0]; window.__pads[0] = null; }); await pulse(); must(!(await rum()).length, 'no pad');
  await page.evaluate(() => { window.__pads[1] = window.__newPad(1); }); await pulse(); r = await rum(); must(r.length === 1 && r[0].pad === 1, { other: r });
  await sleep(500);
  // the setting: off nothing, on the test pulse
  const box = (v) => page.evaluate((v) => { const f = document.querySelector('#options-form [name=vibration]'); f.checked = v; f.dispatchEvent(new Event('input', { bubbles: true })); }, v);
  await box(false); await rum(); await pulse(); must(!(await rum()).length, 'vibrates while switched off');
  await box(true); r = await rum(); must(r.length === 1 && r[0].duration === 500, { test: r });
  // a pad without vibration
  await sleep(700); await page.evaluate(() => { window.__pads[1].vibrationActuator = undefined; }); await pulse(); must((await state(page)).play === 1, 'play');
  return { page };
};
// the game itself: the hovercraft's level through the original's AllLevels code, its engine on the controller
CASES['vibration-game'] = async () => {
  const page = await open({}, { seen: true });
  await toMenu(page, 'ENG'); await newGame(page); await windowed(page);
  await key(page, 'Escape', 120, 900); await pick(page, 1);
  await until(page, (s) => s.map === 1 && s.menu === 0, 30000, 'the map'); await sleep(1500);
  await page.keyboard.down('Space'); await sleep(150);
  for (const k of ['ArrowUp', 'ArrowDown', 'ArrowRight', 'ArrowLeft', 'ArrowUp', 'ShiftLeft']) await key(page, k, 90, 120);
  await page.keyboard.up('Space'); await sleep(400);
  const keyOf = { left: 'ArrowLeft', right: 'ArrowRight', up: 'ArrowUp', down: 'ArrowDown' };   // the map's own neighbours
  for (let n = 0; n < 60; n++) {
    const from = (await state(page)).mapSel;
    if (from === 21) break;
    const prev = new Map([[from, null]]), q = [from];
    while (q.length) { const at = q.shift(); for (const [d, to] of Object.entries(LEVELS[at].neighbors)) if (!prev.has(to)) { prev.set(to, [at, d]); q.push(to); } }
    let step = 21; while (prev.get(step)[0] !== from) step = prev.get(step)[0];
    await key(page, keyOf[prev.get(step)[1]], 80, 350);
  }
  must((await state(page)).mapSel === 21, 'the map stays at ' + (await state(page)).mapSel);
  await page.evaluate(() => window.__rumbles.splice(0));
  await key(page, 'Enter'); await until(page, (s) => s.play === 1 && s.map === 0 && s.scene === LEVELS[21].scene, 40000, 'the hovercraft level');
  const events = () => page.evaluate(() => window.__kao.vibration.log.map((e) => e.event || 'stop'));
  await page.keyboard.down('ArrowUp');
  for (let k = 0; k < 25 && !(await events()).includes('hovercraft'); k++) { await key(page, ['ArrowLeft', 'Space', 'ArrowRight', 'ControlLeft'][k % 4], 300, 600); }
  await page.keyboard.up('ArrowUp');
  const log = await events(), sent = await page.evaluate(() => window.__rumbles.length);
  must(log.includes('hovercraft'), log);
  return { page, events: [...new Set(log)], commands: sent };
};

const names = arg('cases', '').split(',').filter(Boolean), list = names.length ? names : Object.keys(CASES);
const results = [];
// the pace is measured with little beside it
const run = async (n) => {
  let r;
  try { const { page, ...detail } = await CASES[n](); must(!page.errors.length, page.errors.join(' | ')); r = { case: n, ok: true, ...detail }; await page.context().close(); } catch (e) { r = { case: n, ok: false, error: String(e.message || e).split('\n')[0] }; process.exitCode = 1; }
  results.push(r); console.log(r.ok ? 'pass' : 'FAIL', n, JSON.stringify({ ...r, case: undefined, ok: undefined }));
};
const lanes = async (l, k) => { const q = [...l]; await Promise.all(Array.from({ length: k }, async () => { while (q.length) await run(q.shift()); })); };
await lanes(list.filter((n) => !/^rate/.test(n)), 9);
await lanes(list.filter((n) => /^rate/.test(n)), 3);
await browser.close(); await fast?.close(); srv.stop();
const out = arg('json'); if (out) writeFileSync(out, JSON.stringify({ browser: NAME, results }, null, 1));
console.log(`${NAME}: ${results.filter((r) => r.ok).length} of ${results.length} passed`);
process.exit();
