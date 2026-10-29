/** Sky UV movement survives original CMA shot swaps.
 * 004485b0 accumulates movement every fourth logical tick; 004a2b70 consumes
 * it into shared sky UVs. 0045c630 replaces actors/camera, not those sky UVs.
 * Camera/actor clocks remain local to the current shot.
 */
export function nativeFilmSkyTick(localTick, priorShotTicks = []) {
  if (!Number.isSafeInteger(localTick) || localTick < 0 || !Array.isArray(priorShotTicks)) {
    throw new RangeError('Expected a nonnegative film tick and completed shot durations');
  }
  let tick = localTick;
  for (const duration of priorShotTicks) {
    if (!Number.isSafeInteger(duration) || duration < 0 || duration % 4 !== 0) {
      throw new RangeError('Completed native film durations must end on a quarter tick');
    }
    tick += duration;
  }
  if (!Number.isSafeInteger(tick)) throw new RangeError('Film sky clock exceeds safe integer range');
  return tick;
}
