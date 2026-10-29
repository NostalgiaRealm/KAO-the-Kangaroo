import {nativeSupportPlacement,nativeSupportFromThree,nativeSupportKeyMatrix,nativeSupportMultiply,nativeSupportModelExchange} from './game/player-support.js';
import {selectNativeProxyPose} from './proxy-animation.js';
import {poseNativeProxyWorld} from './proxy-world-pose.js';
import {NativeProxyQueryBounds} from './proxy-query-bounds.js';

/** Native 0x4554c0 creates model-proxy collision triangles from T83d faces.
 * Face indices are A,C,B in native world; world-Z reflection yields A,B,C in
 * prepared coordinates. These differ from texture-split display triangles. */
export class NativeProxyCollision {
  constructor(data, placement) {
    this.data = data;
    this.placement=placement;this.ownerMatrix=nativeSupportPlacement(placement);this.pose=null;
    this.queryBounds=new NativeProxyQueryBounds(data,this.ownerMatrix,placement.flags);this.usesCanonicalPose=false;
    const vertexParts=data.objects?.flatMap((object,index)=>Array(object.vertexCount).fill(index));
    this.part = { name: placement.name, kind: 'proxy', sourceOffset: placement.sourceOffset, flags: placement.flags, damage: placement.damage || 0,
      positions: new Float32Array(data.mesh.sourcePositions.length), indices: [], types: [], supportParts:[], bounds: null, queryBounds:null, supportMatrix:part=>this.supportMatrix(part) };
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
    const changed=!previous||['motion','flags','sourceFrame','targetFrame','weight'].some(key=>pose[key]!==previous[key]);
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
  update(sourcePositions, matrix) {
    const e = matrix.elements || matrix, p = this.part.positions;
    const pose=this.pose,canonical=pose&&!(pose.flags&0x2000)&&poseNativeProxyWorld(this.data,pose.motion,pose.flags&0x100000?pose.motion:this.data.motions?.[0],pose,this.ownerMatrix,p);
    this.usesCanonicalPose=Boolean(canonical);this.part.queryBounds=canonical?this.queryBounds.current:null;
    //Only this producer selects004ac6e0's ordinary plane arithmetic. The
    //vehicle callback has a separate normalization/dot path.
    this.part.nativeProxyPlane=!((pose?.flags??this.placement.flags)&0x2000);
    const min = [Infinity, Infinity, Infinity], max = [-Infinity, -Infinity, -Infinity];
    for (let i = 0; i < p.length; i += 3) {
      const x = sourcePositions[i], y = sourcePositions[i + 1], z = sourcePositions[i + 2];
      for (let j = 0; j < 3; j++) {
        const value = canonical?p[i+j]:Math.fround(e[j] * x + e[j + 4] * y + e[j + 8] * z + e[j + 12]);
        p[i + j] = value; min[j] = Math.min(min[j], value); max[j] = Math.max(max[j], value);
      }
    }
    this.part.bounds = { min, max };
    return this.part;
  }
}
