/** Authored CmaPaths and camera tracking426920/426aa0; native XYZ throughout. */
import{nativeMultiply as mul}from'./native-float.js';
const f=Math.fround,angleUnits=r=>Math.trunc(mul(mul(r,65536),.15915493866300567));
const lengthXZ=(a,b)=>{const x=f(a[0]-b[0]),z=f(a[2]-b[2]);return f(Math.sqrt(f(f(x*x)+f(z*z))));};
export function prepareNativeCameraPath(name,keys){
 keys=keys.map(p=>p.map(f));const n=keys.length;if(n<2)throw new Error('Native camera path needs at least2 keys');
 const nodes=keys.map((position,i)=>{let incoming=[0,0,0],outgoing=[0,0,0];
  if(n===2){if(i===0)outgoing=position.map((v,k)=>f(keys[1][k]-v));else incoming=position.map((v,k)=>f(v-keys[0][k]));}
  else if(i===0)outgoing=position.map((v,k)=>{const delta=f(keys[2][k]-v),half=f(delta*.5);return f(half+f(f(f(keys[1][k]-v)-half)*1.5));});
  else if(i===n-1)incoming=position.map((v,k)=>{const delta=f(v-keys[n-3][k]),half=f(delta*.5);return f(half+f(f(f(v-keys[n-2][k])-half)*1.5));});
  else incoming=outgoing=position.map((v,k)=>f(f(f(v-keys[i-1][k])*.5)+f(f(keys[i+1][k]-v)*.5)));
  return{position,incoming,outgoing};});
 return{name:name.toLowerCase(),keys,nodes};
}
export function parseNativeCameraPaths(text=''){
 const lines=text.split(/\r?\n/).map(l=>l.replace(/\/\/.*$/,'').trim()).filter(Boolean);if(!lines.length)return[];
 const count=Number(lines.shift().match(/^Num\s*:\s*(\d+)$/i)?.[1]);if(!Number.isInteger(count))throw new Error('Invalid CmaPaths count');const paths=[];
 for(let i=0;i<count;i++){const name=lines.shift()?.match(/^CmaName\s*=\s*(\S+)$/i)?.[1],n=Number(lines.shift()?.match(/^NumKeys\s*=\s*(\d+)$/i)?.[1]);
  if(!name||!Number.isInteger(n)||n<2)throw new Error('Invalid CmaPaths header');const keys=Array.from({length:n},()=>lines.shift()?.split(',').map(Number));if(keys.some(p=>p?.length!==3||p.some(v=>!Number.isFinite(v))))throw new Error('Invalid CmaPaths point');paths.push(prepareNativeCameraPath(name,keys));}
 if(lines.length)throw new Error('Extra CmaPaths records');return paths;
}
export function sampleNativeCameraPath(path,time){
 const i=Math.floor(time),a=path.nodes[i];if(!a)throw new RangeError('Native camera path time outside storage');if(i===path.nodes.length-1)return a.position.slice();
 const b=path.nodes[i+1],t=f(time-i),t2=f(t*t),t3=f(t2*t),twice=f(t3+t3),thrice=f(t2*3);
 const h0=f(f(twice-thrice)+1),h1=f(thrice-twice),h2=f(t+f(t3-f(t2+t2))),h3=f(t3-t2);
 return a.position.map((v,k)=>f(f(f(f(h3*b.incoming[k])+f(h2*a.outgoing[k]))+f(h1*b.position[k]))+f(h0*v)));
}
export class NativeScriptedCamera{
 constructor(paths=[]){this.paths=typeof paths==='string'?parseNativeCameraPaths(paths):paths;this.active=null;this.time=0;this.point=[0,0,0];this.distance=0;}
 attach(name,hero){const path=name==null?this.paths[0]:this.paths.find(p=>p.name.toLowerCase()===name.toLowerCase());if(!path)throw new Error(name?`No such native camera: ${name}`:'No native camera path');this.active=path.name;this.point=sampleNativeCameraPath(path,.5);this.time=f(.1);this.distance=lengthXZ(this.point,[hero.x,hero.y,hero.z]);}
 detach(){this.active=null;}
 update(hero,target,endpointYaw){if(this.active===null)return null;const path=this.paths.find(p=>p.name===this.active),h=[hero.x,hero.y,hero.z];let time=this.time;
  if(Math.abs(f(lengthXZ(this.point,h)-this.distance))>f(.00001)){
   let previous=time,next=time;
   if(this.distance<=lengthXZ(this.point,h)){do{previous=next;next=f(next-f(.01));if(next<0){this.detach();return null;}this.point=sampleNativeCameraPath(path,next);}while(this.distance<=lengthXZ(this.point,h));}
   else{do{previous=next;next=f(next+f(.001));if(next>path.nodes.length){this.detach();return null;}this.point=sampleNativeCameraPath(path,next);}while(lengthXZ(this.point,h)<=this.distance);}
   let low=Math.min(previous,next),high=Math.max(previous,next);
   do{const middle=f(f(low+high)*.5);this.point=sampleNativeCameraPath(path,middle);const distance=lengthXZ(this.point,h);if(Math.abs(f(distance-this.distance))<f(.00001)){time=this.time;break;}if(distance<this.distance)low=middle;else high=middle;time=middle;}while(f(.0001)<=Math.abs(f(low-high)));
  }
  this.time=time;const d=this.point.map((v,i)=>f(v-[target.x,target.y,target.z][i]));if(f(f(f(d[0]*d[0])+f(d[1]*d[1]))+f(d[2]*d[2]))>0)endpointYaw=(32768-angleUnits(Math.atan2(d[0],d[2])))&65535;
  return{endpoint:{x:this.point[0],y:this.point[1],z:this.point[2]},endpointYaw,smoothYaw:endpointYaw};
 }
 snapshot(){return{active:this.active,time:this.time,point:this.point.slice(),distance:this.distance};}
 restore(s){Object.assign(this,structuredClone(s));}
}
export function nativeCameraOriginPosition(hero,point,base,distance){
 const dx=f(hero.x-point.x),dz=f(hero.z-point.z),yaw=(49152-angleUnits(Math.atan2(-dz,dx)))&65535,q=yaw>>>3;
 const sine=i=>{i&=8191;return !(i&2047)?[0,1,0,-1][i>>>11]:f(Math.sin(i*.0007669904152862728));};distance=f(distance+16);
 const endpoint={x:f(f(sine(q)*distance)+base.x),y:base.y,z:f(base.z-f(sine(q+2048)*distance))};return{endpoint,currentYaw:yaw,endpointYaw:yaw,smoothYaw:yaw,currentHeight:base.y,currentDistance:distance,currentAngle:0,configAngle:0};
}
