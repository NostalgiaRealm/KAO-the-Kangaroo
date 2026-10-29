/** PD097: the original camera-relative control mode (kao.ini
 * `CameraRelativeControll`, global 0055a0d8). The PC release ships with it off
 * (tank controls); the browser port enables it by default as a requested
 * improvement and keeps the tank mode as an option.
 *
 * 0046ba60 adapts the sampled direction bits each tick: it steers the hero yaw
 * toward the stick/arrow direction relative to the camera yaw and turns the bits
 * into FORW, publishing a speed magnitude for 00465740. Arithmetic follows the
 * gameplay FPU control word 007f (PC24): Math.fround after each x87 operation,
 * __ftol truncation. Verified against Unicorn runs of the original function
 * (evidence/native/camera-relative-adapter-emulated.json). */
const f = Math.fround;
export const NATIVE_INPUT_BITS = Object.freeze({ STOP: 1, FORW: 2, BACK: 4, STRR: 8, STRL: 0x10, TRNR: 0x20, TRNL: 0x40 });
/** Native joystick axes (0044e770): range +-1000; 004a5600 treats |v| > 2 as held. */
export const NATIVE_AXIS_RANGE = 1000;

export function flagsToNativeBits(flags) {
  let bits = 0;
  for (const [name, bit] of Object.entries(NATIVE_INPUT_BITS)) if (flags.has(name)) bits |= bit;
  return bits;
}
export function applyNativeBits(flags, bits) {
  for (const [name, bit] of Object.entries(NATIVE_INPUT_BITS)) if (name !== 'STOP') { if (bits & bit) flags.add(name); else flags.delete(name); }
  return flags;
}

/** 46bbc7/46bcf0: FPATAN(-x, y) * 65536 * (1/2pi), truncated, as a 16-bit
 * heading turned by 0x8000 and the camera yaw. */
function heading(x, y, cameraYaw) {
  const angle = Math.trunc(f(f(f(Math.atan2(-x, y)) * 65536) * 0.15915493866300567));
  return (0x8000 - angle - cameraYaw) & 0xffff;
}
/** 46bbf9..46bc30: unsigned shortest distance between two 16-bit angles. */
function distance(target, yaw) {
  let d;
  if (yaw > target) { d = yaw - target; if (d > 0x8000) d = target - yaw + 0x10000; }
  else { d = target - yaw; if (d > 0x8000) d = yaw - target + 0x10000; }
  return d & 0xffff;
}

/** One call of 0046ba60. `x`/`y` are the joystick axes 55a7c8/55a7cc in native
 * units (0 when no stick), `bits` the 45d6f0 direction bits. Returns the new
 * bits, hero yaw, magnitude (578e0c; null = unchanged), strong-sideways flag
 * (578d60) and the FORW/BACK/TRNL/TRNR latches (null = unchanged). */
export function nativeCameraRelativeAdapter(bits, { enabled = true, x = 0, y = 0, invertY = false, cameraYaw = 0, yaw = 0, look = false,
  anchored = false, forwardSpeed = 0, backwardSpeed = 0, turnSpeed = 0 } = {}) {
  const unchanged = { bits, yaw, magnitude: null, strongSideways: 0, latches: null };
  if (!enabled) return unchanged;
  if (look) return { ...unchanged, magnitude: 0 };
  const sx = x !== 0 ? x : bits & 0x20 ? 1000 : bits & 0x40 ? -1000 : 0;
  let sy = y !== 0 ? -y : bits & 2 ? 1000 : bits & 4 ? -1000 : 0;
  if (invertY) sy = -sy;
  if (sx === 0 && sy === 0) return { ...unchanged, magnitude: 0 };
  const strongSideways = Math.abs(sx) > 333 ? 1 : 0;
  let steer = true;
  const latches = { FORW: 0, BACK: 0, TRNL: 0, TRNR: 0 };
  if (anchored) {
    // 46bbb7: PushAni/EdgeHangAni keep their yaw and admit only a forward intent.
    const d = distance(heading(sx, sy, cameraYaw), yaw & 0xffff);
    if (d >= 0x2000) {
      if (d <= 0x6000) return { bits: bits & ~0x66, yaw, magnitude: 0, strongSideways, latches };
      return { bits: (bits & ~0x62) | 4, yaw, magnitude: 0, strongSideways, latches: { ...latches, BACK: 1 } };
    }
    steer = false;
  } else if (forwardSpeed === 0 && backwardSpeed === 0 && turnSpeed === 0) {
    return { ...unchanged, magnitude: 0, strongSideways };
  }
  // 46bcad: sqrt(x^2 + 0.001 y^2), capped at one (saturates for any |x| >= 1).
  const length = f(Math.sqrt(f(sx * sx + f(sy * sy * 0.001))));
  const magnitude = length > 1 ? 1 : length;
  let nextYaw = yaw;
  if (steer) {
    const target = heading(sx, sy, cameraYaw), diff = ((target - yaw) << 16) >> 16;
    nextYaw = diff === 0 ? target : Math.trunc(f(f(diff * 0.10000000149011612) + (yaw & 0xffff))) & 0xffff;
  }
  return { bits: (bits & ~0x64) | 2, yaw: nextYaw, magnitude, strongSideways, latches: { ...latches, FORW: 1 } };
}

/** 00465740's camera-relative branch: turn and strafe zero, forward scaled. */
export function nativeCameraRelativeDisplacement(forwardSpeed, magnitude) {
  return { turn: 0, forward: f(forwardSpeed * magnitude), strafe: 0 };
}

/** 46a7b0: the mode applies unless ice inertia (565a6c) or a vehicle mode
 * (5661c0 1/2) is active. */
export function cameraRelativeActive(setting, { iceInertia = false, vehicle = false } = {}) {
  return !!setting && !iceInertia && !vehicle;
}

/** 426eb0: in this mode the ordinary follow search uses the desired yaw only
 * after more than 20 idle input samples, with follow off, or on a strong
 * sideways input. */
export function cameraRelativeAllowsFollow({ active, follow, idleSamples, strongSideways }) {
  return idleSamples > 20 || !active || !follow || !!strongSideways;
}

/** DirectInput-style per-axis dead zone (0044e770 uses 50 %): inside it the
 * axis reads 0, outside it is rescaled to the full +-1000 range. */
export function nativeAxis(value, deadzone) {
  const v = Number.isFinite(value) ? Math.max(-1, Math.min(1, value)) : 0, d = Math.max(0, Math.min(0.95, deadzone));
  if (Math.abs(v) <= d) return 0;
  return Math.round(Math.sign(v) * (Math.abs(v) - d) / (1 - d) * NATIVE_AXIS_RANGE);
}
