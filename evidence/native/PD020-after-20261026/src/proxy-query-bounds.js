import {poseNativeProxyWorld} from './proxy-world-pose.js';
import {selectNativeProxyPose} from './proxy-animation.js';

const clone=structuredClone;
const equal=(a,b)=>a===b||!!a&&!!b&&a.min.every((v,i)=>v===b.min[i])&&a.max.every((v,i)=>v===b.max[i]);

/** Collision owner+04..18, separate from instantaneous vertices and audio.
 * 4ad250 caches integer endpoint boxes;4aa890 selects them after scripts.
 * 4a7e80 initializes/resets raw motion0/frame0 bounds before that refresh. */
export class NativeProxyQueryBounds {
  constructor(data,ownerMatrix,flags=0){
    this.data=data;this.ownerMatrix=ownerMatrix;this.eligible=!(flags&0x2000)&&!!data.motions?.length;
    this.frames=new WeakMap();this.vertices=new Float32Array(data.mesh.sourcePositions.length);
    this.version=0;this.phase='initial';this.tick=null;
    this.initial=this.eligible?clone(this.frameBounds(data.motions[0],0)?.raw??null):null;
    this.current=clone(this.initial);
  }
  frameBounds(motion,frame){
    if(!this.eligible||!this.data.motions.includes(motion)||!Number.isInteger(frame)||frame<0||frame>=motion.frameCount)return null;
    let frames=this.frames.get(motion);if(!frames){frames=new Map();this.frames.set(motion,frames);}
    if(frames.has(frame))return frames.get(frame);
    // The original loader sets interpolation before building the cache. At
    // quarter0 it still uses the canonical three-SLERP world pose path.
    const selection=selectNativeProxyPose({frame,frameCount:motion.frameCount,flags:0x100000});
    let posed;
    try{posed=poseNativeProxyWorld(this.data,motion,motion,selection,this.ownerMatrix,this.vertices);}
    catch(error){if(!(error instanceof RangeError))throw error;posed=null;}
    if(!posed||!posed.length){frames.set(frame,null);return null;}
    const raw={min:[Infinity,Infinity,Infinity],max:[-Infinity,-Infinity,-Infinity]};
    for(let i=0;i<posed.length;i++){
      const axis=i%3,value=posed[i];raw.min[axis]=Math.min(raw.min[axis],value);raw.max[axis]=Math.max(raw.max[axis],value);
    }
    // Unsupported/malformed data retains the caller's previous fallback path.
    if([...raw.min,...raw.max].some(v=>!Number.isFinite(v)||v< -32767||v>32767)){frames.set(frame,null);return null;}
    const result={raw,rounded:{min:raw.min.map(Math.floor),max:raw.max.map(Math.ceil)}};frames.set(frame,result);return result;
  }
  set(bounds){if(equal(this.current,bounds))return false;this.current=clone(bounds);this.version++;return true;}
  refresh({motion,frame=0,playing=false,reverse=false,tick=0,flags=0}={}){
    this.phase='selected';this.tick=tick;
    const selection=!(flags&0x2000)&&selectNativeProxyPose({frame,frameCount:motion?.frameCount,playing,reverse,tick,flags});
    const a=selection&&this.frameBounds(motion,selection.sourceFrame)?.rounded;
    if(!a)return this.set(null);
    if(!selection.weight)return this.set(a);
    const b=this.frameBounds(motion,selection.targetFrame)?.rounded;
    return this.set(b?{min:a.min.map((v,i)=>Math.min(v,b.min[i])),max:a.max.map((v,i)=>Math.max(v,b.max[i]))}:null);
  }
  resetNative(){this.phase='initial';this.tick=null;return this.set(this.initial);}
  capture(){return clone({bounds:this.current,phase:this.phase,tick:this.tick});}
  restore(state){if(!state)return false;this.phase=state.phase;this.tick=state.tick;return this.set(state.bounds??null);}
}
