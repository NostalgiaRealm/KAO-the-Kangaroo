// Memory shared between the page (main.js) and the game worker (worker.js). The game thread does not return to its event
// loop while the game runs, so what it must learn meanwhile comes through here.

// Control words (Int32Array). FRAMES: frames the page has drawn (the worker keeps at most two ahead); SENT: frames the
// worker has posted; PAUSED: the page is hidden (the game thread sleeps at its next present); DEAD: the page failed.
// SKIP: the page asks for the startup logos to be skipped; PHASE: what runs (recomp/host/skip.js PHASE), from the worker;
// MENU: the game's menu flag 0x557d40, from the worker; DEADZONE: the stick's dead zone from Options, 1/10000 (0: the game's).
// PLAY: a level's hero is loaded (0x55b07c), from the worker.
export const CTRL = { FRAMES: 0, SENT: 1, PAUSED: 2, DEAD: 3, SKIP: 4, PHASE: 5, MENU: 6, DEADZONE: 7, PLAY: 8, PX: 9, PY: 10, MOVES: 11, CLICKS: 12, MAP: 13, HUDTOP: 14, HUDBOTTOM: 15, MODE: 16, MAPSEL: 17, ROW: 18, SCENE: 19, REC: 21, RECFRAME: 22, VSYNC: 23, HZ: 24, LANG: 25, SIZE: 26 };
// REC: the page asks a recording worker for its route (record.js); RECFRAME: the frames it has recorded
// VSYNC: counts the display's refreshes (requestAnimationFrame), HZ: how many a second, times 10 (PD205); LANG: the
// language asked for in the settings, 1 + its index in recomp/host/language.js LANGUAGES (0: none; PD207)
// PX, PY: the pointer on the game's 640x480 layout, times 16; MOVES, CLICKS: counts (recomp/host/menu-pointer.js)
// HUDTOP, HUDBOTTOM: in a tall picture the lines the HUD's top row and bottom group keep to, in 1/10000 of the
// picture's height (0: unset; recomp/host/hud-shape.js, PD200)
// MODE: the mode the page's shape asks for, width << 16 | height (0: none; the worker changes to it, PD202)
// MAPSEL, ROW, SCENE (2 words): the map's selection (0x6473c4), the menu's selected row (0x55ac3c), the first 8 bytes of
// the scene name (0x55a888), from the worker, for the browser checks

// Input (Int32Array): 0..255 one word per Windows virtual-key code (GetAsyncKeyState), 256..511 one per DirectInput
// scancode (DIK_*, the keyboard kao.exe reads); non-zero while down, one bit per source (SRC) so that one source's
// release does not lift a key another still holds. SEQ counts changes. JOY: the DirectInput joystick (a browser
// gamepad): JOY_X/JOY_Y the stick, -10000..10000; JOY_BUTTONS 32 words, 1 while down.
export const IN = { VK: 0, DIK: 256, SEQ: 512, JOY_X: 516, JOY_Y: 517, JOY_BUTTONS: 520, SIZE: 552 };
// FRESH: a press the game may not have read yet; it keeps the key down, also when it was let go meanwhile (PD213).
export const SRC = { KEYBOARD: 1, PAD: 2, TOUCH: 4, SKIP: 8, FRESH: 16 };

/** A short press of a key for the game (source SKIP): held until 200 ms have passed and the game has drawn three more
 *  frames, so a game thread that is held (hidden page) or slow still sees it. */
export function tapKey(ctrl, input, k) {
  const until = Atomics.load(ctrl, CTRL.FRAMES) + 3, t0 = performance.now();
  setKeyBits(input, k, SRC.SKIP, true);
  const iv = setInterval(() => {
    if (performance.now() - t0 < 200 || Atomics.load(ctrl, CTRL.FRAMES) < until) return;
    clearInterval(iv);
    setKeyBits(input, k, SRC.SKIP, false);
  }, 50);
}

/** A key ([VK, DIK] from keys.js) down or up for one source. */
export function setKeyBits(input, k, source, down) {
  const op = down ? Atomics.or : Atomics.and, v = down ? source | SRC.FRESH : ~source;
  op(input, IN.VK + k[0], v);
  if (k[1] !== undefined) op(input, IN.DIK + k[1], v);
  Atomics.add(input, IN.SEQ, 1);
}

/** A joystick button (JOY_BUTTONS) down or up; called at every reading of the pad. */
export function setJoyButton(input, b, down) {
  const i = IN.JOY_BUTTONS + b;
  if (!down) Atomics.and(input, i, ~SRC.PAD);
  else if (!(Atomics.load(input, i) & SRC.PAD)) Atomics.or(input, i, SRC.PAD | SRC.FRESH);
}

/** PD213: called by the worker once per frame of the game. A press shorter than a frame would come and go between two
 *  readings of the keyboard; its FRESH bit goes only after one whole frame in which the game could read it. aged: one
 *  byte per input word, kept by the caller. */
export function agePresses(input, aged) {
  for (let i = 0; i < IN.SIZE; i++) {
    if (i === IN.SEQ) i = IN.JOY_BUTTONS;   // the counter and the stick are no keys
    if (!(Atomics.load(input, i) & SRC.FRESH)) aged[i] = 0;
    else if (aged[i]) { aged[i] = 0; Atomics.and(input, i, ~SRC.FRESH); }
    else aged[i] = 1;
  }
}
