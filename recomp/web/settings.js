// The page's own settings (PD174): the 1.x port's Browser options that make sense around the original game, which keeps
// its own Options (music and sound volume, brightness, keys). Stored in localStorage; without it the defaults apply.
//   volume      master volume over the game's own levels, 0..1
//   scale       the picture: 'auto' (enough for the screen's pixels, at most 4) or 1..4 times the game's 640x480
//   touch       touch controls: 'auto' (touch screens and after a first touch), 'on', 'off'
//   controls    'camera': the original camera-relative mode (kao.ini CameraRelativeControll, PD168); 'tank': the PC
//               release's tank controls. Read by the game at its start: a change takes effect at the next start.
//   aspect      the picture's shape (PD173, PD187): 'auto' a display mode of the window's shape, 4:3 to 21:9, with the
//               original's vertical view (the game draws its menus and counters scaled to the mode's width; wider
//               windows get 21:9 with bars at the sides, narrower ones 4:3 with bars above and below); '4:3' the
//               original mode. Takes effect at the next start. Replaces 1.x-era 'wide' (its false was only a default).
//   deadzone    the controller stick's dead zone, 0.05..0.7 (the original asks DirectInput for 0.5)
const KEY = 'kao-recomp:settings';
export const DEFAULTS = { volume: 1, scale: 'auto', touch: 'auto', controls: 'camera', aspect: 'auto', deadzone: 0.2 };

const clamp = (v, lo, hi, d) => (Number.isFinite(+v) ? Math.min(hi, Math.max(lo, +v)) : d);

export function loadSettings() {
  let raw = {};
  try { raw = JSON.parse(localStorage.getItem(KEY) || '{}') || {}; } catch { raw = {}; }
  return {
    volume: clamp(raw.volume, 0, 1, DEFAULTS.volume),
    scale: ['auto', 1, 2, 3, 4].includes(raw.scale) ? raw.scale : DEFAULTS.scale,
    touch: ['auto', 'on', 'off'].includes(raw.touch) ? raw.touch : DEFAULTS.touch,
    controls: ['camera', 'tank'].includes(raw.controls) ? raw.controls : DEFAULTS.controls,
    aspect: ['auto', '4:3'].includes(raw.aspect) ? raw.aspect : DEFAULTS.aspect,
    deadzone: clamp(raw.deadzone, 0.05, 0.7, DEFAULTS.deadzone),
  };
}

export function saveSettings(s) {
  try { localStorage.setItem(KEY, JSON.stringify(s)); } catch { /* no storage: this visit only */ }
}

/** The display mode for the window's shape: 480 lines, its width (4:3 to 21:9, even), or null for the 4:3 mode. */
export function wideMode(s, w, h) {
  if (s.aspect !== 'auto' || !w || !h) return null;
  const a = Math.min(21 / 9, w / h);
  if (a < 4 / 3 + 0.02) return null;
  return [2 * Math.round((480 * a) / 2), 480];
}

/** The framebuffer scale for 'auto': the canvas's pixel height over 480, rounded up, 1..4. */
export function scaleFor(s, canvas) {
  if (s.scale !== 'auto') return s.scale;
  return Math.max(1, Math.min(4, Math.ceil((canvas.height || 480) / 480)));
}
