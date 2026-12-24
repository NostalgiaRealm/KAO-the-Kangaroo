// The page's own settings (PD174): the 1.x port's Browser options that make sense around the original game, which keeps
// its own Options (music and sound volume, brightness, keys). Stored in localStorage; without it the defaults apply.
//   volume      master volume over the game's own levels, 0..1
//   resolution  the 3D picture's height (PD193, the A2 Racer 4 port's 3D resolution): 'auto' (the picture's own height
//               on the screen, in device pixels) or one of RESOLUTIONS in lines; the width follows the mode's shape.
//               Replaces 'scale' (PD174: 'auto' or 1..4 times 480 lines), taken over as 480 times it.
//   renderScale times that, 0.25..5 in steps of 0.25 (20 stops; PD204, the project's 3D settings rule). 2.1.3 and
//               earlier stored 25..200 % in steps of 5, taken over as that / 100 to the nearest stop.
//   msaa        edge smoothing: 0 (off), 2, 4, 8 samples (the SuperKarts ports' MSAA; the GPU may offer fewer)
//   touch       touch controls: 'auto' (touch screens and after a first touch), 'on', 'off'
//   controls    'camera': the original camera-relative mode (kao.ini CameraRelativeControll, PD168); 'tank': the PC
//               release's tank controls. Read by the game at its start: a change takes effect at the next start.
//   aspect      the picture's shape (PD173, PD187, PD200): 'auto' a display mode of the window's shape, from 4:1 to
//               0.375:1 (beyond: bars), filling the screen: wider than 4:3 480 lines with the original's vertical
//               view, narrower (phones held upright) 640 wide with its horizontal view; the 2D keeps its 4:3 shape
//               (recomp/host/hud-shape.js); '4:3' the original mode. Takes effect at once, and the mode follows
//               the window (PD202: the worker changes the game's mode). Replaces 1.x-era 'wide' (its false was only
//               a default).
//   deadzone    the controller stick's dead zone, 0.05..0.7 (the original asks DirectInput for 0.5)
//   language    the language last chosen (chooser.js or the settings; kao.ini's names), null: not chosen yet
//   skipButton  the Skip button during the logos and films (PD210); E, Square / X and a tap skip without it as well
//   fps         the FPS counter (PD211)
//   vibration   controller vibration (PD206)
//   ('gear', 2.1 and 2.2: F9 used to be remembered. F9 now hides every button of the port for the visit only.)
import { LANGS } from './text.js';

const KEY = 'kao-recomp:settings';
export const DEFAULTS = { volume: 1, resolution: 'auto', renderScale: 1, msaa: 0, touch: 'auto', controls: 'camera', aspect: 'auto', deadzone: 0.2, language: null, skipButton: true, fps: false, vibration: true };
export const SCALE_STOPS = Array.from({ length: 20 }, (_, k) => (k + 1) / 4);
export const RESOLUTIONS = ['auto', '480', '720', '960', '1080', '1440', '1920', '2160'];

const clamp = (v, lo, hi, d) => (Number.isFinite(+v) ? Math.min(hi, Math.max(lo, +v)) : d);

export function loadSettings() {
  let raw = {};
  try { raw = JSON.parse(localStorage.getItem(KEY) || '{}') || {}; } catch { raw = {}; }
  return {
    volume: clamp(raw.volume, 0, 1, DEFAULTS.volume),
    resolution: RESOLUTIONS.includes(String(raw.resolution)) ? String(raw.resolution)
      : [1, 2, 3, 4].includes(raw.scale) ? String(480 * raw.scale) : DEFAULTS.resolution,
    renderScale: scaleOf(raw.renderScale),
    msaa: [0, 2, 4, 8].includes(raw.msaa) ? raw.msaa : DEFAULTS.msaa,
    touch: ['auto', 'on', 'off'].includes(raw.touch) ? raw.touch : DEFAULTS.touch,
    controls: ['camera', 'tank'].includes(raw.controls) ? raw.controls : DEFAULTS.controls,
    aspect: ['auto', '4:3'].includes(raw.aspect) ? raw.aspect : DEFAULTS.aspect,
    deadzone: clamp(raw.deadzone, 0.05, 0.7, DEFAULTS.deadzone),
    language: raw.language in LANGS ? raw.language : null,
    skipButton: raw.skipButton !== false,
    fps: raw.fps === true,
    vibration: raw.vibration !== false,
  };
}

/** A stored render scale as one of the 20 stops: a factor 0.25..5, or a 2.1.3-era percentage (above 5). */
export function scaleOf(v) {
  let x = Number(v);
  if (!Number.isFinite(x) || x <= 0) return DEFAULTS.renderScale;
  if (x > 5) x /= 100;
  return Math.min(5, Math.max(0.25, Math.round(x * 4) / 4));
}

export function saveSettings(s) {
  try { localStorage.setItem(KEY, JSON.stringify(s)); } catch { /* no storage: this visit only */ }
}

/** The display mode for the window's shape (even sizes): wider than 4:3 480 lines and its width (up to 4:1), narrower
 *  640 wide and its height (down to 0.375:1, PD200), or null for the 4:3 mode. */
export function wideMode(s, w, h) {
  if (s.aspect !== 'auto' || !w || !h) return null;
  const a = Math.min(4, Math.max(0.375, w / h));
  if (a > 4 / 3 + 0.02) return [2 * Math.round((480 * a) / 2), 480];
  if (a < 4 / 3 - 0.02) return [640, 2 * Math.round(640 / a / 2)];
  return null;
}

/** The renderer's part of the settings (gl-renderer.js configure). */
export const pictureOf = (s) => ({ resolution: s.resolution, renderScale: s.renderScale, msaa: s.msaa });
