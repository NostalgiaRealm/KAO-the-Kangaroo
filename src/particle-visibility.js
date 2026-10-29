/** Native renderer-group visibility:4969b0/496c30/496e50/4a5be0.
 * Bounds and matrices are native XYZ. Prepared world/camera inputs require Z
 * reflection at this boundary; no Three frustum/aspect approximation is used. */
const f=Math.fround;
const identity=()=>[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1];
const sine=q=>!(q&2047)?[0,1,0,-1][(q>>>11)&3]:f(Math.sin((q&8191)*.0007669904152862728));
const vector=p=>Array.isArray(p)?p:[p.x,p.y,p.z];
const sorted=(a,b)=>({min:a.map((v,k)=>Math.min(f(v),f(b[k]))),max:a.map((v,k)=>Math.max(f(v),f(b[k])))});
/**472040 uses the half-angle table, or the original special zero-FOV planes. */
export function nativeParticlePlanes(fovUnits=0){
 let sy,cy,sx,cx;
 if(fovUnits&65535){const q=(fovUnits&65535)>>>4;sy=sx=sine(q);cy=cx=sine(q+2048);}
 else{const y=f(Math.sqrt(147600)),x=f(Math.sqrt(180000));sy=f(300/y);cy=f(240/y);sx=cx=f(300/x);}
 return [[0,sy,-cy,0],[0,-sy,-cy,0],[sx,0,-cx,0],[-sx,0,-cx,0]];
}
/** Browser adaptation: expand the native4:3 planes for the available viewport.
 * This leaves nativeParticlePlanes and its exact source fixtures unchanged. */
export function adaptedParticlePlanes(planes,aspect=4/3){
 if(!(aspect>0&&Number.isFinite(aspect)))throw new RangeError('Particle viewport aspect must be finite and positive');
 const x=Math.min(1,(4/3)/aspect),y=Math.min(1,aspect/(4/3));
 return planes.map(p=>[f(p[0]*x),f(p[1]*y),p[2],p[3]]);
}
/** Prepared Three camera inverse to native forward-Z camera coordinates.
 * Both input world Z and output camera Z reflect: F * view * F. This is a
 * coordinate adapter, not a separately emulated native camera path. */
export function nativeParticleViewFromPreparedMatrix(matrix){
 const values=matrix.elements||matrix;
 return Array.from(values,(v,i)=>f(v*((i%4===2)!==(Math.floor(i/4)===2)?-1:1)));
}
function multiply(a,b){const result=identity();for(let r=0;r<4;r++)for(let c=0;c<3;c++){
 const sum=f(f(f(a[r*4+1]*b[4+c])+f(a[r*4]*b[c]))+f(a[r*4+2]*b[8+c]));result[r*4+c]=r===3?f(sum+b[12+c]):sum;
 }return result;}
/**429330: translate(-camera), then native Y, X and Z rotation helpers.
 * angles are packed native pitch/yaw/roll units, quantized by >>3. */
export function nativeParticleViewMatrix(position,angles=[0,0,0],coordinateZ=1){
 const p=vector(position),a=angles.map(n=>n&65535);let m=identity();m[12]=f(-p[0]);m[13]=f(-p[1]);m[14]=f(-p[2]*coordinateZ);
 for(const axis of [1,0,2]){if(!a[axis])continue;const q=a[axis]>>>3,s=sine(q),c=sine(q+2048),r=identity();
  if(axis===1){r[0]=c;r[2]=-s;r[8]=s;r[10]=c;}
  else if(axis===0){r[5]=c;r[6]=s;r[9]=-s;r[10]=c;}
  else{r[0]=c;r[1]=s;r[4]=-s;r[5]=c;}
  m=multiply(m,r);
 }return m;
}
export function nativeParticleViewCorners(bounds,view){
 const corners=[];
 for(let i=0;i<8;i++){
  const p=[bounds[i&4?'max':'min'][0],bounds[i&2?'max':'min'][1],bounds[i&1?'max':'min'][2]],v=[];
  for(let j=0;j<3;j++){
   const x=f(p[0]*view[j]),y=f(p[1]*view[4+j]),z=f(p[2]*view[8+j]);
   v.push(f(f(f(x+y)+z)+view[12+j]));
  }corners.push(v);
 }return corners;
}
export function nativeParticleBoundsVisible(bounds,view,{farClip=32767,planes=nativeParticlePlanes()}={}){
 const corners=nativeParticleViewCorners(bounds,view);
 if(!corners.some(p=>p[2]>16)||!corners.some(p=>p[2]<farClip))return false;
 return planes.every(p=>corners.some(v=>f(f(f(f(p[0]*v[0])+f(p[2]*v[2]))+f(p[1]*v[1]))+p[3])<=0));
}
const globalClasses=new Set([4,6,7,8,10,15,16,18,19,23,24,25,26,28,30,31,33,34,35,36,37,40,41,42,43,44,45,46,47,48,49,50,51,52,100]);
/** Constructor bounds only; record is the original unreflected104-byte data.
 * Rain0 expands its stored box during initialization; supply explicit group
 * bounds for that dynamic producer. Unsupported classes return null. */
export function nativeParticleConstructorBounds(classId,record={}){
 if(globalClasses.has(classId))return {min:[-65553,-65553,-65553],max:[65553,65553,65553]};
 if([29,32,38].includes(classId))return {min:[0,0,0],max:[0,0,0]};
 const min=record.min,max=record.max;if(!min||!max)return null;
 if(classId===1||classId===5&&!record.param2)return sorted(min,max);
 if(classId===5)return {min:[-65553,-65553,-65553],max:[65553,65553,65553]};
 if(classId===3)return sorted(min.map((v,k)=>f(v-(k===1?32:128))),max.map((v,k)=>f(v+(k===1?64:128))));
 if(classId===9)return sorted(min.map((v,k)=>k===1?f(v-64):v),max.map((v,k)=>k===1?f(v+256):v));
 if(classId===11)return sorted(min.map((v,k)=>k===1?v:f(v-64)),max.map((v,k)=>k===1?v:f(v+64)));
 if(classId===13||classId===39){const radius=classId===13?128:256;return sorted(min.map(v=>f(v-radius)),min.map(v=>f(v+radius)));}
 if(classId===14||classId===17){const radius=classId===14?128:256,origin=classId===17?(record.position||min):min;return sorted(origin.map((v,k)=>k===1?v:f(v-radius)),origin.map((v,k)=>f(v+(k===1?256:radius))));}
 if(classId===21){const radius=f(record.param4>>>0);return sorted(min.map(v=>f(v-radius)),min.map(v=>f(v+radius)));}
 if(classId===22)return sorted(min.map(v=>f(v-512)),max.map(v=>f(v+512)));
 return null;
}
/** All implemented managers retain native bounds; their rendering conversion
 * is separate. Supports Map groups/beams/items and the explosion groups array.
 * Fixed class17 bounds must be stored before its moving record is updated. */
export function nativeParticleGroupBounds(manager,item){
 const collection=manager?.groups||manager?.beams||manager?.items;
 const group=collection?.get?.(item.id)||collection?.find?.(g=>g.id===item.id);
 if(group?.renderBounds)return group.renderBounds;
 if(group?.bounds)return group.bounds;
 //47a180 is a private rain child, marked100 by the port but pooled as class0.
 if(group?.kind==='rainSplash')return nativeParticleConstructorBounds(100);
 if(item.classId===17)return null;
 return nativeParticleConstructorBounds(item.classId,group?.record||{});
}
/**4969b0 initializes each allocated group's cache to true. Refresh is explicit:
 * native496e50 did this per actual render; the port may normalize it per tick.
 * Keep this cache separate from simulation to preserve its one-pass latency. */
export class NativeParticleVisibility {
 constructor({getBounds}={}){this.getBounds=getBounds;this.cache=new Map();this.pending=new Set();}
 key(item){return `${item.name}:${item.id}`;}
 visible(item){return this.cache.get(this.key(item))??true;}
 refresh(items,view,options={}){
  const alive=new Set();this.pending.clear();
  for(const item of items){if(!item)continue;const key=this.key(item);alive.add(key);const bounds=this.getBounds?.(item);
   if(!bounds){this.pending.add(`${item.name}:${item.classId}`);continue;}
   this.cache.set(key,nativeParticleBoundsVisible(bounds,view,options));
  }for(const key of this.cache.keys())if(!alive.has(key))this.cache.delete(key);
 }
 capture(){return {cache:[...this.cache]};}
 restore(s){this.cache=new Map(s?.cache||[]);this.pending.clear();}
 clear(){this.cache.clear();this.pending.clear();}
}
