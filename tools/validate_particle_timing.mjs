import fs from 'node:fs';
import crypto from 'node:crypto';
import {pathToFileURL} from 'node:url';
import {SimulationClock} from '../src/platform/clock.js';
import {NativeRandom,damagePlayer} from '../src/game/pickups.js';
import {EnemyRandom} from '../src/game/enemies.js';
import {NativeParticleScheduler} from '../src/game/particle-scheduler.js';
import {NativeParticleVisibility,nativeParticleGroupBounds,nativeParticleViewMatrix} from '../src/particle-visibility.js';
import {NativeElectricity} from '../src/game/electricity.js';
import {NativeElectricHurt} from '../src/game/electric-hurt.js';
import {NativePickupParticles} from '../src/game/pickup-particles.js';
import {NativeEnemyParticles} from '../src/game/enemy-particles.js';
import {NativeAnvilParticles} from '../src/game/anvil-particles.js';
import {NativeSparkParticles} from '../src/game/spark-particles.js';
import {NativeGloveSmokeParticles} from '../src/game/glove-smoke-particles.js';
import {NativeStunParticles} from '../src/game/stun-particles.js';
import {NativeBossParticles} from '../src/game/boss-particles.js';
import {NativeBossEffectEmitters} from '../src/game/boss-effect-emitters.js';
import {NativeShieldParticles} from '../src/game/shield-particles.js';
import {NativeCharacterParticleAttachments} from '../src/game/character-particle-attachments.js';
import {parseEnemyDefinition} from '../src/game/enemies.js';
import {NativeWaterEntryParticles} from '../src/game/water-entry.js';
import {NativePlayerWaterEffects} from '../src/game/player-water-effects.js';
import {NativeProjectiles} from '../src/game/projectiles.js';
import {NativeParticleAmbientAudio} from '../src/game/particle-ambient-audio.js';
import {NativeLasers} from '../src/game/lasers.js';
import {NativeWeatherParticles} from '../src/game/weather.js';
import {NativeQuakeParticles} from '../src/game/quake-particles.js';
import {NativeTeleportParticles} from '../src/game/teleport-particles.js';
import {NativeTeleportBParticles} from '../src/game/teleport-b-particles.js';
import {NativeBallisticHazards} from '../src/game/ballistic-hazards.js';
import {NativeAmbientParticles} from '../src/game/ambient-particles.js';
import {NativeImpactSmoke} from '../src/game/impact-smoke.js';
import {NativeObjectExplosionParticles,nativeFlashDescriptor} from '../src/game/object-explosion-particles.js';
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {NativeDenisSmoke} from '../src/game/denis-smoke.js';
import {NativePlayerParticles} from '../src/game/player-particles.js';
import {NativeSnowboardParticles} from '../src/game/snowboard-particles.js';
import {NativeGliderParticles} from '../src/game/glider-particles.js';
import {NativeVehicleWaterParticles} from '../src/game/vehicle-water-particles.js';
import {NativeVehicleSnowboardParticles} from '../src/game/vehicle-snowboard-particles.js';
import {NativeVehicleHovercraftParticles} from '../src/game/vehicle-hovercraft-particles.js';
import {createVehicleParticleState} from '../src/game/vehicle-particle-state.js';
const manifest=JSON.parse(fs.readFileSync(new URL('../public/assets/manifest.json',import.meta.url)));
const model=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url)));
const characterModel=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/swietlik/output.bin.json',import.meta.url)));
const characterConfig=parseEnemyDefinition(fs.readFileSync(new URL('../public/assets/text/charact/swietlik/enemy.def',import.meta.url),'utf8'));
function times(fps,seconds){
 if(fps!=='irregular')return Array.from({length:fps*seconds+1},(_,i)=>i/fps);
 const result=[0],intervals=[.003,.017,.042,.25,.009,.1];for(let t=0;t<seconds;){t=Math.min(seconds,t+intervals[result.length%intervals.length]);result.push(t);}return result;
}
export function replayParticleSchedule(fps,seconds=16){
 const random=new NativeRandom(0x18531),colorRandom=new EnemyRandom(0x78912),pool=new NativeParticleScheduler(),sounds=new NativeSoundEvents(manifest.audio);
 let tick=0,componentSnapshot;const options={random,coordinateZ:1,sounds,getTick:()=>tick},effects=[];
 const player={position:{x:2000,y:0,z:2000},health:100,yawUnits:0,tick:0,coordinateZ:1,config:{NoHurtTime:62,RunAni:'run',RStrafeAni:'strr',LStrafeAni:'strl',BackAni:'back',ReadyAni:'stop',SplashAni:'splash',PainFAni:'fallfrnt',PainBAni:'fallback'},motions:new Map(model.motions.map(m=>[m.name,m])),sourceAnimation:'stop',animation:'stop',sourceFrame:0,targetFrame:0};
 const shared=createVehicleParticleState(),vehicle={position:player.position},vehicleOptions={...options,shared,getPlayer:()=>player,getVehicle:()=>vehicle,floorAt:()=>({y:0,surfaceFlags:tick>=600&&tick<800?0:1})};
 const spawnEffect=e=>{effects.push(e);if(e.classId===30)managers.explosions.spawn([nativeFlashDescriptor(e)]);else if(e.classId===7)managers.ballistics.spawnImpact(e);else if(e.classId===24)managers.electricHurt.spawnEmitter(e);else throw new Error(`Unhandled fixture effect${e.classId}`);};
 const managers={electricity:new NativeElectricity({...options,spawnEffect,onBeamStep:(beam,hero)=>managers.particleAmbientAudio.collectBeam(beam,hero)}),electricHurt:new NativeElectricHurt({...options,getPlayer:()=>player}),particleAmbientAudio:new NativeParticleAmbientAudio({...options,isBeamActive:id=>managers.electricity.beams.has(id)}),lasers:new NativeLasers({...options,spawnEffect}),weather:new NativeWeatherParticles({...options,floorAt:()=>({y:0})}),
  quake:new NativeQuakeParticles(options),teleport:new NativeTeleportParticles({...options,colorRandom}),teleportB:new NativeTeleportBParticles(options),
  ballistics:new NativeBallisticHazards({...options,spawnEffect}),projectiles:new NativeProjectiles({...options,spawnEffect,blocked:position=>position.y<0}),
  bossParticles:new NativeBossParticles({...options,getPlayer:()=>player,floorAt:()=>({y:0}),sphereBlocked:p=>p.x>2450,damage:(power,direction,mode)=>damagePlayer(player,power,{tick,direction,shortInterval:!!mode})}),stunParticles:new NativeStunParticles({...options,getPlayer:()=>player,spawnParticle:r=>managers.impactSmoke.spawnEmitter(r)}),anvilParticles:new NativeAnvilParticles(options),sparkParticles:new NativeSparkParticles({...options,getPlayer:()=>player}),gloveSmoke:new NativeGloveSmokeParticles({...options,getPlayer:()=>player,spawn:spawnEffect}),
  shieldParticles:new NativeShieldParticles(options),ambient:new NativeAmbientParticles(options),pickupParticles:new NativePickupParticles(options),enemyParticles:new NativeEnemyParticles(options),
  waterEntry:new NativeWaterEntryParticles({...options,getPlayer:()=>player,spawn:r=>managers.ambient.spawnEmitter(r),spawnSplash:(p,s)=>managers.weather.spawnRainSplash(p,s)}),
  impactSmoke:new NativeImpactSmoke(options),explosions:new NativeObjectExplosionParticles(random),
  denisSmoke:new NativeDenisSmoke({...options,getPlayer:()=>player}),playerParticles:new NativePlayerParticles({...options,player,floorAt:()=>({y:0,type:0,sourceOffset:1,ownerEnabled:true})}),
  snowboardParticles:new NativeSnowboardParticles(vehicleOptions),gliderParticles:new NativeGliderParticles(vehicleOptions),vehicleWaterParticles:new NativeVehicleWaterParticles(vehicleOptions),vehicleSnowboardParticles:new NativeVehicleSnowboardParticles(vehicleOptions),vehicleHovercraftParticles:new NativeVehicleHovercraftParticles(vehicleOptions)};
 for(const[name,manager]of Object.entries(managers))pool.register(name,manager);
 const character={index:0,name:'fixture-light',config:characterConfig,model:characterModel,motion:0,sourceMotion:0,frame:0,sourceFrame:0,state:1,flags:3,blendFrames:0,scale:1,yawIndex:17,position:{x:100,y:80,z:300}};
 const bossEffects=new NativeBossEffectEmitters({coordinateZ:1,pending:new Set(),spawnParticle:r=>{effects.push(r);managers.impactSmoke.spawnEmitter(r);}},{rainParticles:managers.weather,bossRainFloorAt:()=>({y:0})});
 const boss={specialType:3,animationSlot:5,frame:0,yawIndex:1234,position:{x:1800,y:200,z:2000}};
 const attachments=new NativeCharacterParticleAttachments({actors:[character],coordinateZ:1},{spawn:r=>managers.ballistics.spawnEmitter(r),update:(id,r)=>Object.assign(managers.ballistics.groups.get(id).record,r),remove:(id,immediate)=>managers.ballistics.remove(id,immediate)});
 const waterEffects=new NativePlayerWaterEffects(player,{random,sounds,floorAt:()=>({y:50,surfaceFlags:24}),
  spawn:r=>{effects.push(r);return(r.classId===25?managers.waterEntry:managers.ambient).spawnEmitter(r);}});
 managers.particleAmbientAudio.start(0);
 const visibility=new NativeParticleVisibility({getBounds:item=>nativeParticleGroupBounds(pool.managers.get(item.name),item)}),gates={visible:item=>visibility.visible(item)};
 const record=(classId,overrides={})=>({classId,name:`fixture${classId}`,min:[-100,0,-50],max:[100,160,50],param1:4,param2:30,param3:250,param4:40,flags:0,color:0xffaa77,...overrides});
 managers.electricity.spawn({origin:{x:-100,y:64,z:0},target:{x:100,y:64,z:0},light:400});
 managers.electricity.spawn({origin:{x:1900,y:64,z:2000},target:{x:2100,y:64,z:2000}});
 managers.lasers.spawnEmitter(record(37,{flags:1}));managers.weather.spawnEmitter(record(0));managers.weather.spawnEmitter(record(1));
 managers.quake.spawnEmitter(record(14));managers.teleport.spawnEmitter(record(13,{param1:160}));managers.teleportB.spawnEmitter(record(38));
 managers.ambient.spawnEmitter(record(3));managers.ambient.spawnEmitter(record(5,{max:[100,8,50],param2:0,param4:0}));
 managers.denisSmoke.spawnEmitter(record(18,{param1:0}));managers.playerParticles.spawnEmitter(record(41));managers.playerParticles.spawnEmitter(record(44));managers.snowboardParticles.spawnEmitter(record(42));
 const clock=new SimulationClock(.008),stateHash=crypto.createHash('sha256'),audioHash=crypto.createHash('sha256');
 let births=0,maxSlots=0,culledSamples=0;
 const capture=()=>({pool:pool.capture(),visibility:visibility.capture(),managers:Object.fromEntries(Object.entries(managers).map(([key,m])=>[key,m.capture()])),waterEffects:waterEffects.capture(),attachments:attachments.capture(),bossEffects:bossEffects.capture(),boss:structuredClone(boss),random:random.state,color:colorRandom.state,sounds:sounds.capture(tick),player:Object.fromEntries(['health','lastDamageTick','enemyContactUntil','invulnerableUntil','hurtDirection'].map(key=>[key,player[key]])),tick});
 for(const time of times(fps,seconds))clock.frame(time,(_dt,elapsed)=>{
  if(elapsed===700&&componentSnapshot){pool.restore(componentSnapshot.pool);visibility.restore(componentSnapshot.visibility);for(const[key,m]of Object.entries(managers))m.restore(componentSnapshot.managers[key]);waterEffects.restore(componentSnapshot.waterEffects);attachments.restore(componentSnapshot.attachments);bossEffects.restore(componentSnapshot.bossEffects);Object.assign(boss,structuredClone(componentSnapshot.boss));random.state=componentSnapshot.random;colorRandom.state=componentSnapshot.color;sounds.restore(componentSnapshot.sounds,componentSnapshot.tick);Object.assign(player,componentSnapshot.player);tick=componentSnapshot.tick;}
  player.tick=tick;
  player.position.x=2000+(tick>800?(tick-800)*2:0);player.sourceAnimation=player.animation=tick>=200&&tick<232?'splash':tick===920?'fallfrnt':tick>800?'run':'stop';player.sourceFrame=player.targetFrame=tick===920?6:Math.floor(tick/4)%14;
  if(tick===100){managers.ballistics.spawnEmitter(record(31,{min:[-200,0,0],max:[200,100,0],param1:0}));births++;}
  if([120,390,425,650,1000].includes(tick)){for(const param1 of tick===390?[255,1]:[tick===1000?254:0]){managers.pickupParticles.spawnEmitter(record(15,{min:[player.position.x,32,player.position.z],param1}));births++;}}
  if(tick===180){managers.ballistics.spawnEmitter(record(22));managers.impactSmoke.spawnEmitter(record(46,{param1:8,param2:200,param3:400,param4:64}));births+=2;}
  if(tick===160){managers.shieldParticles.spawnEmitter(record(26,{position:[2000,80,2000],param1:160}));births++;}
  for(const[id,g]of managers.shieldParticles.groups)managers.shieldParticles.updateEmitter(id,{position:[2000+tick*.1,80,2000],param1:tick<1000?160+(tick-160)*3:Math.max(0,2680-(tick-1000)*10)});
  if(tick===1400)for(const id of managers.shieldParticles.groups.keys())managers.shieldParticles.remove(id);
  if(tick===1600)for(const id of managers.shieldParticles.groups.keys())managers.shieldParticles.remove(id,true);
  if(tick===255||tick===750){managers.projectiles.spawn({origin:{x:player.position.x,y:32,z:player.position.z},velocity:{x:0,y:0,z:0},power:20});births++;}
  if(tick===350){managers.projectiles.spawn({origin:{x:0,y:1,z:0},velocity:{x:0,y:-1,z:0},power:20});births++;}
  if(tick===320){managers.gloveSmoke.startGlove();managers.sparkParticles.spawnEmitter(record(16,{position:[2000,32,2000]}));births+=2;}
  if(tick>=320&&tick<610)managers.gloveSmoke.moveGlove([player.position.x+tick-320,64,player.position.z]);
  if(tick===610)for(const id of managers.gloveSmoke.groups.keys())managers.gloveSmoke.finishGlove(id,'hit');
  if(tick===550){managers.anvilParticles.spawnEmitter(record(28,{position:[2000,16,2000],param2:0,param3:0,param4:0}));births++;}
  if(tick===500){managers.bossParticles.spawnEmitter(record(47,{min:[1800,160,2000],max:[2200,-90,2000]}));births++;}
  if(tick===1000){managers.bossParticles.spawnEmitter(record(52,{position:[2100,64,2000]}));births++;}
  if(tick===1450)for(const [id,g]of managers.bossParticles.groups)if(g.record.classId===52)managers.bossParticles.remove(id);
  if(tick===1100)for(const id of [...managers.sparkParticles.groups.keys()])managers.sparkParticles.remove(id);
  if(tick===340){managers.enemyParticles.spawnEmitter(record(4,{min:[2000,60,2000]}));managers.ballistics.spawnEmitter(record(7,{position:[2000,60,2000]}));managers.enemyParticles.spawnEmitter(record(8,{position:[2000,64,2000]}));births+=3;}
  if(tick===460||tick===900){managers.waterEntry.spawnEmitter(record(25,{max:[player.position.x,16,player.position.z]}));births++;}
  if([300,600,800,1000,1200].includes(tick)){
   for(const name of ['gliderParticles','vehicleWaterParticles','vehicleSnowboardParticles','vehicleHovercraftParticles'])for(const id of [...managers[name].groups.keys()])managers[name].remove(id);
   const classId={300:33,600:35,800:34,1000:36,1200:48}[tick],name=classId===33?'vehicleHovercraftParticles':classId===35?'vehicleSnowboardParticles':classId===48?'gliderParticles':'vehicleWaterParticles';
   managers[name].spawnEmitter(record(classId,{position:[player.position.x,0,player.position.z],normal:[0,0,-1]}));births++;
  }
  for(const name of ['gliderParticles','vehicleWaterParticles','vehicleSnowboardParticles','vehicleHovercraftParticles'])for(const[id,g]of managers[name].groups)managers[name].updateEmitter(id,{...g.record,position:[player.position.x,0,player.position.z],normal:[0,0,-1]});
  effects.length=0;pool.updateSimulation(tick,player,null,gates);managers.stunParticles.afterSimulationBatch(tick,player);managers.gloveSmoke.afterSimulationBatch(tick,player);
  waterEffects.floor({position:player.position,surfaceFlags:tick>=470&&tick<620||tick>=1000&&tick<1250?28:0},tick);waterEffects.step(player.position,tick);
  character.position.x=100+tick*.125;character.frame=Math.floor(tick/4)%8;character.flags=tick>=900&&tick<1300?2:3;attachments.afterActor(character);attachments.update(tick);
  const previousBossPosition={...boss.position};boss.position.x=Math.fround(1800+tick*.375);boss.position.y=Math.fround(200+Math.sin(tick/64)*64);boss.frame=Math.floor(tick/4)%24;bossEffects.afterActor(boss);
  if(tick===240)bossEffects.startRain(boss);if(tick>240&&tick<1200)bossEffects.updateRain(boss,previousBossPosition);if(tick===1200)bossEffects.stopRain();
  if(tick===1250||tick===1350)bossEffects.impact(boss,{scale:tick===1250?1.5:.5,params:[20,200,400,64]});
  pool.updateRender(tick,player,null,gates);sounds.update(tick);
  if((tick&3)===3){visibility.refresh(pool.slots,nativeParticleViewMatrix([0,80,-400],[0,Math.trunc(tick/600)*16384,0]),{farClip:4096});if(visibility.pending.size)throw new Error(`Uncovered particle bounds: ${[...visibility.pending]}`);culledSamples+=[...visibility.cache.values()].filter(v=>!v).length;}
  const commands=sounds.drain();audioHash.update(JSON.stringify(commands));stateHash.update(JSON.stringify([capture(),effects]));maxSlots=Math.max(maxSlots,pool.slots.filter(Boolean).length);tick++;
  if(elapsed===400)componentSnapshot=capture();
 });
 return {renderSchedule:fps,ticks:clock.ticks,stateSHA256:stateHash.digest('hex'),audioSHA256:audioHash.digest('hex'),births,maxSlots,culledSamples,finalSceneTick:tick};
}
export function validateParticleTiming(seconds=16){
 const results=[125,30,60,120,144,240,'irregular'].map(fps=>replayParticleSchedule(fps,seconds));
 for(const r of results)if(r.ticks!==seconds*125||!r.culledSamples||r.stateSHA256!==results[0].stateSHA256||r.audioSHA256!==results[0].audioSHA256)throw new Error(`Mixed particle timing mismatch at ${r.renderSchedule}`);
 return {scope:'Controlled shared-pool simulation/fast/render phases with rain/splashes, snow, smoke/bubbles/ripples, quake, both teleports, rotating laser, electricity with shared ambience and contact crosses, cork player/wall impact children, pickup/checkpoint glow15, corrected enemy4 and hurt8, shield spark16 and pooled shield26 mesh/light state, real configured character trail17 attachment, anvil28, player stun45/hit46 producers, boss debris47/plume52 with mixed alpha/additive modes, moving boss rain0 and shared animation-cue46 cooldowns plus scaled fall impacts, glove49 and run-smoke51 with retained globals, water-entry25 with bubble/ring/splash children, bomb/lava/trail/flash, impact smoke, player trail, footsteps, cold breath, player ice42 and sequential vehicle33/34/35/36/48 effects sharing speed/ground/history/audio globals; two RNG streams, moving audio/pitch/pan, dynamic child creation/removal and full component snapshot restoration (not the original named-emitter checkpoint archive). Fixed floor with prescribed surface flags, prescribed player/vehicle poses and animation, and moving view with cached native bounds; no native scene, pixel/audio or physical-display parity claim.',seconds,tolerance:'Bit-identical full state and audio-command hashes',results};
}
if(process.argv[1]&&import.meta.url===pathToFileURL(process.argv[1]).href){const result=validateParticleTiming();fs.writeFileSync(new URL('../evidence/native/particle-render-schedules.json',import.meta.url),JSON.stringify(result,null,2)+'\n');console.log(`Validated ${result.results.length} mixed particle schedules with ${result.results[0].ticks} ticks each`);}
