// A browser gamepad (the Gamepad API, "standard" mapping) as the game's DirectInput joystick, plus the default keys.
//
// kao.exe takes the first joystick DirectInput lists (0x44df60, 0x44ea20, 0x44e0b0), sets its X/Y range to -1000..1000
// and a 50 % dead zone (0x44e770), and reads DIJOYSTATE every frame (0x44e140): lX/lY into 0x55a7c8/0x55a7cc, buttons
// 0..15 as the bindable "keys" joy1..joy16 (Options > Customize). The stick and the buttons go there unchanged
// (recomp/host/dinput.js applies range and dead zone as DirectInput does).
//
// The kao.set the game ships binds only keyboard keys, so the buttons also press those default keys, laid out as the
// 1.x port's controller (src/platform/input.js): an adaptation of this port, like the 1.x layout. A key rebound in
// Customize is not followed: the button keeps pressing the default key (binding joyN there works with any layout).
// In the menus, which take only Enter and Escape, A also confirms (recomp/host/dinput.js) and Start goes back.
import { CTRL, IN, SRC, setJoyButton, setKeyBits } from './shared.js';
import { KEYS } from './keys.js';

// standard mapping button -> KeyboardEvent.code of the kao.set default
const BUTTON_KEYS = {
  0: 'Space',        // A / Cross: KeyJUMP
  1: 'AltLeft',      // B / Circle: KeyFIRE2 (tail)
  2: 'ControlLeft',  // X / Square: KeyFIRE1 (punch)
  3: 'ShiftLeft',    // Y / Triangle: KeyTRNH (turn around)
  4: 'KeyZ',         // left shoulder: KeySTRL
  5: 'KeyX',         // right shoulder: KeySTRR
  7: 'ShiftRight',   // right trigger: KeyFIRE3 (glove)
  8: 'Enter',        // View / Select: KeyDROP (checkpoint), Enter in the menus
  9: 'Escape',       // Menu / Start: pause, back
  10: 'Home',        // left stick button: KeyHOME
  11: 'Numpad0',     // right stick button: KeyLOOK
  12: 'ArrowUp', 13: 'ArrowDown', 14: 'ArrowLeft', 15: 'ArrowRight',   // D-pad
};

// The touch controls (touch.js) are a second, virtual pad in the same layout: axes -1..1, buttons by standard index.
// tapped: buttons touched since the last reading, so that a tap between two readings counts (PD213)
export const virtualPad = { axes: [0, 0], buttons: new Set(), tapped: new Set() };

// PD204: nothing reaches the game while the page's Options are open (blocked), and Select + Start together, which opens
// them (options.js), is neither Enter nor Escape.
// PD210: Square / X during the logos or a film skips it (skip: skip.js pad) and is not the punch key until it is let go.
export function startGamepad(input, ctrl, blocked = () => false, skip = () => false) {
  const held = new Set();
  let xWas = false, xSkipped = false;
  let aWasUi = false;   // A went down in a menu or on the map: no Space until it is let go
  const poll = () => {
    const pad = [...(navigator.getGamepads?.() || [])].find((p) => p && p.connected);
    const now = new Set();
    // per axis the larger deflection of the real pad and the touch stick
    const axisOf = (k) => {
      const a = pad ? pad.axes[k] || 0 : 0, b = virtualPad.axes[k];
      return Math.max(-1, Math.min(1, Math.abs(b) > Math.abs(a) ? b : a));
    };
    const off = blocked();
    Atomics.store(input, IN.JOY_X, off ? 0 : Math.round(axisOf(0) * 10000));
    Atomics.store(input, IN.JOY_Y, off ? 0 : Math.round(axisOf(1) * 10000));
    const isDown = (b) => (!!pad && !!pad.buttons[b] && (pad.buttons[b].pressed || pad.buttons[b].value > 0.5)) || virtualPad.buttons.has(b) || virtualPad.tapped.has(b);
    const x = !!pad && !!pad.buttons[2] && (pad.buttons[2].pressed || pad.buttons[2].value > 0.5);
    if (x && !xWas && !off && !document.hidden && skip()) xSkipped = true;
    if (!x) xSkipped = false;
    xWas = x;
    const chord = isDown(8) && isDown(9);
    // In a menu or on the world map A confirms (recomp/host/dinput.js) and is not also Space, the jump key: the map does
    // not take Enter while Space is down (0x4aea00; PD184).
    // A held from such a confirm into the level it starts is not a jump there until it is let go.
    const ui = ctrl && (Atomics.load(ctrl, CTRL.MENU) || Atomics.load(ctrl, CTRL.MAP));
    const a = pad && pad.buttons[0], aDown = (!!a && (a.pressed || a.value > 0.5)) || virtualPad.buttons.has(0) || virtualPad.tapped.has(0);
    if (!aDown) aWasUi = false;
    else if (ui) aWasUi = true;
    for (let b = 0; b < 32; b++) {
      const down = !off && isDown(b) && !(chord && (b === 8 || b === 9)) && !(b === 2 && xSkipped);
      setJoyButton(input, b, down);
      if (down && BUTTON_KEYS[b] && !(b === 0 && aWasUi)) now.add(BUTTON_KEYS[b]);
    }
    for (const code of now) if (!held.has(code)) setKeyBits(input, KEYS[code], SRC.PAD, true);
    for (const code of held) if (!now.has(code)) setKeyBits(input, KEYS[code], SRC.PAD, false);
    held.clear();
    for (const code of now) held.add(code);
    virtualPad.tapped.clear();
  };
  // read on the browser's display clock, and (main.js) at every frame of the game: a page in the background gets no
  // animation frames
  const tick = () => { poll(); requestAnimationFrame(tick); };
  requestAnimationFrame(tick);
  window.addEventListener('gamepadconnected', poll);
  window.addEventListener('gamepaddisconnected', poll);
  return poll;
}
