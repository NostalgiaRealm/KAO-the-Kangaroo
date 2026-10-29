import { nativeAxis } from '../game/camera-relative-controls.js';
/** Names and defaults are from the supplied kao.set and disc read_me_eng.rtf.
 * These bindings inventory actions; their presence does not imply implemented gameplay. */
export const ACTIONS = Object.freeze({
  forward: { label: 'Run forward', keys: ['ArrowUp'], pad: 'Left stick up / D-pad up' },
  backward: { label: 'Walk backward', keys: ['ArrowDown'], pad: 'Left stick down / D-pad down' },
  turnLeft: { label: 'Turn left', keys: ['ArrowLeft'], pad: 'Left stick left / D-pad left' },
  turnRight: { label: 'Turn right', keys: ['ArrowRight'], pad: 'Left stick right / D-pad right' },
  turnAround: { label: 'Turn around', keys: ['ShiftLeft'], pad: 'Y / Triangle' },
  checkpoint: { label: 'Drop checkpoint', keys: ['Enter'], pad: 'View / Select' },
  look: { label: 'Camera look', keys: ['Numpad0'], pad: 'Right stick button' },
  punch: { label: 'Punch', keys: ['ControlLeft'], pad: 'X / Square' },
  tail: { label: 'Hit with tail', keys: ['AltLeft'], pad: 'B / Circle' },
  glove: { label: 'Throw glove', keys: ['ShiftRight'], pad: 'Right trigger' },
  strafeLeft: { label: 'Strafe left', keys: ['KeyZ'], pad: 'Left shoulder' },
  strafeRight: { label: 'Strafe right', keys: ['KeyX'], pad: 'Right shoulder' },
  jump: { label: 'Jump (hold for height)', keys: ['Space'], pad: 'A / Cross' },
  cameraHome: { label: 'Reset camera (hold for close view)', keys: ['Home'], pad: 'Left stick button' },
  pause: { label: 'Pause / Back', keys: ['Escape'], pad: 'Menu / Start' },
});
const PAD_BUTTONS = { 0: 'jump', 1: 'tail', 2: 'punch', 3: 'turnAround', 4: 'strafeLeft', 5: 'strafeRight', 7: 'glove', 8: 'checkpoint', 9: 'pause', 10: 'cameraHome', 11: 'look', 12: 'forward', 13: 'backward', 14: 'turnLeft', 15: 'turnRight' };

export class ActionInput {
  constructor(bindings = {}) {
    this.bindings = Object.fromEntries(Object.entries(ACTIONS).map(([a, d]) => [a, bindings[a] || d.keys]));
    this.sources = new Map(); this.held = new Set(); this.pressed = new Set(); this.released = new Set();
    this.keysDown = new Set(); this.blockedKeys = new Set();
    this.padHeld = new Map(); this.blockedPads = new Map(); this.clearListeners = new Set();
    // PD097: analog stick axes in native joystick units (55a7c8/55a7cc, +-1000).
    this.axes = new Map();
  }
  setAxes(source, x, y) { if (x || y) this.axes.set(source, { x, y }); else this.axes.delete(source); }
  /** Per axis, the source with the largest deflection (one native joystick). */
  currentAxes() {
    let x = 0, y = 0;
    for (const a of this.axes.values()) { if (Math.abs(a.x) > Math.abs(x)) x = a.x; if (Math.abs(a.y) > Math.abs(y)) y = a.y; }
    return { x, y };
  }
  setSource(source, actions) {
    this.sources.set(source, new Set(actions));
    this.refresh();
  }
  removeSource(source) { this.sources.delete(source); this.axes.delete(source); this.refresh(); }
  refresh() {
    const now = new Set([...this.sources.values()].flatMap(s => [...s]));
    for (const a of now) if (!this.held.has(a)) this.pressed.add(a);
    for (const a of this.held) if (!now.has(a)) this.released.add(a);
    this.held = now;
  }
  observeKey(code, down, repeat) {
    if (!down) { this.keysDown.delete(code); this.blockedKeys.delete(code); return true; }
    // A fresh DOM keydown also recovers a release that happened outside the tab.
    if (repeat === false) this.blockedKeys.delete(code);
    this.keysDown.add(code);
    return !this.blockedKeys.has(code);
  }
  suppressKey(code) { this.keysDown.add(code); this.blockedKeys.add(code); this.removeSource(`key:${code}`); }
  key(code, down) {
    const source = `key:${code}`;
    const allowed = this.observeKey(code, down);
    if (down && allowed) this.setSource(source, Object.entries(this.bindings).filter(([, c]) => c.includes(code)).map(([a]) => a));
    else this.removeSource(source);
  }
  disconnectGamepad(index) {
    const source = `pad:${index}`;
    this.padHeld.delete(source); this.blockedPads.delete(source); this.removeSource(source);
  }
  gamepads(pads, deadzone = 0.2) {
    const live = new Set();
    for (const p of pads || []) {
      if (!p?.connected) continue;
      const source = `pad:${p.index}`; live.add(source);
      const actions = [];
      for (const [b, action] of Object.entries(PAD_BUTTONS)) if (p.buttons[b]?.pressed || p.buttons[b]?.value > 0.5) actions.push(action);
      const [x = 0, y = 0] = p.axes || [];
      // Digital directional intent (the original 004a5600 actions) drives the
      // tank controls; the scaled axes also feed the camera-relative adapter.
      if (x < -deadzone) actions.push('turnLeft'); if (x > deadzone) actions.push('turnRight');
      if (y < -deadzone) actions.push('forward'); if (y > deadzone) actions.push('backward');
      const raw = new Set(actions), blocked = this.blockedPads.get(source) || new Set();
      for (const action of blocked) if (!raw.has(action)) blocked.delete(action);
      this.padHeld.set(source, raw); this.blockedPads.set(source, blocked);
      this.setSource(source, actions.filter(action => !blocked.has(action)));
      const xBlocked = blocked.has('turnLeft') || blocked.has('turnRight'), yBlocked = blocked.has('forward') || blocked.has('backward');
      this.setAxes(source, xBlocked ? 0 : nativeAxis(x, deadzone), yBlocked ? 0 : nativeAxis(y, deadzone));
    }
    for (const source of new Set([...this.padHeld.keys(), ...this.sources.keys()])) if (source.startsWith('pad:') && !live.has(source)) this.disconnectGamepad(Number(source.slice(4)));
  }
  consume() {
    const state = { held: new Set(this.held), pressed: new Set(this.pressed), released: new Set(this.released), axes: this.currentAxes() };
    this.pressed.clear(); this.released.clear();
    return state;
  }
  onClear(callback) { this.clearListeners.add(callback); return () => this.clearListeners.delete(callback); }
  clear() {
    // Explicit UI/focus boundaries require a physical release before repeating
    // the same intent. Ordinary simulation/retry keeps the existing held state.
    for (const code of this.keysDown) this.blockedKeys.add(code);
    for (const [source, actions] of this.padHeld) this.blockedPads.set(source, new Set(actions));
    this.sources.clear(); this.axes.clear(); this.held.clear(); this.pressed.clear(); this.released.clear();
    for (const callback of this.clearListeners) callback();
  }
}

export function attachInput(input, { target = window, onBlur = () => {}, touchRoot = document } = {}) {
  const abort = new AbortController(), opts = { signal: abort.signal }, pointers = new Map();
  const clearTouch = input.onClear(() => {
    const active = [...pointers]; pointers.clear();
    for (const [id, button] of active) {
      button.classList.remove('held');
      if (button.hasPointerCapture?.(id)) button.releasePointerCapture(id);
    }
  });
  const key = down => e => {
    if (!input.observeKey(e.code, down, e.repeat)) { e.preventDefault(); return; }
    if (/^(INPUT|SELECT|TEXTAREA)$/.test(e.target.tagName) || e.target.isContentEditable) return;
    // Buttons already implement Enter/Space activation. Feeding the same press
    // to menuInput would activate twice and could pass through a new dialog.
    if (['BUTTON','SUMMARY'].includes(e.target.tagName) && (e.code === 'Enter' || e.code === 'Space')) return;
    if (Object.values(input.bindings).some(codes => codes.includes(e.code))) {
      if (e.target.tagName !== 'BUTTON') e.preventDefault();
      input.key(e.code, down);
    }
  };
  target.addEventListener('keydown', key(true), opts);
  target.addEventListener('keyup', e => { input.key(e.code, false); }, opts);
  const clear = () => { input.clear(); onBlur(); };
  target.addEventListener('blur', clear, opts);
  target.addEventListener('orientationchange', clear, opts);
  target.addEventListener('gamepaddisconnected', e => input.disconnectGamepad(e.gamepad.index), opts);
  document.addEventListener('visibilitychange', () => { if (document.hidden) clear(); }, opts);
  for (const button of touchRoot.querySelectorAll('[data-action]')) {
    button.addEventListener('pointerdown', e => {
      e.preventDefault(); button.setPointerCapture(e.pointerId);
      pointers.set(e.pointerId, button);
      input.setSource(`touch:${e.pointerId}`, [button.dataset.action]); button.classList.add('held');
    }, opts);
    const release = e => {
      if (pointers.get(e.pointerId) !== button) return;
      pointers.delete(e.pointerId); input.removeSource(`touch:${e.pointerId}`);
      if (![...pointers.values()].includes(button)) button.classList.remove('held');
    };
    for (const event of ['pointerup', 'pointercancel', 'lostpointercapture']) button.addEventListener(event, release, opts);
  }
  return () => { abort.abort(); input.clear(); clearTouch(); };
}
