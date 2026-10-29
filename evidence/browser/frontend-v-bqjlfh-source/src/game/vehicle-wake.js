/** Native34/36 water ribbon:487d20. There are40 segments and82 vertices;
 * history includes one extra direction sample. All coordinates are native. */
import {nativeMultiply as mul,nativeAdd as add} from './native-float.js';
const f=Math.fround,sin=q=>!(q&2047)?[0,1,0,-1][(q>>>11)&3]:f(Math.sin((q&8191)*.0007669904152862728));
export function vehicleWakeTriangles(offset=0,count=40){const step=f(255/count),a=f(offset),b=f(a+step),out=[];let cursor=f(255-step);
 for(let i=0;i<count;i++){const u=Math.trunc(f(b+cursor))&255,v=Math.trunc(f(a+cursor))&255;out.push({index:i*2,vertices:[i*2,i*2+2,i*2+1],uv:[[u,255],[v,255],[u,0]]},{index:i*2+1,vertices:[i*2+2,i*2+3,i*2+1],uv:[[v,255],[v,0],[u,0]]});cursor=f(cursor-step);}return out;
}
export function nativeVehicleWake(history,current,{scale=1,width=1,alpha=1,offset=0,vendor=0,device=0,count=40}={}){
 const vertices=[],rgba=[],collapseATI=vendor===0x1002&&[0x4742,0x4744,0x4749,0x4750].includes(device);
 const point=p=>p.position.map((v,k)=>{const delta=f(f(f(v)+(k===1?4:0))-f(current[k]));return f(f(delta*f(scale))+f(current[k]));});
 for(let i=0;i<=count;i++){
  const p=point(history[i]),next=point(history[i+1]),d=p.map((v,k)=>f(v-next[k]));
  const length=f(Math.sqrt(f(f(d[1]*d[1])+f(f(d[0]*d[0])+f(d[2]*d[2])))));let pair;
  if(length<=.1)pair=[current.map(f),current.map(f)];
  else{const yaw=Math.trunc(mul(Math.atan2(d[0],d[2]),10430.37806021874)),q=(yaw&65535)>>>3,radius=f(add(mul(count-i,1/3),1.5)*f(width)),x=f(radius*sin(q+2048)),z=f(radius*-sin(q));
   pair=[-16,16].map(sign=>[f(f(x*sign)+p[0]),p[1],f(f(z*sign)+p[2])]);if(!history[i].water&&collapseATI)pair[1]=pair[0].slice();
  }
  let opacity=i>count-11?Math.trunc(mul(count-i,23.15)):255;if(i<6)opacity=Math.trunc(mul(i,42.5));if(!history[i].water)opacity=0;
  opacity=Math.trunc(f(opacity*f(alpha)));const color=((opacity<<24)|0xffffff)>>>0;vertices.push(...pair);rgba.push(color,color);
 }
 for(let i=0;i<count;i++){const a=vertices[i*2],b=vertices[i*2+1],c=vertices[i*2+2];
  if(f(f(f(b[2]-a[2])*f(c[0]-a[0]))-f(f(c[2]-a[2])*f(b[0]-a[0])))<0){vertices[i*2]=c.slice();vertices[i*2+1]=vertices[i*2+3].slice();}
 }
 return {vertices,rgba,triangles:vehicleWakeTriangles(offset,count)};
}
