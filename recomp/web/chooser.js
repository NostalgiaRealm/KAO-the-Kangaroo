// The language chooser (PD209): the launcher of the original disc (data/eng_normal.jpg, made ready by
// tools/recomp/build-chooser-art.py) with a language on each of its seven ovals, in the letters of the game's menu. Kao's
// glove goes to the oval under the pointer or the focus; choosing one lets it punch the oval, with the game's own sounds,
// and the game starts in that language. The last language chosen (else the browser's) has the focus, so one press starts.
// Mouse, touch, keyboard (arrows, Tab, Enter, Space) and a controller (D-pad or stick, A or Start). Later the language
// can be changed in the settings without a restart (recomp/host/language.js).
//   Only the seven files beside this one are fetched before the choice, through the gate of net.js; the names stand on
//   the ovals as ordinary text until the pictures are there.
import './chooser.css';
import { gateFetch } from './net.js';
import { LANGS } from './text.js';
import stage from './chooser/stage.webp?no-inline';
import scene from './chooser/scene.webp?no-inline';
import logo from './chooser/logo.webp?no-inline';
import glove from './chooser/glove.webp?no-inline';
import names from './chooser/names.webp?no-inline';
import moveSound from './chooser/move.wav?no-inline';
import punchSound from './chooser/punch.wav?no-inline';

// the ovals in the launcher's picture (640x398): left, top, width, height of the black edge
const OVALS = { ENG: [49, 95, 185, 66], NEE: [17, 165, 212, 66], DE: [40, 243, 203, 60], PL: [242, 294, 148, 56], FR: [404, 95, 179, 66], ES: [408, 166, 205, 65], ITA: [396, 243, 201, 60] };
const NAME_ROW = ['ENG', 'NEE', 'DE', 'FR', 'ES', 'ITA', 'PL'];

export function startChooser({ root, gate, language, volume, blocked, onChoose }) {
  const frame = root.querySelector('.ch-stage'), hand = root.querySelector('.ch-glove');
  const buttons = new Map();
  let chosen = null, current = null;
  for (const [lang, [l, top, w, h]] of Object.entries(OVALS)) {
    const b = document.createElement('button');
    b.type = 'button'; b.className = 'ch-oval'; b.dataset.lang = lang; b.lang = LANGS[lang].tag;
    b.setAttribute('aria-label', LANGS[lang].name);
    b.style.cssText = `--l:${(l / 640) * 100}%;--t:${(top / 398) * 100}%;--w:${(w / 640) * 100}%;--h:${(h / 398) * 100}%;--row:${NAME_ROW.indexOf(lang)}`;
    const name = document.createElement('span');
    name.textContent = LANGS[lang].name; name.setAttribute('aria-hidden', 'true');
    b.append(name);
    frame.append(b);
    buttons.set(lang, b);
  }

  const urls = [], sounds = {};
  const load = (url) => gateFetch(gate, url, (r) => r.blob()).then((b) => { const u = URL.createObjectURL(b); urls.push(u); return u; });
  const ready = Promise.all([
    ...Object.entries({ stage, scene, logo, glove, names }).map(([k, url]) => load(url).then((u) => root.style.setProperty(`--${k}`, `url("${u}")`))),
    ...Object.entries({ move: moveSound, punch: punchSound }).map(([k, url]) => load(url).then((u) => { sounds[k] = new Audio(u); })),
  ]).then(() => root.classList.add('art'), (e) => console.warn('[kao] chooser picture', e));
  // a browser plays them only after a first click, tap or key; until then the ovals stay silent
  const play = (k) => { const s = sounds[k]; if (!s) return; s.volume = Math.min(1, Math.max(0, volume())); s.currentTime = 0; s.play().catch(() => {}); };

  const reach = (b) => {
    const f = frame.getBoundingClientRect(), r = b.getBoundingClientRect(), right = r.left + r.width / 2 > f.left + f.width / 2 + 2;
    // the glove comes from Kao's side: at the oval's inner end
    hand.style.left = `${(((right ? r.left : r.right) - f.left) / f.width) * 100}%`;
    hand.style.top = `${((r.top + r.height * 0.55 - f.top) / f.height) * 100}%`;
    hand.classList.toggle('right', right);
    hand.classList.add('on');
  };
  const point = (b, sound = true) => {
    if (chosen) return;
    if (current !== b) { if (sound && current) play('move'); current = b; for (const o of buttons.values()) o.classList.toggle('lit', o === b); }
    reach(b);
  };
  const choose = (b) => {
    if (chosen || blocked()) return;
    point(b, false);
    chosen = b.dataset.lang;
    b.classList.add('hit'); hand.classList.add('punch');
    root.classList.add('chosen');
    play('punch');
    for (const o of buttons.values()) if (o !== b) o.disabled = true;
    onChoose(chosen);                            // at once: fullscreen and sound need the press itself
  };
  for (const b of buttons.values()) {
    b.addEventListener('pointerenter', (e) => { if (e.pointerType === 'mouse') point(b); });
    b.addEventListener('focus', () => point(b));
    b.addEventListener('click', () => choose(b));
  }

  // the nearest oval in a direction, for the arrows and the D-pad
  const go = (dx, dy) => {
    const from = current || buttons.get(language), a = from.getBoundingClientRect(), x = a.left + a.width / 2, y = a.top + a.height / 2;
    let best = null, least = Infinity;
    for (const b of buttons.values()) {
      if (b === from) continue;
      const r = b.getBoundingClientRect(), u = r.left + r.width / 2 - x, v = r.top + r.height / 2 - y;
      const along = u * dx + v * dy, side = Math.abs(u * dy) + Math.abs(v * dx);
      if (along < 8 || (dx && side > along * 2.5)) continue;
      const d = along + side * (dx ? 2.5 : 0.8);
      if (d < least) { least = d; best = b; }
    }
    if (best) best.focus({ focusVisible: true });
  };
  const ARROWS = { ArrowLeft: [-1, 0], ArrowRight: [1, 0], ArrowUp: [0, -1], ArrowDown: [0, 1] };
  const onKey = (e) => {
    if (blocked() || chosen) return;
    const d = ARROWS[e.code];
    if (d) { e.preventDefault(); go(...d); }
    else if ((e.code === 'Enter' || e.code === 'Space') && !e.repeat && !root.contains(document.activeElement) && document.activeElement?.tagName !== 'BUTTON') { e.preventDefault(); choose(current || buttons.get(language)); }
  };
  window.addEventListener('keydown', onKey);

  let was = null, raf = 0;
  const pad = () => {
    raf = requestAnimationFrame(pad);
    const p = [...(navigator.getGamepads?.() || [])].find((q) => q && q.connected), now = new Set();
    if (p) {
      p.buttons.forEach((b, k) => { if (b && (b.pressed || b.value > 0.5)) now.add(k); });
      const [x = 0, y = 0] = p.axes;
      if (y < -0.6) now.add(12); if (y > 0.6) now.add(13); if (x < -0.6) now.add(14); if (x > 0.6) now.add(15);
    }
    if (was && !blocked() && !chosen) {
      const hit = (k) => now.has(k) && !was.has(k);
      if (hit(12)) go(0, -1); else if (hit(13)) go(0, 1); else if (hit(14)) go(-1, 0); else if (hit(15)) go(1, 0);
      else if ((hit(0) || hit(9)) && !now.has(8)) choose(current || buttons.get(language));
    }
    was = now;                                   // what is already down when the page opens does not count
  };
  raf = requestAnimationFrame(pad);
  const again = () => { if (current) reach(current); };
  window.addEventListener('resize', again);
  buttons.get(language)?.focus({ preventScroll: true });

  return {
    ready,
    /** The settings changed the language before the start. */
    select(lang) { language = lang; if (!chosen) point(buttons.get(lang), false); },
    /** The game's first picture is there. */
    remove() {
      cancelAnimationFrame(raf); window.removeEventListener('keydown', onKey); window.removeEventListener('resize', again);
      root.remove();
      for (const u of urls) URL.revokeObjectURL(u);
    },
  };
}
