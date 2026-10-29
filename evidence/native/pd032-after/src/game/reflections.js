const f=Math.fround;
const xyz=p=>Array.isArray(p)||ArrayBuffer.isView(p)?p:[p.x,p.y,p.z];

/**444650. Static file order, first reflective hit, independent of owner flags
 * and nonreflective occluders. All public positions/planes are prepared XYZ. */
export class NativeReflectionProbe {
 constructor(parts){
  this.parts=[];this.hasReflectiveFaces=false;
  for(const part of parts){if(part.kind!=='static')continue;const seen=new Set(),faces=[];
   for(let i=0;i<(part.faceIndices?.length||0);i++){
    const index=part.faceIndices[i];if(seen.has(index))continue;seen.add(index);
    const type=(part.typesRaw||part.types)[i];if(!(type&0x2000))continue;this.hasReflectiveFaces=true;
    const plane=part.planes[i].map((v,k)=>f(k===2?-v:v));if(type&0x4000||!(Math.abs(plane[1])>1e-5))continue;
    let indices=[...part.polygons[index]].reverse();if(plane[1]<0)indices.reverse();
    const vertices=indices.map(index=>[f(part.positions[index*3]),f(part.positions[index*3+1]),f(-part.positions[index*3+2])]);
    faces.push({index,type,plane,vertices});
   }
   if(faces.length)this.parts.push({sourceOffset:part.sourceOffset,bounds:part.bounds,faces});
  }
 }
 probe(position){
  const p=xyz(position),x=f(p[0]),y=f(p[1]),z=f(-p[2]);
  for(const part of this.parts){const b=part.bounds;if(b&&(x<b.min[0]||x>b.max[0]||-z<b.min[2]||-z>b.max[2]||y<b.min[1]))continue;
   for(const face of part.faces){const {vertices:v,plane:n,type}=face;let inside=true;
    for(let i=0;i<v.length;i++){const a=v[i],b=v[(i+1)%v.length];
     if(f(f(x-a[0])*f(a[2]-b[2]))>f(f(z-a[2])*f(a[0]-b[0]))){inside=false;break;}
    }if(!inside)continue;
    const height=f(-f(f(f(f(n[0]*x)+f(n[2]*z))+n[3])/n[1]));
    if(!(height>-999999)||((type&0x40)?height>=y:height>y))continue;
    return{enabled:true,height,plane:[n[0],n[1],-n[2],n[3]],surfaceFlags:type,object:part.sourceOffset,face:face.index};
   }
  }return null;
 }
}

/**41b220 resets cached item reflection;41b9a0 probes checkpoint placement.
 * Ordinary pickup shadow refresh must never call this cache implicitly. */
export class NativePickupReflectionCache {
 constructor(probe,items=[]){this.probe=probe;this.reset(items);}
 reset(items){this.entries=items.map(item=>this.probe.probe(item.position));}
 place(index,position){return this.entries[index]=this.probe.probe(position);}
 get(index){return this.entries[index]||null;}
 capture(){return structuredClone(this.entries);}
 restore(snapshot){this.entries=structuredClone(snapshot);}
}

/**4695f0 publishes reflections with the mode-zero, positive raw body-fade gate.
 * Inputs use prepared planes/XYZ; dot product is invariant under Z reflection.
 * 42ca60 truncates only the attached vehicle height, not the player's height. */
export class NativeHeroReflectionState {
 constructor(){this.enabled=false;this.height=0;}
 update({position,floorPlane,plane=floorPlane,surfaceFlags=0,mapReflective=true,bodyVisible=true}){
  if(!bodyVisible)return this;
  this.enabled=!!mapReflective&&!!(surfaceFlags&0x2000)&&!!plane&&plane[1]>.1;
  if(this.enabled){const p=xyz(position),n=plane.map(f);this.height=f(-f(f(f(f(n[0]*f(p[0]))+f(n[2]*f(p[2])))+n[3])*n[1]));}
  return this;
 }
 get vehicle(){return{enabled:this.enabled,height:Math.trunc(this.height)|0};}
 capture(){return{enabled:this.enabled,height:this.height};}
 restore(state){this.enabled=!!state.enabled;this.height=f(state.height);}
}

/**43c040 probes once in pass0 with ordinary floor semantics, above10/mask1. */
export function nativeCharacterReflection(floorAt,position){
 const p=xyz(position),hit=floorAt({x:p[0],y:p[1],z:p[2]},{objectMask:1,above:10});
 return hit&&(hit.surfaceFlags&0x2000)?{enabled:true,height:hit.y,plane:hit.plane,object:hit.object}:null;
}
/**42db20, column-major, equally valid in prepared and native world axes. */
export function nativeReflectionMatrix(height){return[1,0,0,0,0,-1,0,0,0,0,1,0,0,f(f(height)+f(height)),0,1];}
