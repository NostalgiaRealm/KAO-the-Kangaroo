/** Integer source-pose vehicle emitter triangles:416440,410590,4980a0,
 * 42dc50(type6),42cbd0. Matrices use the native row-vector layout and PC24
 * operation order. This path neither interpolates nor normalizes keys. */
import {nativeEmitterFaces} from './actor-anchors.js';
const f=Math.fround,identity=()=>[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1];
const sine=q=>!(q&2047)?[0,1,0,-1][(q>>>11)&3]:f(Math.sin((q&8191)*.0007669904152862728));
function multiply(a,b){const out=identity();
 for(let r=0;r<3;r++)for(let c=0;c<3;c++)out[r*4+c]=f(f(f(a[r*4+2]*b[8+c])+f(a[r*4]*b[c]))+f(a[r*4+1]*b[4+c]));
 for(let c=0;c<3;c++)out[12+c]=f(f(f(f(a[12]*b[c])+f(a[14]*b[8+c]))+f(a[13]*b[4+c]))+b[12+c]);
 return out;
}
function transform(rotation,position,scale){let m=identity();m[0]=m[5]=m[10]=f(scale);
 for(let n=0;n<3;n++){const angle=rotation[n]&65535;if(!angle)continue;const axis=[2,1,0][n],s=sine(angle>>>3),c=sine((angle>>>3)+2048),r=identity();
  if(axis===0){r[5]=c;r[6]=s;r[9]=-s;r[10]=c;}
  else if(axis===1){r[0]=c;r[2]=-s;r[8]=s;r[10]=c;}
  else{r[0]=c;r[1]=s;r[4]=-s;r[5]=c;}
  m=multiply(m,r);
 }m[12]=f(position[0]);m[13]=f(position[1]);m[14]=f(position[2]);
 // The fixed native model-to-world matrix exchanges Y and Z.
 return multiply([1,0,0,0,0,0,1,0,0,1,0,0,0,0,0,1],m);
}
function keyMatrix(key){
 const ix=((-key[2])&65535)>>>4,iy=key[3]>>>4,iz=((-key[4])&65535)>>>4;
 const sx=sine(ix),cx=sine(ix+2048),sy=sine(iy),cy=sine(iy+2048),sz=sine(iz),cz=sine(iz+2048);
 const cc=f(cx*cz),sc=f(sx*cz),cs=f(cx*sz),ss=f(sx*sz);
 const x=f(f(cy*sc)-f(sy*cs)),y=-f(f(sy*cc)+f(cy*ss)),z=f(f(cy*cs)-f(sy*sc)),w=f(f(cy*cc)+f(sy*ss));
 const xx=f(x+x),yy=f(y+y),zz=f(z+z),xxx=f(xx*x),yyy=f(yy*y),zzz=f(zz*z),xy=f(yy*x),zw=f(zz*w),yw=f(yy*w),xz=f(zz*x),yz=f(zz*y),xw=f(xx*w);
 const m=[f(1-f(zzz+yyy)),f(xy-zw),f(yw+xz),0,f(zw+xy),f(1-f(zzz+xxx)),f(yz-xw),0,f(xz-yw),f(xw+yz),f(1-f(yyy+xxx)),0,f(key[5]),f(key[6]),f(key[7]),1];
 if(key[1]&128)for(const i of[0,1,2,4,5,6,8,9,10])m[i]=-m[i];return m;
}
/** Returns three native XYZ arrays. coordinateZ describes record.position;
 * output remains native. Active motion carries native pitch/yaw/roll units.
 * Unattached objects retain their authored rotationRaw and scale. */
export function nativeVehicleEmitterVertices(record,index,sourceMotion,sourceFrame,{coordinateZ=1,motion}={}){
 const model=record.model,indices=nativeEmitterFaces(model)[index];if(!indices)return null;
 const animation=model.motions[sourceMotion],keys=animation?.keys[sourceFrame];if(!keys)return null;
 const p=record.position,position=[p.x??p[0],p.y??p[1],(p.z??p[2])*coordinateZ];
 const rotation=motion?[motion.roll,motion.yaw,motion.pitch]:record.rotationRaw||[0,record.yawUnits||0,0];
 const world=transform(rotation,position,record.scale??1),matrices=new Map();
 return indices.map(sourceIndex=>{let index=sourceIndex,objectIndex=0;
  while(index>=model.objects[objectIndex].vertexCount)index-=model.objects[objectIndex++].vertexCount;
  const object=model.objects[objectIndex],key=keys[objectIndex],vertex=object.groups[key[0]|((key[1]&127)<<8)][index];
  let matrix=matrices.get(objectIndex);if(!matrix){matrix=multiply(keyMatrix(key),world);matrices.set(objectIndex,matrix);}
  return [0,1,2].map(c=>f(f(f(f(matrix[8+c]*f(vertex[2]))+f(matrix[4+c]*f(vertex[1])))+f(matrix[c]*f(vertex[0])))+matrix[12+c]));
 });
}
