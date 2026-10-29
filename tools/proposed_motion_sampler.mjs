/** Proposed only; not imported by product. Exact PC24 operation order from
 * 44ff50 /44fe20 /44fc00. Rotation deliberately outside this proposal. */
const f=Math.fround;
function ease(t,easeOut=0,easeIn=0){
  easeOut=f(easeOut);easeIn=f(easeIn);const total=f(easeOut+easeIn);
  if(!total)return t;
  if(total>1){easeOut=f(easeOut/total);easeIn=f(easeIn/total);}
  const factor=f(1/f(f(2-easeOut)-easeIn));
  if(t<easeOut)return f(f(f(factor/easeOut)*t)*t);
  if(t<f(1-easeIn))return f(f(f(t+t)-easeOut)*factor);
  const left=f(1-t);return f(1-f(f(f(factor/easeIn)*left)*left));
}
export function proposedSampleTrackPosition(track,frame,quarter=0){
  const keys=track.positionKeys;
  if(!keys?.length)throw new TypeError('Track has no translation keys');
  let index=0;while(index+1<keys.length&&keys[index+1].frame<=frame)index++;
  const a=keys[index],b=keys[index+1]||(track.loop?keys[0]:a);
  const duration=index+1<keys.length?b.frame-a.frame:track.frameCount-a.frame;
  if(a===b||track.positionMode===2||(frame===a.frame&&quarter===0))return a.position.map(f);
  const time=f(((frame-a.frame)*4+quarter)/(duration*4));
  if(track.positionMode===0){const t=ease(time,a.easeOut,b.easeIn),left=f(1-t);
    return a.position.map((v,i)=>f(f(f(v)*left)+f(f(b.position[i])*t)));}
  if(track.positionMode!==1)throw new TypeError(`Unsupported position interpolation${track.positionMode}`);
  const t2=f(time*time),t3=f(t2*time),twice=f(t3+t3),thrice=f(t2*3);
  const h0=f(f(twice-thrice)+1),h1=f(thrice-twice),h2=f(f(t3-f(t2+t2))+time),h3=f(t3-t2);
  //44fc5c..44fc85 accumulates outgoing,incoming,destination,source in that order.
  return a.position.map((v,i)=>f(f(f(f(h2*f(a.outgoing[i]))+f(h3*f(b.incoming[i])))+f(h1*f(b.position[i])))+f(h0*f(v))));
}
