/**46b04a..46b0a8, after sampled controls on each local four-tick wrap.
 * Count15 may become17 after release/repress: the original checks before
 * adding2 and does not clamp. These counters also advance outside jumps. */
export function advanceDirectionDelay(state,flags){
 for(const [key,flag] of [['forward','FORW'],['backward','BACK']]){
  const count=state[key];
  if(flags.has(flag)){if(count<16)state[key]=count+2;}
  else if(count>0)state[key]=count-1;
 }
}

/**465740 uses source-animation flag0x20, configured by AnimsWithDelay.
 * Its cached speed globals and every x87 operation have single precision. */
export function delayedForwardDisplacement(state,forwardSpeed,backwardSpeed){
 const f=Math.fround;
 return f(f(f(state.forward*.0625)*f(forwardSpeed))-f(f(state.backward*.0625)*f(backwardSpeed)));
}
