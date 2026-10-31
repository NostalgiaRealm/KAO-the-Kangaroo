import {nativeSupportPlacement,nativeSupportFromThree,nativeSupportKeyMatrix,nativeSupportMultiply,nativeSupportModelExchange} from './game/player-support.js';
import {selectNativeProxyPose} from './proxy-animation.js';
import {poseNativeProxyWorld,nativeProxyWorldPoseValid,nativeProxyOwnerMatrix} from './proxy-world-pose.js';
import {NativeProxyQueryBounds} from './proxy-query-bounds.js';

/** Native 0x4554c0 creates model-proxy collision triangles from T83d faces.
 * Face indices are A,C,B in native world; world-Z reflection yields A,B,C in
 * prepared coordinates. These differ from texture-split display triangles. */
export class NativeProxyCollision {
  constructor(data, placement) {
    this.data = data;
    this.placement=placement;this.ownerMatrix=nativeProxyOwnerMatrix(placement);this.pose=null; //PD148: frozen placements key the pose cache
    this.queryBounds=new NativeProxyQueryBounds(data,this.ownerMatrix,placement.flags);this.usesCanonicalPose=false;
    const vertexParts=data.objects?.flatMap((object,index)=>Array(object.vertexCount).fill(index));
    this.positions = new Float32Array(data.mesh.sourcePositions.length); this.bounds = null; this.pendingPose = null;
    this.part = { name: placement.name, kind: 'proxy', sourceOffset: placement.sourceOffset, flags: placement.flags, damage: placement.damage || 0,
      indices: [], types: [], supportParts:[], queryBounds:null, supportMatrix:part=>this.supportMatrix(part) };
    //PD092: a deferred canonical pose is computed when positions or bounds are read.
    const collider = this;
    Object.defineProperties(this.part, {
      positions: { enumerable: true, get() { collider.resolvePose(); return collider.positions; } },
      bounds: { enumerable: true, get() { collider.resolvePose(); return collider.bounds; }, set(value) { collider.bounds = value; } },
      pendingPose: { enumerable: false, get() { return collider.pendingPose; } },
    });
    for (const face of data.facesRaw) {
      this.part.indices.push(face[0], face[2], face[4]);
      this.part.types.push((face[6] & 1 ? 0x80 : 0) | (face[6] & 4 ? 0x4000 : 0));
      const bone=vertexParts?.[face[0]];
      this.part.supportParts.push(data.motions?.length&&bone!==undefined&&bone===vertexParts[face[2]]&&bone===vertexParts[face[4]]?bone:-1);
    }
  }
  refreshQueryBounds(state){const changed=this.queryBounds.refresh(state);this.part.queryBounds=this.usesCanonicalPose?this.queryBounds.current:null;return changed;}
  restoreQueryBounds(state,{reset=false}={}){const changed=reset?this.queryBounds.resetNative():this.queryBounds.restore(state);this.part.queryBounds=this.usesCanonicalPose?this.queryBounds.current:null;return changed;}
  setSupportPose({motion,frame=0,playing=false,reverse=false,tick=0,flags=this.placement.flags}={},matrix){
    const pose={motion,flags,...selectNativeProxyPose({frame,frameCount:motion?.frameCount,reverse,playing,flags,tick})},previous=this.pose;
    const changed=!previous||pose.motion!==previous.motion||pose.flags!==previous.flags||pose.sourceFrame!==previous.sourceFrame||pose.targetFrame!==previous.targetFrame||pose.weight!==previous.weight;
    this.pose=pose;
    // Vehicle placement is mutable; ordinary proxy placement is source type6.
    if(matrix&&(flags&0x2000))this.ownerMatrix=nativeSupportFromThree(matrix);
    return changed;
  }
  supportMatrix(part){
    const {motion,sourceFrame,targetFrame,weight}=this.pose??{};
    if(part<0||!motion?.keys?.length)return this.ownerMatrix;
    const a=motion.keys[sourceFrame]?.[part],b=motion.keys[targetFrame]?.[part];if(!a||!b)return null;
    const key=nativeSupportKeyMatrix(a,b,weight);
    return nativeSupportMultiply(nativeSupportMultiply(key,nativeSupportModelExchange),this.ownerMatrix);
  }
  /** `sourcePositions` may be a function, read only on the non-canonical path.
   * With `defer`, a canonical pose whose query bounds exist is validated now and
   * computed on first read (PD092): by the collision bucket from the captured
   * pose, or here when `part.positions`/`part.bounds` is read. */
  update(sourcePositions, matrix, { defer = false } = {}) {
    const pose=this.pose,ordinary=pose&&!(pose.flags&0x2000),target=pose?.flags&0x100000?pose?.motion:this.data.motions?.[0];
    //Only this producer selects004ac6e0's ordinary plane arithmetic. The
    //vehicle callback has a separate normalization/dot path.
    this.part.nativeProxyPlane=!((pose?.flags??this.placement.flags)&0x2000);
    const e = matrix.elements || matrix;
    if (defer && ordinary && this.queryBounds.current && nativeProxyWorldPoseValid(this.data, pose.motion, target, pose)) {
      this.pendingPose = { data: this.data, source: pose.motion, target, selection: pose, ownerMatrix: this.ownerMatrix };
      this.usesCanonicalPose = true; this.part.queryBounds = this.queryBounds.current;
      return this.part;
    }
    this.pendingPose = null;
    const p = this.positions;
    const canonical=ordinary&&poseNativeProxyWorld(this.data,pose.motion,target,pose,this.ownerMatrix,p);
    this.usesCanonicalPose=Boolean(canonical);this.part.queryBounds=canonical?this.queryBounds.current:null;
    if (canonical) { this.bounds = boundsOf(p); return this.part; }
    const source = typeof sourcePositions === 'function' ? sourcePositions() : sourcePositions;
    for (let i = 0; i < p.length; i += 3) {
      const x = source[i], y = source[i + 1], z = source[i + 2];
      for (let j = 0; j < 3; j++) p[i + j] = Math.fround(e[j] * x + e[j + 4] * y + e[j + 8] * z + e[j + 12]);
    }
    this.bounds = boundsOf(p);
    return this.part;
  }
  resolvePose() {
    const pending = this.pendingPose; if (!pending) return;
    this.pendingPose = null;
    poseNativeProxyWorld(pending.data, pending.source, pending.target, pending.selection, pending.ownerMatrix, this.positions);
    this.bounds = boundsOf(this.positions);
  }
}
function boundsOf(p) {
  const min = [Infinity, Infinity, Infinity], max = [-Infinity, -Infinity, -Infinity];
  for (let i = 0; i < p.length; i += 3) for (let j = 0; j < 3; j++) { const value = p[i + j]; min[j] = Math.min(min[j], value); max[j] = Math.max(max[j], value); }
  return { min, max };
}
