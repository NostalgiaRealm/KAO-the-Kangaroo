/** PD103, from the Spookkasteel port: three's exact sRGB output runs pow() for every
 * pixel. This sqrt form stays within 0.41 of a byte and keeps the exact linear
 * segment near black. */
const EXACT_SRGB_OUTPUT = 'vec4( mix( pow( value.rgb, vec3( 0.41666 ) ) * 1.055 - vec3( 0.055 ), value.rgb * 12.92, vec3( lessThanEqual( value.rgb, vec3( 0.0031308 ) ) ) ), value.a )';
const FAST_SRGB_OUTPUT = 'vec4( mix( max( 0.585122381 * sqrt( value.rgb ) + 0.783140355 * sqrt( sqrt( value.rgb ) ) - 0.368262736 * sqrt( sqrt( sqrt( value.rgb ) ) ), vec3( 0.0 ) ), value.rgb * 12.92, vec3( lessThanEqual( value.rgb, vec3( 0.0031308 ) ) ) ), value.a )';
export function fastSrgbOutput(chunk) {
  if (!chunk.includes(EXACT_SRGB_OUTPUT)) throw new Error('Unknown sRGB output chunk');
  return chunk.replace(EXACT_SRGB_OUTPUT, FAST_SRGB_OUTPUT);
}
/** PD104: a 90/120 Hz phone would otherwise render the whole game up to twice as
 * often. Display frames between 60 Hz deadlines are skipped; simulation follows
 * elapsed time. */
export class FrameLimiter {
  constructor(interval = 1000 / 60) { this.interval = interval; this.due = -Infinity; }
  ready(now) {
    if (now < this.due - 1.5) return false;
    this.due += this.interval;
    // After a slow frame, restart the cadence instead of catching up.
    if (this.due < now) this.due = now + this.interval;
    return true;
  }
}
