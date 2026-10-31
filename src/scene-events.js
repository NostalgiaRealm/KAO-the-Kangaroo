import * as THREE from 'three';
import { NativeProxySoundBounds } from './proxy-sound.js';
import { selectNativeProxyPose } from './proxy-animation.js';
import { NativeEvents } from './game/events.js';
import { nativeZoneRecord } from './game/zone-types.js';
import { NativeRandom,damagePlayer } from './game/pickups.js';
import { OriginalMotion } from './object-motion.js';
import { resolveObjectAnimationPredicate } from './object-predicates.js';
import { NativeParticleEmitters } from './game/particle-emitters.js';
import { NativeElectricity } from './game/electricity.js';
import { NativeElectricHurt } from './game/electric-hurt.js';
import { NativePickupParticles } from './game/pickup-particles.js';
import { NativePickupPopups } from './game/pickup-popups.js';
import { NativeEnemyParticles } from './game/enemy-particles.js';
import { NativeWaterEntryParticles } from './game/water-entry.js';
import { NativeAnvilParticles } from './game/anvil-particles.js';
import { NativeGloveSmokeParticles } from './game/glove-smoke-particles.js';
import { NativeSparkParticles } from './game/spark-particles.js';
import { NativeStunParticles } from './game/stun-particles.js';
import { NativeBossParticles } from './game/boss-particles.js';
import { NativeShieldParticles } from './game/shield-particles.js';
import { nativeFlashDescriptor } from './game/object-explosion-particles.js';
import { NativeParticleAmbientAudio } from './game/particle-ambient-audio.js';
import { NativeLasers } from './game/lasers.js';
import { NativeEnvironmentEffects } from './game/environment-effects.js';
import { NativeFlameHazards } from './game/flame-hazards.js';
import { NativeParticleScheduler } from './game/particle-scheduler.js';
import { NativeWeatherParticles } from './game/weather.js';
import { NativeQuakeParticles } from './game/quake-particles.js';
import { NativeBallisticHazards } from './game/ballistic-hazards.js';
import { NativeTeleportParticles } from './game/teleport-particles.js';
import { NativeRingParticles } from './game/ring-particles.js';
import { NativeImpactSmoke } from './game/impact-smoke.js';
import { NativeAmbientParticles } from './game/ambient-particles.js';
import { NativeTeleportBParticles } from './game/teleport-b-particles.js';
import { NativeDenisSmoke } from './game/denis-smoke.js';
import { NativePlayerParticles } from './game/player-particles.js';
import { NativeSnowboardParticles } from './game/snowboard-particles.js';
import { NativeGliderParticles } from './game/glider-particles.js';
import { NativeVehicleWaterParticles } from './game/vehicle-water-particles.js';
import { NativeVehicleSnowboardParticles } from './game/vehicle-snowboard-particles.js';
import { NativeVehicleHovercraftParticles } from './game/vehicle-hovercraft-particles.js';
import { createVehicleParticleState,resetVehicleParticleStateForLevel } from './game/vehicle-particle-state.js';
import { NativeParticleVisibility,nativeParticleGroupBounds } from './particle-visibility.js';

function poseActorAt(scene,actor,tick){
  if((actor.flags&0x2000)&&scene.vehicles)return;
  const pose=selectNativeProxyPose({frame:actor.frame,frameCount:actor.animation.motion?.frameCount,reverse:actor.reverse,playing:actor.playing,flags:actor.flags,tick});
  if(pose)actor.animation.poseFrames(pose.sourceFrame,pose.targetFrame,pose.weight);
}
const composePosition=new THREE.Vector3(),composeRotation=new THREE.Quaternion(),UNIT_SCALE=new THREE.Vector3(1,1,1);
/** Handlers whose native implementation has been recovered. Other handlers
 * remain visible in events.unsupported instead of masquerading as success. */
export class SceneEvents {
  constructor(scene,{deferStart=scene.deferInitialEvents}={}) {
    this.scene = scene; this.random = new NativeRandom(); this.caseRandom = 0; this.player = null; this.requests = [];
    this.electricity = new NativeElectricity({ random: this.random, coordinateZ: -1, spawnEffect:effect=>this.spawnEffect(effect), onBeamStep:(beam,player)=>this.particleAmbientAudio.collectBeam(beam,player) });
    this.electricHurt=new NativeElectricHurt({random:this.random,coordinateZ:-1,getPlayer:()=>this.player,sounds:scene.sounds,getTick:()=>Math.max(0,this.particleScheduler?.lastSimulation??0)});
    this.pickupParticles=new NativePickupParticles({coordinateZ:-1,sounds:scene.sounds,getTick:()=>Math.max(0,this.particleScheduler?.lastSimulation??0)});
    this.pickupPopups=new NativePickupPopups();
    this.particleAmbientAudio=new NativeParticleAmbientAudio({sounds:scene.sounds,coordinateZ:-1,isBeamActive:id=>this.electricity.beams.has(id)});
    this.lasers = new NativeLasers({random:this.random,coordinateZ:-1,spawnEffect:effect=>this.spawnEffect(effect)});
    this.environment = new NativeEnvironmentEffects({coordinateZ:-1});
    this.flames=new NativeFlameHazards({random:this.random,coordinateZ:-1,sounds:scene.sounds,getTick:()=>Math.max(0,this.particleScheduler?.lastSimulation??0)});
    this.weather=new NativeWeatherParticles({random:this.random,coordinateZ:-1,floorAt:(position,options)=>scene.collisionWorld?.floorAt(position,options),sounds:scene.sounds,getTick:()=>Math.max(0,this.particleScheduler?.lastSimulation??0)});
    this.quake=new NativeQuakeParticles({random:this.random,coordinateZ:-1,sounds:scene.sounds,getTick:()=>Math.max(0,this.particleScheduler?.lastSimulation??0)});
    this.ballistics=new NativeBallisticHazards({random:this.random,coordinateZ:-1,sounds:scene.sounds,getTick:()=>Math.max(0,this.particleScheduler?.lastSimulation??0),spawnEffect:effect=>this.spawnEffect(effect)});
    this.teleport=new NativeTeleportParticles({random:this.random,colorRandom:scene.enemies.random,coordinateZ:-1,sounds:scene.sounds,getTick:()=>Math.max(0,this.particleScheduler?.lastSimulation??0)});
    this.ring=new NativeRingParticles({random:this.random,coordinateZ:-1});
    this.impactSmoke=new NativeImpactSmoke({random:this.random,coordinateZ:-1});
    this.shieldParticles=new NativeShieldParticles({coordinateZ:-1});
    this.ambient=new NativeAmbientParticles({random:this.random,coordinateZ:-1});
    this.enemyParticles=new NativeEnemyParticles({random:this.random,coordinateZ:-1});
    this.anvilParticles=new NativeAnvilParticles({coordinateZ:-1});
    this.bossParticles=new NativeBossParticles({random:this.random,coordinateZ:-1,getPlayer:()=>this.player,floorAt:(position,options)=>scene.collisionWorld?.floorAt(position,{above:0,...options}),sphereBlocked:(position,radius,options)=>scene.collisionWorld?.sphereBlocked(position,radius,options),damage:(power,yaw,mode)=>this.player?damagePlayer(this.player,power,{tick:Math.max(0,this.particleScheduler.lastSimulation),direction:yaw,shortInterval:!!mode}):false});
    this.stunParticles=new NativeStunParticles({coordinateZ:-1,getPlayer:()=>this.player,sounds:scene.sounds,getTick:()=>Math.max(0,this.particleScheduler?.lastSimulation??0),spawnParticle:record=>this.spawnNativeParticle(record)});
    this.sparkParticles=new NativeSparkParticles({random:this.random,coordinateZ:-1,getPlayer:()=>this.player,sounds:scene.sounds,getTick:()=>Math.max(0,this.particleScheduler?.lastSimulation??0)});
    this.gloveSmoke=new NativeGloveSmokeParticles({sharedState:scene.gloveSmokeState,random:this.random,coordinateZ:-1,getPlayer:()=>this.player,sounds:scene.sounds,getTick:()=>Math.max(0,this.particleScheduler?.lastSimulation??0),spawn:record=>this.spawnNativeParticle(record)});
    this.waterEntry=new NativeWaterEntryParticles({random:this.random,coordinateZ:-1,getPlayer:()=>this.player,
      spawn:r=>this.ambient.spawnEmitter(r),spawnSplash:(position,scale)=>this.weather.spawnRainSplash(position,scale),sounds:scene.sounds,getTick:()=>Math.max(0,this.particleScheduler?.lastSimulation??0)});
    this.teleportB=new NativeTeleportBParticles({coordinateZ:-1,sounds:scene.sounds,getTick:()=>Math.max(0,this.particleScheduler?.lastSimulation??0)});
    this.denisSmoke=new NativeDenisSmoke({random:this.random,coordinateZ:-1,getPlayer:()=>this.player});
    this.playerParticles=new NativePlayerParticles({random:this.random,coordinateZ:-1,getPlayer:()=>this.player,
      floorAt:(point,options)=>{const hit=scene.collisionWorld?.floorAt(point,options);if(!hit)return null;const owner=scene.objectStates.get(hit.object);return {y:hit.y,type:owner?.kind==='moving'?1:0,sourceOffset:hit.object,ownerEnabled:owner?.visible};},
      ownerActivated:id=>(scene.objectStates.get(id)?.activatedTick??-1)>0});
    this.vehicleParticleState=createVehicleParticleState();
    const vehicleOptions={random:this.random,coordinateZ:-1,getPlayer:()=>this.player,getVehicle:()=>scene.vehicles?.active,
      shared:this.vehicleParticleState,floorAt:(point,options)=>scene.collisionWorld?.floorAt(point,options),sounds:scene.sounds,getTick:()=>Math.max(0,this.particleScheduler?.lastSimulation??0)};
    this.snowboardParticles=new NativeSnowboardParticles(vehicleOptions);
    this.gliderParticles=new NativeGliderParticles(vehicleOptions);
    this.vehicleWaterParticles=new NativeVehicleWaterParticles(vehicleOptions);
    this.vehicleSnowboardParticles=new NativeVehicleSnowboardParticles(vehicleOptions);
    this.vehicleHovercraftParticles=new NativeVehicleHovercraftParticles(vehicleOptions);
    this.particleScheduler=new NativeParticleScheduler();
    this.particleVisibility=new NativeParticleVisibility({getBounds:item=>nativeParticleGroupBounds(this.particleScheduler.managers.get(item.name),item)});
    for(const name of ['electricity','electricHurt','pickupParticles','enemyParticles','anvilParticles','shieldParticles','bossParticles','stunParticles','sparkParticles','gloveSmoke','waterEntry','particleAmbientAudio','lasers','environment','flames','weather','quake','ballistics','teleport','ring','impactSmoke','ambient','teleportB','denisSmoke','playerParticles','snowboardParticles','gliderParticles','vehicleWaterParticles','vehicleSnowboardParticles','vehicleHovercraftParticles'])this.particleScheduler.register(name,this[name]);
    if(scene.explosionParticles)this.particleScheduler.register('explosions',scene.explosionParticles.state);
    this.actors = scene.proxyActors; this.proxySoundBounds=new NativeProxySoundBounds(this.actors,{placements:scene.data.proxies}); this.moving = new Map(); this.transforms = new Map();
    this.zones = new Map(scene.data.zones.map(z => [z.name.toLowerCase(), { ...nativeZoneRecord(z), enabled: true }]));
    for (const item of scene.data.motionObjects || []) {
      const motion = new OriginalMotion(item.tracks, { playing: false });
      const record = { ...item, motion, meshes: [...scene.scene.children].filter(m => m.userData.motionId === item.id), visible: !(item.flags & 64), matrix: new THREE.Matrix4(), previousMatrix: new THREE.Matrix4() };
      this.moving.set(item.name.toLowerCase(), record); this.transforms.set(item.id, record);
    }
    this.scene.events=this;this.render(0);if(scene.collisionWorld)scene.updateCollisionWorld?.(scene.collisionWorld);
    this.particleAmbientAudio.start(0);
    this.particles = new NativeParticleEmitters(scene.data.scripts.particle, { difficulty: scene.difficulty,
      spawn: record => this.particleManager(record.classId).spawnEmitter(record),
      remove: (handle,record) => this.particleManager(record.classId).remove(handle,true) });
    this.events = new NativeEvents(scene.data.scripts.prog_ini, scene.data.scripts.prog_run, { difficulty: scene.difficulty, resolve: c => this.resolve(c) });
    this.scene.events = this; this.render(0); if(!deferStart)this.start();
  }
  //4434bd clears caseRandom (5431ac) after prog_ini on every 443340 reset.
  start(){if(this.started)return;this.started=true;this.events.start();this.caseRandom=0;this.render(0);}
  restart(){this.scene.authoredBillboards?.reset();this.pickupPopups.reset();this.events.queue=[];this.events.variables.clear();this.requests.length=0;this.events.start(0);this.caseRandom=0;this.render(0);}
  refreshParticleVisibility(view,options){
    this.particleVisibility.refresh(this.particleScheduler.slots,view,options);
    for(const item of this.particleScheduler.slots){
      if(!item)continue;const manager=this.particleScheduler.managers.get(item.name),collection=manager.groups||manager.beams||manager.items;
      const group=collection?.get?.(item.id)||collection?.find?.(g=>g.id===item.id);
      if(group)group.renderVisible=this.particleVisibility.visible(item);
    }
  }
  /** Dynamic producers pass prepared coordinates; named emitters remain native. */
  spawnEffect(effect){
    if(effect.classId===15){const min=effect.position.map((v,k)=>Math.fround(k===2?-v:v));return this.pickupParticles.spawnEmitter({...effect,min,max:min.slice()});}
    if(effect.classId===30)return this.scene.explosionParticles?.state.spawn([nativeFlashDescriptor(effect)]);
    if(effect.classId===7)return this.ballistics.spawnImpact(effect);
    if(effect.classId===24)return this.electricHurt.spawnEmitter(effect);
    this.electricity.pending.add(`particle class${effect.classId}`);
  }
  /** Native dynamic constructors retain original XYZ. Class30's existing
   * renderer state uses prepared coordinates, so reflect that boundary once. */
  spawnNativeParticle(record){
    //4764e0/476610:12 is a successful no-op,27 a silent failed allocation.
    //2/20 are undefined classes, reported without entering an effect manager.
    if(record.classId===12)return 0;
    if(record.classId===27)return -1;
    if(record.classId===2||record.classId===20){this.electricity.pending.add(`undefined native particle class${record.classId}`);return -1;}
    if(record.classId===30){const prepared={...record};for(const key of ['position','min','max'])if(record[key])prepared[key]=record[key].map((v,k)=>k===2?-v:v);return this.spawnEffect(prepared);}
    return this.particleManager(record.classId).spawnEmitter(record);
  }
  particleLive(name){
    const record=this.particles.get(name);if(record.handle===null)return false;
    const manager=this.particleManager(record.classId),collection=manager.groups||manager.beams||manager.items;
    return collection instanceof Map?collection.has(record.handle):!!collection?.some(group=>group.id===record.handle);
  }
  particleManager(classId){return classId===26?this.shieldParticles:[47,52].includes(classId)?this.bossParticles:classId===45?this.stunParticles:classId===16?this.sparkParticles:[49,51].includes(classId)?this.gloveSmoke:[0,1,9].includes(classId)?this.weather:[3,5,6].includes(classId)?this.ambient:[38,39].includes(classId)?this.teleportB:[40,41,43,44].includes(classId)?this.playerParticles:[34,36].includes(classId)?this.vehicleWaterParticles:classId===33?this.vehicleHovercraftParticles:classId===35?this.vehicleSnowboardParticles:classId===48?this.gliderParticles:classId===42?this.snowboardParticles:classId===24?this.electricHurt:classId===15?this.pickupParticles:classId===25?this.waterEntry:classId===28?this.anvilParticles:[4,8].includes(classId)?this.enemyParticles:classId===18?this.denisSmoke:classId===14?this.quake:classId===11?this.ring:classId===13?this.teleport:classId===46?this.impactSmoke:[7,17,22,31].includes(classId)?this.ballistics:classId===37?this.lasers:[21,23].includes(classId)?this.flames:[29,32].includes(classId)?this.environment:this.electricity;}
  resolve(c) {
    const name = c.object?.slice(2), method = c.method, args = c.args;
    const particleHandler = this.particles.resolve(c); if (particleHandler) return particleHandler;
    const billboardHandler=this.scene.authoredBillboards?.resolve(c);if(billboardHandler)return billboardHandler;
    const animationPredicate = resolveObjectAnimationPredicate(c, { actors: this.actors, moving: this.moving });
    if (animationPredicate) return animationPredicate;
    const soundHandler = this.scene.sounds?.resolveScript(c, () => this.events.tick);
    if (soundHandler) return soundHandler;
    const objectHandler = this.scene.objectStates?.resolve(c);
    if (objectHandler) return objectHandler;
    const enemyHandler = this.scene.enemies?.resolve(c);
    if (enemyHandler) return enemyHandler;
    const playerHandler = this.scene.playerEffects?.resolve(c);
    if (playerHandler) return playerHandler;
    const vehicleHandler=this.scene.vehicles?.resolve?.(c);if(vehicleHandler)return vehicleHandler;
    const cameraHandler = this.scene.followCamera?.resolve(c);
    if(cameraHandler)return cameraHandler;
    if (/^[aox]_/.test(c.object || '') && method === 'bherohit') return () => {
      const object = this.scene.objectStates.get(c.object); if (!object) return false;
      const hit = !!object.heroHit; object.heroHit = false; return hit;
    };
    if (c.object?.startsWith('a_')) {
      const actor = this.actors.get(name); if (!actor) return;
      const frames = () => actor.animation.motion?.frameCount || 1;
      if (method === 'vplay') return () => {
        // 0043fcf0 explicitly accepts vPlay on a model with no motions.
        if (!actor.data.motions.length) return true;
        const motion = actor.data.motions[args[0]]; if (!motion || args[1] < 0) throw new Error(`Invalid original model animation: ${c.object}`);
        actor.animation.set(motion.name); actor.frame = args[1] % motion.frameCount; actor.playing = true; actor.complete = false;
      };
      if (method === 'vpause') return () => { actor.playing = !args[0]; if (actor.playing) actor.complete = false; };
      if (method === 'vreverse') return () => { actor.reverse = Boolean(args[0]); };
      if (method === 'vvisible') return () => { actor.mesh.visible = Boolean(args[0]) && Boolean(actor.flags & this.scene.difficulty); };
      if (method === 'bframe') return () => actor.data.motions.length > 0 && actor.frame === (args[0] < 0 ? frames() + args[0] : args[0]);
    }
    if (c.object?.startsWith('o_')) {
      const object = this.moving.get(name); if (!object) return;
      const motion = object.motion;
      if (method === 'vplay') return () => { motion.setTrack(args[0], args[1]); motion.playing = true; };
      if (method === 'vpause') return () => { motion.playing = !args[0]; if (motion.playing) motion.complete = false; };
      if (method === 'vreverse') return () => { motion.reverse = Boolean(args[0]); };
      if (method === 'vvisible') return () => { object.visible = Boolean(args[0]); };
      if (method === 'bframe') return () => motion.frame === (args[0] < 0 ? motion.tracks[motion.track].frameCount + args[0] : args[0]);
    }
    if (c.object?.startsWith('z_')) {
      const zone = this.zones.get(name); if (!zone) return;
      if (method === 'venable') return () => { zone.enabled = Boolean(args[0]); };
      if (method === 'bherohit') return () => { if (!zone.enabled) return false; const hit=!!zone.heroHit; zone.heroHit=false; return hit; };
      if (method === 'vhidebonuses') return () => this.scene.pickups?.setZoneVisibility(zone,false);
      if (method === 'vshowbonuses') return () => this.scene.pickups?.setZoneVisibility(zone,true,{revive:!!args[0]});
      if (method === 'bdenisinside' || (method === 'binside' && args[0]?.reference === 'c_denis')) return () => {
        if (!zone.enabled || !this.player) return false;
        // 0043e3b0 adds the binary constant64 to the hero origin.
        const point = [this.player.position.x, this.player.position.y + 64, this.player.position.z];
        return point.every((v, i) => v >= zone.min[i] && v <= zone.max[i]);
      };
    }
    if (!c.object || c.object.startsWith('s_')) {
      if (method === 'bplayeragain') return () => !!this.scene.playerAgain;
      // Windows0049ff80 is a bare RET; DSP settings only affect other builds.
      if (method === 'vsetdsplevels') return () => true;
      if (method === 'vseaenable'||method === 'vseadisable') return () => {this.scene.sea.active=method==='vseaenable';return true;};
      //43eee0 converts its signed integer argument to a float.460600 clears
      //this player field on reset, including checkpoint hero restoration.
      if (method === 'vattackexploderange') return () => {if(this.player)this.player.attackExplodeRange=Math.fround(args[0]|0);return true;};
      if (method === 'vnext') return () => this.requests.push({kind:'next',target:args[0]});
      if (method === 'vbonus') return () => this.requests.push({kind:'bonus',target:args[0]});
      if (method === 'vtext') return () => true; // Native debug log, not on-screen dialogue.
      if (method === 'vcaserandom') return () => { this.caseRandom = this.random.range(args[0]); };
      if (method === 'bcaserandom') return () => this.caseRandom === args[0];
      if (method === 'brandom') return () => args[0] > 0 && this.random.range(args[0]) === 0;
      if (method === 'vskyenable') return () => { this.scene.sky.object.visible = Boolean(args[0]); };
      if (method === 'vfogcolor') return () => { if (this.scene.scene.fog) this.scene.scene.fog.color.setHex(args[0]); };
      //43f070 stores both colours: color1 above and color2 below the 4a3190 split.
      if (method === 'vbckgndcolor') return () => { this.scene.scene.background.setHex(args[0]); this.scene.backgroundColor2?.setHex(args[1] ?? args[0]); };
    }
  }
  update(tick, player, {suspended=false}={}) {
    this.player = player;
    //4aac9c (movers) and4aae25 (animated objects) stop the expiring owner.
    for(const s of this.scene.objectStates?.update(tick)||[]){
      const name=String(s.name).toLowerCase(),owner=s.kind==='moving'?this.moving.get(name)?.motion:s.kind==='proxy'?this.actors.get(name):null;
      if(owner)owner.playing=false;
    }
    this.pickupPopups.update(tick);
    //4aac6a/4aadef: owners excluded by the difficulty mask (+0x34) do not advance.
    if(!suspended)for (const object of this.moving.values()) if(object.flags&this.scene.difficulty) object.motion.step(tick);
    if (!suspended && (tick & 3) === 0) {
      for (const actor of this.actors.values()) if (actor.playing&&!(actor.flags&0x2000)&&(actor.flags&this.scene.difficulty)) {
        const count = actor.animation.motion?.frameCount || 1;
        actor.frame += actor.reverse ? -1 : 1;
        if (actor.frame < 0 || actor.frame >= count) { actor.frame = (actor.frame + count) % count; actor.complete = true; }
        //4aac30 emits the new frame's cue from the previously cached bounds,
        //before443080 runs scripts. Visibility does not gate this source path.
        const name=actor.mesh.name.toLowerCase(),position=this.proxySoundBounds.position(name);
        if(position)this.scene.sounds.proxyAnimation(`a_${name}`,actor.data,{source:actor.animation.name,sourceFrame:actor.frame,position},tick);
      }
      this.events.update(tick);
    }
    this.proxySoundBounds.refresh(tick); //4aab00 follows source scripts, including while suspended.
    this.scene.refreshProxyQueryBounds?.(tick);
    this.render(tick);
  }
  capture({mode='replay'}={}) {
    return {
      checkpointGraphic:structuredClone(this.scene.pickups?.checkpointGraphic??null),
      reflections:this.scene.reflections?.capture({mode}),
      ...(mode==='native-world'?{mode}:{
      proxySoundBounds:this.proxySoundBounds.capture(),
      proxyQueryBounds:this.scene.captureProxyQueryBounds?.(),
      poseTick:this.poseTick,
      playerPhase:this.player?.capturePhase(),
      playerSupport:this.player?.support?.capture(),
      ...(this.player?{playerCameraPolicy:{floorQueryFound:this.player.floorQueryFound,cameraKillLatched:this.player.cameraKillLatched,cameraKill2Latched:this.player.cameraKill2Latched}}:{}),
      ...(this.player?.fallVoice?{playerFallVoice:this.player.fallVoice.capture()}:{}),
      ...(this.player?.actionAudio?{playerActionAudio:this.player.actionAudio.capture()}:{}),
      ...(this.player?{playerControlCache:{...this.player.cachedControls}}:{}),
      ...(this.player?{playerPowerups:{speedupFrames:this.player.speedupFrames}}:{}),
      ...(this.player?{playerCollision:{animationBreak:this.player.animationBreak}}:{}),
      ...(this.player?{playerInput:{state:structuredClone(this.player.inputState),previousPosition:{...this.player.inputPreviousPosition},stationary:this.player.stationary,directionDelay:{...this.player.directionDelay},grounded:this.player.grounded,groundNormal:structuredClone(this.player.groundNormal),surfaceFlags:this.player.surfaceFlags}}:{}),
      playerDraw:this.player?.captureDraw(),
      ...(this.player?{playerSurface:{surfaceAnimationMaterial:this.player.surfaceAnimationMaterial,iceInertiaActive:this.player.iceInertiaActive,surfaceGrounded:this.player.surfaceGrounded}}:{}),
      ...(this.player?.iceInertia?{playerIceInertia:[...this.player.iceInertia]}:{}),
      playerBones:this.scene.playerBonePresentation?.capture(),
      playerLeave:this.scene.playerLeave?.capture(),
      pickupPopups:this.pickupPopups.capture(),
      ...(this.scene.authoredBillboards?{authoredBillboards:this.scene.authoredBillboards.capture()}:{}),
      ...(this.scene.environmentUVs?{environmentUVs:this.scene.environmentUVs.capture()}:{}),
      weather:this.weather.capture(), quake:this.quake.capture(), ballistics:this.ballistics.capture(), teleport:this.teleport.capture(), ring:this.ring.capture(), impactSmoke:this.impactSmoke.capture(), ambient:this.ambient.capture(), teleportB:this.teleportB.capture(), denisSmoke:this.denisSmoke.capture(), playerParticles:this.playerParticles.capture(), snowboardParticles:this.snowboardParticles.capture(), particleScheduler:this.particleScheduler.capture(), particleVisibility:this.particleVisibility.capture(), random: this.random.state, electricity: this.electricity.capture(), lasers:this.lasers.capture(), environment:this.environment.capture(), flames:this.flames.capture(), explosionParticles:this.scene.explosionParticles?.capture(),
      }),
      ...(mode==='native-world'?{}:{particleAmbientAudio:this.particleAmbientAudio.capture(),electricHurt:this.electricHurt.capture(),pickupParticles:this.pickupParticles.capture(),enemyParticles:this.enemyParticles.capture(),anvilParticles:this.anvilParticles.capture(),gloveSmoke:this.gloveSmoke.capture(),sparkParticles:this.sparkParticles.capture(),stunParticles:this.stunParticles.capture(),bossParticles:this.bossParticles.capture(),shieldParticles:this.shieldParticles.capture(),waterEntry:this.waterEntry.capture(),gliderParticles:this.gliderParticles.capture(),vehicleWaterParticles:this.vehicleWaterParticles.capture(),vehicleSnowboardParticles:this.vehicleSnowboardParticles.capture(),vehicleHovercraftParticles:this.vehicleHovercraftParticles.capture()}),
      caseRandom:this.caseRandom, particles:this.particles.capture(),
      objectStates: this.scene.objectStates?.capture(),
      events: { tick: this.events.tick, queue: structuredClone(this.events.queue), variables: [...this.events.variables] },
      actors: [...this.actors].map(([name, a]) => [name, { motion: a.animation.name, frame: a.frame, playing: a.playing, reverse: a.reverse, complete: a.complete, visible: a.mesh.visible }]),
      moving: [...this.moving].map(([name, o]) => [name, { track: o.motion.track, frame: o.motion.frame, playing: o.motion.playing, reverse: o.motion.reverse, complete: o.motion.complete, lastTick: o.motion.lastTick, visible: o.visible }]),
      zones: [...this.zones].map(([name, z]) => [name, {enabled:z.enabled,heroHit:!!z.heroHit}]),
      background: this.scene.scene.background.getHex(), background2: this.scene.backgroundColor2?.getHex(), fog: this.scene.scene.fog?.color.getHex(), sky: this.scene.sky.object.visible, seaActive:this.scene.sea?.active,
    };
  }
  restore(snapshot, tick = snapshot.poseTick??snapshot.events.tick, {reset=false}={}) {
    if(this.scene.pickups)this.scene.pickups.checkpointGraphic=structuredClone(snapshot.checkpointGraphic??null);
    this.scene.reflections?.restore(snapshot.reflections,{mode:snapshot.mode??'replay',reset});
    if(snapshot.mode==='native-world'){
      this.particleVisibility.clear();
      this.pickupPopups.restore(null,{mode:'native-world',reset});
      if(reset){
        this.scene.authoredBillboards?.reset();
        this.random.state=new NativeRandom().state;
        this.environment.wind={x:0,y:0,z:0};
        this.flames.torchIndex=0;
      }
      if(reset){this.proxySoundBounds.resetNative();this.scene.restoreProxyQueryBounds?.(null,{reset:true});this.particleScheduler.clearNative(tick,{resetLights:true});this.stunParticles.resetForLevel();resetVehicleParticleStateForLevel(this.vehicleParticleState,this.scene.sounds,tick);this.scene.sounds?.reset(tick);this.particleAmbientAudio.start(tick);}
      else this.particles.restoreNative(snapshot.particles,{clearGroups:()=>this.particleScheduler.clearNative(tick)});
      this.scene.vehicleEffectEmitters?.resetHandles();
    }else{
    this.proxySoundBounds.restore(snapshot.proxySoundBounds);
    this.scene.restoreProxyQueryBounds?.(snapshot.proxyQueryBounds);
    if(snapshot.playerPhase)this.player?.restorePhase(snapshot.playerPhase);
    this.player?.support?.restore(snapshot.playerSupport);
    if(snapshot.playerCameraPolicy&&this.player)for(const key of ['floorQueryFound','cameraKillLatched','cameraKill2Latched'])this.player[key]=!!snapshot.playerCameraPolicy[key];
    if(snapshot.playerFallVoice)this.player?.fallVoice?.restore(snapshot.playerFallVoice);
    if(snapshot.playerActionAudio)this.player?.actionAudio?.restore(snapshot.playerActionAudio);
    if(snapshot.playerControlCache&&this.player)this.player.cachedControls={...snapshot.playerControlCache};
    if(snapshot.playerPowerups&&this.player)this.player.speedupFrames=snapshot.playerPowerups.speedupFrames;
    if(snapshot.playerCollision&&this.player)this.player.animationBreak=!!snapshot.playerCollision.animationBreak;
    if(snapshot.playerInput&&this.player){this.player.inputState=structuredClone(snapshot.playerInput.state);this.player.inputPreviousPosition={...snapshot.playerInput.previousPosition};this.player.stationary=snapshot.playerInput.stationary;this.player.directionDelay={...snapshot.playerInput.directionDelay};this.player.grounded=snapshot.playerInput.grounded;this.player.groundNormal=structuredClone(snapshot.playerInput.groundNormal);this.player.surfaceFlags=snapshot.playerInput.surfaceFlags;}
    if(snapshot.playerDraw)this.player?.restoreDraw(snapshot.playerDraw);
    if(snapshot.playerSurface&&this.player)for(const key of ['surfaceAnimationMaterial','iceInertiaActive','surfaceGrounded'])this.player[key]=snapshot.playerSurface[key];
    if(snapshot.playerIceInertia&&this.player)this.player.iceInertia=[...snapshot.playerIceInertia];
    if(snapshot.playerBones)this.scene.playerBonePresentation?.restore(snapshot.playerBones);
    if(snapshot.playerLeave)this.scene.playerLeave?.restore(snapshot.playerLeave);
    if(snapshot.pickupPopups)this.pickupPopups.restore(snapshot.pickupPopups);
    if(snapshot.authoredBillboards)this.scene.authoredBillboards?.restore(snapshot.authoredBillboards);
    if(snapshot.environmentUVs)this.scene.environmentUVs?.restore(snapshot.environmentUVs);
    this.particles.restore(snapshot.particles,{recreate:!snapshot.electricity});
    if(snapshot.electricity)this.electricity.restore(snapshot.electricity);
    if(snapshot.electricHurt)this.electricHurt.restore(snapshot.electricHurt);
    if(snapshot.pickupParticles)this.pickupParticles.restore(snapshot.pickupParticles);
    if(snapshot.enemyParticles)this.enemyParticles.restore(snapshot.enemyParticles);
    if(snapshot.anvilParticles)this.anvilParticles.restore(snapshot.anvilParticles);
    if(snapshot.gloveSmoke)this.gloveSmoke.restore(snapshot.gloveSmoke);
    if(snapshot.sparkParticles)this.sparkParticles.restore(snapshot.sparkParticles);
    if(snapshot.stunParticles)this.stunParticles.restore(snapshot.stunParticles);
    if(snapshot.bossParticles)this.bossParticles.restore(snapshot.bossParticles);
    if(snapshot.shieldParticles)this.shieldParticles.restore(snapshot.shieldParticles);
    if(snapshot.waterEntry)this.waterEntry.restore(snapshot.waterEntry);
    if(snapshot.particleAmbientAudio)this.particleAmbientAudio.restore(snapshot.particleAmbientAudio);
    if(snapshot.lasers)this.lasers.restore(snapshot.lasers);
    if(snapshot.environment)this.environment.restore(snapshot.environment);
    if(snapshot.flames)this.flames.restore(snapshot.flames);
    if(snapshot.weather)this.weather.restore(snapshot.weather);
    if(snapshot.quake)this.quake.restore(snapshot.quake);
    if(snapshot.ballistics)this.ballistics.restore(snapshot.ballistics);
    if(snapshot.teleport)this.teleport.restore(snapshot.teleport);
    this.ring.restore(snapshot.ring??{groups:[],nextId:0,lastBatch:-1});
    if(snapshot.impactSmoke)this.impactSmoke.restore(snapshot.impactSmoke);
    if(snapshot.ambient)this.ambient.restore(snapshot.ambient);
    if(snapshot.teleportB)this.teleportB.restore(snapshot.teleportB);
    if(snapshot.denisSmoke)this.denisSmoke.restore(snapshot.denisSmoke);
    if(snapshot.playerParticles)this.playerParticles.restore(snapshot.playerParticles);
    if(snapshot.snowboardParticles)this.snowboardParticles.restore(snapshot.snowboardParticles);
    if(snapshot.gliderParticles)this.gliderParticles.restore(snapshot.gliderParticles);
    if(snapshot.vehicleWaterParticles)this.vehicleWaterParticles.restore(snapshot.vehicleWaterParticles);
    if(snapshot.vehicleSnowboardParticles)this.vehicleSnowboardParticles.restore(snapshot.vehicleSnowboardParticles);
    if(snapshot.vehicleHovercraftParticles)this.vehicleHovercraftParticles.restore(snapshot.vehicleHovercraftParticles);
    if(snapshot.explosionParticles)this.scene.explosionParticles?.restore(snapshot.explosionParticles);
    if(snapshot.particleScheduler)this.particleScheduler.restore(snapshot.particleScheduler);
    if(snapshot.particleVisibility)this.particleVisibility.restore(snapshot.particleVisibility);
    this.random.state = snapshot.random;
    }
    this.caseRandom = snapshot.caseRandom;
    //004ac1d0/004abf20 never archive +0x88, +0x8c or +0x1b4/+0x1b8; the
    //native reload leaves them at 004a8310's values (0, 0, 1, 1).
    const nativeWorld=snapshot.mode==='native-world';
    this.scene.objectStates?.restore(snapshot.objectStates,{nativeWorld}); this.requests.length = 0;
    this.events.tick = snapshot.events.tick; this.events.queue = structuredClone(snapshot.events.queue); this.events.variables = new Map(snapshot.events.variables);
    for (const [name, state] of snapshot.actors) {
      const actor = this.actors.get(name); if (!actor) continue;
      // Static T83d proxies have no motion table/name. Their archive still
      // restores visibility and owner state, but has no animation to select.
      if(actor.data.motions.length)actor.animation.set(state.motion); actor.mesh.visible = state.visible;
      for (const key of ['frame', 'playing', 'reverse', 'complete']) actor[key] = state[key];
      if(nativeWorld)actor.reverse=false;
    }
    for (const [name, state] of snapshot.moving) {
      const object = this.moving.get(name); if (!object) continue;
      object.visible = state.visible;
      for (const key of ['track', 'frame', 'playing', 'reverse', 'complete', 'lastTick']) object.motion[key] = state[key];
      if(nativeWorld)object.motion.reverse=false;
    }
    for (const [name, state] of snapshot.zones) if (this.zones.has(name)) Object.assign(this.zones.get(name), typeof state === 'boolean' ? {enabled:state,heroHit:false} : state);
    this.scene.scene.background.setHex(snapshot.background);
    if(snapshot.background2!==undefined)this.scene.backgroundColor2?.setHex(snapshot.background2);
    if(snapshot.seaActive!==undefined)this.scene.sea.active=snapshot.seaActive;
    if (snapshot.fog !== undefined && this.scene.scene.fog) this.scene.scene.fog.color.setHex(snapshot.fog);
    this.scene.sky.object.visible = snapshot.sky; this.render(tick);
    for (const object of this.moving.values()) object.previousMatrix.copy(object.matrix);
    if(reset&&snapshot.mode==='native-world'){
      this.scene.updateCollisionWorld?.(this.scene.collisionWorld);
      this.scene.sounds?.startAutoPlay(tick);
      this.particles.restoreNative(snapshot.particles,{clearGroups:()=>{}});
    }
  }
  poseActor(actor,tick=this.poseTick){poseActorAt(this.scene,actor,tick);}
  render(tick) {
    this.poseTick=tick; // Current source quarter, independent of script updates.
    for (const object of this.moving.values()) {
      const pose = object.motion.sample(tick);
      object.previousMatrix.copy(object.matrix);
      composePosition.fromArray(pose.position); composeRotation.fromArray(pose.quaternion); object.matrix.compose(composePosition, composeRotation, UNIT_SCALE); //PD123
      for (const mesh of object.meshes) {
        mesh.visible = object.visible && Boolean(object.flags & this.scene.difficulty);
        mesh.position.fromArray(pose.position); mesh.quaternion.fromArray(pose.quaternion);
      }
    }
    //PD129: a proxy's display pose is selected when it is read or presented (`poseActor`),
    //from the same frame, flags and tick; between presentations each tick would overwrite it.
    if(!this.scene.deferProxyPoses)for (const actor of this.actors.values()) poseActorAt(this.scene,actor,tick);
  }
}
