/** Vehicle33 engine glow and crossed exhaust. Original487870/486c60,
 *487490/486f50. All coordinates are native; shared sound handles match33–48. */
import {NativeGliderParticles} from './glider-particles.js';
import {NativeRandom} from './pickups.js';
import {nativeMultiply as mul,nativeAdd as add} from './native-float.js';
const f=Math.fround;
const sub=(a,b)=>a.map((v,k)=>f(v-b[k])),cross=(a,b)=>[f(f(a[2]*b[1])-f(b[2]*a[1])),f(f(b[2]*a[0])-f(a[2]*b[0])),f(f(b[0]*a[1])-f(a[0]*b[1]))];
function normalize(v){const n=f(Math.sqrt(f(f(f(v[0]*v[0])+f(v[1]*v[1]))+f(v[2]*v[2]))));return n>0?v.map(x=>f(x*f(1/n))):v;}
export function hovercraftTriangles(count=5){const t=[];for(let i=0;i<count;i++){const a=Math.trunc(f(i*f(255/count)))&255,b=Math.trunc(f((i+1)*f(255/count)))&255,j=i*2,k=(i+count)*2+2;
 t.push({index:i*2,vertices:[j,j+2,j+1],uv:[[a,255],[b,255],[a,0]]},{index:(count+i)*2,vertices:[k,k+2,k+1],uv:[[a,255],[b,255],[a,0]]},{index:i*2+1,vertices:[j+2,j+3,j+1],uv:[[b,255],[b,0],[a,0]]},{index:(count+i)*2+1,vertices:[k+2,k+3,k+1],uv:[[b,255],[b,0],[a,0]]});}return t;}
export function nativeHovercraftExhaust(position,normal,extent,uniform,count=5){
 const alpha=add(mul(uniform(),.4000000059604645),.6),step=f(add(mul(uniform(),6),16)*extent),vertices=Array((count+1)*4),rgba=Array(vertices.length);
 for(let i=0;i<=count;i++){
  const a=normal.map((v,k)=>f(f(f(i*step)*v)+position[k])),b=normal.map((v,k)=>f(f(f((i+1)*step)*v)+position[k])),mid=a.map((v,k)=>f(f(v+b[k])*.5));mid[1]=f(mid[1]+1);
  let n=normalize(cross(sub(b,a),sub(mid,a)));const left=[f(a[0]+f(n[0]*32)),a[1],f(a[2]+f(n[2]*32))],right=[f(a[0]-f(n[0]*32)),a[1],f(a[2]-f(n[2]*32))];
  vertices[i*2]=left;vertices[i*2+1]=right;
  n=normalize(cross(sub(right,b),sub(left,b))).map(v=>f(v*32));vertices[(count+i)*2+2]=a.map((v,k)=>f(v+n[k]));vertices[(count+i)*2+3]=a.map((v,k)=>f(v-n[k]));
  const color=((Math.trunc(f((255-i*20)*alpha))<<24)|0xffffff)>>>0;for(const j of[i*2,i*2+1,(count+i)*2+2,(count+i)*2+3])rgba[j]=color;
 }
 return{vertices,rgba};
}
export class NativeVehicleHovercraftParticles extends NativeGliderParticles {
 constructor(options={}){super(options);this.random=options.random||new NativeRandom(1);}
 uniform(){return f(this.random.next()/4294967296);}
 spawnEmitter(record){if(record.classId!==33)return null;const state=this.state(),id=this.nextId++,r=structuredClone(record);r.position=(r.position||r.min).map(f);r.min=state.position.slice();
  const initial={position:r.position.slice(),age:0,growth:80,color:0xffffffff},g={id,record:r,capacity:2,age:0,particles:[{...initial,size:0,rgba:0,rotation:[0,0,0],drawPosition:[0,0,0],drawFlags:1,drawn:false},{...structuredClone(initial),kind:'mesh',vertices:Array.from({length:24},()=>r.position.slice()),rgba:Array(24).fill(0),triangles:hovercraftTriangles(),drawFlags:0,drawn:false}],bounds:{min:[-65553,-65553,-65553],max:[65553,65553,65553]}};
  this.groups.set(id,g);this.scheduler?.allocate(this.schedulerName,id,33,{fast:true});
  for(const [key,name,distance]of[['loopSound','engine/silnik',128],['secondLoopSound','engine/otwsilnk',14024]])if(this.shared[key]===null){this.shared[key]=`vehicle:${key}`;this.audio.push({kind:'play',name});this.sounds?.play(name,this.getTick(),{id:this.shared[key],position:state.position.map((n,k)=>k===2?n*this.coordinateZ:n),near:distance,far:distance});}
  return id;
 }
 stepGroup(id,tick,player){const g=this.groups.get(id);if(!g)return;g.age++;const age=g.age,position=(g.record.position||g.record.min).map(f),normal=g.record.normal.map(f),state=this.state(player||this.getPlayer());
  const base=f(Math.max(1,f(f((this.getSpeed?.()??this.speed)-6)*5))+35),size=f(f(f(base*.125)*this.uniform())+base);let intensity=add(mul(size,1.7000000000000002),32);
  if(age<275){const wave=mul(add(Math.sin(mul(age,.44857142857142857)),1),.5),growth=add(mul(age,.0009090909090909091),.25);intensity=f(add(f(wave*growth),.5)*intensity);}
  intensity=Math.max(48,Math.min(255,intensity));g.intensity=intensity;
  const p=g.particles[0];Object.assign(p,{position:position.slice(),size,rgba:((Math.trunc(intensity)<<24)|0xffffff)>>>0,rotation:[0,0,(age<<6)&65535],drawPosition:position.slice(),drawFlags:(p.drawFlags&0xef)|0xc,drawn:true});
  const soundPosition=state.position.slice(),move=sound=>{this.audio.push({kind:'position',position:soundPosition});this.sounds?.move?.(sound,soundPosition.map((n,k)=>k===2?n*this.coordinateZ:n),this.getTick(),{near:1024,far:1024});};
  if(this.shared.secondLoopSound!==null){const pan=add(.5,-mul(age,.0035714285714285713)),sound=this.shared.secondLoopSound;this.audio.push({kind:'pan',pan});this.sounds?.pan?.(sound,pan,this.getTick());move(sound);}
  if(age>275)this.shared.secondLoopSound=null;
  if(this.shared.loopSound!==null){const sound=this.shared.loopSound,pitch=add(mul(intensity,.0033333333333333335),.7);this.audio.push({kind:'pitch',pitch});this.sounds?.pitch?.(sound,pitch,this.getTick());move(sound);const volume=age<275?add(mul(age,.002545454545454545),.3):add(mul(intensity,.001953125),.5);this.audio.push({kind:'volume',volume});this.sounds?.volume?.(sound,volume,this.getTick());}
  const mesh=g.particles[1];Object.assign(mesh,nativeHovercraftExhaust(position,normal,add(mul(intensity,.015625),-1.4),()=>this.uniform()));if(age*4-64>16){mesh.drawFlags|=1;mesh.drawn=true;}
 }
 remove(id){if(!this.groups.has(id))return;for(const key of['loopSound','secondLoopSound'])if(this.shared[key]!==null){this.audio.push({kind:'stop'});this.sounds?.stop?.(this.shared[key],this.getTick());this.shared[key]=null;}super.remove(id);}
}
