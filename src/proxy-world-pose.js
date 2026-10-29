import {keyQuaternion,nativeSlerp,vertexGroupIndex} from './animation.js';
import {nativeSupportMultiply,nativeSupportModelExchange} from './game/player-support.js';

const f=Math.fround,mul=(a,b)=>f(a*b),lerp=(a,b,t)=>f(mul(f(b-a),t)+a);

//4980a0. World/collision poses use411d70's three normalized SLERPs, including
//weight0; support carry deliberately retains its separate raw-key path.
function quaternionMatrix([x,y,z,w]){
 const xx=f(x+x),yy=f(y+y),zz=f(z+z),xxx=mul(xx,x),yyy=mul(yy,y),zzz=mul(zz,z),xy=mul(yy,x),zw=mul(zz,w),yw=mul(yy,w),xz=mul(zz,x),yz=mul(zz,y),xw=mul(xx,w);
 return[f(1-f(zzz+yyy)),f(xy-zw),f(yw+xz),0,f(zw+xy),f(1-f(zzz+xxx)),f(yz-xw),0,f(xz-yw),f(xw+yz),f(1-f(yyy+xxx)),0,0,0,0,1];
}
//494e60 accumulates X,Y,Z for outputX, but Z,Y,X for outputsY/Z.
function worldPoint(m,x,y,z,output,offset){
 output[offset]=f(f(f(mul(m[0],x)+mul(m[4],y))+mul(m[8],z))+m[12]);
 output[offset+1]=f(f(f(mul(m[9],z)+mul(m[5],y))+mul(m[1],x))+m[13]);
 output[offset+2]=-f(f(f(mul(m[10],z)+mul(m[6],y))+mul(m[2],x))+m[14]);
}

/** Ordinary4136d0/413360 integer-key world buffer, not projected494f00 output.
 * Compose the part, model exchange and source type6 placement before applying
 * any vertices. Returns null for absent pose data, preserving caller fallback.
 * Target motion is explicit:413360 selects motion0/frame0 even at weight0. */
function poseKeys(data,source,target,selection){
 const {sourceFrame,targetFrame,weight}=selection??{};
 if(!Number.isInteger(sourceFrame)||!Number.isInteger(targetFrame)||!Number.isFinite(weight)||!source?.frameCount||!target?.frameCount)return null;
 const a=source.keys?.[sourceFrame],b=source.keys?.[(sourceFrame+1)%source.frameCount],c=target.keys?.[targetFrame],d=target.keys?.[(targetFrame+1)%target.frameCount];
 if(!a||!b||!c||!d||!data.objects?.every((object,i)=>!object.vertexCount||(object.groups?.length&&[a,b,c,d].every(keys=>keys[i]?.length>=8))))return null;
 return {a,b,c,d,weight};
}
/** PD092: true when poseNativeProxyWorld would produce a pose, throwing the same
 * RangeError it would, without computing any vertex. */
export function nativeProxyWorldPoseValid(data,source,target,selection){
 const keys=poseKeys(data,source,target,selection);if(!keys)return false;
 for(let oi=0;oi<data.objects.length;oi++){
  const object=data.objects[oi];if(!object.vertexCount)continue;
  if(!object.groups[vertexGroupIndex(keys.a[oi])]||!object.groups[vertexGroupIndex(keys.c[oi])])throw new RangeError(`Invalid animation group for ${object.name}`);
 }
 return true;
}
export function poseNativeProxyWorld(data,source,target,selection,ownerMatrix,output){
 const keys=poseKeys(data,source,target,selection);if(!keys)return null;
 const {a,b,c,d,weight}=keys;
 const placement=nativeSupportMultiply(nativeSupportModelExchange,ownerMatrix);let cursor=0;
 for(let oi=0;oi<data.objects.length;oi++){
  const object=data.objects[oi];if(!object.vertexCount)continue;
  const qSource=nativeSlerp(keyQuaternion(a[oi]),keyQuaternion(b[oi]),0),qTarget=nativeSlerp(keyQuaternion(c[oi]),keyQuaternion(d[oi]),0),matrix=quaternionMatrix(nativeSlerp(qSource,qTarget,weight));
  if(a[oi][1]&128)for(const i of[0,1,2,4,5,6,8,9,10])matrix[i]=-matrix[i];
  for(let j=0;j<3;j++)matrix[12+j]=lerp(a[oi][j+5],c[oi][j+5],weight);
  const composed=nativeSupportMultiply(matrix,placement),left=object.groups[vertexGroupIndex(a[oi])],right=object.groups[vertexGroupIndex(c[oi])];
  if(!left||!right)throw new RangeError(`Invalid animation group for ${object.name}`);
  for(let vi=0;vi<object.vertexCount;vi++){
   //411d70 copies the selected source shape directly when all weights are0.
   const p=left[vi],q=right[vi];worldPoint(composed,weight?lerp(p[0],q[0],weight):p[0],weight?lerp(p[1],q[1],weight):p[1],weight?lerp(p[2],q[2],weight):p[2],output,cursor);cursor+=3;
  }
 }
 return output;
}
