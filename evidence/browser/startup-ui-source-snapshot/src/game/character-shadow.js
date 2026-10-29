/** Original43c040/43c400 render-time shadow gate and4175a0 projections.
 * Pure geometry uses native XYZ coordinates and the native plane equation. */
import{nativeCharacterFadeAlpha}from'./character-distance-fade.js';
const f=Math.fround;
const dot=(p,n)=>f(f(f(f(p[2]*n[2])+f(p[1]*n[1]))+f(p[0]*n[0]))+n[3]);
const project=(p,n,d)=>p.map((v,i)=>f(v-f(n[i]*d)));
export const nativeCharacterShadowAlpha=(type,alpha)=>type===1?255:Math.trunc((alpha&255)*65/255);
export function nativeCharacterShadowState({position,enabled=true,removed=false,alpha=255,factor=1,rendered=true},floorAt){
 const effectiveAlpha=enabled&&!removed?nativeCharacterFadeAlpha(alpha,factor):0;
 const hit=effectiveAlpha?floorAt(position,{objectMask:1,above:10}):null;
 return {effectiveAlpha,renderPass:effectiveAlpha&&rendered?(effectiveAlpha===255?0:1):-1,hit,
  visible:Boolean(effectiveAlpha&&rendered&&hit)};
}
export function nativeCharacterShadowPositions({type,position,plane,vertices=[],size=24}){
 if(type<1||type>4)return null;
 position=position.map(f);plane=plane.map(f);size=f(size);
 if(type!==4&&plane[1]<f(.7))return null;
 if(type===1){
  const [x,,z]=position,y=f(-f(f(f(f(plane[2]*z)+f(x*plane[0]))+plane[3])/plane[1]));
  return [[f(x+size),y,f(z+size)],[f(x+size),y,f(z-size)],[f(x-size),y,f(z-size)],[f(x-size),y,f(z+size)]].map(p=>project(p,plane,f(dot(p,plane)-1)));
 }
 if(type===2)return vertices.map(p=>{p=p.map(f);return project(p,plane,f(dot(p,plane)-1));});
 if(type===4){
  return Array.from({length:4},(_,i)=>{const q=(0x1800+i*0x4000)>>>3,angle=(q&8191)*.0007669904152862728;
   const p=[f(f(f(Math.sin(angle))*42)+position[0]),-345,f(f(f(Math.sin(((q+2048)&8191)*.0007669904152862728))*60)+position[2])];
   const d=f(f(f(f(f(plane[1]*p[1])+f(p[2]*plane[2]))+f(p[0]*plane[0]))+plane[3])-1);
   return project(p,plane,d);
  });
 }
 //499de0 is a stub returning[1,1,1].417df0 narrows its horizontal component
 //to its height, normalizes and positions the point light1024 units away.
 const horizontal=f(Math.sqrt(2)),xz=f(1/horizontal),norm=f(Math.sqrt(f(f(xz*xz)+f(1+f(xz*xz))))),inv=f(1/norm);
 const direction=[f(xz*inv),inv,f(xz*inv)],light=position.map((v,i)=>f(f(direction[i]*1024)+v));
 const lightDistance=f(f(f(f(light[2]*plane[2])+f(light[0]*plane[0]))+f(light[1]*plane[1]))+plane[3]);
 if(!(lightDistance>0))return null;
 return vertices.map(p=>{p=p.map(f);const distance=f(f(f(f(p[1]*plane[1])+f(p[2]*plane[2]))+f(p[0]*plane[0]))+plane[3]);
  if(lightDistance<=distance)return project(p,plane,f(distance-1));
  const ratio=f(distance/f(lightDistance-distance));return p.map((v,i)=>f(f(f(f(v-light[i])*ratio)+v)+plane[i]));
 });
}
