import {poseModel} from './animation.js';
const f=Math.fround;
const clone=structuredClone;
const midpoint=b=>b.min.map((v,i)=>f(f(v+b.max[i])*.5));
/**4ad250 stores floor(min)/ceil(max) world bounds for integer model poses.
 *4aa890 selects those cached boxes;4aac30 consumes the previous selection
 *before4aab00 refreshes it. This cache belongs only to sound positioning. */
export class NativeProxySoundBounds {
  constructor(actors){
    this.actors=actors;this.frames=new WeakMap();this.current=new Map();this.initial=new Map();
    for(const [name,a]of actors)if(a.data.soundEvents?.length&&!(a.flags&0x2000)){
      const bounds=this.frameBounds(a,a.animation.motion,0,false);
      this.current.set(name,bounds);this.initial.set(name,clone(bounds));
    }
  }
  frameBounds(actor,motion,frame,integer=true){
    actor.mesh.updateWorldMatrix(true,false);
    const matrix=actor.mesh.matrixWorld.elements,key=matrix.join(','),index=((Math.trunc(frame)%motion.frameCount)+motion.frameCount)%motion.frameCount;
    let cache=this.frames.get(actor);
    if(!cache||cache.matrix!==key){cache={matrix:key,motions:new Map(),vertices:new Float32Array(actor.data.objects.reduce((n,o)=>n+o.vertexCount*3,0))};this.frames.set(actor,cache);}
    let frames=cache.motions.get(motion);if(!frames){frames=new Map();cache.motions.set(motion,frames);}
    let raw=frames.get(index);
    if(!raw){
      poseModel(actor.data,motion,index,cache.vertices);
      const min=[Infinity,Infinity,Infinity],max=[-Infinity,-Infinity,-Infinity],p=cache.vertices;
      for(let i=0;i<p.length;i+=3)for(let axis=0;axis<3;axis++){
        const value=f(f(f(f(matrix[axis]*p[i])+f(matrix[axis+4]*p[i+1]))+f(matrix[axis+8]*p[i+2]))+matrix[axis+12]);
        min[axis]=Math.min(min[axis],value);max[axis]=Math.max(max[axis],value);
      }
      raw={min,max};frames.set(index,raw);
    }
    return integer?{min:raw.min.map(Math.floor),max:raw.max.map(Math.ceil)}:clone(raw);
  }
  position(name){const bounds=this.current.get(name);return bounds?midpoint(bounds):null;}
  refresh(tick){
    for(const [name,a]of this.actors){
      if(!this.current.has(name))continue;
      const motion=a.animation.motion,frame=((a.frame%motion.frameCount)+motion.frameCount)%motion.frameCount,bounds=this.frameBounds(a,motion,frame);
      // Native loader forces0x100000 on every proxy.0x200000 controls only
      //adjacent-bound wrap; the animation clock itself always wraps.
      if((tick&3)!==0&&a.playing){
        let next=frame+(a.reverse?-1:1);
        if(next<0||next>=motion.frameCount)next=a.flags&0x200000?(next+motion.frameCount)%motion.frameCount:frame;
        const other=this.frameBounds(a,motion,next);
        for(let i=0;i<3;i++){bounds.min[i]=Math.min(bounds.min[i],other.min[i]);bounds.max[i]=Math.max(bounds.max[i],other.max[i]);}
      }
      this.current.set(name,bounds);
    }
  }
  capture(){return clone([...this.current]);}
  restore(snapshot){if(snapshot)this.current=new Map(clone(snapshot));}
  /**443340→4a85b0→4a7e80 restores fresh raw pose bounds. Native world
   *archives do not store these fields; replay snapshots do. */
  resetNative(){this.current=new Map(clone([...this.initial]));}
}
