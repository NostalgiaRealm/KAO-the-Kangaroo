// Memory shared between the page (main.js) and the game worker (worker.js). The game thread does not return to its event
// loop while the game runs, so what it must learn meanwhile comes through here.

// Control words (Int32Array). FRAMES: frames the page has drawn (the worker keeps at most two ahead); SENT: frames the
// worker has posted; PAUSED: the page is hidden (the game thread sleeps at its next present); DEAD: the page failed.
export const CTRL = { FRAMES: 0, SENT: 1, PAUSED: 2, DEAD: 3, SIZE: 8 };

// Input (Int32Array): 0..255 one word per Windows virtual-key code (GetAsyncKeyState), 256..511 one per DirectInput
// scancode (DIK_*, the keyboard kao.exe reads); 1 while down. SEQ counts changes.
export const IN = { VK: 0, DIK: 256, SEQ: 512, SIZE: 516 };
