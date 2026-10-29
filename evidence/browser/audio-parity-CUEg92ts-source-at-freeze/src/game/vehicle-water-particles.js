/** Motorboat34 and crocodile36:488c30/489530,488510/488ef0,
 * shared474910 ground state and487d20 water wake. */
import {NativeGliderParticles} from './glider-particles.js';
import {nativeVehicleWake} from './vehicle-wake.js';
import {nativeMultiply as mul,nativeAdd as add} from './native-float.js';
const f=Math.fround;
export class NativeVehicleWaterParticles extends NativeGliderParticles {
 constructor(options={}){super(options);Object.assign(this,{random:options.random,vendor:options.vendor||0,device:options.device||0,isSoundActive:options.isSoundActive});}
 play(name,options={}){const {id:requestedId,...output}=options,event={kind:'play',name,...output};this.audio.push(event);return this.sounds?.play(name,this.getTick(),{...options,position:options.position?.map((n,k)=>k===2?n*this.coordinateZ:n)})??requestedId;}
 spawnEmitter(record){if(![34,36].includes(record.classId))return null;const s=this.state(),id=this.nextId++,r=structuredClone(record);r.min=s.position.slice();
  const position=(r.position||r.min).map(f),g={id,record:r,capacity:1,age:0,counter:0,particles:[{kind:'ribbon',position:position.slice(),vertices:[],rgba:[],triangles:[],drawFlags:0,drawn:false}],bounds:{min:[-65553,-65553,-65553],max:[65553,65553,65553]}};
  this.groups.set(id,g);this.scheduler?.allocate(this.schedulerName,id,r.classId,{fast:true});
  if(this.shared.loopSound===null){const name=r.classId===34?'engine/engine':'engine/crock',range=r.classId===34?65535:1024;this.shared.loopSound='vehicle:loop0';this.play(name,{id:this.shared.loopSound,position:s.position.slice(),near:range,far:range});}
  this.shared.wakeCount=40;this.shared.wakeHistory=Array.from({length:42},()=>({position:position.slice(),water:0}));return id;
 }
 updatePan(delta){let pan=this.shared.pan;
  if(delta>50){if(pan<=0)pan=add(pan,-.001);if(pan>0)pan=add(pan,-.0025);}
  if(delta< -50){if(pan>=0)pan=add(pan,.0001);if(pan<=0)pan=add(pan,.0025);}
  if(Math.abs(delta)<50&&pan>0)pan=add(pan,-.005);if(Math.abs(delta)<50&&pan<0)pan=add(pan,.005);
  this.shared.pan=f(Math.max(-.1,Math.min(.1,pan)));
 }
 scrapeActive(classId){const key=`scrape${classId}`,id=this.shared[key];return id!==null&&id!==undefined&&(this.isSoundActive?.(id)??(this.sounds?.active?this.sounds.active.has(id):true));}
 groundSounds(classId){const g=this.shared.ground;
  if(g.previousAir&&!g.air&&!g.jumpCooldown){this.play(g.water?'engine/splash':'engine/snowbl');g.jumpCooldown=10;}
  if(!g.air&&!g.water){if(!g.landCooldown&&!this.scrapeActive(classId)){const id=`vehicle:scrape${classId}`;this.shared[`scrape${classId}`]=id;this.play('engine/skuterk',{id});g.landCooldown=10;}}
  else if(this.scrapeActive(classId)&&!g.previousWater){this.audio.push({kind:'stop'});this.sounds?.stop(this.shared[`scrape${classId}`],this.getTick());this.shared[`scrape${classId}`]=null;}
 }
 soundUpdate(kind,value){const id=this.shared.loopSound;if(id===null)return;
  if(kind==='position'){this.audio.push({kind,position:value.position,near:value.near,far:value.far});this.sounds?.move?.(id,value.position.map((n,k)=>k===2?n*this.coordinateZ:n),this.getTick(),{near:value.near,far:value.far});}
  else{this.audio.push({kind,[kind]:value});this.sounds?.[kind]?.(id,value,this.getTick());}
 }
 stepGroup(id,tick,player){const g=this.groups.get(id);if(!g)return;const s=this.state(player||this.getPlayer()),state=this.shared.ground;this.ground(s);this.updatePan(state.yawDelta);this.groundSounds(g.record.classId);
  g.age++;const speed=f(this.getSpeed?.()??this.speed);let factor,intensity,width,alpha,scale,range;
  if(g.record.classId===36){factor=Math.max(0,Math.min(1,add(mul(speed,.125),-.4)));intensity=Math.max(48,Math.min(255,add(mul(factor,255),32)));range=1024;
   this.soundUpdate('pitch',add(mul(add(intensity,-48),1/512),1));this.soundUpdate('volume',mul(state.air?0:1,.8));this.soundUpdate('position',{position:s.position,near:range,far:range});this.soundUpdate('pan',this.shared.pan);
   width=f(1-mul(f(1-factor),.25));alpha=add(mul(factor,.25),.3);scale=add(f(1-factor),1.5);
  }else{factor=f(f(speed-6)*40);if(factor<1)factor=1;factor=add(mul(factor,.125),35);const random=f(this.random.next()/4294967296);
   intensity=Math.max(48,Math.min(255,add(mul(f(mul(mul(factor,.0625),random)+factor),1.7000000000000002),32)));range=65535;
   const second=this.shared.secondLoopSound;if(second!==null){this.audio.push({kind:'position',position:s.position,near:range,far:range},{kind:'volume',volume:.5});this.sounds?.move?.(second,s.position.map((n,k)=>k===2?n*this.coordinateZ:n),this.getTick(),{near:range,far:range});this.sounds?.volume?.(second,.5,this.getTick());}
   if(this.shared.loopSound!==null){let pitch=add(f(intensity*f(.01)),.7),volume=add(mul(intensity,1/1024),.75);
    if(state.air){if(this.shared.engineAirBoost<3)this.shared.engineAirBoost=add(this.shared.engineAirBoost,.05);volume=f(.9);}else if(this.shared.engineAirBoost>0)this.shared.engineAirBoost=add(this.shared.engineAirBoost,-.1);
    pitch=Math.min(3,f(pitch+this.shared.engineAirBoost));this.soundUpdate('pitch',pitch);this.soundUpdate('volume',mul(volume,.8));this.soundUpdate('position',{position:s.position,near:range,far:range});this.soundUpdate('pan',this.shared.pan);
   }width=add(mul(intensity,.0025),.8);alpha=1;scale=f(1.3);
  }
  g.counter=Math.trunc(f(g.counter+intensity))|0;const position=(g.record.position||g.record.min).map(f),history=this.shared.wakeHistory;
  if(this.shared.wakeCount>=41){for(let i=0;i<41;i++)history[i]=structuredClone(history[i+1]);this.shared.wakeCount--;}
  history[++this.shared.wakeCount]={position,water:state.water&&!state.air?1:0};
  const offset=Math.trunc(mul(mul(g.counter,-2),1/256));Object.assign(g.particles[0],nativeVehicleWake(history,position,{width,alpha,scale,offset,vendor:this.vendor,device:this.device}),{position,drawFlags:1,drawn:true});
 }
 remove(id){if(!this.groups.has(id))return;for(const key of['loopSound','secondLoopSound'])if(this.shared[key]!==null){this.audio.push({kind:'stop'});this.sounds?.stop(this.shared[key],this.getTick());this.shared[key]=null;}this.groups.delete(id);this.scheduler?.release(this.schedulerName,id);}
 update(tick,player){if(tick<=this.lastTick)return;this.lastTick=tick;this.beginTick(tick);for(const id of this.groups.keys())this.stepGroup(id,tick,player);}
}
