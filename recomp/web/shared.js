// Memory shared between the page (main.js) and the game worker (worker.js). The game thread does not return to its event
// loop while the game runs, so what it must learn meanwhile comes through here.

// Control words (Int32Array). FRAMES: frames the page has drawn (the worker keeps at most two ahead); SENT: frames the
// worker has posted; PAUSED: the page is hidden (the game thread sleeps at its next present); DEAD: the page failed.
// SKIP: the page asks for the startup logos to be skipped; PHASE: what runs (recomp/host/skip.js PHASE), from the worker.
export const CTRL = { FRAMES: 0, SENT: 1, PAUSED: 2, DEAD: 3, SKIP: 4, PHASE: 5, SIZE: 8 };

// Input (Int32Array): 0..255 one word per Windows virtual-key code (GetAsyncKeyState), 256..511 one per DirectInput
// scancode (DIK_*, the keyboard kao.exe reads); non-zero while down, one bit per source (SRC) so that one source's
// release does not lift a key another still holds. SEQ counts changes. JOY: the DirectInput joystick (a browser
// gamepad): JOY_X/JOY_Y the stick, -10000..10000; JOY_BUTTONS 32 words, 1 while down.
export const IN = { VK: 0, DIK: 256, SEQ: 512, JOY_X: 516, JOY_Y: 517, JOY_BUTTONS: 520, SIZE: 552 };
export const SRC = { KEYBOARD: 1, PAD: 2, TOUCH: 4, SKIP: 8 };

/** A key ([VK, DIK] from keys.js) down or up for one source. */
export function setKeyBits(input, k, source, down) {
  const op = down ? Atomics.or : Atomics.and, v = down ? source : ~source;
  op(input, IN.VK + k[0], v);
  if (k[1] !== undefined) op(input, IN.DIK + k[1], v);
  Atomics.add(input, IN.SEQ, 1);
}
