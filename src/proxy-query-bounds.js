import {poseNativeProxyWorld} from './proxy-world-pose.js';
import {selectNativeProxyPose} from './proxy-animation.js';

const clone=structuredClone;
const plain=b=>!!b&&Object.keys(b).length===2&&[b.min,b.max].every(v=>Array.isArray(v)&&v.length===3&&Object.keys(v).length===3&&v.every(n=>typeof n==='number'));
const copyBounds=b=>plain(b)?{min:[b.min[0],b.min[1],b.min[2]],max:[b.max[0],b.max[1],b.max[2]]}:clone(b);
const equal=(a,b)=>{
 if(a===b)return true;if(!a||!b)return false;
 const{min:p,max:q}=a,{min:r,max:s}=b;
 for(let i=0;i<p.length;i++)if(p[i]!==r[i])return false;
 for(let i=0;i<q.length;i++)if(q[i]!==s[i])return false;
 return true;
};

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
    //PD111: only validated frames are cached, so a hit needs no further checks.
    const hit=this.frames.get(motion)?.get(frame);if(hit!==undefined)return hit;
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
  //PD094: plain {min,max} triples are copied directly; anything else keeps structuredClone.
  set(bounds){if(equal(this.current,bounds))return false;this.current=copyBounds(bounds);this.version++;return true;}
  refresh({motion,frame=0,playing=false,reverse=false,tick=0,flags=0}={}){
    this.phase='selected';this.tick=tick;
    const selection=!(flags&0x2000)&&selectNativeProxyPose({frame,frameCount:motion?.frameCount,playing,reverse,tick,flags});
    const a=selection&&this.frameBounds(motion,selection.sourceFrame)?.rounded;
    if(!a)return this.set(null);
    if(!selection.weight)return this.set(a);
    const b=this.frameBounds(motion,selection.targetFrame)?.rounded;
    if(!b)return this.set(null);
    const union=this.union??={min:[0,0,0],max:[0,0,0]};
    for(let i=0;i<3;i++){union.min[i]=Math.min(a.min[i],b.min[i]);union.max[i]=Math.max(a.max[i],b.max[i]);}
    return this.set(union);
  }
  resetNative(){this.phase='initial';this.tick=null;return this.set(this.initial);}
  capture(){return clone({bounds:this.current,phase:this.phase,tick:this.tick});}
  restore(state){if(!state)return false;this.phase=state.phase;this.tick=state.tick;return this.set(state.bounds??null);}
}
