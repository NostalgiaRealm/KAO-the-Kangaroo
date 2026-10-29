// Moving T8LM objects. One animation frame is four original8ms ticks.
// Native evidence:0x44ff50 position,0x44fc00 Hermite,0x44fe20 easing,
// 0x4502d0 relative-axis rotation,0x4aac30 clock,0x4acd70 interpolation.
export function nativeEase(t,easeOut=0,easeIn=0) {
  const total=easeOut+easeIn;
  if(!total)return t;
  if(total>1){easeOut/=total;easeIn/=total;}
  const factor=1/(2-easeOut-easeIn);
  if(t<easeOut)return factor/easeOut*t*t;
  if(t<1-easeIn)return (2*t-easeOut)*factor;
  return 1-factor/easeIn*(1-t)*(1-t);
}

function segment(keys,frame,frameCount,loop) {
  let index=0;
  while(index+1<keys.length && keys[index+1].frame<=frame)index++;
  const a=keys[index],b=keys[index+1]||(loop?keys[0]:a);
  const duration=index+1<keys.length?b.frame-a.frame:frameCount-a.frame;
  return {a,b,index,duration};
}

const f=Math.fround;
/**44fe20 with the gameplay PC24 arithmetic. Rotation's existing evaluator
 * remains separate until its complete quaternion path has native fixtures. */
function nativeTranslationEase(t,easeOut=0,easeIn=0){
  easeOut=f(easeOut);easeIn=f(easeIn);const total=f(easeOut+easeIn);
  if(!total)return t;
  if(total>1){easeOut=f(easeOut/total);easeIn=f(easeIn/total);}
  const factor=f(1/f(f(2-easeOut)-easeIn));
  if(t<easeOut)return f(f(f(factor/easeOut)*t)*t);
  if(t<f(1-easeIn))return f(f(f(t+t)-easeOut)*factor);
  const left=f(1-t);return f(1-f(f(f(factor/easeIn)*left)*left));
}

export function sampleTrackPosition(track,frame,quarter=0) {
  const keys=track.positionKeys;
  if(!keys?.length)throw new TypeError('Track has no translation keys');
  const {a,b,duration}=segment(keys,frame,track.frameCount,track.loop);
  if(a===b || track.positionMode===2 || (frame===a.frame && quarter===0))return a.position.map(f);
  const time=f(((frame-a.frame)*4+quarter)/(duration*4));
  if(track.positionMode===0){const t=nativeTranslationEase(time,a.easeOut,b.easeIn),left=f(1-t);
    return a.position.map((v,i)=>f(f(f(v)*left)+f(f(b.position[i])*t)));}
  if(track.positionMode!==1)throw new TypeError(`Unsupported position interpolation${track.positionMode}`);
  // Native TCB position path uses direct time; ease fields apply to linear mode.
  const t2=f(time*time),t3=f(t2*time),twice=f(t3+t3),thrice=f(t2*3);
  const h0=f(f(twice-thrice)+1),h1=f(thrice-twice),h2=f(f(t3-f(t2+t2))+time),h3=f(t3-t2);
  //44fc5c..44fc85: outgoing,incoming,destination,source; each add rounds.
  return a.position.map((v,i)=>f(f(f(f(h2*f(a.outgoing[i]))+f(h3*f(b.incoming[i])))+f(h1*f(b.position[i])))+f(h0*f(v))));
}

function multiply(a,b){return [a[3]*b[0]+a[0]*b[3]+a[1]*b[2]-a[2]*b[1],a[3]*b[1]-a[0]*b[2]+a[1]*b[3]+a[2]*b[0],a[3]*b[2]+a[0]*b[1]-a[1]*b[0]+a[2]*b[3],a[3]*b[3]-a[0]*b[0]-a[1]*b[1]-a[2]*b[2]];}
function axisAngle(key,fraction=1){const half=key.angleDegrees*0.017453293005625408*fraction*0.5,s=Math.sin(half);return [...key.axisRaw.map(v=>v*s),Math.cos(half)];}
export function sampleTrackRotation(track,frame) {
  const keys=track.rotationKeys;
  if(!keys?.length)return [0,0,0,1];
  if(track.rotationMode!==0&&track.rotationMode!==2)throw new TypeError('Unsupported rotation track mode');
  const {a,b,index,duration}=segment(keys,frame,track.frameCount,track.loop);
  let q=[0,0,0,1];for(let i=0;i<=index;i++)q=multiply(q,axisAngle(keys[i]));
  if(a!==b&&track.rotationMode!==2&&frame!==a.frame){const time=nativeEase((frame-a.frame)/duration,a.easeOut,b.easeIn);q=multiply(q,axisAngle(b,time));}
  const length=Math.hypot(...q)||1;
  // Native quaternion matrix is applied to row vectors, then map Z is reflected.
  return [q[0]/length,q[1]/length,-q[2]/length,q[3]/length];
}

export class OriginalMotion {
  constructor(tracks,{track=0,frame=0,playing=true,reverse=false}={}) {
    if(!tracks?.length)throw new TypeError('Moving object requires tracks');
    this.tracks=tracks;this.track=track;this.frame=frame;this.playing=playing;this.reverse=reverse;this.complete=false;this.lastTick=null;
  }
  setTrack(index,frame=0){if(!this.tracks[index])throw new RangeError('Unknown motion track');this.track=index;this.frame=frame;this.complete=false;}
  seek(frame){this.frame=Math.max(0,Math.min(this.tracks[this.track].frameCount-1,Math.trunc(frame)));this.complete=false;}
  sample(nativeTick=0){
    const t=this.tracks[this.track],quarter=this.playing?(Math.floor(nativeTick)&3):0;
    return {position:sampleTrackPosition(t,this.frame,quarter),quaternion:sampleTrackRotation(t,this.frame),scale:1,frame:this.frame,complete:this.complete};
  }
  step(nativeTick){
    if(!Number.isSafeInteger(nativeTick)||nativeTick<0)throw new RangeError('Expected nonnegative integer native tick');
    if(this.lastTick!==nativeTick&&!(nativeTick&3)&&this.playing){
      const t=this.tracks[this.track];this.frame+=this.reverse?-1:1;
      if(this.frame<0||this.frame>=t.frameCount){
        if(t.loop)this.frame=(this.frame+t.frameCount)%t.frameCount;
        else{this.frame=Math.max(0,Math.min(t.frameCount-1,this.frame));this.playing=false;this.complete=true;}
      }
    }
    this.lastTick=nativeTick;return this.sample(nativeTick);
  }
}
