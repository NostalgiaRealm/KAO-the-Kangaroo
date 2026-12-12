// Skip on the page (PD167): the 1.x port's control (src/platform/movie-skip.js, PD035/PD100/PD160) on what the game
// worker reports (CTRL.PHASE, recomp/host/skip.js).
//   - Logos (Titus, X-Ray, Tate): hold E or the Skip button for 2 seconds, or on a touch screen one press anywhere.
//     The worker then lets the original code play them out at once (CTRL.SKIP); the picture and the sound are held back
//     meanwhile. Once the logos have been seen or skipped in this browser they are skipped by themselves at later starts
//     (the 1.x port's PD158, its own key in localStorage); without usable storage they keep showing.
//   - Films (the intro, the outro): the same hold or press gives the game Escape, the original's own skip of a film.
//   A new group needs a new hold: a key still held from the last one does not count until it is let go.
//   A controller holds A or Start the same 2 seconds (the page's gamepad words, IN.JOY_BUTTONS, gamepad.js); a button
//   already down when a group begins counts only after it is let go. Start also gives the game Escape as always, which
//   ends a film at once, as Escape on the keyboard does.
import { MovieSkipControl } from '../../src/platform/movie-skip.js';
import { CTRL, IN, tapKey } from './shared.js';
import { KEYS } from './keys.js';
import { PHASE } from '../host/skip.js';

const SEEN = 'kao-recomp:logos-seen';

export function startSkip({ ctrl, input, canvas, sink, touchMode }) {
  const root = document.getElementById('skip');
  const control = new MovieSkipControl({
    root,
    button: document.getElementById('skip-button'),
    progress: document.getElementById('skip-progress'),
    // a touch press (or the touch controls showing) skips at once; mouse and keys keep the hold
    isTapMode: (e) => (e ? e.pointerType === 'touch' : touchMode()),
    canTap: (e) => !(e.target instanceof Element && !e.target.closest('#skip-button') && e.target.closest('button, select, input, a, .tc-stick')),
  });
  // PD195: on a touch screen the control stays visible ("Tap to skip"; the 1.x control hides it there, so a phone showed
  // nothing to press), and a tap on it skips at once as one anywhere does
  const label = root.querySelector('#skip-button > span');
  const HOLD_LABEL = control.button.getAttribute('aria-label');
  const begin = (callback) => {
    control.begin(callback);
    const tap = !!touchMode();
    root.hidden = false;
    root.classList.toggle('tap', tap);
    if (label) label.textContent = tap ? 'Tap to skip' : 'Skip';
    control.button.setAttribute('aria-label', tap ? 'Skip: tap here or anywhere on the picture' : HOLD_LABEL);
  };
  let seen = false;
  try { seen = localStorage.getItem(SEEN) === '1'; } catch { /* no storage: the logos keep showing */ }
  if (seen) Atomics.store(ctrl, CTRL.SKIP, 1);

  const hide = (on) => { canvas.style.visibility = on ? 'hidden' : ''; sink.mute(on); };
  const escape = () => tapKey(ctrl, input, KEYS.Escape);
  let phase = -1, padWas = true;
  const PAD_SKIP = [0, 9];   // A / Cross, Start / Menu
  const pad = () => {
    const down = PAD_SKIP.some((b) => Atomics.load(input, IN.JOY_BUTTONS + b));
    if (down && !padWas && control.callback && !document.hidden) control.start('pad');
    else if (!down && control.hold?.source === 'pad') control.cancel();
    padWas = down;
  };
  /** Called for every frame the page draws. */
  return function update() {
    pad();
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
    padWas = true;   // a new group: a button still down from before waits to be let go
    if (p === PHASE.LOGOS) {
      if (Atomics.load(ctrl, CTRL.SKIP)) { control.end(); hide(true); }
      else begin(() => { Atomics.store(ctrl, CTRL.SKIP, 1); hide(true); });
    } else if (p === PHASE.FILM) begin(escape);
    else control.end();
  };
}
