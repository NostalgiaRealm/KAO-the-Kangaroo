/** Native object animation queries: 0x43d620..0x43d890 and
 * 0x43f8f0..0x43fb60. All operate on mutable integer simulation state. */
export function resolveObjectAnimationPredicate(command, { actors, moving }) {
  const name = command.object?.slice(2).toLowerCase(), method = command.method.toLowerCase(), args = command.args || [];
  let state, frameCount;
  if (command.object?.toLowerCase().startsWith('a_')) {
    state = actors.get(name);
    if (!state) return;
    frameCount = () => state.data.motions.length ? state.animation.motion.frameCount : 0;
  } else if (command.object?.toLowerCase().startsWith('o_')) {
    state = moving.get(name)?.motion;
    if (!state) return;
    frameCount = () => state.tracks[state.track].frameCount;
  } else return;
  if (method === 'bpause') return () => !state.playing;
  if (method === 'bfinished') return () => Boolean(state.complete);
  if (method === 'bfinishedonce') return () => {
    const completed = Boolean(state.complete); state.complete = false; return completed;
  };
  if (method === 'bframe') return () => {
    const count = frameCount();
    return count > 0 && state.frame === (args[0] < 0 ? args[0] + count : args[0]);
  };
  if (method === 'bframeinrange') return () => {
    const count = frameCount(); if (!count) return false;
    const low = (args[0] < 0 ? args[0] + count : args[0]) >>> 0;
    const high = (args[1] < 0 ? args[1] + count : args[1]) >>> 0;
    return low <= (state.frame >>> 0) && (state.frame >>> 0) <= high;
  };
}
