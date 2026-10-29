/** Original vehicle class48 is a sound-only group. 48fa50 is RET;48fba0
 * allocates capacity1 but initializes zero particles. No artwork is missing. */
import {createVehicleParticleState,updateVehicleParticleSpeed} from './vehicle-particle-state.js';
const f=Math.fround;
export class NativeGliderParticles {
 constructor({coordinateZ=-1,getPlayer=()=>null,getVehicle=()=>null,getSpeed,floorAt=()=>null,sounds,getTick=()=>0,shared}={}){
  Object.assign(this,{coordinateZ,getPlayer,getVehicle,getSpeed,floorAt,sounds,getTick});this.groups=new Map();this.nextId=0;this.lastTick=-1;this.audio=[];
  this.shared=shared||createVehicleParticleState();
 }
 get previousPosition(){return this.shared.previousPosition;}set previousPosition(v){this.shared.previousPosition=v;}
 get speed(){return this.shared.speed;}set speed(v){this.shared.speed=v;}
 state(player=this.getPlayer()){const toNative=p=>[f(p.x??p[0]),f(p.y??p[1]),f((p.z??p[2])*this.coordinateZ)],vehicle=this.getVehicle();return {position:toNative(player.position),vehicle:vehicle?.position?toNative(vehicle.position):null,yaw:player.yawUnits&65535};}
 beginTick(tick){this.audio.length=0;if(!this.getPlayer()?.position)return;const s=this.state();updateVehicleParticleSpeed(this.shared,s.vehicle||s.position,tick);}
 spawnEmitter(record){if(record.classId!==48)return null;const s=this.state(),id=this.nextId++,r=structuredClone(record);r.min=s.position.slice();
  const g={id,record:r,capacity:1,age:0,counter:0,particles:[],bounds:{min:[-65553,-65553,-65553],max:[65553,65553,65553]}};
  this.groups.set(id,g);this.scheduler?.allocate(this.schedulerName,id,48);
  if(this.shared.loopSound===null){this.shared.loopSound='vehicle:loop0';this.audio.push({kind:'play',name:'engine/lotnia',position:s.position.slice(),near:1024,far:1024});this.sounds?.play('engine/lotnia',this.getTick(),{id:this.shared.loopSound,position:s.position.map((n,k)=>k===2?n*this.coordinateZ:n),near:1024,far:1024});}
  return id;
 }
 updateEmitter(id,record){const g=this.groups.get(id);if(g)g.record=structuredClone(record);}
 ground(s){const g=this.shared.ground,p=s.vehicle||s.position;g.previousAir=g.air;if(s.vehicle)g.previousWater=g.water;
  const result=this.floorAt({x:p[0],y:f(p[1]+16),z:p[2]*this.coordinateZ},{above:0,objectMask:1}),hit=Number.isFinite(result?.y),distance=hit?Math.abs(f(result.y-p[1])):Infinity;
  if(!s.vehicle)g.air=distance>16?1:0;
  else if(!hit){g.air=1;g.water=0;}
  else{if(g.air===1&&f(p[1]-g.lastVehicleY)<0&&g.jumpPhase===1&&distance<48)g.jumpPhase=2;g.lastVehicleY=p[1];if(distance<=8){g.air=0;g.jumpPhase=0;}else{g.air=1;if(!g.jumpPhase)g.jumpPhase=1;}g.water=(result.surfaceFlags??0)&1;}
  for(const key of['jumpCooldown','landCooldown','slideCooldown'])if(g[key])g[key]--;
  g.yawDelta=g.olderYaw-g.previousYaw;g.olderYaw=g.previousYaw;g.previousYaw=s.yaw;
 }
 stepGroup(id,tick,player){if(!this.groups.has(id))return;const s=this.state(player||this.getPlayer());this.ground(s);const factor=Math.max(0,Math.min(1,f((this.getSpeed?.()??this.speed)*.125))),sound=this.shared.loopSound;if(sound===null)return;
  const position=[s.position[0],f(s.position[1]+100),s.position[2]],volume=f(f(factor+1)*.5),pitch=f(f(factor*.5)+1);
  this.audio.push({kind:'position',position,near:1024,far:1024},{kind:'volume',volume},{kind:'pitch',pitch});
  this.sounds?.move?.(sound,position.map((n,k)=>k===2?n*this.coordinateZ:n),this.getTick(),{near:1024,far:1024});this.sounds?.volume?.(sound,volume,this.getTick());this.sounds?.pitch?.(sound,pitch,this.getTick());
 }
 //48fba0 leaves group+9c=-1, so4790a0 does not stop shared loop0 here.
 remove(id){if(this.groups.delete(id))this.scheduler?.release(this.schedulerName,id);}
 update(tick,player){if(tick<=this.lastTick)return;this.lastTick=tick;this.beginTick(tick);if(!(tick&3))for(const id of this.groups.keys())this.stepGroup(id,tick,player);}
 capture(){return structuredClone({groups:[...this.groups],nextId:this.nextId,lastTick:this.lastTick,previousPosition:this.previousPosition,speed:this.speed,shared:this.shared});}
 restore(s){this.groups=new Map(structuredClone(s.groups));for(const key of['nextId','lastTick','previousPosition','speed'])this[key]=structuredClone(s[key]);Object.assign(this.shared,structuredClone(s.shared));this.audio=[];}
}
