// The settings of the page (PD174; markup in recomp.html #options): the values of settings.js, fullscreen, and the export
// of a save as the original .sav file (the 1.x port's PD161), in the language of the game (text.js). Opened with the ⚙
// button, shown while one of the game's menus is up (and on the language chooser), or with F10.
//   F9 (PD210) hides everything the port lays over the game's picture and shows it again: the ⚙ and these settings, the
//   touch controls, the Skip button, the FPS counter and the messages. It lasts for the visit, through every scene,
//   resize and change of input, and changes no setting; what is shown again is what the settings and the scene allow by
//   then. Once per press, and the key is not the game's. Without a keyboard three fingers at once or a controller's
//   Select + Start bring everything back; when nothing is hidden they open the settings, where the D-pad moves,
//   left/right change a value, A presses and B or Start closes.
import { saveSettings } from './settings.js';
import { LANGS, onTextLanguage, t } from './text.js';

const SAVE = /^(current|kao[1-9])\.sav$/;

export function startOptions({ settings, apply, listSaves, picture = () => null, onOpen = () => {}, onClose = () => {}, onBare = () => {} }) {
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
    const msaa = (n) => `${n}× MSAA`, out = [t('picture', { w: p.width, h: p.height, s: settings.renderScale }) + (p.limited ? ` (${t('gpuLimit')})` : '')];
    if (p.fallback) out.push(t('fallback', { f: `${p.fallback.width} × ${p.fallback.height}${p.fallback.samples > 1 ? `, ${msaa(p.fallback.samples)}` : ''}` }) + (p.samples > 1 ? `, ${msaa(p.samples)}` : ''));
    else if (p.requested) out.push(!p.samples ? t('noMsaa') : p.samples !== p.requested ? t('otherMsaa', { a: p.requested, b: p.samples }) : msaa(p.samples));
    info.textContent = out.join(' · ');
  };
  let infoTimer = 0;
  const showPictureSoon = () => { showPicture(); clearTimeout(infoTimer); infoTimer = setTimeout(showPicture, 150); };
  for (const [k, l] of Object.entries(LANGS)) { const o = new Option(l.name, k); o.lang = l.tag; field('language').append(o); }
  const BOXES = ['skipButton', 'fps', 'vibration'];
  const fill = () => {
    field('language').value = settings.language || 'ENG';
    for (const k of BOXES) field(k).checked = settings[k];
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
  form.addEventListener('submit', (e) => e.preventDefault());
  form.addEventListener('input', (e) => {
    // the language only from its own field: before the first choice it is still open
    if (e.target === field('language')) settings.language = field('language').value;
    for (const k of BOXES) settings[k] = field(k).checked;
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
    apply(settings, e.target.name);
    showPictureSoon();
  });

  const exportSlot = document.getElementById('export-slot');
  const open = async () => {
    fill();
    status.textContent = '';
    exportSlot.replaceChildren();
    const saves = await listSaves().catch(() => ({}));
    const names = Object.keys(saves).filter((n) => SAVE.test(n)).sort((a, b) => (a === 'current.sav' ? -1 : b === 'current.sav' ? 1 : a.localeCompare(b, 'en', { numeric: true })));
    for (const n of names) exportSlot.append(new Option(`${n === 'current.sav' ? t('current') : t('slot', { n: n.match(/\d/)[0] })} (${n})`, n));
    document.getElementById('export-save').disabled = !names.length;
    if (!names.length) status.textContent = t('noSave');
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
    status.textContent = t('exported', { name });
  });
  document.getElementById('options-fullscreen').addEventListener('click', () => {
    if (document.fullscreenElement) document.exitFullscreen?.().catch(() => {});
    else document.documentElement.requestFullscreen?.().catch(() => {});
  });
  document.getElementById('options-close').addEventListener('click', () => dialog.close());
  dialog.addEventListener('close', () => { if (document.activeElement instanceof HTMLElement && document.activeElement !== document.body && !document.getElementById('start')) document.activeElement.blur(); onClose(); });
  gear.addEventListener('click', () => open());
  onTextLanguage(() => { gear.title = t('gearHint'); if (dialog.open) showPicture(); });
  // the button where the game shows a menu (or has not started; in play it would cover the picture)
  let bare = false;
  const setBare = (on) => {
    if (bare === on) return;
    bare = on;
    if (on) {
      if (dialog.open) dialog.close();
      const el = document.activeElement;
      if (el && el.closest('#touch, #skip, #options-open')) el.blur();
    }
    document.body.classList.toggle('bare', on);
    onBare(on);
  };
  const restore = () => { if (bare) setBare(false); else if (!dialog.open) open(); };
  window.addEventListener('keydown', (e) => {
    if (e.code === 'F10' && !dialog.open) { e.preventDefault(); e.stopImmediatePropagation(); if (!e.repeat) { setBare(false); open(); } }
    if (e.code === 'F9') { e.preventDefault(); e.stopImmediatePropagation(); if (!e.repeat) setBare(!bare); }
  }, true);
  window.addEventListener('keyup', (e) => { if (e.code === 'F9' || e.code === 'F10') { e.preventDefault(); e.stopImmediatePropagation(); } }, true);
  // three fingers at once anywhere (not one of the game's touch gestures)
  window.addEventListener('touchstart', (e) => { if (e.touches.length === 3) { e.preventDefault(); restore(); } }, { capture: true, passive: false });

  // a controller: Select + Start together opens the Options; in them the D-pad or stick moves between the fields
  const PAD = { A: 0, B: 1, SELECT: 8, START: 9, UP: 12, DOWN: 13, LEFT: 14, RIGHT: 15 };
  let prev = new Set();
  const focusables = () => [...dialog.querySelectorAll('input, select, button')].filter((el) => !el.disabled && el.offsetParent !== null);
  const step = (el, dir) => {
    if (el.type === 'checkbox') el.checked = dir > 0;
    else if (el.tagName === 'SELECT') { el.selectedIndex = Math.max(0, Math.min(el.options.length - 1, el.selectedIndex + dir)); }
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
      if (hit(PAD.A)) { const el = document.activeElement; if (dialog.contains(el) && (el.tagName === 'BUTTON' || el.type === 'checkbox')) el.click(); }
      if (hit(PAD.B) || (hit(PAD.START) && !now.has(PAD.SELECT))) dialog.close();
    }
    prev = now;
  };
  const tick = () => { pollPad(); requestAnimationFrame(tick); };
  requestAnimationFrame(tick);
  return {
    dialog,
    /** The ⚙ button only where the game shows a menu (or has not started): in play it would cover the picture. */
    showGear: (on) => { if (gear.hidden === on) gear.hidden = !on; },
    isOpen: () => dialog.open,
    isBare: () => bare,
    pollPad,
  };
}
