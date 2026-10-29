/** Snowboard42 spray and51-row ground ribbon. Sources48caa0/48c070/48c4d0,
 *474910 and489c40. Each original physics tick updates this fast group. */
import {nativeMultiply as mul,nativeAdd as add} from './native-float.js';
import {createVehicleParticleState,updateVehicleParticleSpeed} from './vehicle-particle-state.js';
const f=Math.fround,sine=new Float32Array(10240);
for(let i=0;i<8192;i++)sine[i]=Math.sin(i*.0007669904152862728);
for(const[i,v]of[[0,0],[2048,1],[4096,0],[6144,-1]])sine[i]=v;sine.set(sine.subarray(0,2048),8192);
const rotate=(v,y)=>{const q=(y&65535)>>>3,s=sine[q],c=sine[q+2048];return[f(f(v[0]*c)+f(v[2]*s)),v[1],f(f(v[2]*c)-f(v[0]*s))];};
export function snowboardRibbonTriangles(){const out=[];let uv=f(249.9);for(let i=0;i<50;i++){const a=Math.trunc(f(uv+f(5.1)))&255,b=Math.trunc(uv)&255;out.push({index:i*2,vertices:[i*2,i*2+2,i*2+1],uv:[[a,255],[b,255],[a,0]]},{index:i*2+1,vertices:[i*2+2,i*2+3,i*2+1],uv:[[b,255],[b,0],[a,0]]});uv=f(uv-f(5.1));}return out;}
export class NativeSnowboardParticles {
 constructor({random,coordinateZ=-1,getPlayer=()=>null,getVehicle=()=>null,getSpeed,sounds,getTick=()=>0,floorAt=()=>null,orange=false,vendor=0,device=0,shared}={}){
  Object.assign(this,{random,coordinateZ,getPlayer,getVehicle,getSpeed,sounds,getTick,floorAt,orange,vendor,device});this.groups=new Map();this.nextId=0;this.lastTick=-1;this.shared=shared||createVehicleParticleState();this.audio=[];
 }
 get globals(){return this.shared.ground;}set globals(v){this.shared.ground=v;}
 get history(){return this.shared.snowboardHistory;}set history(v){this.shared.snowboardHistory=v;}
 get loopSound(){return this.shared.loopSound;}set loopSound(v){this.shared.loopSound=v;}
 get previousPosition(){return this.shared.previousPosition;}set previousPosition(v){this.shared.previousPosition=v;}
 get speed(){return this.shared.speed;}set speed(v){this.shared.speed=v;}
 state(player=this.getPlayer()){
  if(!player?.position)throw new Error('Original snowboard42 requires current player state');const point=p=>Array.isArray(p)?[f(p[0]),f(p[1]),f(p[2]*this.coordinateZ)]:[f(p.x),f(p.y),f(p.z*this.coordinateZ)],vehicle=this.getVehicle();
  return {position:point(player.position),yaw:player.yawUnits,vehicle:vehicle?.position?point(vehicle.position):null};
 }
 beginTick(tick){this.audio.length=0;const player=this.getPlayer();if(!player?.position)return;const s=this.state(player);updateVehicleParticleSpeed(this.shared,s.vehicle||s.position,tick);}
 uniform(){return f(this.random.next()/4294967296);}
 play(name,s){this.audio.push({kind:'play',name});return this.sounds?.play(name,this.getTick(),name==='engine/snowbord'?{id:'snowboard:loop',position:s.position.map((v,k)=>k===2?v*this.coordinateZ:v),near:1024,far:1024}:{});}
 spawnEmitter(record){
  if(record.classId!==42)return null;const s=this.state(),r={param1:0,param2:0,param3:0,param4:0,...structuredClone(record)};r.min=s.position.slice();
  const id=this.nextId++,capacity=this.vendor===0x1002&&[0x4742,0x4750].includes(this.device)?4:17,g={id,record:r,capacity,age:0,counter:0,velocity:[0,0,0],particles:[],bounds:{min:[-65553,-65553,-65553],max:[65553,65553,65553]}};
  this.scheduler?.allocate(this.schedulerName,id,42,{fast:true});this.groups.set(id,g);
  if(this.loopSound===null){this.loopSound='snowboard:loop';this.play('engine/snowbord',s);}
  this.history=Array.from({length:52},()=>({vertices:[s.position.slice(),s.position.slice()],position:s.position.slice(),alpha:-1}));
  const ribbon=this.initialize(g,s);Object.assign(ribbon,{kind:'ribbon',drawFlags:0,vertices:[],rgba:[],drawn:false});g.particles.push(ribbon);this.play('engine/snowbl',s);return id;
 }
 initialize(g,s,previous){
  const n=f(1/f(Math.sqrt(3))),v=rotate([n,n,n],s.yaw);g.velocity=v.slice();const side=rotate(v,16383),factor=f(f(8-f(this.uniform()*16))*4),position=[f(f(side[0]*factor)-f(v[0]*5)),6,f(f(side[2]*factor)-f(v[2]*5))];
  const vx=add(.8,-mul(this.uniform(),1.600000023841858)),vz=add(.8,-mul(this.uniform(),1.600000023841858));
  const velocity=[f(f(vx+v[0])*3),f(Math.max(.1,v[1])*3),f(f(vz+v[2])*3)];
  return {position,velocity,age:0,lifetime:Math.trunc(f(f(this.uniform()*16)+32)),growth:this.globals.air?0:8,color:this.orange?0xe6aa1e:0xffffff,
   size:previous?.size??0,rgba:previous?.rgba??0x80ffffff,rotation:previous?.rotation??[0,0,0],drawPosition:previous?.drawPosition??[0,0,0],drawFlags:previous?.drawFlags??1,drawn:previous?.drawn??false};
 }
 ground(s){const g=this.globals,position=s.vehicle||s.position;g.previousAir=g.air;if(s.vehicle)g.previousWater=g.water;
  const hit=this.probe([position[0],f(position[1]+16),position[2]],1),distance=hit?Math.abs(f(hit.y-position[1])):Infinity;
  if(!s.vehicle)g.air=distance>16?1:0;
  else if(!hit){g.air=1;g.water=0;}
  else{if(g.air===1&&f(position[1]-g.lastVehicleY)<0&&g.jumpPhase===1&&distance<48)g.jumpPhase=2;g.lastVehicleY=position[1];
   if(distance<=8){g.air=0;g.jumpPhase=0;}else{g.air=1;if(g.jumpPhase===0)g.jumpPhase=1;}g.water=(hit.surfaceFlags??hit.flags??0)&1;}
  for(const k of['jumpCooldown','landCooldown','slideCooldown'])if(g[k])g[k]--;
  g.yawDelta=g.olderYaw-g.previousYaw;g.olderYaw=g.previousYaw;g.previousYaw=s.yaw&65535;
 }
 probe(p,objectMask){return this.floorAt({x:p[0],y:p[1],z:p[2]*this.coordinateZ},{above:0,objectMask});}
 ribbon(g,s,{position=s.position,width=.8,enabled=true}={}){const state=this.globals;state.historyPhase=(state.historyPhase+1)%2;
  if(!state.historyPhase)for(let i=51;i>=1;i--){this.history[i]=structuredClone(this.history[i-1]);if(this.history[i].alpha>=0)this.history[i].alpha=Math.min(255,i*42);}
  const row=this.history[0],delta=position.map((v,k)=>f(v-this.history[1].position[k]));row.position=position.slice();
  const horizontal=f(f(delta[0]*delta[0])+f(delta[2]*delta[2])),length=f(Math.sqrt(f(f(delta[1]*delta[1])+horizontal)));
  if(length<=.001){row.vertices=[position.slice(),position.slice()];for(const v of row.vertices){const hit=this.probe([v[0],f(v[1]+64),v[2]],0);if(hit)v[1]=f(hit.y+1);}row.alpha=-1;}
  else{const yaw=Math.trunc(mul(Math.atan2(delta[0],delta[2]),10430.37806021874)),q=(yaw&65535)>>>3;
   // The fixed pair lies on localX, so source pitch rotation has no effect.
   const x=f(f(width)*sine[q+2048]),z=f(f(width)*-sine[q]);row.alpha=state.air?-1:0;
   row.vertices=[-16,16].map(sign=>[f(f(x*sign)+position[0]),position[1],f(f(z*sign)+position[2])]);
   for(const v of row.vertices){const hit=this.probe([v[0],f(v[1]+64),v[2]],1);if(hit)v[1]=f(hit.y+8);else row.alpha=-1;}
  }
  if(state.air||!enabled)row.alpha=-1;const p=g.particles[0];p.vertices=[];p.rgba=[];
  for(const row of this.history.slice(0,51)){const collapse=row.alpha<0&&this.vendor===0x1002&&[0x4742,0x4744,0x4749,0x4750].includes(this.device);p.vertices.push(row.vertices[0].slice(),row.vertices[collapse?0:1].slice());const rgba=((Math.max(0,row.alpha)<<24)|0x3c3c3c)>>>0;p.rgba.push(rgba,rgba);}
  if(g.age*4-90>16)p.drawFlags|=1;p.drawn=!!(p.drawFlags&1);
 }
 stepGroup(id,tick,player){const g=this.groups.get(id);if(!g)return;const s=this.state(player??this.getPlayer()),state=this.globals;this.ground(s);
  if(!state.previousAir&&state.air&&!state.jumpCooldown){this.play('engine/snowbj',s);state.jumpCooldown=40;}
  if(Math.abs(state.yawDelta)>200&&!state.slideCooldown&&!state.air){this.play('engine/snowbs',s);state.slideCooldown=80;}
  if(state.previousAir&&!state.air&&!state.landCooldown&&!state.jumpCooldown){this.play('engine/snowbl',s);state.landCooldown=40;}
  const factor=Math.max(0,Math.min(1,mul(this.getSpeed?.()??this.speed,.1)));
  if(g.particles.length<g.capacity&&g.counter>2){g.particles.push(this.initialize(g,s));g.counter=0;}g.counter++;g.age++;
  for(let i=1;i<g.particles.length;i++){let p=g.particles[i];p.position=p.position.map((v,k)=>f(v+p.velocity[k]));p.age++;
   if(p.age>p.lifetime)g.particles[i]=p=this.initialize(g,s,p);
   let alpha=Math.min(255,Math.max(0,mul(f(f(1-f(p.age/p.lifetime))*255),.7)));if(state.air)alpha=0;
   p.size=mul(state.air||p.growth===0?0:f(p.age*3+p.growth),.85);p.rgba=((Math.trunc(alpha)<<24)|p.color)>>>0;p.rotation=[0,0,(p.age<<8)&65535];p.drawPosition=p.position.map((v,k)=>f(v+s.position[k]));p.drawFlags=(p.drawFlags&0xef)|0xc;p.drawn=true;
  }
  if(this.loopSound!==null){const position=state.air?[0,32,0]:[s.position[0],f(s.position[1]+32),s.position[2]],volume=add(mul(factor,.3),.7);this.audio.push({kind:'position',position},{kind:'volume',volume});this.sounds?.move?.(this.loopSound,position.map((v,k)=>k===2?v*this.coordinateZ:v),this.getTick(),{near:1024,far:1024});this.sounds?.volume?.(this.loopSound,volume,this.getTick());}
  this.ribbon(g,s);
 }
 remove(id){if(!this.groups.has(id))return;for(const key of['loopSound','secondLoopSound'])if(this.shared[key]!==null){this.audio.push({kind:'stop'});this.sounds?.stop(this.shared[key],this.getTick());this.shared[key]=null;}this.groups.delete(id);this.scheduler?.release(this.schedulerName,id);}
 update(tick,player){if(tick<=this.lastTick)return;this.lastTick=tick;this.beginTick(tick);for(const id of this.groups.keys())this.stepGroup(id,tick,player);}
 capture(){return structuredClone({groups:[...this.groups],nextId:this.nextId,lastTick:this.lastTick,previousPosition:this.previousPosition,speed:this.speed,globals:this.globals,history:this.history,loopSound:this.loopSound,shared:this.shared});}
 restore(s){const c=structuredClone(s);this.groups=new Map(c.groups);if(c.shared)Object.assign(this.shared,c.shared);for(const k of['nextId','lastTick','previousPosition','speed','globals','history','loopSound'])this[k]=c[k];this.audio=[];}
}
