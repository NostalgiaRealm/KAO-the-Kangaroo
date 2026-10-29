/** Ordinary proxy callback4ac6e0 and support selector4ac660. Keep the current
 * integer key as source, since its reversal flag remains authoritative. */
export function selectNativeProxyPose({frame=0,frameCount=0,reverse=false,playing=false,flags=0,tick=0}={}) {
  if (!Number.isInteger(frameCount) || frameCount <= 0) return null;
  const sourceFrame=((Math.trunc(frame)%frameCount)+frameCount)%frameCount;
  if (!(flags&0x100000)) return {sourceFrame,targetFrame:0,weight:0};
  const loop=Boolean(flags&0x200000);
  const targetFrame=reverse
    ? (sourceFrame>0?sourceFrame-1:loop?frameCount-1:0)
    : (sourceFrame<frameCount-1?sourceFrame+1:loop?0:sourceFrame);
  return {sourceFrame,targetFrame,weight:playing?(tick&3)*.25:0};
}
