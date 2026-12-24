// On-screen touch controls: a stick and buttons that act as a second gamepad (gamepad.js virtualPad), so they reach the
// game exactly as a controller does: the stick as the DirectInput joystick (and the arrow keys in the menus), the
// buttons as the kao.set default keys (and Enter in the menus for Jump). The labels and layout follow the 1.x port's
// touch overlay (index.html there). Shown on touch screens, or after the first touch.
import { virtualPad } from './gamepad.js';
import { t, onTextLanguage } from './text.js';

const BUTTONS = [
  // [standard button index, label (text.js), class]
  [9, 'tPause', 'tc-pause'],
  [4, 'tStepL', 'tc-small'], [3, '180°', 'tc-small'], [5, 'tStepR', 'tc-small'],
  [11, 'tLook', 'tc-small'], [10, 'tCamera', 'tc-small'], [8, 'tFlag', 'tc-small'],
  [1, 'tTail', 'tc-tail'], [7, 'tGlove', 'tc-glove'], [2, 'tPunch', 'tc-punch'], [0, 'tJump', 'tc-jump'],
];

export function startTouch(root) {
  const stick = root.querySelector('.tc-stick'), knob = root.querySelector('.tc-knob');
  const row = root.querySelector('.tc-row'), pad = root.querySelector('.tc-pad'), near = root.querySelector('.tc-near');
  const els = [];
  for (const [b, label, cls] of BUTTONS) {
    const el = document.createElement('button');
    const name = () => { el.textContent = label === '180°' ? label : t(label); };
    name(); onTextLanguage(name);
    el.className = cls;
    el.dataset.button = b;
    (cls === 'tc-small' || cls === 'tc-pause' ? row : pad).appendChild(el);
    els.push(el);
    const pointers = new Set();
    const up = (e) => {
      pointers.delete(e.pointerId);
      if (!pointers.size) { virtualPad.buttons.delete(b); el.classList.remove('held'); }
    };
    el.addEventListener('pointerdown', (e) => {
      e.preventDefault();
      try { el.setPointerCapture(e.pointerId); } catch { /* a pointer that is already gone */ }
      pointers.add(e.pointerId);
      virtualPad.buttons.add(b); virtualPad.tapped.add(b);
      el.classList.add('held');
    });
    for (const t of ['pointerup', 'pointercancel', 'lostpointercapture']) el.addEventListener(t, up);
  }
  // PD201: held upright the top row is out of thumb reach: ◀ Step, Step ▶ and Camera go above the stick, back to the row
  // when the screen turns (the row's order kept)
  const NEAR = new Set([4, 5, 10]), upright = matchMedia('(orientation: portrait)');
  const arrange = () => { for (const el of els) if (el.parentNode !== pad) (upright.matches && NEAR.has(+el.dataset.button) ? near : row).appendChild(el); };
  upright.addEventListener('change', arrange);
  arrange();

  let stickId = null;
  const move = (e) => {
    const r = stick.getBoundingClientRect(), radius = r.width / 2;
    let dx = (e.clientX - (r.left + radius)) / radius, dy = (e.clientY - (r.top + radius)) / radius;
    const len = Math.hypot(dx, dy);
    if (len > 1) { dx /= len; dy /= len; }
    virtualPad.axes[0] = dx;
    virtualPad.axes[1] = dy;
    knob.style.transform = `translate(${dx * radius * 0.6}px, ${dy * radius * 0.6}px)`;
  };
  const release = (e) => {
    if (e.pointerId !== stickId) return;
    stickId = null;
    virtualPad.axes[0] = virtualPad.axes[1] = 0;
    knob.style.transform = '';
  };
  stick.addEventListener('pointerdown', (e) => { e.preventDefault(); stickId = e.pointerId; try { stick.setPointerCapture(e.pointerId); } catch { /* gone */ } move(e); });
  stick.addEventListener('pointermove', (e) => { if (e.pointerId === stickId) move(e); });
  for (const t of ['pointerup', 'pointercancel', 'lostpointercapture']) stick.addEventListener(t, release);

  // mode (Options, PD174): 'auto' shows them on touch screens and after a first touch, 'on' always, 'off' never
  let mode = 'auto', touched = matchMedia('(pointer: coarse)').matches || new URLSearchParams(location.search).has('touch');
  const update = () => root.classList.toggle('on', mode === 'on' || (mode === 'auto' && touched));
  update();
  window.addEventListener('touchstart', () => { touched = true; update(); }, { once: true, passive: true });
  // everything let go when the page loses focus or turns
  const clear = () => { virtualPad.buttons.clear(); virtualPad.tapped.clear(); virtualPad.axes[0] = virtualPad.axes[1] = 0; knob.style.transform = ''; for (const el of root.querySelectorAll('.held')) el.classList.remove('held'); };
  window.addEventListener('blur', clear);
  window.addEventListener('orientationchange', clear);
  return { clear, setMode: (m) => { mode = m; if (mode === 'off') clear(); update(); } };
}
