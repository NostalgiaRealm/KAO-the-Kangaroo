export const DEFAULT_SETTINGS = Object.freeze({
  resolution: 'auto', renderScale: 100, masterVolume: 1,
  musicVolume: 1, effectsVolume: 1, videoVolume: 1, touch: 'auto',
  // PD097: camera-relative (kao.ini CameraRelativeControll=1) or the original PC tank controls.
  controls: 'camera',
  brightness:0.2, deadzone: 0.2, bindings: {},
});
export const RESOLUTIONS = Object.freeze({
  auto: 'Auto / native', full: 'Full screen resolution', '640x480': '640 × 480', '1280x720': '1280 × 720',
  '1920x1080': '1920 × 1080', '2560x1440': '2560 × 1440', '3840x2160': '3840 × 2160',
});
const clamp = (n, lo, hi, fallback) => typeof n === 'number' && Number.isFinite(n) ? Math.min(hi, Math.max(lo, n)) : fallback;
export function normalizeSettings(raw = {}) {
  if (!raw || typeof raw !== 'object' || Array.isArray(raw)) raw = {};
  const s = { ...DEFAULT_SETTINGS, bindings: {} };
  if (Object.hasOwn(RESOLUTIONS, raw.resolution)) s.resolution = raw.resolution;
  s.renderScale = clamp(raw.renderScale, 25, 200, 100);
  for (const key of ['masterVolume', 'musicVolume', 'effectsVolume', 'videoVolume']) s[key] = clamp(raw[key], 0, 1, 1);
  s.brightness = clamp(raw.brightness,0,1,0.2);
  s.deadzone = clamp(raw.deadzone, 0.05, 0.7, 0.2);
  if (['auto', 'on', 'off'].includes(raw.touch)) s.touch = raw.touch;
  if (['camera', 'tank'].includes(raw.controls)) s.controls = raw.controls;
  if (raw.bindings && typeof raw.bindings === 'object') {
    for (const [action, codes] of Object.entries(raw.bindings)) {
      if (Array.isArray(codes) && codes.length <= 4 && codes.every(c => typeof c === 'string' && /^[A-Za-z0-9]+$/.test(c))) s.bindings[action] = [...codes];
    }
  }
  return s;
}

/** Auto pixel budget on touch devices (PD134; PD101 960×540, PD090 1280×720): 854×480. */
export const TOUCH_AUTO_PIXELS = 854 * 480;
/** The selected preset is the exact base pixel size. CSS fits without stretching.
 * DPR is applied only in Auto mode; renderer pixel ratio must remain one.
 * `autoPixels` limits Auto's effective pixel ratio (never below 1). */
export function renderDimensions(settings, cssWidth, cssHeight, dpr = 1, maxSize = 16384, maxPixels = 33554432, { autoPixels = Infinity } = {}) {
  const s = normalizeSettings(settings);
  let width, height, budgeted = false;
  const fitted = s.resolution === 'auto' || s.resolution === 'full';
  if (fitted) {
    //PD101: 'full' is Auto without the touch-device budget.
    if (s.resolution === 'full') autoPixels = Infinity;
    const limit = Math.max(1, Math.sqrt(autoPixels / Math.max(1, cssWidth * cssHeight)));
    if (dpr > limit) { dpr = limit; budgeted = true; }
    width = Math.max(1, Math.round(cssWidth * dpr));
    height = Math.max(1, Math.round(cssHeight * dpr));
  } else [width, height] = s.resolution.split('x').map(Number);
  const base = { width, height };
  width = Math.max(1, Math.round(width * s.renderScale / 100));
  height = Math.max(1, Math.round(height * s.renderScale / 100));
  const requested = { width, height };
  const reduction = Math.min(1, maxSize / width, maxSize / height, Math.sqrt(maxPixels / (width * height)));
  width = Math.max(1, Math.floor(width * reduction));
  height = Math.max(1, Math.floor(height * reduction));
  //Auto fills the stage: keep its exact aspect so pixel rounding at fractional
  //ratios cannot letterbox by a CSS pixel.
  const aspect = fitted && cssWidth > 0 && cssHeight > 0 ? cssWidth / cssHeight : width / height;
  return { base, requested, width, height, aspect, fallback: reduction < 1, budgeted };
}

/** Maintain the reference 4:3 vertical framing for wide views. Portrait widens
 * vertical coverage enough to retain the reference horizontal field. */
export function adaptedVerticalFov(referenceVerticalDegrees, aspect, referenceAspect = 4 / 3) {
  if (aspect >= referenceAspect) return referenceVerticalDegrees;
  return 2 * Math.atan(Math.tan(referenceVerticalDegrees * Math.PI / 360) * referenceAspect / aspect) * 180 / Math.PI;
}
