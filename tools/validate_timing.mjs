import fs from 'node:fs';
import crypto from 'node:crypto';
import { fileURLToPath } from 'node:url';
import { NativePlayer } from '../src/game/player.js';
import { NativePlayerEffects } from '../src/game/player-effects.js';
import { NativeCamera } from '../src/game/camera.js';
import { NativeDeathAngel } from '../src/game/death-angel.js';
import { NativeSoundEvents } from '../src/game/sound-events.js';
import { NativePickups, NativeRandom, damagePlayer } from '../src/game/pickups.js';
import { NativeLifecycle } from '../src/game/lifecycle.js';
import { NativeEvents } from '../src/game/events.js';
import { NativeEnemies, EnemyRandom } from '../src/game/enemies.js';
import { NativeCombat } from '../src/game/combat.js';
import { NativeBosses } from '../src/game/bosses.js';
import { NativeElectricity } from '../src/game/electricity.js';
import { NativeProjectiles } from '../src/game/projectiles.js';
import { NativePickupShadowCache, heroShadowVertices, pickupShadowVertices } from '../src/shadows.js';
import { SimulationClock } from '../src/platform/clock.js';

const model = JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json', import.meta.url)));
const angelModel=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/angel/output.bin.json',import.meta.url)));
const audioAssets=JSON.parse(fs.readFileSync(new URL('../public/assets/manifest.json',import.meta.url))).audio;
const definition = fs.readFileSync(new URL('../public/assets/text/charact/denis.win/anim3.def', import.meta.url), 'utf8');
const speedPickup=JSON.parse(fs.readFileSync(new URL('../public/assets/scenes/level.18.json',import.meta.url))).bonuses[78];
const hash = rows => crypto.createHash('sha256').update(JSON.stringify(rows)).digest('hex');
export function renderSchedule(fps, seconds = 16) {
  if (fps === 'irregular') {
    const result = [0], intervals = [.003, .017, .042, .25, .009, .1];
    for (let t = 0; t < seconds;) { t = Math.min(seconds, t + intervals[result.length % intervals.length]); result.push(t); }
    return result;
  }
  return Array.from({ length: fps * seconds + 1 }, (_, i) => i / fps);
}

/** Controlled render scheduling, not a high-refresh hardware or complete-game
 * parity claim. The fixture includes a flat ground adapter; actual mesh edges,
 * the additional synthetic enemy/boss/shadow fixture is separate below. Actual
 * mesh edges, vehicle physics and audio output are outside this scheduling check.
 * Original body/angel cue scheduling is included; the browser mixer is separate. */
export function replaySchedule(schedule) {
  const p = new NativePlayer(model, definition, { initialAnimation: 'stop' });
  const sounds=new NativeSoundEvents(audioAssets),audio=[],angelStates=new Set();
  p.deathAngel=new NativeDeathAngel(p,angelModel,{sounds,deferSound:true});
  const enemies=new NativeEnemies([]); //Real zero-actor AI dispatcher owns freeze countdown.
  let enemyDispatches=0,skippedEnemyDispatches=0,frozenEnemyDispatches=0;
  const camera = new NativeCamera(p, { 'cma.dist': 180, 'cma.origin': 250, 'cma.target': 10 });
  const pickups = new NativePickups(p, [0,5,7,9].map((type, index) => ({ type, position: [0,50,0], difficulty:2,index })), { random: new NativeRandom(0x1234) });
  const triggers = [], records = [], events = new NativeEvents('b_ready.vSet(T):75', 'b_ready.bValue() -> vText("trigger"), b_ready.vSet(F)', { resolve: c => c.method === 'vtext' ? () => triggers.push({ type:'script', tick:p.tick }) : undefined });
  events.start();
  const lifecycle = new NativeLifecycle(p, pickups, { sceneId: 'level.01',
    captureWorld: () => ({ tick: events.tick, variables:[...events.variables], queue:structuredClone(events.queue), camera:camera.snapshot() }),
    restoreWorld: state => { events.tick=state.tick;events.variables=new Map(state.variables);events.queue=structuredClone(state.queue);camera.restore(state.camera); },
  });
  lifecycle.captureInitial();
  const clock = new SimulationClock(.008); let previous = new Set(), apex=0,delayedReleaseTicks=0;
  for (const time of schedule) {
    const result = clock.frame(time, (_dt, elapsed) => {
      const held = new Set();
      if (elapsed>=10&&elapsed<90) held.add('forward');
      if (elapsed>=100&&elapsed<150) held.add('jump');
      if (elapsed>=110&&elapsed<122) held.add('forward');
      if (elapsed>=200&&elapsed<240) { held.add('forward');held.add('turnRight'); }
      if (elapsed>=280&&elapsed<284) held.add('checkpoint');
      if (elapsed>=320&&elapsed<350) held.add('punch');
      if (elapsed>=500&&elapsed<550) { held.add('look');held.add('turnLeft'); }
      if (elapsed>=600&&elapsed<625) held.add('cameraHome');
      const input={held,pressed:new Set([...held].filter(a=>!previous.has(a))),released:new Set([...previous].filter(a=>!held.has(a)))};previous=held;
      //Native state4 is processed by the outer controller at the next global
      //quarter before this tick's simulation. Admission itself does not save.
      if(pickups.checkpointDue(p.tick))triggers.push(...pickups.commitCheckpoint({tick:p.tick,captureCheckpoint:()=>lifecycle.captureCheckpoint()}).map(e=>({...e,elapsed})));
      if ([400,420,650].includes(elapsed)) triggers.push({type:'damage',elapsed,accepted:damagePlayer(p,elapsed===650?100:20)});
      const tick=p.tick,suspended=lifecycle.suspension.active(tick);
      if(!suspended)events.update(tick);
      pickups.beginTick({tick,held,sceneId:'level.01',groundNormalY:1});
      p.update(input, { move: (_from,to) => ({ position:to,floorHeight:0,ceiling:false }),
        beforeInput:()=>pickups.collectQuarter(),afterInput:()=>pickups.admitCheckpoint() });
      apex=Math.max(apex,p.position.y);
      triggers.push(...pickups.finishTick().map(e=>({...e,elapsed})));
      triggers.push(...p.events.map(e=>({...e,elapsed})));
      sounds.animation('hero',model,{source:p.sourceAnimation,sourceFrame:p.sourceFrame,target:p.animation,targetFrame:p.targetFrame,blendFrames:p.blendFrames,position:p.position,disabled:p.deathAngel.visualState.heroAlpha===0},p.tick-1);
      p.deathAngel.scheduleSound();audio.push(...sounds.drain().map(e=>({...e,elapsed})));
      const angel=p.deathAngel.visualState;angelStates.add(angel.active?'active':p.deathTicks?'body':'alive');
      camera.update(input,p);
      const armed=lifecycle.update({tick,transitionBlocked:suspended||!!pickups.pendingCheckpoint,deferRetry:true});
      triggers.push(...armed.map(e=>({...e,elapsed})));
      //4485b0 completes the old-tick AI tail with7 pending;44aad0 consumes
      //that request only afterward. Suspension, not retry arming, skips AI.
      if(!suspended){const freezeTicks=pickups.stepEnemyFreeze();enemies.update(p,{tick,freezeTicks});enemyDispatches++;if(freezeTicks)frozenEnemyDispatches++;}
      else skippedEnemyDispatches++;
      const lifecycleEvents=armed.some(e=>e.type==='retry-pending')?lifecycle.commitRetry():[];
      triggers.push(...lifecycleEvents.map(e=>({...e,elapsed})));
      //The restored T is a render-only boundary for this nonzero checkpoint;
      //the next fixture dispatch must start at T+1. No display frame is emitted
      //by this CPU scheduling test, and no RAF catch-up remainder is modeled.
      const retry=lifecycleEvents.find(e=>e.type==='respawn');
      if(retry){if(retry.bootstrap)throw new Error('This controlled fixture requires its nonzero checkpoint');p.tick=retry.nextTick;}
      if(p.delayedAnimations.has(p.sourceAnimation)&&p.directionDelay.forward>0&&!p.sampledFlags.has('FORW'))delayedReleaseTicks++;
      records.push([elapsed,p.tick,p.capturePhase(),...Object.values(p.position),p.yawUnits,p.animation,p.sourceFrame,p.targetFrame,p.health,p.lives,p.coins,p.gloves,p.checkpoints,p.speedupFrames,pickups.freezeTicks,p.deathTicks,p.rootScale,...Object.values(p.previousPosition),p.deathAngel.capture(),...Object.values(camera.position),...camera.angles,{...p.inputState},{...p.directionDelay},p.animationBreak,{...p.inputPreviousPosition},{...p.cachedControls}]);
    });
    if (result.interrupted) throw new Error('Unexpected suspension in bounded render schedule');
  }
  return { ticks:clock.ticks, samples:records.length, trajectorySHA256:hash(records), eventsSHA256:hash(triggers), events:triggers, audioSHA256:hash(audio), angelStates:[...angelStates], angelSounds:audio.filter(e=>e.type==='play'&&e.actor==='angel'), maximumY:apex,delayedReleaseTicks, enemyDispatches,skippedEnemyDispatches,frozenEnemyDispatches, final:records.at(-1) };
}

/** Synthetic subsystem integration, not a native-gameplay replay: straight
 * ground probes, explicit attack windows and injected boss vulnerability states
 * isolate scheduling of implemented AI, combat, anvil and shadow-cache logic. */
export function replaySystemsSchedule(schedule) {
  const names=['walk','attack','failed','vulnerable','hit','idle','attack2','death'];
  const actorModel={motions:names.map(name=>({name,frameCount:100,frameBoundsRaw:Array.from({length:100},()=>[-30,0,-30,30,110,30])}))};
  const base={enemytype:0,destroyable:1,'anim walk':0,'anim attack':1,'anim attack failed':2,'anim rand1':3,'anim rand2':4,'anim rand3':5,'anim attack1':6,'anim death':7,
    'anim walk speed':2,'anim attack speed':3,'enemy attack range':150,'enemy attack power':20,'time beetwen attacks':175,'anim rand probability':50};
  const placed=(id,position,path=[position],range=0)=>({id,enemyname:id,enabledWin:true,flags:0,difficultyMask:15,position,path,range,angle:0});
  const player={position:{x:0,y:0,z:0},yawUnits:32768,health:100,tick:0,config:{NoHurtTime:62}};
  const ordinary=new NativeEnemies([
    placed('patrol',[300,0,300],[[300,0,300],[300,0,500],[500,0,500]],500),
    placed('melee',[0,0,80]),placed('glove',[0,0,300]),
  ],{models:Object.fromEntries(['patrol','melee','glove'].map(id=>[id,actorModel])),
    definitions:{patrol:base,melee:{...base,'anim walk speed':0,'enemy attack power':0},glove:{...base,'anim walk speed':0,'enemy attack power':0}},
    random:new EnemyRandom(0x1234),floorAt:()=>0,traceRay:()=>true,chaseBlocked:()=>false});
  const events=[],records=[],states=new Set();
  const combat=new NativeCombat(player,ordinary,{projectileBlocked:()=>false,onWorldAttack:()=>events.push({tick:player.tick,type:'world-melee'})});
  const bossPlayer={position:{x:0,y:0,z:0},yawUnits:32768,health:100,tick:0,config:{}};
  const bossEnemies=new NativeEnemies([placed('anvil',[0,200,0]),placed('boss',[1000,0,0])],{
    models:{anvil:actorModel,boss:actorModel},definitions:{anvil:{...base,boss:5,'anim walk speed':0},boss:{...base,boss:6,'anim walk speed':0}},random:new EnemyRandom(0x5678),floorAt:()=>0});
  const bosses=new NativeBosses(bossEnemies,bossPlayer,{floorAt:()=>0,cameraPosition:()=>({x:0,y:100,z:200}),onExit:()=>events.push({tick:bossPlayer.tick,type:'exit-callback'})});
  const boss=bosses.firstBoss,bossCombat=new NativeCombat(bossPlayer,[boss],{onBossAttack:actor=>bosses.attack(actor)});
  const shadowItems=[{position:[0,100,0],type:0,difficulty:2},{position:[3,100,3],type:6,difficulty:2}];
  let floorHeight=0,probes=0;
  const shadowRandom=new NativeRandom(0x99),shadows=new NativePickupShadowCache(shadowItems,{difficulty:2,random:shadowRandom,floorAt:()=>{probes++;return floorHeight===null?null:{y:floorHeight};}});
  const remember=(entries,tick)=>{for(const e of entries)events.push({tick,type:e.type,actor:e.actor?.id??null,reason:e.reason??null,hits:e.hits??null,applied:e.applied??null});};
  const actorState=a=>[a.id,a.position.x,a.position.y,a.position.z,a.yawIndex,a.state,a.motion,a.frame,a.sourceFrame,a.blendFrames,a.blendProgress,a.pathIndex,a.pathFraction,a.cooldown,a.contactCooldown,a.clock,a.alpha,a.scale,a.noRespawn];
  const clock=new SimulationClock(.008);
  for(const time of schedule){const result=clock.frame(time,(_dt,tick)=>{
    player.tick=tick;bossPlayer.tick=tick;
    player.position=tick>=30&&tick<100?{x:300,y:0,z:400}:{x:0,y:0,z:0};
    const attacks=tick===200?[{type:'attack-window',attack:'punch'}]:tick===350?[{type:'attack-window',attack:'glove',target:ordinary.actors[2]}]:[];
    if(tick===350)player.gloveInFlight=true;
    remember(combat.update(attacks),tick);
    remember(ordinary.update(player,{tick,freezeTicks:tick>=450&&tick<500?50:0}),tick);
    states.add(ordinary.actors[0].state);
    // Fixture drives the anvil naturally, then injects three vulnerable phases
    // to cover boss melee, hit count, death animation and completion scheduling.
    bossPlayer.position=tick<10||tick>=800?{x:0,y:0,z:0}:{x:300,y:0,z:0};
    bossEnemies.events=[];
    if([800,1000,1200].includes(tick)){
      boss.position={x:0,y:0,z:0};boss.state=0x41;boss.animationSlot=3;boss.motion=boss.motions[3];boss.frame=0;bosses.winLock=false;
      remember(bossCombat.update([{type:'attack-window',attack:'punch'}]),tick);
      remember(bossEnemies.events,tick);
    }
    remember(bossEnemies.update(bossPlayer,{tick}),tick);
    if(tick===400)floorHeight=20;if(tick===800)floorHeight=null;if(tick===1100)floorHeight=10;
    if(tick===600)shadowItems[0].active=false;
    shadows.step(tick);
    const shadowEntries=shadows.visibleEntries(),g=combat.projectile;
    records.push([tick,player.health,player.enemyContactUntil??0,ordinary.random.state,...ordinary.actors.map(actorState),
      g?[g.tick,g.duration,g.position.x,g.position.y,g.position.z]:null,
      bossPlayer.health,bosses.hits,bosses.winLock,bosses.exited,...bossEnemies.actors.map(actorState),bossEnemies.actors[0].anvilWait,bossEnemies.actors[0].anvilVelocity,bossEnemies.actors[0].anvilFade,
      shadows.capture(),shadowRandom.state,probes,shadowEntries,
      heroShadowVertices([player.position.x,50,player.position.z],[0,.8,.6,0]),
      shadowEntries.map(e=>e.visible?pickupShadowVertices(e.floorPosition,e.type):null)]);
  });if(result.interrupted)throw new Error('Unexpected systems fixture suspension');}
  return {ticks:clock.ticks,samples:records.length,stateSHA256:hash(records),eventsSHA256:hash(events),events,patrolStates:[...states].sort((a,b)=>a-b),shadowProbes:probes,bossHits:bosses.hits,bossExited:bosses.exited,
    pending:[...ordinary.pending,...bossEnemies.pending,...combat.pending,...bosses.pending]};
}

/** Controlled hazard descriptors: shared RNG jitter, four-tick beam contact /
 * mode1 drain and every-tick cork flight/collision. The health reset and clear
 * floor/wall probes are fixture inputs, not a full boss arena simulation. */
export function replayHazardSchedule(schedule) {
  const player={position:{x:0,y:0,z:0},health:100,yawUnits:0,tick:0,enemyContactUntil:0,config:{NoHurtTime:62}};
  const random=new NativeRandom(0x314159),electricity=new NativeElectricity({random,coordinateZ:1});
  const projectiles=new NativeProjectiles({coordinateZ:1,blocked:position=>position.x>1100&&position.z<1});
  const stationary=electricity.spawn({origin:{x:-100,y:64,z:0},target:{x:100,y:64,z:0},light:400});
  const events=[],records=[],clock=new SimulationClock(.008);
  const remember=(entries,tick)=>events.push(...entries.map(event=>({tick,type:event.type,health:event.health??null,applied:event.applied??null})));
  for(const time of schedule){const result=clock.frame(time,(_dt,tick)=>{
    player.tick=tick;
    if(tick===420){electricity.remove(stationary);electricity.consume([{type:'boss-electricity-fire',actor:{index:0},origin:{x:500,y:100,z:0},parameters:[32,0,0,400,0xffffff,1]}],player);}
    if(tick===700){player.health=100;player.enemyContactUntil=0;player.lastDamageTick=-1000;
      electricity.spawn({origin:{x:1000,y:100,z:1000},target:{x:1200,y:100,z:1000},mode:2,jitterExtent:50,light:100});}
    if([720,800,900].includes(tick)){
      const origin=tick===720?{x:-200,y:32,z:0}:tick===800?{x:1000,y:32,z:0}:{x:500,y:100,z:1000};
      projectiles.consume([{type:'boss-projectile',origin,velocity:tick===900?{x:.1,y:0,z:0}:{x:1,y:0,z:0},power:20}]);
      remember(projectiles.events,tick);
    }
    electricity.update(tick,player);remember(electricity.events,tick);
    projectiles.update(tick,player);remember(projectiles.events,tick);
    records.push([tick,player.health,player.enemyContactUntil,player.electricTilt??null,random.state,electricity.capture(),projectiles.capture()]);
  });if(result.interrupted)throw new Error('Unexpected hazard fixture suspension');}
  return {ticks:clock.ticks,samples:records.length,stateSHA256:hash(records),eventsSHA256:hash(events),events,
    finalHealth:player.health,remainingProjectiles:projectiles.items.size,remainingBeams:electricity.beams.size,pending:[...electricity.pending,...projectiles.pending]};
}

/** Controlled material phases and flat floor, with the authored Level18 type9
 * pickup and original hero roots. No level geometry or native route claim.
 * The real pickup consumer runs between timer decrement and input sampling.
 * Ice uses a nonaligned world tick, so only the player's local phase controls
 * graph/quarter behavior. Pauses discard accumulator residue as in production;
 * comparison ends after2,000 dispatched ticks, not a fixed wall-clock span. */
export function replayMovementSchedule(schedule) {
  const speed=new NativePlayer(model,definition,{initialAnimation:'stop',position:{x:speedPickup.position[0],y:-166.78338623046875,z:speedPickup.position[2]},yawUnits:32768,coordinateZ:-1});
  const ice=new NativePlayer(model,definition,{initialAnimation:'stop',position:{x:5200,y:-357.7562255859375,z:-2400},yawUnits:49152,coordinateZ:-1});ice.tick=7;
  const pickup=new NativePickups(speed,[speedPickup],{difficulty:2,random:new NativeRandom(0x1234)}),effects=new NativePlayerEffects(ice);
  const clock=new SimulationClock(.008),records=[],events=[],timerOrdering=[],floorEdges=[],interruptions=[];
  const animations={speed:new Set(),ice:new Set()};let maximumInertia=0,poweredTicks=0,expiredRunTicks=0,postExpiryPoweredTicks=0,wallOffset=0,paused=false,stalled=false;
  const state=p=>[p.tick,p.capturePhase(),p.position.x,p.position.y,p.position.z,p.yawUnits,p.animation,p.sourceAnimation,p.sourceFrame,p.targetFrame,p.blendFrames,p.blendProgress,p.speedupFrames,p.health,p.surfaceAnimationMaterial,p.iceInertiaActive,p.surfaceGrounded,[...p.iceInertia],{...p.inputState},{...p.directionDelay},p.animationBreak,{...p.inputPreviousPosition},{...p.cachedControls}];
  const snapshot=()=>[clock.ticks,state(speed),state(ice)];
  const freeze=(now,reason)=>{
    const before=snapshot(),beforeHash=hash(before),counter=speed.speedupFrames,vector=[...ice.iceInertia];
    const unexpected=()=>{throw new Error(`Movement advanced while ${reason}`);};
    let interrupted=false;
    if(reason==='oversized-gap')interrupted=clock.frame(now+.75,unexpected).interrupted;
    else clock.pause();
    clock.frame(now+1,unexpected);const afterHash=hash(snapshot());
    if(beforeHash!==afterHash||!clock.suspended||reason==='oversized-gap'&&!interrupted)throw new Error(`Movement pause contract failed: ${reason}`);
    clock.resume();clock.frame(now+1,unexpected);
    interruptions.push({reason,atTick:clock.ticks,beforeSHA256:beforeHash,afterSHA256:afterHash,counter,vector,interrupted});wallOffset+=1;
  };
  for(const time of schedule){
    const now=time+wallOffset,result=clock.frame(now,(_dt,elapsed)=>{
      const held=new Set(elapsed<300||elapsed>=920&&elapsed<1050||elapsed>=1700&&elapsed<1780?['forward']:[]);
      const tick=speed.tick;pickup.beginTick({tick,held,sceneId:'level.18'});
      speed.update({held},{move:(_from,to)=>({position:{...to,y:-166.78338623046875},floorHeight:-166.78338623046875,grounded:true}),beforeInput:()=>{
        const before=speed.speedupFrames;pickup.collectQuarter();if(elapsed===4||elapsed===8)timerOrdering.push({elapsed,tick,before,after:speed.speedupFrames});
      }});
      events.push(...pickup.finishTick().map(e=>({...e,elapsed})),...speed.events.map(e=>({...e,actor:'speed',elapsed})));
      const material=elapsed>=100&&elapsed<1100?1:0,before={active:ice.iceInertiaActive,vector:[...ice.iceInertia]};
      ice.update({held:new Set(elapsed>=10&&elapsed<90?['forward']:[])},{move:(_from,to,_player,context)=>{
        effects.applySurface({position:context.preGravityPosition,floorHeight:-357.7562255859375,surfaceFlags:material<<2,grounded:true});
        return {position:{...to,y:-357.7562255859375},floorHeight:-357.7562255859375,grounded:true};
      }});
      events.push(...ice.events.map(e=>({...e,actor:'ice',elapsed})));
      if([100,101,102,1100,1101,1102].includes(elapsed))floorEdges.push({elapsed,before,after:{active:ice.iceInertiaActive,vector:[...ice.iceInertia]}});
      maximumInertia=Math.max(maximumInertia,Math.hypot(...ice.iceInertia));animations.speed.add(speed.animation);animations.ice.add(ice.animation);
      if(speed.animation==='speedup')poweredTicks++;if(elapsed>=920&&speed.animation==='run')expiredRunTicks++;if(elapsed>=876&&speed.animation==='speedup')postExpiryPoweredTicks++;
      records.push([elapsed,state(speed),state(ice)]);if(clock.ticks===2000)clock.pause();
    });
    if(result.interrupted)throw new Error('Unexpected movement schedule interruption');
    if(clock.ticks===2000)break;
    if(!paused&&clock.ticks>=250){freeze(now,'explicit-pause');paused=true;}
    else if(!stalled&&clock.ticks>=750){freeze(now,'oversized-gap');stalled=true;}
  }
  if(records.length!==2000)throw new Error('Movement schedule must allow2,000 ticks after pause reset');
  return {ticks:clock.ticks,samples:records.length,stateSHA256:hash(records),eventsSHA256:hash(events),events,timerOrdering,floorEdges,interruptions,
    speedAnimations:[...animations.speed],iceAnimations:[...animations.ice],poweredTicks,expiredRunTicks,postExpiryPoweredTicks,maximumInertia,final:records.at(-1)};
}
export function validateTiming() {
  const rates = [125,30,60,120,144,240,'irregular'];
  const results = rates.map(fps => ({renderSchedule:fps,...replaySchedule(renderSchedule(fps)),systems:replaySystemsSchedule(renderSchedule(fps)),hazards:replayHazardSchedule(renderSchedule(fps)),movement:replayMovementSchedule(renderSchedule(fps,20))}));
  const baseline=results[0];
  for(const result of results) if(result.ticks!==2000||result.trajectorySHA256!==baseline.trajectorySHA256||result.eventsSHA256!==baseline.eventsSHA256||result.audioSHA256!==baseline.audioSHA256) throw new Error(`Timing divergence at ${result.renderSchedule}`);
  for(const result of results)if(result.systems.ticks!==2000||result.systems.stateSHA256!==baseline.systems.stateSHA256||result.systems.eventsSHA256!==baseline.systems.eventsSHA256)throw new Error(`Systems timing divergence at ${result.renderSchedule}`);
  for(const result of results)if(result.hazards.ticks!==2000||result.hazards.stateSHA256!==baseline.hazards.stateSHA256||result.hazards.eventsSHA256!==baseline.hazards.eventsSHA256)throw new Error(`Hazard timing divergence at ${result.renderSchedule}`);
  for(const result of results)if(result.movement.ticks!==2000||result.movement.stateSHA256!==baseline.movement.stateSHA256||result.movement.eventsSHA256!==baseline.movement.eventsSHA256)throw new Error(`Power/ice timing divergence at ${result.renderSchedule}`);
  return { scope:'Controlled scheduling of implemented player local phase/draw snapshot, camera, split pre-input pickups/checkpoint admission with subsequent global-quarter predispatch archive commit, zero-actor enemy freeze countdown with checkpoint suspension, powers, damage immunity, events, checkpoint/death restore, original death angel/body root motion/opacity/camera and hero/angel sound scheduling; synthetic AI/combat/anvil/boss/shadow-cache fixture; beam contact/jitter/mode1 drain plus cork flight/player/wall/expiry fixture; and authored type9 pickup with actual timer-before-pickup/input ordering, powered/expired animation, material1 inertia entry/exit with nonaligned world time and explicit/oversized-gap pause freezing. Fixed ground/wall adapters, controlled material phases, explicit attack windows, injected boss vulnerability and health reset; not additional native parity, complete-game, rendered-effect or real-display validation. Nonzero retry retains its draw latch and starts the next simulation at restoredT+1; the first rendered frame and RAF accumulator reset are covered separately, not emitted by this CPU scheduler. The power/ice fixture ends after2,000 updates despite pause residue loss; its wall-clock duration is intentionally longer.', simulatedSeconds:16, nativeTicksPerSecond:125, expectedSamples:2000, tolerance:'Bit-identical state and event hashes across schedules', results };
}
if (process.argv[1] && fileURLToPath(import.meta.url)===fileURLToPath(new URL(`file://${process.argv[1]}`))) {
  const report=validateTiming();fs.writeFileSync(new URL('../evidence/native/render-schedule-comparison.json',import.meta.url),JSON.stringify(report,null,2)+'\n');
  console.log(`Validated ${report.results.length} render schedules with ${report.expectedSamples} identical state samples each.`);
}
