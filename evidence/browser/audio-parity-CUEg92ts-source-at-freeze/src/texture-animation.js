// Original .at timing: native selector 0x454550, world render caller 0x46dda0.
// Inputs use the game simulation's 8 ms ticks. No animation state is advanced
// by rendering, so pause, arbitrary refresh rates, and stalled loads stay coherent.
export function textureFrameAtNativeTick(animation, ticks) {
  if (!Number.isFinite(ticks) || ticks < 0) throw new RangeError('Expected nonnegative native clock ticks');
  const frames = animation.frames;
  if (!frames?.length || frames.some(f => !Number.isSafeInteger(f.delay) || f.delay < 1)) {
    throw new TypeError('Animated texture requires positive integer frame delays');
  }
  const divisor = animation.tickDivisor ?? 4;
  if (!Number.isSafeInteger(divisor) || divisor < 1) throw new TypeError('Invalid tick divisor');
  let time = Math.floor(ticks / divisor) % frames.reduce((sum, f) => sum + f.delay, 0);
  for (let i = 0; i < frames.length; i++) {
    if (time < frames[i].delay) return i;
    time -= frames[i].delay;
  }
  throw new Error('Unreachable texture timeline position');
}

// loadTexture must use the owning scene's texture cache/disposal registry.
// Bindings are arrays indexed by texture descriptor index; an index can have
// several material variants (opacity, double sided, vertex lighting).
export async function prepareTextureAnimations(descriptors, loadTexture, bindings) {
  const tracks = await Promise.all(descriptors.map(async (descriptor, textureIndex) => {
    if (!descriptor.animation) return null;
    const animation = descriptor.animation;
    const textures = await Promise.all(animation.frames.map(frame => loadTexture(frame.url)));
    return { animation, textures, materials: bindings[textureIndex] || [], last: -1 };
  }));
  return {
    count: tracks.filter(Boolean).length,
    updateNativeTicks(ticks) {
      for (const track of tracks) {
        if (!track) continue;
        const index = textureFrameAtNativeTick(track.animation, ticks);
        if (index === track.last) continue;
        for (const material of track.materials) material.map = track.textures[index];
        track.last = index;
      }
    },
  };
}
