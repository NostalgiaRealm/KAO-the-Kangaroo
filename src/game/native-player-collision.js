import { Vector3 } from 'three';
import { nativeSphereQuery,nativeEdgeCircleIntersects } from './native-camera-collision.js';

const f=Math.fround, v=p=>new Vector3(p.x,p.y,p.z), zero=()=>({x:0,y:0,z:0});
const dot=(n,p)=>n.x*p.x+n.y*p.y+n.z*p.z;
const polygon=item=>item.polygon||[item.triangle.a,item.triangle.b,item.triangle.c];
const dOf=item=>item.planeDistance??-dot(item.normal,item.triangle.a);
export const NATIVE_PLAYER_SHAPE=Object.freeze({radius:25,height:100,step:40,bottom:20,objectMask:9});

/** Original CRT qsort004b3c4e/004b3da2 is not stable. Its <=8 selection
 * sort deliberately swaps equal records, which affects first-contact mode. */
export function nativeCollisionSort(records) {
  const compare=(a,b)=>a.distance>b.distance?-1:a.distance<b.distance?1:0;
  const swap=(a,b)=>{const value=records[a];records[a]=records[b];records[b]=value;};
  function sort(low,high) {
    if(high<=low)return;
    if(high-low+1<=8) {
      while(high>low) {
        let largest=low;
        for(let i=low+1;i<=high;i++)if(compare(records[i],records[largest])>0)largest=i;
        swap(largest,high--);
      }
      return;
    }
    swap(low+Math.floor((high-low+1)/2),low);
    let lo=low,hi=high+1;
    for(;;) {
      do{lo++;}while(lo<=high&&compare(records[lo],records[low])<=0);
      do{hi--;}while(hi>low&&compare(records[hi],records[low])>=0);
      if(hi<lo)break;swap(lo,hi);
    }
    swap(low,hi);sort(low,hi-1);sort(lo,high);
  }
  sort(0,records.length-1);return records;
}

/** 004228f0 clips each original edge into an inclusive horizontal band,
 * retaining its source order and repeated boundary vertices. */
export function nativeClipHeightBand(vertices,minimum,maximum) {
  if(vertices.every(p=>p.y<minimum)||vertices.every(p=>p.y>maximum))return [];
  const result=[],kind=p=>p.y<minimum?-1:p.y>maximum?1:0;
  const intersect=(a,b,y)=>{const t=f((y-a.y)/(b.y-a.y));return {x:f((b.x-a.x)*t+a.x),y:f((b.y-a.y)*t+a.y),z:f((b.z-a.z)*t+a.z)};};
  for(let i=0;i<vertices.length;i++) {
    const a=vertices[i],b=vertices[(i+1)%vertices.length],ka=kind(a),kb=kind(b);
    if(ka===0)result.push({x:a.x,y:a.y,z:a.z});
    if(ka<0&&kb>=0)result.push(intersect(a,b,minimum));
    if(ka<=0&&kb>0)result.push(intersect(a,b,maximum));
    if(ka>0&&kb<=0)result.push(intersect(a,b,maximum));
    if(ka>=0&&kb<0)result.push(intersect(a,b,minimum));
  }
  return result;
}

function rootsIntersect(aa,bb,cc,epsilon) {
  if(epsilon===0?aa===0:Math.abs(aa)<epsilon) {
    if(epsilon===0?bb===0:Math.abs(bb)<epsilon)return false;
    const t=f(-cc/bb);return t>=0&&t<=1;
  }
  const discriminant=f(bb*bb-cc*aa*4);if(discriminant<0)return false;
  const root=f(Math.sqrt(discriminant)),lower=f((-bb-root)/(aa+aa)),upper=f((root-bb)/(aa+aa));
  return (lower>=0&&lower<1)||(upper>=0&&upper<=1);
}
/** 00422c00, including the asymmetric inclusive/exclusive root boundaries. */
export function nativeCylinderEdgeIntersects(a,b,center,radius) {
  const x=f(a.x-center.x),z=f(a.z-center.z),dx=f(f(b.x-center.x)-x),dz=f(f(b.z-center.z)-z);
  return rootsIntersect(f(dx*dx+dz*dz),f(2*f(x*dx+z*dz)),f(x*x+z*z-radius*radius),f(1e-9));
}
/** 00422dc0: lower cone apex at origin+bottom, reaching radius at step. */
export function nativeConeEdgeIntersects(a,b,apex,radius,coneHeight) {
  const x=f(a.x-apex.x),y=f(a.y-apex.y),z=f(a.z-apex.z);
  const dx=f(f(b.x-apex.x)-x),dy=f(f(b.y-apex.y)-y),dz=f(f(b.z-apex.z)-z),ratio=f(radius/coneHeight);
  return rootsIntersect(f(dx*dx+dz*dz-dy*dy*ratio*ratio),f(2*f(x*dx+z*dz)-2*f(y*dy*ratio*ratio)),f(x*x+z*z-y*y*ratio*ratio),0);
}
function clips(item,origin,shape) {
  const p=polygon(item);
  return {cylinder:nativeClipHeightBand(p,f(origin.y+shape.step),f(origin.y+shape.height)),
    cone:nativeClipHeightBand(p,f(origin.y+shape.bottom),f(origin.y+shape.step)),
    all:nativeClipHeightBand(p,f(origin.y+shape.bottom),f(origin.y+shape.height))};
}
/** 00423310 tests the circumference against every clipped polygon edge. */
export function nativePlayerPolygonIntersects(parts,origin,offset,shape=NATIVE_PLAYER_SHAPE) {
  const center={x:f(origin.x+offset.x),y:f(origin.y+offset.y),z:f(origin.z+offset.z)};
  for(let i=0;i<parts.cylinder.length;i++)if(nativeCylinderEdgeIntersects(parts.cylinder[i],parts.cylinder[(i+1)%parts.cylinder.length],center,shape.radius))return true;
  center.y=f(center.y+shape.bottom);
  for(let i=0;i<parts.cone.length;i++)if(nativeConeEdgeIntersects(parts.cone[i],parts.cone[(i+1)%parts.cone.length],center,shape.radius,shape.step-shape.bottom))return true;
  return false;
}
function lineXZ(a,b) {
  const x=f(a.z-b.z),z=f(b.x-a.x),length=f(Math.hypot(x,z));if(!length)return null;
  const nx=f(x/length),nz=f(z/length);return {x:nx,z:nz,d:f(-(nx*a.x+nz*a.z))};
}
/** 00422fd0 chooses an outward horizontal direction; near-horizontal faces
 * use their clipped perimeter, while walls use their source plane. */
export function nativePlayerSeparationDirection(item,parts,origin,shape=NATIVE_PLAYER_SHAPE) {
  const n=item.normal;
  if(Math.abs(n.y)<f(.8)) {
    let sign=1;
    if(item.type&0x80) {
      let sides=0;for(const h of [shape.bottom,shape.step,shape.height])sides+=dot(n,{...origin,y:origin.y+h})+dOf(item)<0?-1:1;
      if(sides<1)sign=-1;
    }
    const length=f(Math.sqrt(f(f(n.z*n.z)+f(n.x*n.x)))),inverse=length?f(1/length):0;
    return length?{x:f(n.x*sign*inverse),y:0,z:f(n.z*sign*inverse)}:zero();
  }
  let maximum=-999999,direction=zero();
  for(let i=0;i<parts.all.length;i++) {
    const j=(i+1)%parts.all.length,line=lineXZ(parts.all[i],parts.all[j]);if(!line)continue;
    if(parts.all.some((p,k)=>k!==i&&k!==j&&line.x*p.x+line.z*p.z+line.d>f(.001))) {line.x=-line.x;line.z=-line.z;line.d=-line.d;}
    const distance=f(line.x*origin.x+line.z*origin.z+line.d);
    if(maximum<distance){maximum=distance;direction={x:line.x,y:0,z:line.z};}
  }
  return direction;
}
/** 004234e0 binary-searches a clear horizontal displacement to0.1 units. */
export function nativePlayerSeparationDistance(direction,parts,origin,shape=NATIVE_PLAYER_SHAPE) {
  let high=f(shape.radius*100),low=0;
  const at=t=>({x:f(direction.x*t),y:f(direction.y*t),z:f(direction.z*t)});
  if(nativePlayerPolygonIntersects(parts,origin,at(high),shape))return 0;
  while(Math.abs(high-low)>=f(.1)) {
    const middle=f((high+low)*.5);
    if(nativePlayerPolygonIntersects(parts,origin,at(middle),shape))low=middle;else high=middle;
  }
  return high;
}

function ceilingOverlaps(item,origin,radius) {
  const points=polygon(item),center=new Vector3(origin.x,0,origin.z);
  for(let i=0;i<points.length;i++) {
    const a=points[i],b=points[(i+1)%points.length];
    const line=item.normal.y>0?lineXZ(a,b):lineXZ(b,a);if(!line)continue;
    const distance=f(line.x*origin.x+line.z*origin.z+line.d);
    if(radius<=distance)return false;
    if(distance>0&&!nativeEdgeCircleIntersects(new Vector3(a.x,0,a.z),new Vector3(b.x,0,b.z),center,radius))return false;
  }
  return true;
}
/** 00423640/004246b0 find the lowest ceiling height across the body's radius,
 * clamp it to the face's minimum vertex Y, and accept corrections below20. */
export function nativePlayerCeilingCorrection(item,origin,shape=NATIVE_PLAYER_SHAPE) {
  const sign=item.normal.y>0?-1:1,n={x:item.normal.x*sign,y:item.normal.y*sign,z:item.normal.z*sign},d=dOf(item)*sign;
  if(!n.y)return 0;
  const horizontal=Math.hypot(n.x,n.z),planeY=-(n.x*origin.x+n.z*origin.z+d)/n.y;
  const lowY=planeY-(horizontal?horizontal*shape.radius/Math.abs(n.y):0);
  const y=Math.max(f(lowY),Math.min(...polygon(item).map(p=>p.y)));
  const penetration=f(f(origin.y+shape.height+2)-y);
  return penetration>0&&penetration<20?penetration:0;
}

/** Recovered ordinary solver00423820. The result is a displacement from the
 * already floor-adjusted position. The caller restores the previous player
 * origin if success=false, matching0046a7b0. Contacts preserve callback order. */
export function nativePlayerCollision(world,current,previous,options={}) {
  const shape={...NATIVE_PLAYER_SHAPE,...options},origin={...current},offset=zero(),contacts=[];
  const half=f((shape.height-shape.bottom)*.5),center=v({...current,y:f(current.y+shape.height-half)});
  const records=nativeCollisionSort(nativeSphereQuery(world,center,f(half+shape.radius),{objectMask:shape.objectMask,limit:128}).map(item=>{
    const value=dot(item.normal,{...current,y:f(current.y+shape.step)})+dOf(item);
    return {item,distance:f(item.type&0x80?Math.abs(value):value),state:0};
  }));
  let ceilingIndex=-1;
  for(let i=0;i<records.length;i++) {
    const r=records[i],ny=r.item.normal.y;
    if((ny<-f(Math.SQRT1_2)||((r.item.type&0x80)&&ny>f(Math.SQRT1_2)))&&ceilingOverlaps(r.item,origin,shape.radius)&&nativePlayerCeilingCorrection(r.item,origin,shape)) {
      r.state=2;ceilingIndex=i; // Source keeps the last eligible ceiling.
    }
  }
  let first=-1;
  if(records.filter(r=>r.state===0).length>1) {
    let best=f(3.37e38),bestY=1;
    for(let i=0;i<records.length;i++) {
      const r=records[i];if(r.state)continue;const parts=clips(r.item,origin,shape);
      if(!nativePlayerPolygonIntersects(parts,origin,zero(),shape))continue;
      const direction=nativePlayerSeparationDirection(r.item,parts,origin,shape),distance=nativePlayerSeparationDistance(direction,parts,origin,shape),ny=Math.abs(r.item.normal.y);
      // Preserve the source's repeated multiplication of the prior best.
      best=f(best*ny);
      if(distance<best||(distance===best&&ny<bestY)){first=i;best=distance;bestY=ny;}
    }
  }
  const directions=[];let contactMode=1;
  for(let order=first<0?0:-1;order<records.length;order++) {
    const index=order===-1?first:order,r=records[index];if(r.state)continue;r.state=1;
    const parts=clips(r.item,origin,shape);if(!nativePlayerPolygonIntersects(parts,origin,offset,shape))continue;
    for(const part of Object.values(parts))for(const p of part){p.x=f(p.x-offset.x);p.y=f(p.y-offset.y);p.z=f(p.z-offset.z);}
    let direction=nativePlayerSeparationDirection(r.item,parts,origin,shape);
    for(const earlier of directions) {
      const product=f(direction.x*earlier.x+direction.z*earlier.z);
      if(product<0&&product>-.5) {
        let x=earlier.z,z=-earlier.x;if(x*direction.x+z*direction.z<0){x=-x;z=-z;}direction={x,y:0,z};
      }
    }
    directions.push(direction);
    const distance=nativePlayerSeparationDistance(direction,parts,origin,shape);
    offset.x=f(offset.x+direction.x*distance);offset.y=f(offset.y+direction.y*distance);offset.z=f(offset.z+direction.z*distance);
    contacts.push({item:r.item,direction,mode:contactMode,distance});contactMode=0;
  }
  const smaller={...shape,radius:shape.radius-1};
  for(const r of records)if(nativePlayerPolygonIntersects(clips(r.item,origin,smaller),origin,offset,smaller))
    return {success:false,offset,contacts,position:{...previous},ceiling:false};
  origin.x=f(current.x+offset.x);origin.y=f(current.y+offset.y);origin.z=f(current.z+offset.z);
  let ceiling=false;
  if(ceilingIndex>=0) {
    const r=records[ceilingIndex],distance=nativePlayerCeilingCorrection(r.item,origin,shape);
    r.state=1;
    if(distance){offset.y=f(offset.y-distance);contacts.push({item:r.item,direction:null,mode:2,distance});ceiling=true;}
  }
  if(!ceiling)for(const r of records)if(r.state===2) {
    const distance=nativePlayerCeilingCorrection(r.item,origin,shape);r.state=1;
    if(distance){offset.y=f(offset.y-distance);origin.y=f(origin.y-distance);contacts.push({item:r.item,direction:null,mode:2,distance});ceiling=true;}
  }
  const success=Math.hypot(offset.x,offset.y,offset.z)<shape.radius*2;
  return {success,offset,contacts,ceiling,position:success?{x:f(current.x+offset.x),y:f(current.y+offset.y),z:f(current.z+offset.z)}:{...previous}};
}
