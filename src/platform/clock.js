/** A rate-agnostic fixed-step accumulator. Callers must supply an evidence-backed
 * simulation interval; this module does not assert a native game tick rate.
 * `maxStepsPerFrame` (PD087, browser adaptation) bounds catch-up work per frame
 * and discards the excess owed time, so a device that cannot simulate in real
 * time slows down instead of spiralling into the gap guard. Native 0044aad0
 * runs every elapsed tick; the default keeps that unbounded behaviour. */
export class SimulationClock {
  constructor(stepSeconds, { maxGapSeconds = 0.5, maxStepsPerFrame = Infinity } = {}) {
    if (!(stepSeconds > 0) || !Number.isFinite(stepSeconds)) throw new Error('A measured simulation interval is required');
    this.stepSeconds = stepSeconds; this.maxGapSeconds = maxGapSeconds; this.maxStepsPerFrame = maxStepsPerFrame;
    this.droppedSeconds = 0;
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
    let steps = 0;
    while (this.remainder + 1e-10 >= this.stepSeconds) {
      if (steps++ >= this.maxStepsPerFrame) {
        const kept = this.remainder % this.stepSeconds;
        this.droppedSeconds += this.remainder - kept; this.remainder = kept; break;
      }
      this.remainder = Math.max(0, this.remainder - this.stepSeconds);
      update(this.stepSeconds, this.ticks++);
      if (this.suspended) return { alpha: 0, interrupted: false };
    }
    return { alpha: this.remainder / this.stepSeconds, interrupted: false };
  }
}
