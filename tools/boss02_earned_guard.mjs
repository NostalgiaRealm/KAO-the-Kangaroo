/** Fail-closed wrapper around the historical ordinary-key candidate.
 * No transport, simulation stepping, saves or engine setters. */
import {ObservedBoss02Candidate} from './observed_boss02_candidate.mjs';

export const BOSS02_DECK_OWNERS=Object.freeze([33884,35582,36948]);
// Interior of the retained source floor grid, inset by the30unit footprint.
// This is a conservative candidate corridor, not a live swept-path proof.
export const BOSS02_DECK_INTERIOR=Object.freeze({minX:7155,maxX:7995,minZ:155,maxZ:995});
export function boss02DeckPoint(point) {
 const b=BOSS02_DECK_INTERIOR;
 return point&&Number.isFinite(point.x)&&Number.isFinite(point.z)&&point.x>=b.minX&&point.x<=b.maxX&&point.z>=b.minZ&&point.z<=b.maxZ;
}
export function boss02EarnedGuard(observation,initial,{lastTick=initial.tick,maxTicks=3000}={}) {
 const o=observation,p=o.player;
 if(o.scene!=='boss.02'||o.sampledScene!=='boss.02'||o.mode!=='playing')return 'scene or mode changed';
 if(!p||!o.boss||!Number.isInteger(o.tick)||!Number.isInteger(o.hits)||!Number.isInteger(o.requiredHits))return 'incomplete boss observation';
 if(![p.position?.x,p.position?.y,p.position?.z,p.yawUnits,p.lives,o.boss.position?.x,o.boss.position?.z,o.boss.frame].every(Number.isFinite)||!o.meleeNow||typeof o.meleeNow.eligible!=='boolean')return 'incomplete boss geometry/control observation';
 if(o.tick<lastTick||o.tick-lastTick>32)return 'clock rewind or observation gap';
 if(o.tick-initial.tick>maxTicks)return 'bounded tick duration';
 if(!Array.isArray(o.pending)||o.pending.length||!Array.isArray(o.unsupportedEvents)||o.unsupportedEvents.length)return 'pending or unsupported subsystem';
 if(!o.lifecycle||o.lifecycle.suspended||o.lifecycle.lastLoadTick!==initial.lifecycle.lastLoadTick)return 'lifecycle or checkpoint changed';
 if(!Number.isFinite(p.health)||p.health<initial.player.health||p.health<=0||p.lives!==initial.player.lives||p.deathTicks!==0||p.fallTicks!==0)return 'damage, death, fall or life change';
 if(o.requiredHits!==initial.requiredHits||o.hits<initial.hits||o.hits>initial.hits+1)return 'unexpected boss hit count';
 if(o.hits===initial.hits+1)return 'first newly accepted hit';
 if(!p.grounded||!BOSS02_DECK_OWNERS.includes(o.support?.groundObject)||!Number.isFinite(o.support?.normalY)||o.support.normalY<.98||!boss02DeckPoint(p.position))return 'left conservative grounded deck';
 if(o.exited||o.phase==='dying'||o.phase==='inactive'||o.phase==='unclassified')return 'unexpected boss phase';
 return null;
}
export function validateBoss02AttemptEntry(o) {
 if(o.mode!=='paused'||o.scene!=='boss.02'||o.sampledScene!=='boss.02')throw Error('Alive paused owned Boss2 scene required');
 if(!o.lifecycle||!Number.isInteger(o.lifecycle.lastLoadTick)||o.tick-o.lifecycle.lastLoadTick<=186)throw Error('Unmodeled entry/checkpoint suspension');
 if(o.coordinateZ!==-1||!Number.isInteger(o.hits)||o.hits<0||o.hits>=o.requiredHits||![2,3,4].includes(o.requiredHits))throw Error('Unrecognized Boss2 coordinate/hit contract');
 const failure=boss02EarnedGuard({...o,mode:'playing'},o);
 if(failure)throw Error(failure);
}
export function createBoss02EarnedController(initial,{maxTicks=3000}={}) {
 validateBoss02AttemptEntry(initial);
 if(!Number.isInteger(maxTicks)||maxTicks<1||maxTicks>3000)throw Error('Boss2 attempt tick budget must be1..3000');
 const candidate=new ObservedBoss02Candidate({maxTicks});let lastTick=initial.tick;
 return {update(o){
  const reason=boss02EarnedGuard(o,initial,{lastTick,maxTicks});lastTick=o.tick;
  if(reason)return {done:true,success:reason==='first newly accepted hit',reason,held:[]};
  const decision=candidate.update(o);
  if(decision.done)return {...decision,success:false};
  if(decision.target&&!boss02DeckPoint(decision.target))return {done:true,success:false,reason:'candidate target outside reviewed deck interior',held:[]};
  return {...decision,success:false};
 }};
}

/** Executed read-only on an already captured scene inspector object. No floor
 * query is called: those queries can mutate the native polyhedron scratch. */
export function captureBoss02Handles() {
 const p=this.id===globalThis.__kao.scene?this.events?.player:null;
 if(this.id!=='boss.02'||!p||!this.bosses||!this.enemies)throw Error('Stale or incomplete Boss2 scene handle');
 const fields=['position','yawUnits','health','lives','grounded','fallTicks','deathTicks','enemyContactUntil','animation','sourceAnimation','sourceFrame','targetFrame','blendFrames','blendProgress','attackAvailability'];
 return {tick:__kao.tick,scene:__kao.scene,sampledScene:this.id,mode:__kao.mode,coordinateZ:this.enemies.coordinateZ,
  player:Object.fromEntries(fields.map(key=>[key,structuredClone(p[key])])),
  enemies:{coordinateZ:this.enemies.coordinateZ,actors:this.enemies.actors.filter(a=>a.specialType===1).map(a=>{
   const keys=['index','id','name','specialType','position','center','yawDegrees','yawIndex','state','animationSlot','motion','frame','sourceFrame','sourceSlot','pendingMotion','blendFrames','blendProgress','cooldown','attackPower','collisionHeight','flags'];
   const motion=a.model?.motions[a.motion],bounds=a.bounds??motion?.frameBoundsRaw[(a.frame>>>0)%motion.frameCount]?.slice(0,6);
   return {...Object.fromEntries(keys.map(key=>[key,structuredClone(a[key])])),bounds:bounds?Array.from(bounds):null,model:{motions:a.model.motions.map(m=>({name:m.name,frameCount:m.frameCount}))}};
  })},
  bosses:Object.fromEntries(['hits','requiredHits','winLock','celebrated','exited'].map(key=>[key,structuredClone(this.bosses[key])])),
  support:{groundObject:p.groundObject,normalY:p.groundNormalY,floorHeight:p.floorHeight},
  lifecycle:structuredClone(__kao.lifecycle),pending:structuredClone(__kao.pendingSystems),unsupportedEvents:structuredClone(__kao.unsupportedEvents),
  playerLeave:structuredClone(__kao.playerLeave),requests:structuredClone(this.events.requests)};
}
