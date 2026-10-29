const f=Math.fround;
const nearestEven=x=>{const lo=Math.floor(x),fraction=x-lo;return fraction===.5?(lo%2===0?lo:lo+1):Math.round(x);};
/** CRT4b4ac0: FYL2X retains the transcendental result; the subsequent
 * FRNDINT/FSUB/F2XM1/FADD/FSCALE sequence rounds its fraction and sum at PC24.
 * Rounding Math.pow to float32 instead differs at some authored durations. */
export function nativeMaskPower(ratio,power){
  if(ratio===0)return 0;
  const log=Math.log2(ratio)*power,integer=nearestEven(log),fraction=f(log-integer);
  return f(2**fraction)*2**integer;
}
export function nativeMaskScale(progress,duration,model=0){
  const ratio=f(progress/duration),value=f(f(nativeMaskPower(ratio,model===1?20:5)*f(4.996))+f(.004));
  return model===0?f(value*f(.41046690940856934)):value;
}
/**457ad0 opens,457b10 closes;4578e0 clears the mode only AFTER duration.
 * The clearing call still submits one terminal geometry frame. */
export class NativeTransitionMask {
  constructor(){this.clear();}
  clear(){this.mode=0;this.start=0;this.duration=125;this.model=0;}
  begin(mode,tick,{duration=125,model=0}={}){
    if(![1,2].includes(mode)||![0,1].includes(model)||!Number.isInteger(duration)||duration<=0)throw new RangeError('Invalid original transition mask');
    Object.assign(this,{mode,start:tick>>>0,duration:duration>>>0,model});
  }
  advance(tick,{enabled=true,sceneMode=0}={}){
    if(!enabled||sceneMode!==0||!this.mode)return null;
    const elapsed=(tick-this.start)>>>0;let progress;
    if(this.mode===1)progress=Math.min(elapsed,this.duration);else progress=elapsed>this.duration?0:this.duration-elapsed;
    if(elapsed>this.duration)this.mode=0;
    return{model:this.model,scale:nativeMaskScale(progress,this.duration,this.model),progress,duration:this.duration};
  }
  capture(){return{mode:this.mode,start:this.start,duration:this.duration,model:this.model};}
  restore(state){Object.assign(this,state);}
}
/**453f70/453fb0 and453dd0. Durations are 8ms logical ticks. The completed
 * closing fade keeps alpha255 until453f40 or the level initializer clears it. */
export class NativeScreenFade {
  constructor(){this.clear();}
  clear(){Object.assign(this,{mode:0,alpha:0,color:0xffffffff,start:0,duration:0});}
  begin(mode,color,duration,tick){if(![1,2].includes(mode)||!Number.isInteger(duration)||duration<=0)throw new RangeError('Invalid original screen fade');Object.assign(this,{mode,alpha:mode===1?255:0,color:color>>>0,duration:duration>>>0,start:tick>>>0});}
  advance(tick){
    if(this.mode){const elapsed=(tick-this.start)>>>0;
      if(elapsed>=this.duration){this.alpha=this.mode===1?0:255;this.mode=0;}
      else{const amount=Math.trunc(((elapsed*255)>>>0)/this.duration);this.alpha=this.mode===1?255-amount:amount;}
    }
    return{alpha:this.alpha,color:((this.alpha<<24)|(this.color&0xffffff))>>>0};
  }
  capture(){return{mode:this.mode,alpha:this.alpha,color:this.color,start:this.start,duration:this.duration};}
  restore(state){Object.assign(this,state);}
}
/**Clock adapter: sample exactly once after each logical dispatcher tick.
 * Rendering only reads frame. This deliberately removes source render-rate
 * dependence from retry/game-over admission while preserving its call order. */
export class NativeTransitionPresentation {
  constructor(){this.mask=new NativeTransitionMask();this.fade=new NativeScreenFade();this.frame={mask:null,fade:{alpha:0,color:0x00ffffff}};this.lastTick=null;}
  clear(){this.mask.clear();this.fade.clear();this.lastTick=null;this.frame={mask:null,fade:{alpha:0,color:0x00ffffff}};}
  open(tick,options){this.fade.clear();this.mask.begin(1,tick,options);this.lastTick=null;}
  close(tick,options){this.mask.begin(2,tick,options);this.lastTick=null;}
  fadeTo(color,duration,tick){this.fade.begin(2,color,duration,tick);this.lastTick=null;}
  advance(tick,options){tick>>>=0;if(this.lastTick===tick)return this.frame;this.lastTick=tick;this.frame={fade:this.fade.advance(tick),mask:this.mask.advance(tick,options)};return this.frame;}
  capture(){return{mask:this.mask.capture(),fade:this.fade.capture(),lastTick:this.lastTick,frame:structuredClone(this.frame)};}
  restore(state){this.mask.restore(state.mask);this.fade.restore(state.fade);this.lastTick=state.lastTick;this.frame=structuredClone(state.frame);}
}

/**494f00 after the mask's Y/Z swap and scaleZ0 transform. Prepared model XY
 * already equals the native raw X/Z; the temporary view depth is always32. */
export function nativeMaskProjectedVertices(positions,scale,{focalX=320,focalY=300}={}){
  const output=new Float32Array(positions.length/3*2);
  for(let i=0,j=0;i<positions.length;i+=3,j+=2){const x=f(positions[i]*scale),y=f(positions[i+1]*scale);
    output[j]=f(f(f(focalX*x)*.03125)+320);output[j+1]=f(240-f(f(focalY*y)*.03125));}
  return output;
}
