// The Options dialog of the page (PD174; markup in recomp.html #options): the settings of settings.js, fullscreen, and
// the export of a save as the original .sav file (the 1.x port's PD161). Opened with the ⚙ button, shown while one of
// the game's menus is up (and before the game starts), or with F10.
import { saveSettings } from './settings.js';

const SAVE = /^(current|kao[1-9])\.sav$/;

export function startOptions({ settings, apply, listSaves, picture = () => null }) {
  const dialog = document.getElementById('options'), form = document.getElementById('options-form');
  const gear = document.getElementById('options-open');
  const status = document.getElementById('export-status');
  const field = (name) => form.elements.namedItem(name);

  // the picture's size and samples as drawn (A2 Racer 4's effective-size line, SuperKarts' MSAA fallback note); the
  // renderer takes a change at its next frame, so it is read again a moment later
  const info = document.getElementById('picture-info');
  const showPicture = () => {
    const p = picture();
    document.getElementById('renderScale-value').textContent = settings.renderScale + ' %';
    if (!p || !p.width) { info.textContent = ''; return; }
    let t = `3D picture: ${p.width} × ${p.height} pixels${p.limited ? ' · GPU limit' : ''}`;
    if (p.requested) t += !p.samples ? ' · this graphics card has no MSAA: edge smoothing stays off'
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
    if (!dialog.open) dialog.showModal();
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
  window.addEventListener('keydown', (e) => { if (e.code === 'F10' && !dialog.open) { e.preventDefault(); e.stopImmediatePropagation(); open(); } }, true);
  return {
    dialog,
    /** The ⚙ button only where the game shows a menu (or has not started): in play it would cover the picture. */
    showGear: (on) => { gear.hidden = !on; },
    isOpen: () => dialog.open,
  };
}
