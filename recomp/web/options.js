// The Options dialog of the page (PD174; markup in recomp.html #options): the settings of settings.js, fullscreen, and
// the export of a save as the original .sav file (the 1.x port's PD161). Opened with the ⚙ button, shown while one of
// the game's menus is up (and before the game starts), or with F10. PD204: F9 hides or shows the button (once per press,
// the key is not the game's); without a keyboard a controller's Select + Start, or a three-finger tap, shows it again
// and opens the Options, where the D-pad moves, left/right change a value, A presses and B or Start closes.
import { saveSettings } from './settings.js';

const SAVE = /^(current|kao[1-9])\.sav$/;

export function startOptions({ settings, apply, listSaves, picture = () => null, onOpen = () => {} }) {
  const dialog = document.getElementById('options'), form = document.getElementById('options-form');
  const gear = document.getElementById('options-open');
  const status = document.getElementById('export-status');
  const field = (name) => form.elements.namedItem(name);

  // the picture's size and samples as drawn (A2 Racer 4's effective-size line, SuperKarts' MSAA fallback note); the
  // renderer takes a change at its next frame, so it is read again a moment later
  const info = document.getElementById('picture-info');
  const showPicture = () => {
    const p = picture();
    document.getElementById('renderScale-value').textContent = settings.renderScale.toFixed(2).replace(/0$/, '') + '×';
    if (!p || !p.width) { info.textContent = ''; return; }
    let t = `3D picture: ${p.width} × ${p.height} pixels at ${settings.renderScale}×${p.limited ? ' · GPU limit' : ''}`;
    if (p.fallback) t += ` · ${p.fallback.width} × ${p.fallback.height}${p.fallback.samples > 1 ? ` with ${p.fallback.samples}× MSAA` : ''} could not be allocated, so this is used instead${p.samples > 1 ? ` (${p.samples}× MSAA)` : p.requested ? ' (MSAA off)' : ''}`;
    else if (p.requested) t += !p.samples ? ' · this graphics card has no MSAA: edge smoothing stays off'
      : p.samples !== p.requested ? ` · ${p.requested}× MSAA is not available here: ${p.samples}× is used` : ` · ${p.samples}× MSAA`;
    info.textContent = t;
  };
  let infoTimer = 0;
  const showPictureSoon = () => { showPicture(); clearTimeout(infoTimer); infoTimer = setTimeout(showPicture, 150); };
  const fill = () => {
    field('volume').value = settings.volume;
    field('resolution').value = settings.resolution;
    field('renderScale').value = settings.renderScale;
    field('msaa').value = String(settings.msaa);
    field('touch').value = settings.touch;
    field('controls').value = settings.controls;
    field('aspect').value = settings.aspect;
    field('deadzone').value = settings.deadzone;
    document.getElementById('deadzone-value').textContent = Math.round(settings.deadzone * 100) + ' %';
    showPictureSoon();
  };
  form.addEventListener('input', () => {
    settings.volume = +field('volume').value;
    settings.resolution = field('resolution').value;
    settings.renderScale = +field('renderScale').value;
    settings.msaa = +field('msaa').value;
    settings.touch = field('touch').value;
    settings.controls = field('controls').value;
    settings.aspect = field('aspect').value;
    settings.deadzone = +field('deadzone').value;
    document.getElementById('deadzone-value').textContent = Math.round(settings.deadzone * 100) + ' %';
    saveSettings(settings);
    apply(settings);
    showPictureSoon();
  });

  const exportSlot = document.getElementById('export-slot');
  const open = async () => {
    fill();
    status.textContent = '';
    exportSlot.replaceChildren();
    const saves = await listSaves().catch(() => ({}));
    const names = Object.keys(saves).filter((n) => SAVE.test(n)).sort((a, b) => (a === 'current.sav' ? -1 : b === 'current.sav' ? 1 : a.localeCompare(b, 'en', { numeric: true })));
    for (const n of names) exportSlot.append(new Option(n === 'current.sav' ? 'Current game (current.sav)' : `Slot ${n.match(/\d/)[0]} (${n})`, n));
    document.getElementById('export-save').disabled = !names.length;
    if (!names.length) status.textContent = 'No saved game yet.';
    dialog._saves = saves;
    if (!dialog.open) { dialog.showModal(); onOpen(); }   // PD204: opened in play, the game pauses (its own pause menu)
  };
  document.getElementById('export-save').addEventListener('click', () => {
    const name = exportSlot.value, bytes = dialog._saves && dialog._saves[name];
    if (!bytes) return;
    const a = document.createElement('a');
    a.href = URL.createObjectURL(new Blob([bytes], { type: 'application/octet-stream' }));
    a.download = name;
    a.click();
    setTimeout(() => URL.revokeObjectURL(a.href), 1000);
    status.textContent = `${name} exported (${bytes.length} bytes).`;
  });
  document.getElementById('options-fullscreen').addEventListener('click', () => {
    if (document.fullscreenElement) document.exitFullscreen?.().catch(() => {});
    else document.documentElement.requestFullscreen?.().catch(() => {});
  });
  document.getElementById('options-close').addEventListener('click', () => dialog.close());
  gear.addEventListener('click', () => open());
  // the button where the game shows a menu (or has not started; in play it would cover the picture), unless hidden
  let wanted = true;
  const showGear = () => { gear.hidden = !(wanted && settings.gear); };
  const setGear = (on) => { settings.gear = on; saveSettings(settings); showGear(); };
  const restore = () => { setGear(true); if (!dialog.open) open(); };
  window.addEventListener('keydown', (e) => {
    if (e.code === 'F10' && !dialog.open) { e.preventDefault(); e.stopImmediatePropagation(); open(); }
    if (e.code === 'F9') { e.preventDefault(); e.stopImmediatePropagation(); if (!e.repeat) setGear(!settings.gear); }
  }, true);
  window.addEventListener('keyup', (e) => { if (e.code === 'F9') { e.preventDefault(); e.stopImmediatePropagation(); } }, true);
  // three fingers at once anywhere (not one of the game's touch gestures)
  window.addEventListener('touchstart', (e) => { if (e.touches.length === 3) { e.preventDefault(); restore(); } }, { capture: true, passive: false });

  // a controller: Select + Start together opens the Options; in them the D-pad or stick moves between the fields
  const PAD = { A: 0, B: 1, SELECT: 8, START: 9, UP: 12, DOWN: 13, LEFT: 14, RIGHT: 15 };
  let prev = new Set();
  const focusables = () => [...dialog.querySelectorAll('input, select, button')].filter((el) => !el.disabled && el.offsetParent !== null);
  const step = (el, dir) => {
    if (el.tagName === 'SELECT') { el.selectedIndex = Math.max(0, Math.min(el.options.length - 1, el.selectedIndex + dir)); }
    else if (el.type === 'range') { if (dir > 0) el.stepUp(); else el.stepDown(); }
    else return;
    el.dispatchEvent(new Event('input', { bubbles: true }));
    el.dispatchEvent(new Event('change', { bubbles: true }));
  };
  const pollPad = () => {
    const pad = [...(navigator.getGamepads?.() || [])].find((p) => p && p.connected);
    const now = new Set();
    if (pad) {
      pad.buttons.forEach((b, k) => { if (b && (b.pressed || b.value > 0.5)) now.add(k); });
      const [x = 0, y = 0] = pad.axes;
      if (y < -0.6) now.add(PAD.UP); if (y > 0.6) now.add(PAD.DOWN); if (x < -0.6) now.add(PAD.LEFT); if (x > 0.6) now.add(PAD.RIGHT);
    }
    const hit = (b) => now.has(b) && !prev.has(b);
    if (now.has(PAD.SELECT) && now.has(PAD.START) && (hit(PAD.SELECT) || hit(PAD.START))) restore();
    else if (dialog.open) {
      const list = focusables(), at = list.indexOf(document.activeElement);
      if (hit(PAD.DOWN) || hit(PAD.UP)) (list[(at + (hit(PAD.DOWN) ? 1 : -1) + list.length) % list.length] || list[0])?.focus();
      if (hit(PAD.LEFT) || hit(PAD.RIGHT)) { const el = document.activeElement; if (dialog.contains(el)) step(el, hit(PAD.RIGHT) ? 1 : -1); }
      if (hit(PAD.A)) { const el = document.activeElement; if (dialog.contains(el) && el.tagName === 'BUTTON') el.click(); }
      if (hit(PAD.B) || (hit(PAD.START) && !now.has(PAD.SELECT))) dialog.close();
    }
    prev = now;
  };
  const tick = () => { pollPad(); requestAnimationFrame(tick); };
  requestAnimationFrame(tick);
  showGear();
  return {
    dialog,
    /** The ⚙ button only where the game shows a menu (or has not started): in play it would cover the picture. */
    showGear: (on) => { wanted = on; showGear(); },
    isOpen: () => dialog.open,
    pollPad,
  };
}
