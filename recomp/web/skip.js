// Skip on the page (PD167, PD210): one press skips the logos or a film at once, also the first time it is shown.
//   - Press E, Square / X on a controller (standard button 2), the Skip button, or tap the picture anywhere. The button is
//     a setting (Show skip button) and F9 hides it; the other ways work all the same.
//   - Logos (Titus, X-Ray, Tate): the worker lets the original code play them out at once (CTRL.SKIP, recomp/host/skip.js);
//     the picture and the sound are held back meanwhile. Once they have been seen or skipped in this browser they are
//     skipped by themselves at later starts (the 1.x port's PD158); without usable storage they keep showing.
//   - Films (the intro, the outro): the press gives the game Escape, the original's own skip of a film. Start and Escape
//     do that by themselves, as in the original.
//   Each logo group or film is skipped at most once, and the press that did it is used up until it is let go: neither the
//   key's repeats, nor the button still held, nor the click a browser makes of a tap reaches the game or the next film.
import { CTRL, tapKey } from './shared.js';
import { KEYS } from './keys.js';
import { PHASE } from '../host/skip.js';
import { t, onTextLanguage } from './text.js';

const SEEN = 'kao-recomp:logos-seen';
export const PAD_SKIP = 2;   // Square / X

export function startSkip({ ctrl, input, canvas, sink, touchMode, allowed, blocked }) {
  const root = document.getElementById('skip'), button = document.getElementById('skip-button');
  let seen = false;
  try { seen = localStorage.getItem(SEEN) === '1'; } catch { /* no storage: the logos keep showing */ }
  if (seen) Atomics.store(ctrl, CTRL.SKIP, 1);

  const hide = (on) => { canvas.style.visibility = on ? 'hidden' : ''; sink.mute(on); };
  let phase = PHASE.NONE, action = null;
  const show = () => {
    const on = !!action && allowed();
    if (!on && root.contains(document.activeElement)) document.activeElement.blur();
    root.hidden = !on;
    const tap = !!touchMode();
    root.classList.toggle('tap', tap);
    button.querySelector('span').textContent = t(tap ? 'tapToSkip' : 'skip');
    button.setAttribute('aria-label', t('skip'));
  };
  const skip = () => {
    if (!action || blocked()) return false;
    const run = action;
    action = null;
    show();
    run();
    return true;
  };

  let keyHeld = false;
  window.addEventListener('keydown', (e) => {
    if (e.code !== 'KeyE') return;
    if (keyHeld || (!e.repeat && !e.ctrlKey && !e.metaKey && !e.altKey && skip())) { keyHeld = true; e.preventDefault(); e.stopImmediatePropagation(); }
  }, true);
  window.addEventListener('keyup', (e) => { if (e.code === 'KeyE' && keyHeld) { keyHeld = false; e.preventDefault(); e.stopImmediatePropagation(); } }, true);
  window.addEventListener('blur', () => { keyHeld = false; });

  // a tap or click on the picture or the Skip button; the settings, the ⚙ and other controls keep theirs. It counts when
  // the finger is lifted, and not when more fingers came (three open the settings, options.js)
  let pointer = null, wanted = null, clickUntil = 0;
  const swallow = (e) => { e.preventDefault(); e.stopImmediatePropagation(); };
  window.addEventListener('pointerdown', (e) => {
    if (!e.isPrimary) { wanted = null; return; }
    if (e.pointerType === 'mouse' && e.button !== 0) return;
    const el = e.target instanceof Element ? e.target : null;
    if (el && !el.closest('#skip') && el.closest('button, select, input, a, dialog, #start, #retry, #ended')) return;
    if (action && !blocked()) { pointer = e.pointerId; wanted = action; swallow(e); }
  }, true);
  for (const type of ['pointerup', 'pointercancel']) window.addEventListener(type, (e) => {
    if (e.pointerId !== pointer) return;
    const same = type === 'pointerup' && wanted && wanted === action;
    pointer = wanted = null; clickUntil = performance.now() + 600;
    swallow(e);
    if (same) skip();
  }, true);
  window.addEventListener('click', (e) => {
    if (performance.now() < clickUntil) { clickUntil = 0; swallow(e); return; }
    if (e.target instanceof Element && e.target.closest('#skip')) skip();   // Enter or Space on the button
  }, true);
  onTextLanguage(show);

  return {
    /** Called for every frame the page draws. */
    update() {
      const p = Atomics.load(ctrl, CTRL.PHASE);
      if (p === phase) return;
      const was = phase;
      phase = p;
      if (was === PHASE.LOGOS) {
        try { localStorage.setItem(SEEN, '1'); } catch { /* as above */ }
        Atomics.store(ctrl, CTRL.SKIP, 0);
        hide(false);
      }
      document.body.classList.toggle('cutscene', p !== PHASE.NONE);   // PD195: the touch buttons step aside
      action = null;
      if (p === PHASE.LOGOS) {
        if (Atomics.load(ctrl, CTRL.SKIP)) hide(true);
        else action = () => { Atomics.store(ctrl, CTRL.SKIP, 1); hide(true); };
      } else if (p === PHASE.FILM) action = () => tapKey(ctrl, input, KEYS.Escape);
      show();
    },
    /** The setting, F9 or the input mode changed. */
    show,
    /** A controller's Square / X went down (gamepad.js): true when it skipped, and is then not the game's. */
    pad: skip,
    active: () => !!action,
  };
}
