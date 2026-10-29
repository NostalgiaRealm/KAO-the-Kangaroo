/** A rate-agnostic fixed-step accumulator. Callers must supply an evidence-backed
 * simulation interval; this module does not assert a native game tick rate. */
export class SimulationClock {
  constructor(stepSeconds, { maxGapSeconds = 0.5 } = {}) {
    if (!(stepSeconds > 0) || !Number.isFinite(stepSeconds)) throw new Error('A measured simulation interval is required');
    this.stepSeconds = stepSeconds; this.maxGapSeconds = maxGapSeconds;
    this.last = null; this.remainder = 0; this.ticks = 0; this.suspended = false;
  }
  reset() { this.last = null; this.remainder = 0; }
  pause() { this.suspended = true; this.reset(); }
  resume() { this.suspended = false; this.reset(); }
  frame(seconds, update) {
    if (this.suspended) return { alpha: 0, interrupted: false };
    if (this.last === null) { this.last = seconds; return { alpha: 0, interrupted: false }; }
    const elapsed = seconds - this.last; this.last = seconds;
    if (elapsed < 0 || elapsed > this.maxGapSeconds) {
      this.pause(); return { alpha: 0, interrupted: true };
    }
    this.remainder += elapsed;
    while (this.remainder + 1e-10 >= this.stepSeconds) {
      this.remainder = Math.max(0, this.remainder - this.stepSeconds);
      update(this.stepSeconds, this.ticks++);
      if (this.suspended) return { alpha: 0, interrupted: false };
    }
    return { alpha: this.remainder / this.stepSeconds, interrupted: false };
  }
}
