// What the browser checks of tools/recomp share: the packaged site on a local port, Playwright's browsers (Chromium: the
// host's own, as tools/parity/browser-cases.mjs runs it), the page's state words and a controller to press.
import { spawn, spawnSync } from 'node:child_process';
import { existsSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
export const ROOT = resolve(dirname(fileURLToPath(import.meta.url)), '../..');
export const sleep = (ms) => new Promise((r) => setTimeout(r, ms));

export async function serveSite({ port = 0, dir, prefix = '/kao-recomp/', script = 'tools/recomp/serve-site.mjs', args = [] } = {}) {
  const n = port || 20000 + Math.floor(Math.random() * 20000);
  const p = spawn(process.execPath, [join(ROOT, script), '--port', String(n), '--prefix', prefix, ...(dir ? ['--dir', dir] : []), ...args], { stdio: ['ignore', 'pipe', 'inherit'] });
  await new Promise((res, rej) => { p.stdout.once('data', res); p.once('exit', () => rej(new Error('the server ended'))); });
  const stop = () => p.kill();
  process.on('exit', stop);
  return { url: `http://127.0.0.1:${n}${prefix}`, stop };
}

export async function launchBrowser(name = 'chromium', { headless = true, args = [] } = {}) {
  const pw = await import(join(ROOT, 'node_modules/playwright/index.mjs'));
  if (name !== 'chromium') return pw[name].launch({ headless, ...(name === 'firefox' ? { firefoxUserPrefs: { 'media.autoplay.default': 0, 'media.autoplay.blocking_policy': 0 } } : {}) });
  const flags = ['--use-angle=vulkan', '--enable-features=Vulkan', '--autoplay-policy=no-user-gesture-required', ...args];
  if (existsSync('/run/.containerenv') && existsSync('/run/host/usr/lib64/chromium-browser')) {
    const dir = join(ROOT, '.local/parity/chromium'), wrap = join(dir, 'run.sh');
    if (!existsSync(wrap)) spawnSync('sh', [join(ROOT, 'tools/parity/chromium-wrap.sh'), dir], { stdio: 'inherit' });
    return pw.chromium.launch({ headless, executablePath: wrap, args: ['--no-sandbox', '--no-zygote', `--browser-subprocess-path=${wrap}`, ...flags] });
  }
  const system = '/usr/bin/chromium-browser';
  return pw.chromium.launch({ headless, args: flags, ...(existsSync(system) ? { executablePath: system } : {}) });
}

/** The words the game thread shares with the page (recomp/web/shared.js CTRL). */
export const state = (page) => page.evaluate(() => {
  const c = window.__kao && window.__kao.ctrl;
  if (!c) return null;
  const scene = new TextDecoder().decode(new Uint8Array(new Int32Array([c[19], c[20]]).buffer)).replace(/\0.*$/s, '');
  return { frames: c[0], phase: c[5], menu: c[6], play: c[8], map: c[13], mode: c[16], mapSel: c[17], row: c[18], hz: c[24], scene, status: document.getElementById('status').textContent };
});
export async function until(page, f, ms, what) {
  const t = Date.now();
  for (;;) {
    const s = await state(page).catch(() => null);
    if (s && f(s)) return s;
    if (Date.now() - t > ms) throw new Error(`timeout (${ms / 1000} s): ${what} ${JSON.stringify(s)}`);
    await sleep(100);
  }
}

/** A simulated controller (standard mapping): __pad(button, ms) presses it, __padState changes it, __rumbles lists the
 *  vibration commands it was sent. */
export const fakePad = (page) => page.addInitScript(() => {
  const mk = (index) => ({ index, id: 'Simulated controller', connected: true, mapping: 'standard', timestamp: 0, axes: [0, 0, 0, 0], buttons: Array.from({ length: 17 }, () => ({ pressed: false, value: 0 })),
    vibrationActuator: { playEffect(type, p) { window.__rumbles.push({ t: performance.now(), pad: index, type, ...p }); return Promise.resolve('complete'); }, reset() { window.__rumbles.push({ t: performance.now(), pad: index, reset: true }); return Promise.resolve('complete'); } } });
  window.__rumbles = [];
  const pads = window.__pads = [mk(0), null, null, null];
  window.__newPad = mk;
  navigator.getGamepads = () => pads;
  window.__pad = async (b, ms = 120) => { pads[0].buttons[b] = { pressed: true, value: 1 }; await new Promise((r) => setTimeout(r, ms)); pads[0].buttons[b] = { pressed: false, value: 0 }; };
});

/** From the chooser to the game's main menu: a language, then E at every logo and film. */
export async function toMenu(page, lang, { hold = 0 } = {}) {   // hold: 2.2.0 and earlier skip a film by holding E
  if (lang) { await page.waitForSelector('#start'); await page.click(`.ch-oval[data-lang=${lang}]`); }
  await until(page, (s) => s.frames > 5, 90000, 'first picture');
  for (let k = 0; k < 90; k++) {
    const s = await state(page);
    if (s && s.menu) return s;
    if (s && s.phase) { if (hold) await key(page, 'KeyE', hold, 100); else await page.keyboard.press('KeyE'); }
    await sleep(600);
  }
  throw new Error('no menu: ' + JSON.stringify(await state(page)));
}
export async function key(page, code, hold = 120, after = 500) { await page.keyboard.down(code); await sleep(hold); await page.keyboard.up(code); await sleep(after); }
/** The menu's row by the arrows, then Enter. */
export async function pick(page, row) {
  for (let n = 0; n < 12; n++) { const r = (await state(page)).row; if (r === row) break; await key(page, r < row ? 'ArrowDown' : 'ArrowUp', 100, 300); }
  await key(page, 'Enter', 120, 900);
}
export async function newGame(page) {
  // Start Game, then the difficulty (Normal), both row 1; once more while a menu is still up (a slow machine can miss
  // a short press, as the original does)
  await pick(page, 1); await pick(page, 1);
  for (let k = 0; k < 4 && await until(page, (q) => q.menu === 0, 5000, 'the menu closed').then(() => false, () => true); k++) await pick(page, 1);
  const s = await until(page, (q) => q.play === 1 && q.menu === 0, 120000, 'level 1');
  await sleep(2500);
  return s;
}
