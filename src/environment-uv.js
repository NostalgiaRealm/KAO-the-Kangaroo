import {nativeParticleViewFromPreparedMatrix} from './particle-visibility.js';

const f=Math.fround,SCALE=f(.48);
/**494f00's camera-space transform: all components add X+Z, then Y, then
 * translation. Input/output are native forward-Z coordinates. */
export function nativeEnvironmentViewPositions(positions,view,output=new Float32Array(positions.length)){
 for(let i=0;i<positions.length;i+=3)for(let axis=0;axis<3;axis++)output[i+axis]=f(f(f(f(f(positions[i])*f(view[axis]))+f(f(positions[i+2])*f(view[8+axis])))+f(f(positions[i+1])*f(view[4+axis])))+f(view[12+axis]));
 return output;
}
/**4a8a60: equal-weight unit face normals, summed at ORIGINAL shared vertices,
 * then normalized once more. A quad contributes its first-three normal once
 * to all four corners. No topology is inferred from display triangles.
 * Result is the original unsigned16-bit U/V pair, before /256 and V flip. */
export function nativeEnvironmentUVs(positions,polygons,output=new Uint16Array(positions.length/3*2),normals=new Float32Array(positions.length)){
 normals.fill(0);
 for(const face of polygons){const a=face[0]*3,b=face[1]*3,c=face[2]*3;
  const dx=f(positions[b]-positions[a]),dy=f(positions[b+1]-positions[a+1]),dz=f(positions[b+2]-positions[a+2]);
  const ex=f(positions[c]-positions[a]),ey=f(positions[c+1]-positions[a+1]),ez=f(positions[c+2]-positions[a+2]);
  let x=-f(f(ez*dy)-f(ey*dz)),y=-f(f(ex*dz)-f(dx*ez)),z=-f(f(dx*ey)-f(ex*dy));
  const length=f(f(f(z*z)+f(y*y))+f(x*x));
  if(length>0){const reciprocal=f(1/f(Math.sqrt(length)));x=f(x*reciprocal);y=f(y*reciprocal);z=f(z*reciprocal);}
  for(const index of face){const i=index*3;normals[i]=f(normals[i]+x);normals[i+1]=f(normals[i+1]+y);normals[i+2]=f(normals[i+2]+z);}
 }
 for(let i=0,j=0;i<positions.length;i+=3,j+=2){let x=normals[i],y=normals[i+1],z=normals[i+2];
  const length=f(f(f(x*x)+f(z*z))+f(y*y));
  if(length>0){const reciprocal=f(1/f(Math.sqrt(length)));x=f(x*reciprocal);y=f(y*reciprocal);}
  output[j]=Math.trunc(f(f(f(x*SCALE)+1.5)*256));output[j+1]=Math.trunc(f(f(f(y*SCALE)+1.5)*256));
 }return output;
}

/**Derived per-render state. Original camera-normal mapping rewrites the
 * owner's display UVs in pass0; no RNG/clock/archive field is involved.
 * Mesh shells, attributes and textures stay owned by the scene. */
export class NativeEnvironmentUVs{
 constructor(scene){this.scene=scene;this.records=new Map();this.disposed=false;}
 register(mesh,part,source){
  if(!(part.flags&16))return null;
  if(!source||!part.sourceIndices||part.sourceIndices.length!==mesh.geometry.getAttribute('uv')?.count)throw new Error('Camera-normal UV owner requires original vertex indices and polygon topology');
  let record=this.records.get(part.sourceOffset);
  if(!record){const count=source.positions.length;record={id:part.sourceOffset,source,parts:[],world:new Float32Array(count),view:new Float32Array(count),normals:new Float32Array(count),uv:new Uint16Array(count/3*2),polygons:source.polygons.map(p=>[...p].reverse())};this.records.set(part.sourceOffset,record);}
  record.parts.push({mesh,indices:part.sourceIndices});return record;
 }
 update(camera=this.scene.camera){if(this.disposed)return;camera.updateWorldMatrix(true,false);const view=nativeParticleViewFromPreparedMatrix(camera.matrixWorldInverse);
  for(const record of this.records.values()){
   const state=this.scene.objectStates?.get(record.id),part=record.parts.find(p=>p.mesh.visible);
   if(!part||state&&(state.activatedTick>=0&&(state.nativeFlags&0x8600)))continue;
   part.mesh.updateWorldMatrix(true,false);const m=part.mesh.matrixWorld.elements,positions=record.source.positions;
   for(let i=0;i<positions.length;i+=3){const x=positions[i],y=positions[i+1],z=positions[i+2];
    for(let axis=0;axis<3;axis++)record.world[i+axis]=f(f(f(f(f(m[axis])*x)+f(f(m[4+axis])*y))+f(f(m[8+axis])*z))+f(m[12+axis]))*(axis===2?-1:1);
   }
   nativeEnvironmentViewPositions(record.world,view,record.view);nativeEnvironmentUVs(record.view,record.polygons,record.uv,record.normals);
   for(const{mesh,indices}of record.parts){const uv=mesh.geometry.getAttribute('uv');for(let i=0;i<indices.length;i++){const n=indices[i]*2;uv.setXY(i,record.uv[n]/256,1-record.uv[n+1]/256);}uv.needsUpdate=true;}
  }
 }
 /**Component replay only. Native4abf20/4ac1d0 do not archive display UVs. */
 capture(){return [...this.records].map(([id,r])=>[id,r.parts.map(p=>Array.from(p.mesh.geometry.getAttribute('uv').array))]);}
 restore(snapshot){if(this.disposed)return;for(const[id,parts]of snapshot||[]){const r=this.records.get(id);if(!r)continue;for(let i=0;i<r.parts.length;i++){const uv=r.parts[i].mesh.geometry.getAttribute('uv'),values=parts[i];if(!values||values.length!==uv.array.length)throw new Error('Invalid camera-normal UV replay snapshot');uv.array.set(values);uv.needsUpdate=true;}}}
 dispose(){this.records.clear();this.disposed=true;}
}
