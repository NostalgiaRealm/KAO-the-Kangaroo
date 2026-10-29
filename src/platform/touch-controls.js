/** Touch-screen detection and the on-screen movement stick (browser adaptation).
 * The stick graphic follows the RedCat Spookkasteel port. KAO itself has tank
 * controls with digital intent, as on keyboard and controller: up runs, down
 * walks back, left/right turn, and diagonals combine them. While Look is held
 * the same directions aim the camera, as the original Look key does. */
export const STICK_ACTIONS = Object.freeze(['forward', 'backward', 'turnLeft', 'turnRight']);
const DEAD_ZONE = .25;
// A direction counts when it lies within 67.5 degrees of the finger: eight sectors.
const SECTOR = Math.sin(Math.PI / 8);

export function normalizeTouchPreference(value) {
  return value === 'on' || value === 'off' ? value : 'auto';
}

/** Phones, tablets and touch laptops with no fine primary pointer. A touch is
 * also detected the first time one reaches the page (see `noteTouch`). */
export function isTouchDevice({navigator: device = globalThis.navigator, matchMedia = globalThis.matchMedia?.bind(globalThis)} = {}) {
  const ua = device?.userAgent || '', touches = Number(device?.maxTouchPoints || 0);
  if (device?.userAgentData?.mobile === true) return true;
  if (/Android|iPhone|iPad|iPod|IEMobile|Opera Mini|Mobile/i.test(ua)) return true;
  // iPadOS reports itself as a Macintosh with touch points.
  if (touches > 1 && (/Macintosh/i.test(ua) || device?.platform === 'MacIntel')) return true;
  try { return touches > 0 && !!matchMedia?.('(pointer: coarse)').matches; } catch { return false; }
}

export function touchControlsEnabled(preference, {device = false, touched = false} = {}) {
  const p = normalizeTouchPreference(preference);
  return p === 'on' || (p === 'auto' && (device || touched));
}

/** Finger offset from the stick centre, in pixels, to held actions. */
export function stickActions(dx, dy, radius) {
  const distance = Math.hypot(dx, dy);
  if (!(radius > 0) || distance < radius * DEAD_ZONE) return [];
  const x = dx / distance, y = dy / distance, actions = [];
  if (y < -SECTOR) actions.push('forward');
  if (y > SECTOR) actions.push('backward');
  if (x < -SECTOR) actions.push('turnLeft');
  if (x > SECTOR) actions.push('turnRight');
  return actions;
}

/** Drives `input` from the stick element: digital directions for the tank
 * controls and native axes for the camera-relative mode. Every explicit input clear (pause,
 * focus loss, rotation) also releases the stick, its capture and the knob. */
export function attachTouchStick(input, stick, {knob = stick.querySelector('.touch-move-knob'), onTouch = () => {}} = {}) {
  const abort = new AbortController(), opts = {signal: abort.signal, passive: false};
  let pointer = null;
  const render = (dx = 0, dy = 0) => {
    if (knob) knob.style.transform = dx || dy ? `translate(${dx}px, ${dy}px)` : '';
    stick.classList.toggle('is-pressed', !!pointer);
    stick.dataset.held = pointer ? stickActions(dx, dy, pointer.radius).join(' ') : '';
  };
  const update = event => {
    const dx = event.clientX - pointer.x, dy = event.clientY - pointer.y, distance = Math.hypot(dx, dy);
    const travel = distance > pointer.radius ? pointer.radius / distance : 1;
    input.setSource('touch:stick', stickActions(dx, dy, pointer.radius));
    // PD097: the camera-relative adapter reads the stick direction as native axes.
    const outside = distance >= pointer.radius * DEAD_ZONE, clamp = v => Math.max(-1, Math.min(1, v / pointer.radius));
    input.setAxes?.('touch:stick', outside ? Math.round(clamp(dx) * 1000) : 0, outside ? Math.round(clamp(dy) * 1000) : 0);
    render(dx * travel, dy * travel);
  };
  const release = () => {
    if (!pointer) return;
    const {id} = pointer;pointer = null;
    input.removeSource('touch:stick');
    try { if (stick.hasPointerCapture?.(id)) stick.releasePointerCapture(id); } catch { /* Already released. */ }
    render();
  };
  stick.addEventListener('pointerdown', event => {
    if (pointer || (event.button != null && event.button !== 0)) return;
    event.preventDefault();onTouch(event);
    const bounds = stick.getBoundingClientRect();
    pointer = {id: event.pointerId, x: bounds.left + bounds.width / 2, y: bounds.top + bounds.height / 2,
      radius: Math.max(1, Math.min(bounds.width, bounds.height) * .34)};
    try { stick.setPointerCapture(event.pointerId); } catch { /* Window release still clears. */ }
    update(event);
  }, opts);
  stick.addEventListener('pointermove', event => { if (pointer?.id === event.pointerId) { event.preventDefault(); update(event); } }, opts);
  for (const type of ['pointerup', 'pointercancel', 'lostpointercapture'])
    stick.addEventListener(type, event => { if (pointer?.id === event.pointerId) release(); }, opts);
  stick.addEventListener('contextmenu', event => event.preventDefault(), opts);
  const stopClear = input.onClear(release);
  return () => { release(); stopClear(); abort.abort(); };
}
