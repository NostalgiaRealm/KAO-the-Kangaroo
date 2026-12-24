// The page of the recompiled game: the canvas (recomp/render/gl-renderer.js draws every frame the game worker sends),
// the keyboard into shared memory, the sound (audio.js). Needs a cross-origin isolated page (SharedArrayBuffer).
import { GLRenderer } from '../render/gl-renderer.js';
import { createAudioSink } from './audio.js';
import { CTRL, IN, SRC, setKeyBits, tapKey } from './shared.js';
import { startGamepad } from './gamepad.js';
import { startTouch } from './touch.js';
import { startPakFetcher } from './pak.js';
import { gateFetch, openGate } from './net.js';
import workerUrl from './worker.js?worker&url';
import { KEYS } from './keys.js';
import { startSkip } from './skip.js';
import { startChooser } from './chooser.js';
import { startVibration } from './vibration.js';
import { startFps } from './fps.js';
import { browserLanguage, LANGS, onTextLanguage, setTextLanguage, t } from './text.js';
import { LANGUAGES } from '../host/language.js';
import { loadSettings, pictureOf, saveSettings, wideMode } from './settings.js';
import { startOptions } from './options.js';

const canvas = document.getElementById('screen');
const status = document.getElementById('status');
const say = (s) => { status.textContent = s; };
const params = new URLSearchParams(location.search);

// PD203: kao.ini Language is the extension of text/localize.win/denis.<lang> in kao.pak. 2.1.3 and earlier offered GER and
// POL, which the game cannot open; old links (?lang=) keep working.
const OLD_LANG = { GER: 'DE', POL: 'PL' };
const settings = loadSettings();
const asked = (params.get('lang') || '').toUpperCase(), linked = OLD_LANG[asked] || asked;
setTextLanguage(linked in LANGS ? linked : settings.language || browserLanguage());
if (!self.crossOriginIsolated) say(t('isolation'));

// PD210: every download goes through this gate (net.js). While it waits the page says so; after the last try it offers
// a new one, and the game, which stands still meanwhile, goes on from there.
const retry = document.getElementById('retry');
let netWaiting = false, gaveUp = null;
const net = (m) => {
  window.__kaoNet = [...(window.__kaoNet || []), m].slice(-50);
  const status = m.status || t('noConnection');
  if (m.shut) {
    gaveUp = m; netWaiting = false; say('');
    document.getElementById('retry-text').textContent = t('gaveUp', { file: m.file, status });
    if (retry.hidden) { retry.hidden = false; document.getElementById('retry-button').focus(); }
  } else if (m.waiting) { netWaiting = true; say(t('waiting', { status, s: Math.max(1, Math.round(m.ms / 1000)) })); }
  else if (netWaiting) { netWaiting = false; say(''); }
};
const gate = openGate(undefined, undefined, net);
document.getElementById('retry-button').addEventListener('click', () => { retry.hidden = true; gaveUp = null; gate.open(); canvas.focus?.(); });
onTextLanguage(() => { if (gaveUp) net(gaveUp); });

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

let options = null;
const setKey = (e, down) => {
  // keys belong to the settings, the chooser and the retry message while one is up
  if (down && ((options && options.isOpen()) || !started || !retry.hidden)) return;
  const k = KEYS[e.code];
  if (!k) return;
  e.preventDefault();
  setKeyBits(input, k, SRC.KEYBOARD, down);
};
window.addEventListener('keydown', (e) => { if (!e.repeat) setKey(e, true); });
window.addEventListener('keyup', (e) => setKey(e, false));
window.addEventListener('blur', () => { for (let k = 0; k < 512; k++) Atomics.and(input, k, ~(SRC.KEYBOARD | SRC.TOUCH | SRC.FRESH)); });
let skip = null;
const pollGamepad = startGamepad(input, ctrl, () => !!(options && options.isOpen()), () => !!skip && skip.pad());
const touchRoot = document.getElementById('touch');
const touchShown = () => touchRoot.classList.contains('on') && !document.body.classList.contains('bare');   // not hidden with F9
// PD200: in a tall picture (a phone held upright) the HUD's top row keeps below the touch buttons' row and its bottom
// group above the stick, the pad and the buttons above the stick (PD201), as the other ports' portrait layout; without
// them at the picture's edges
function hudLines() {
  const r = canvas.getBoundingClientRect();
  let top = 0, bottom = 1;
  if (touchShown() && r.height > r.width * 0.75 + 1) {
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
skip = startSkip({ ctrl, input, canvas, sink, touchMode: () => touchRoot.classList.contains('on'), allowed: () => settings.skipButton, blocked: () => !!(options && options.isOpen()) });
const fps = startFps(document.getElementById('fps'), () => settings.fps && started);
// PD206: no vibration while the game's own menus are up, the page's settings are open or the game is not running
const vibration = startVibration({ enabled: () => settings.vibration, playing: () => started && !Atomics.load(ctrl, CTRL.MENU) && Atomics.load(ctrl, CTRL.PLAY) !== 0 && !options.isOpen() });
let chooser = null, started = false;
// the settings in effect (PD174): at once, except the movement controls, which the game reads at its start; changed: the
// one the player just changed
function apply(s, changed) {
  if (changed === 'language') {
    setTextLanguage(s.language);
    if (chooser) chooser.select(s.language);
    Atomics.store(ctrl, CTRL.LANG, 1 + LANGUAGES.indexOf(s.language));   // PD207: the game's own texts, live
  }
  if (changed === 'vibration') { if (s.vibration) vibration.test(); else vibration.stop(); }
  skip.show();
  fps.update();
  sink.setVolume(s.volume);
  touch.setMode(s.touch);
  Atomics.store(ctrl, CTRL.DEADZONE, Math.round(s.deadzone * 10000));
  if (renderer) renderer.configure(pictureOf(s));
  sendMode();
}
options = startOptions({ settings, apply, listSaves: () => store.all(), picture: () => (renderer ? renderer.info() : null), onOpen: () => { vibration.stop(); pauseIfPlaying(); },
  onBare: (on) => { if (on) touch.clear(); hudLines(); sendMode(); } });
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
const touchBars = () => (touchShown() && matchMedia('(min-aspect-ratio: 16/10)').matches ? 360 : 0);

async function play(language) {
  if (!chooser) document.getElementById('start').remove();   // ?autostart
  Atomics.store(ctrl, CTRL.LANG, 1 + LANGUAGES.indexOf(language));
  setTextLanguage(language);
  sink.resume();
  resize();
  renderer = new GLRenderer(canvas, { scale: Number(params.get('scale')) || null, ...pictureOf(settings) });
  renderer.onContext = (lost) => say(lost ? t('contextLost') : '');
  options.showGear(false);
  started = true;
  responsive = !params.get('mode');
  sendMode();
  // build.json (a production build, tools/recomp/package.mjs) names the folder of this build's game module; the dev
  // server has none and serves it at game/
  const site = new URL('./', location.href).href;
  // PD204: a production page knows its own module (vite.recomp.config.js); only the dev server reads build.json, and has none
  const own = typeof __KAO_GAME__ === 'string' && __KAO_GAME__ ? __KAO_GAME__ : null;
  const build = own ? { game: own } : await gateFetch(gate, site + 'build.json', (r) => r.json(), { cache: 'no-store' }).catch(() => ({}));
  const [files, saves] = await Promise.all([gateFetch(gate, site + 'kao-data/files.json', (r) => r.json()), store.all().catch(() => ({}))]);
  const imported = await import1x(saves).catch(() => []);
  if (imported.length) console.log('[kao] saves taken over from the 1.x port:', imported.join(', '));
  delete saves[MIGRATED];
  window.__kao = { renderer, sink, ctrl, input, gate, vibration, options, skip };
  // PD210: a refused worker script cannot wait in the gate by itself: fetched through it first (the browser keeps the
  // file, whose name holds its hash), and once more should the browser ask again and be refused
  const newWorker = async () => {
    for (;;) {
      await gateFetch(gate, workerUrl, (r) => r.arrayBuffer());
      await gate.pass();
      const w = new Worker(workerUrl, { type: 'module' }), ticket = gate.ticket();
      const up = await new Promise((ok) => { w.onmessage = (e) => { if (e.data.t === 'up') ok(true); }; w.onerror = (e) => { e.preventDefault(); ok(false); }; });
      w.onerror = null;
      if (up) return w;
      w.terminate();
      gate.refused(ticket, 0, 'worker.js');
    }
  };
  const worker = await newWorker();
  let frames = 0, last = performance.now(), first = true;
  const pages = params.has('dev') ? window.__kaoPages = [] : null;   // [page, SHA-256] of what arrived (tools/recomp/check-rate-limit.mjs)
  const pak = startPakFetcher(gate, pages && ((p, b) => crypto.subtle.digest('SHA-256', b).then((h) => pages.push([p, Array.from(new Uint8Array(h, 0, 8), (x) => x.toString(16).padStart(2, '0')).join('')]))));   // PD196: kao.pak pages for the worker
  window.__kao.pak = pak.stats;   // requests, pages, waits (for checks)
  worker.onmessage = (e) => {
    const d = e.data;
    if (pak(d)) return;
    switch (d.t) {
      case 'frame':
        try { renderer.frame(d.ops, d.width, d.height); } catch (err) { Atomics.store(ctrl, CTRL.DEAD, 1); say(t('stopped', { s: err.message })); throw err; }
        if (first) { first = false; if (chooser) { chooser.remove(); chooser = null; } fps.update(); }
        fps.frame();
        pollGamepad();
        skip.update();
        vibration.update();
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
      case 'net': net(d); break;
      case 'rumble': vibration.play(d.pulse); break;
      case 'messagebox': console.warn('MessageBox', d.caption, d.text); say(`${d.caption}: ${d.text}`); break;
      // PD176: the original's Exit ends the program; a page cannot close its tab, so it says so and offers a new start
      // (the desktop app, kao://, closes its window)
      case 'exit': if (location.protocol === 'kao:') window.close();
        document.getElementById('ended').hidden = false; canvas.style.visibility = 'hidden'; started = false; vibration.stop(); fps.update(); sink.suspend(); break;
      case 'crash': console.error(d.message, d.stack); vibration.stop(); say(t('stopped', { s: d.message })); break;
      default: break;
    }
  };
  worker.postMessage({ t: 'start', ctrl: ctrl.buffer, input: input.buffer, gate: gate.words.buffer, epoch: gate.epoch, base: site, game: build.game || 'game/', language, files, saves, record: !!recorder,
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
// PD205: the display's refreshes, for the game thread's pace (worker.js), and how many there are a second: the middle of
// the last intervals, so that a few long ones (a busy page) do not count
{
  const list = [];
  let was = 0;
  const beat = (now) => {
    Atomics.add(ctrl, CTRL.VSYNC, 1);
    Atomics.notify(ctrl, CTRL.VSYNC);
    if (was) list.push(now - was);
    was = now;
    if (list.length >= 40) { list.sort((a, b) => a - b); Atomics.store(ctrl, CTRL.HZ, Math.round(10000 / Math.max(1, list[20]))); list.length = 0; }
    requestAnimationFrame(beat);
  };
  requestAnimationFrame(beat);
}
const begin = (language) => play(language).catch((e) => say(t('stopped', { s: String(e.message || e) })));
if (params.has('autostart')) begin(linked in LANGS ? linked : 'ENG');
else {
  chooser = startChooser({
    root: document.getElementById('start'), gate, language: linked in LANGS ? linked : settings.language || browserLanguage(),
    volume: () => settings.volume, blocked: () => options.isOpen() || !retry.hidden,
    onChoose: (language) => {
      // fullscreen from the press that starts the game (the 1.x port's PD159); a page without it plays in the window
      document.documentElement.requestFullscreen?.().catch(() => {});
      settings.language = language;
      saveSettings(settings);
      begin(language);
    },
  });
  options.showGear(true);
}

// PD186: a browser lets sound start only from a click, tap or key press. A context made without one (?autostart, or a
// start the browser did not count) stays suspended and the game is silent: the next such input turns the sound on,
// and until then the page says so. Nothing is said while the page is hidden or after Exit (the sound is held there).
const soundOff = () => started && !document.hidden && document.getElementById('ended').hidden && sink.contextState() === 'suspended';
const wakeSound = () => { if (soundOff()) sink.resume(); };
for (const type of ['pointerdown', 'keydown', 'touchend']) window.addEventListener(type, wakeSound, true);
setInterval(() => {
  if (soundOff()) { if (!status.textContent) say(t('soundHint')); } else if (status.textContent === t('soundHint')) say('');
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
