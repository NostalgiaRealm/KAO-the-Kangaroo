/** Native model emitter triangles:0040fb60 partition,0043c630/0043c6c0
 * pose,00408660/00408f20 centroid and100-unit normal endpoint. */
import {keyQuaternion,vertexGroupIndex} from '../animation.js';
const f=Math.fround,TAU=2*Math.PI,facesCache=new WeakMap();
export function nativeEmitterFaces(model){let result=facesCache.get(model);if(result)return result;
  const faces=[...(model.facesRaw||[])];let i=0,end=faces.length;
  while(i<end){if(faces[i][6]&2){end--;[faces[i],faces[end]]=[faces[end],faces[i]];}else i++;}
  result=faces.slice(end).map(face=>[face[0],face[2],face[4]]);facesCache.set(model,result);return result;
}
function posedVertex(model,motion,frame,index){let objectIndex=0;
  while(index>=model.objects[objectIndex].vertexCount)index-=model.objects[objectIndex++].vertexCount;
  const object=model.objects[objectIndex],key=motion.keys[((frame%motion.frameCount)+motion.frameCount)%motion.frameCount][objectIndex],v=object.groups[vertexGroupIndex(key)][index];
  const [x,y,z,w]=keyQuaternion(key),sign=key[1]&128?-1:1;
  const m=[f(sign*(1-2*(y*y+z*z))),f(sign*2*(x*y+z*w)),f(sign*2*(x*z-y*w)),f(sign*2*(x*y-z*w)),f(sign*(1-2*(x*x+z*z))),f(sign*2*(y*z+x*w)),f(sign*2*(x*z+y*w)),f(sign*2*(y*z-x*w)),f(sign*(1-2*(x*x+y*y)))];
  const raw=[f(key[5]+m[0]*v[0]+m[1]*v[1]+m[2]*v[2]),f(key[6]+m[3]*v[0]+m[4]*v[1]+m[5]*v[2]),f(key[7]+m[6]*v[0]+m[7]*v[1]+m[8]*v[2])];
  return [raw[0],raw[2],raw[1]]; //0x4cde7c is the original Y/Z exchange
}
function fractionalVertex(model,motion,frame,index){const integer=Math.floor(frame),fraction=frame-integer,a=posedVertex(model,motion,integer,index);if(!fraction)return a;
  const b=posedVertex(model,motion,integer+1,index);return a.map((v,i)=>f(v+(b[i]-v)*fraction));}
function rotate(v,index,axis){if(!index)return v;const angle=(index&8191)*TAU/8192,c=f(Math.cos(angle)),s=f(Math.sin(angle)),[x,y,z]=v;
  if(axis===0)return [x,f(y*c-z*s),f(y*s+z*c)];if(axis===1)return [f(x*c+z*s),y,f(z*c-x*s)];return [f(x*c-y*s),f(x*s+y*c),z];}
/** Integer current frame reproduces00408660 (firing). interpolated=true uses
 * the linear interpolation of posed vertices in00408f20 (held attachment),
 * which differs from the renderer's quaternion interpolation. */
export function nativeActorEmitterVertices(actor,emitterIndex=0,{coordinateZ=1,interpolated=false,tick=0}={}){
  const model=actor.model,indices=nativeEmitterFaces(model)[emitterIndex];if(!indices)return null;
  const motion=model.motions[actor.motion],source=model.motions[actor.sourceMotion],quarter=(tick&3)/4;
  const vertices=indices.map(index=>{let v;
    if(interpolated){v=fractionalVertex(model,motion,actor.frame+quarter,index);
      if(actor.blendFrames){const old=fractionalVertex(model,source,actor.sourceFrame+quarter,index),blend=(actor.blendProgress+quarter)/actor.blendFrames;v=v.map((x,i)=>f(old[i]+(x-old[i])*blend));}}
    else v=posedVertex(model,motion,actor.frame,index);
    v=v.map(x=>f(x*actor.scale));v=rotate(v,actor.pitchIndex||0,0);v=rotate(v,actor.yawIndex+4096,1);v=rotate(v,actor.rollIndex||0,2);
    return [f(v[0]+actor.position.x),f(v[1]+actor.position.y),f(v[2]+actor.position.z*coordinateZ)];});
  return vertices;
}
export function nativeActorAnchors(actor,emitterIndex=0,options={}){
  const vertices=nativeActorEmitterVertices(actor,emitterIndex,options);if(!vertices)return null;
  const coordinateZ=options.coordinateZ??1,[a,b,c]=vertices,center=a.map((x,i)=>f((x+b[i]+c[i])*f(1/3))),u=b.map((x,i)=>f(x-a[i])),v=c.map((x,i)=>f(x-a[i]));
  let n=[f(u[1]*v[2]-u[2]*v[1]),f(u[2]*v[0]-u[0]*v[2]),f(u[0]*v[1]-u[1]*v[0])];const length=f(Math.hypot(...n));if(length>0){const reciprocal=f(1/length);n=n.map(x=>f(x*reciprocal));}
  const end=n.map((x,i)=>f(f(x*100)+center[i]));return [center,end].map(p=>({x:p[0],y:p[1],z:p[2]*coordinateZ}));
}
