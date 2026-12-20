// The page of the recompiled game: the canvas (recomp/render/gl-renderer.js draws every frame the game worker sends),
// the keyboard into shared memory, the sound (audio.js). Needs a cross-origin isolated page (SharedArrayBuffer).
import { GLRenderer } from '../render/gl-renderer.js';
import { createAudioSink } from './audio.js';
import { CTRL, IN, SRC, setKeyBits, tapKey } from './shared.js';
import { startGamepad } from './gamepad.js';
import { startTouch } from './touch.js';
import { startPakFetcher } from './pak.js';
import { fetchRetry } from './net.js';
import { KEYS } from './keys.js';
import { startSkip } from './skip.js';
import { loadSettings, pictureOf, wideMode } from './settings.js';
import { startOptions } from './options.js';

const canvas = document.getElementById('screen');
const status = document.getElementById('status');
const say = (s) => { status.textContent = s; };
const params = new URLSearchParams(location.search);

if (!self.crossOriginIsolated) say('This page needs cross-origin isolation (COOP/COEP headers) for SharedArrayBuffer.');

const ctrl = new Int32Array(new SharedArrayBuffer(CTRL.SIZE * 4));
const input = new Int32Array(new SharedArrayBuffer(IN.SIZE * 4));
let renderer = null;
const sink = createAudioSink();

function resize() {
  const dpr = window.devicePixelRatio || 1;   // PD204: Auto at 1× is the viewport times the device pixel ratio
  canvas.width = Math.round(canvas.clientWidth * dpr);
  canvas.height = Math.round(canvas.clientHeight * dpr);
  if (renderer) renderer.show();   // the framebuffer follows the new size at the next frame (gl-renderer.js plan)
  hudLines();
  sendMode();
}
// PD202: the mode of the page's shape (a window made larger or smaller, a screen turned, the Options' picture shape)
// for the worker, which changes the game's mode to it while it runs; ?mode= keeps the one given
let responsive = false;
function sendMode() {
  if (!responsive) return;
  const [w, h] = wideMode(settings, canvas.clientWidth - touchBars(), canvas.clientHeight) || [640, 480];
  Atomics.store(ctrl, CTRL.MODE, (w << 16) | h);
}
window.addEventListener('resize', resize);

const settings = loadSettings();
let options = null;
const setKey = (e, down) => {
  if (down && options && options.isOpen()) return;   // keys belong to the Options dialog while it is open
  const k = KEYS[e.code];
  if (!k) return;
  e.preventDefault();
  setKeyBits(input, k, SRC.KEYBOARD, down);
};
window.addEventListener('keydown', (e) => { if (!e.repeat) setKey(e, true); });
window.addEventListener('keyup', (e) => setKey(e, false));
window.addEventListener('blur', () => { for (let k = 0; k < 512; k++) Atomics.and(input, k, ~(SRC.KEYBOARD | SRC.TOUCH)); });
const pollGamepad = startGamepad(input, ctrl, () => !!(options && options.isOpen()));
const touchRoot = document.getElementById('touch');
// PD200: in a tall picture (a phone held upright) the HUD's top row keeps below the touch buttons' row and its bottom
// group above the stick, the pad and the buttons above the stick (PD201), as the other ports' portrait layout; without
// them at the picture's edges
function hudLines() {
  const r = canvas.getBoundingClientRect();
  let top = 0, bottom = 1;
  if (touchRoot.classList.contains('on') && r.height > r.width * 0.75 + 1) {
    const row = touchRoot.querySelector('.tc-row').getBoundingClientRect();
    const low = Math.min(...['.tc-stick', '.tc-pad', '.tc-near:not(:empty)'].map((q) => touchRoot.querySelector(q)).filter(Boolean).map((e) => e.getBoundingClientRect().top));
    top = Math.max(0, (row.bottom + 6 - r.top) / r.height);
    bottom = Math.min(1, (low - 6 - r.top) / r.height);
  }
  Atomics.store(ctrl, CTRL.HUDTOP, Math.round(top * 10000));
  Atomics.store(ctrl, CTRL.HUDBOTTOM, Math.round(bottom * 10000));
}
new MutationObserver(() => { hudLines(); sendMode(); }).observe(touchRoot, { attributes: true, attributeFilter: ['class'] });
const touch = startTouch(touchRoot);
const updateSkip = startSkip({ ctrl, input, canvas, sink, touchMode: () => touchRoot.classList.contains('on') });
// the settings in effect (PD174): at once, except the movement controls, which the game reads at its start
function apply(s) {
  sink.setVolume(s.volume);
  touch.setMode(s.touch);
  Atomics.store(ctrl, CTRL.DEADZONE, Math.round(s.deadzone * 10000));
  if (renderer) renderer.configure(pictureOf(s));
  sendMode();
}
options = startOptions({ settings, apply, listSaves: () => store.all(), picture: () => (renderer ? renderer.info() : null), onOpen: () => pauseIfPlaying() });
apply(settings);
// PD177: the pointer on the game's 640x480 layout for its menus (recomp/host/menu-pointer.js); the picture is fitted
// to the canvas at the game's shape, as gl-renderer.js show() does
const toLayout = (e) => {
  const r = canvas.getBoundingClientRect(), sc = renderer && renderer.screen;
  const a = sc && sc.w ? sc.w / sc.h : 4 / 3;
  let w = r.width, h = w / a;
  if (h > r.height) { h = r.height; w = h * a; }
  const x = (e.clientX - r.left - (r.width - w) / 2) / w, y = (e.clientY - r.top - (r.height - h) / 2) / h;
  if (x < 0 || x > 1 || y < 0 || y > 1) return false;
  Atomics.store(ctrl, CTRL.PX, Math.round(x * 640 * 16));
  Atomics.store(ctrl, CTRL.PY, Math.round(y * 480 * 16));
  return true;
};
let downAt = null;
canvas.addEventListener('pointermove', (e) => {
  if (e.pointerType === 'mouse' && Atomics.load(ctrl, CTRL.MENU) && toLayout(e)) Atomics.add(ctrl, CTRL.MOVES, 1);
});
canvas.addEventListener('pointerdown', (e) => { if (e.isPrimary && (e.pointerType !== 'mouse' || e.button === 0)) downAt = [e.clientX, e.clientY]; });
canvas.addEventListener('pointerup', (e) => {
  const d = downAt; downAt = null;
  if (!d || Math.hypot(e.clientX - d[0], e.clientY - d[1]) > 12) return;
  if (!Atomics.load(ctrl, CTRL.MENU) && !Atomics.load(ctrl, CTRL.MAP)) return;
  if (toLayout(e)) Atomics.add(ctrl, CTRL.CLICKS, 1);
});

// PD170: focus loss in play gives the game Escape, its own pause menu (not in a menu, a film or outside a level, where
// Escape means something else)
let started = false;
const pauseIfPlaying = () => {
  if (!started || !Atomics.load(ctrl, CTRL.PLAY) || Atomics.load(ctrl, CTRL.MENU) || Atomics.load(ctrl, CTRL.PHASE)) return;
  tapKey(ctrl, input, KEYS.Escape);
};
window.addEventListener('blur', pauseIfPlaying);
document.addEventListener('visibilitychange', () => {
  if (document.hidden) pauseIfPlaying();
  Atomics.store(ctrl, CTRL.PAUSED, document.hidden ? 1 : 0);
  Atomics.notify(ctrl, CTRL.FRAMES);
  if (document.hidden) sink.suspend(); else sink.resume();
});

// The game's saves (current.sav, kao1..9.sav, kao.set) in IndexedDB, one record per file name.
const store = {
  db: null,
  open() {
    if (!this.db) this.db = new Promise((resolve, reject) => {
      const r = indexedDB.open('kao-recomp', 1);
      r.onupgradeneeded = () => r.result.createObjectStore('files');
      r.onsuccess = () => resolve(r.result);
      r.onerror = () => reject(r.error);
    });
    return this.db;
  },
  async run(mode, fn) {
    const db = await this.open();
    return new Promise((resolve, reject) => {
      const tx = db.transaction('files', mode), os = tx.objectStore('files');
      const req = fn(os);
      tx.oncomplete = () => resolve(req && req.result);
      tx.onerror = () => reject(tx.error);
    });
  },
  async all() {
    const db = await this.open();
    return new Promise((resolve, reject) => {
      const out = {}, tx = db.transaction('files'), cur = tx.objectStore('files').openCursor();
      cur.onsuccess = () => { const c = cur.result; if (c) { out[c.key] = c.value; c.continue(); } };
      tx.oncomplete = () => resolve(out);
      tx.onerror = () => reject(tx.error);
    });
  },
  put(name, bytes) { return this.run('readwrite', (os) => os.put(bytes, name)); },
  remove(name) { return this.run('readwrite', (os) => os.delete(name)); },
};

// Saves of the 1.x port (the JavaScript reimplementation at /kao/, same origin): its BrowserStore keeps each slot in
// localStorage as { version: 1, data: { format: 'kao-save-v4', bytes } } under kao-port-v1:campaign:<slot>, the bytes in
// the original save format (src/game/native-save.js). Slot 0 is current.sav, 1..9 kao1..9.sav (docs/campaign-integration.md).
// Taken over once, and only into names this port has no file for; the 1.x records are left as they are.
const MIGRATED = '.migrated-1x';
async function import1x(saves) {
  if (saves[MIGRATED]) return [];
  const taken = [];
  for (let slot = 0; slot <= 9; slot++) {
    const name = slot ? `kao${slot}.sav` : 'current.sav';
    try {
      const raw = localStorage.getItem(`kao-port-v1:campaign:${slot}`);
      if (!raw || saves[name]) continue;
      const rec = JSON.parse(raw);
      const bytes = rec?.version === 1 && rec.data?.format === 'kao-save-v4' && Array.isArray(rec.data.bytes) ? rec.data.bytes : null;
      if (!bytes || !bytes.length || bytes.some((n) => !Number.isInteger(n) || n < 0 || n > 255)) continue;
      saves[name] = Uint8Array.from(bytes);
      await store.put(name, saves[name]);
      taken.push(name);
    } catch (e) { console.warn('1.x save', slot, e); }
  }
  await store.put(MIGRATED, new Date().toISOString());
  return taken;
}

// PD195: with the touch controls on a sideways screen, the picture's shape is chosen for the room between their two
// columns (recomp.html, min-aspect-ratio 16/10: stick and pad each about 180 px wide), so they sit beside the picture
const touchBars = () => (touchRoot.classList.contains('on') && matchMedia('(min-aspect-ratio: 16/10)').matches ? 360 : 0);

async function play(language) {
  document.getElementById('start').remove();
  sink.resume();
  resize();
  renderer = new GLRenderer(canvas, { scale: Number(params.get('scale')) || null, ...pictureOf(settings) });
  renderer.onContext = (lost) => say(lost ? 'The graphics were reset by the browser; waiting for them to come back…' : '');
  options.showGear(false);
  started = true;
  responsive = !params.get('mode');
  sendMode();
  // build.json (a production build, tools/recomp/package.mjs) names the folder of this build's game module; the dev
  // server has none and serves it at game/
  const site = new URL('./', location.href).href;
  // PD204: tried again while the server refuses; only a missing build.json (the dev server) means game/
  const waitNet = (st, ms) => say(`Waiting for the server (${st || 'no connection'}), trying again in ${Math.round(ms / 1000)} s…`);
  // PD204: a production page knows its own module (vite.recomp.config.js); only the dev server reads build.json
  const own = typeof __KAO_GAME__ === 'string' && __KAO_GAME__ ? __KAO_GAME__ : null;
  const build = own ? { game: own } : await fetchRetry(site + 'build.json', { cache: 'no-store' }, waitNet).then((r) => (r.ok ? r.json() : r.status === 404 ? {} : Promise.reject(new Error('build.json: ' + r.status))));
  const [files, saves] = await Promise.all([fetchRetry(site + 'kao-data/files.json', undefined, waitNet).then((r) => (r.ok ? r.json() : Promise.reject(new Error('files.json: ' + r.status)))), store.all().catch(() => ({}))]);
  say('');
  const imported = await import1x(saves).catch(() => []);
  if (imported.length) console.log('[kao] saves taken over from the 1.x port:', imported.join(', '));
  delete saves[MIGRATED];
  window.__kao = { renderer, sink, ctrl, input };
  const worker = new Worker(new URL('./worker.js', import.meta.url), { type: 'module' });
  let frames = 0, last = performance.now();
  const pak = startPakFetcher();   // PD196: kao.pak pages for the worker
  window.__kao.pak = pak.stats;   // requests, pages, waits (for checks)
  worker.onmessage = (e) => {
    const d = e.data;
    if (pak(d)) return;
    switch (d.t) {
      case 'frame':
        try { renderer.frame(d.ops, d.width, d.height); } catch (err) { Atomics.store(ctrl, CTRL.DEAD, 1); say('Renderer: ' + err.message); throw err; }
        pollGamepad();
        updateSkip();
        options.showGear(Atomics.load(ctrl, CTRL.MENU) !== 0);
        Atomics.add(ctrl, CTRL.FRAMES, 1);
        Atomics.notify(ctrl, CTRL.FRAMES);
        frames++;
        if (params.has('stats') && performance.now() - last > 1000) { say(`${frames} fps, ${renderer.stats.draws} draws, ${renderer.textures.size} textures`); frames = 0; renderer.stats.draws = 0; last = performance.now(); }
        break;
      case 'audio': sink.handle(d.list); break;
      case 'gamma': renderer.setGamma(d.ramp); break;
      case 'save': store.put(d.path, d.data).catch((e) => console.warn('save', d.path, e)); break;
      case 'delete': store.remove(d.path).catch(() => {}); break;
      case 'log': console.log('[kao]', d.s); break;
      case 'route': recorder.got(d.route, d.asked); break;
      // PD204: the server refused or a request failed; the game waits and tries again
      case 'net': if (d.waiting) say(`Waiting for the server (${d.status || 'no connection'}), trying again in ${Math.round(d.ms / 1000)} s…`); else if (/^Waiting for the server/.test(status.textContent)) say(''); window.__kao.net = (window.__kao.net || 0) + (d.waiting ? 1 : 0); break;
      case 'messagebox': console.warn('MessageBox', d.caption, d.text); say(`${d.caption}: ${d.text}`); break;
      // PD176: the original's Exit ends the program; a page cannot close its tab, so it says so and offers a new start
      case 'exit': document.getElementById('ended').hidden = false; canvas.style.visibility = 'hidden'; sink.suspend(); break;
      case 'crash': console.error(d.message, d.stack); say('The game stopped: ' + d.message); break;
      default: break;
    }
  };
  worker.postMessage({ t: 'start', ctrl: ctrl.buffer, input: input.buffer, base: site, game: build.game || 'game/', language, files, saves, record: !!recorder,
    // ?hudshape=0: the game's 2D as the original draws it in a wide mode (PD188), for comparison
    options: { controls: settings.controls, hudShape: params.get('hudshape') !== '0', responsive,
      wide: params.get('mode') ? params.get('mode').split('x').map(Number) : wideMode(settings, canvas.clientWidth - touchBars(), canvas.clientHeight) } });
}
// ?record: an input route for the parity job (record.js, docs/functional-parity.md "Routes"). The button saves the
// route as a file; the worker sends one every 30 s too, so a closed tab loses at most that much.
const recorder = params.has('record') ? (() => {
  const bar = document.createElement('div');
  bar.style.cssText = 'position:fixed;left:8px;bottom:8px;z-index:20;font:13px system-ui;color:#fff;background:#a00c;padding:4px 8px;border-radius:6px;display:flex;gap:8px;align-items:center';
  const text = document.createElement('span'), button = document.createElement('button');
  button.type = 'button'; button.textContent = 'Save route'; text.textContent = '● REC';
  bar.append(text, button); document.body.append(bar);
  let latest = null;
  const download = (route) => {
    const a = document.createElement('a');
    a.href = URL.createObjectURL(new Blob([JSON.stringify(route)], { type: 'application/json' }));
    a.download = `kao-route-${route.created.replace(/[:.]/g, '-')}.json`; a.click();
    setTimeout(() => URL.revokeObjectURL(a.href), 10000);
  };
  button.addEventListener('click', () => { Atomics.store(ctrl, CTRL.REC, 1); });
  setInterval(() => { text.textContent = `● REC frame ${Atomics.load(ctrl, CTRL.RECFRAME)}`; }, 500);
  window.__kaoRoute = () => latest;
  return { got(route, asked) { latest = route; if (asked) download(route); } };
})() : null;
document.getElementById('again').addEventListener('click', () => location.reload());
const lang = document.getElementById('language');
document.getElementById('play').addEventListener('click', () => {
  // fullscreen from the click that starts the game (the 1.x port's PD159); a page without it plays in the window
  document.documentElement.requestFullscreen?.().catch(() => {});
  play(lang.value).catch((e) => say(String(e)));
});
// PD203: kao.ini Language is the extension of text/localize.win/denis.<lang> in kao.pak (eng, nee, ita, de, fr, es, pl, cz).
// 2.1.3 and earlier offered GER and POL, which the game cannot open; old links keep working.
const LANG = { GER: 'DE', POL: 'PL' };
if (params.has('autostart')) { const l = (params.get('lang') || 'ENG').toUpperCase(); play(LANG[l] || l).catch((e) => say(String(e))); }

// PD186: a browser lets sound start only from a click, tap or key press. A context made without one (?autostart, or a
// start the browser did not count) stays suspended and the game is silent: the next such input turns the sound on,
// and until then the page says so. Nothing is said while the page is hidden or after Exit (the sound is held there).
const SOUND_HINT = 'Click or press a key to turn on the sound';
const soundOff = () => started && !document.hidden && document.getElementById('ended').hidden && sink.contextState() === 'suspended';
const wakeSound = () => { if (soundOff()) sink.resume(); };
for (const type of ['pointerdown', 'keydown', 'touchend']) window.addEventListener(type, wakeSound, true);
setInterval(() => {
  if (soundOff()) { if (!status.textContent) say(SOUND_HINT); } else if (status.textContent === SOUND_HINT) say('');
}, 1000);

// development checks (?dev): key presses and pictures saved through the dev server (vite.config.js /kao-dev/snap)
if (params.has('dev')) {
  const wait = (ms) => new Promise((r) => setTimeout(r, ms));
  window.__press = async (code, ms = 150) => { window.dispatchEvent(new KeyboardEvent('keydown', { code })); await wait(ms); window.dispatchEvent(new KeyboardEvent('keyup', { code })); };
  window.__shot = async (name) => {
    const r = window.__kao.renderer, w = 640, h = 480;
    const c = new OffscreenCanvas(w, h);
    c.getContext('2d').putImageData(new ImageData(r.snapshot(w, h), w, h), 0, 0);
    await fetch('/kao-dev/snap?name=' + name, { method: 'POST', body: await c.convertToBlob({ type: 'image/png' }) });
    return name;
  };
  // from the start to level 1 of a new game on Normal: skip the films' cutscene, New game, Normal
  window.__toLevel1 = async () => { await wait(12000); await window.__press('Escape'); await wait(2500); await window.__press('Enter'); await wait(1500); await window.__press('Enter'); await wait(13000); };
}
