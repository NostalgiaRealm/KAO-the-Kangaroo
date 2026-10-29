/** Boss controllers and falling anvil. Native0041c010..0041c1b0,
 * 0041d470,0041da80,0041de70,0041e400..0041e9e0,00421900. */
import {actorBounds,playerIntersectsActor} from './combat.js';
import {damagePlayer} from './pickups.js';
import {NativeShieldBoss} from './boss-shield.js';
import {NativeFlyingBoss} from './boss-flying.js';
import {NativeBossEffectEmitters} from './boss-effect-emitters.js';
import {NativeFinalBoss} from './boss-final.js';
import {nativeEnemyParticleDescriptor,nativePlayerHurtParticleDescriptor} from './enemy-particles.js';
import {nativeActorAnchors} from './actor-anchors.js';
const f=Math.fround,TAU=2*Math.PI;
/**00407a60 takes the caller's positive(degrees+180) rotation. */
export function pointInBossBounds(actor,point,{coordinateZ=1,origin=actor.position,scale=1}={}){
  const b=actorBounds(actor);if(!b)return false;
  const units=Math.trunc((actor.yawDegrees+180)*65535/360)&65535,angle=(units&~7)*TAU/65536,c=f(Math.cos(angle)),s=f(Math.sin(angle));
  const x=f(point.x-origin.x),y=f(point.y-origin.y),z=f((point.z-origin.z)*coordinateZ);
  const local=[f(x*c+z*s),y,f(z*c-x*s)];return local.every((v,i)=>v>=f(b[i]*scale)&&v<=f(b[i+3]*scale));
}
export class NativeBosses {
  constructor(enemies,player,{difficulty=enemies.difficulty,cameraPosition,floorAt,onExit,previousRequiredHits=1,spawnParticle=enemies.spawnParticle,...options}={}){
    this.spawnParticle=spawnParticle;this.stunParticles=options.stunParticles;this.bossParticles=options.bossParticles;this.bossShotAnchors=options.bossShotAnchors;this.stunHandle=null;this.enemies=enemies;this.player=player;this.coordinateZ=enemies.coordinateZ;this.difficulty=difficulty;
    this.cameraPosition=cameraPosition;this.floorAt=floorAt;this.onExit=onExit;this.pending=new Set();enemies.bosses=this;
    this.requiredHits=({1:2,2:3,4:4})[difficulty]??previousRequiredHits;this.hits=0;this.anvilHitLock=false;this.winLock=false;this.celebrated=false;this.exited=false;
    this.firstBoss=enemies.actors.find(a=>a.specialType===6);
    for(const a of enemies.actors)if(a.specialType){a.attackPower=a.specialType===5?0:this.attackPower;
      if(a.specialType===5){a.anvilOrigin={...a.position};a.anvilWait=-1;a.anvilFade=-1;a.anvilFadeStart=-1;a.anvilVelocity=0;a.anvilPush=0;a.anvilDirection={x:0,y:0,z:0};}
      if(a.specialType===6)a.bossChaseTicks=0;
      if(a.specialType===4)a.deathPlumeHandle=null;
      if(!this.supports(a))this.pending.add(`boss type${a.specialType}`);
    }
    options.bossShotAnchors??=(a,emitter=0,interpolated=false)=>nativeActorAnchors(a,emitter,{coordinateZ:this.coordinateZ,interpolated,tick:enemies.tick});
    this.effects=new NativeBossEffectEmitters(this,options);this.bossShotAnchors=options.bossShotAnchors;this.shield=new NativeShieldBoss(this,options);this.flying=new NativeFlyingBoss(this,options);this.finalBoss=new NativeFinalBoss(this,options);this.initial=this.snapshot();
  }
  get attackPower(){return this.difficulty===1||this.difficulty===2?20:this.difficulty===4?25:100;}
  supports(a){return [1,3,4,5,6,7].includes(a.specialType);}
  snapshot(){return {effects:this.effects?.capture(),stunHandle:this.stunHandle,requiredHits:this.requiredHits,hits:this.hits,anvilHitLock:this.anvilHitLock,winLock:this.winLock,celebrated:this.celebrated,exited:this.exited,shield:this.shield?.snapshot(),flying:this.flying?.snapshot(),finalBoss:this.finalBoss?.snapshot()};}
  restore(s,options={}){const {effects,shield,flying,finalBoss,...shared}=s;if(effects)this.effects.restore(effects,options);Object.assign(this,shared);if(shield)this.shield.restore(shield);if(flying)this.flying.restore(flying);if(finalBoss)this.finalBoss.restore(finalBoss,options);}
  reset(){this.restore(this.initial,{mode:'native-world',reset:true});}
  afterActor(a){this.effects.afterActor(a);}
  emit(type,a,extra={}){this.enemies.events.push({type,actor:a,...extra});}
  direct(a,slot,state,cooldown=a.cooldown){a.motion=a.motions[slot];a.animationSlot=slot;a.frame=0;a.state=state;a.cooldown=cooldown;}
  returnToWalk(a,cooldown){this.direct(a,0,1,cooldown);}
  attack(a){
    if(![1,3,4,6,7].includes(a.specialType)){this.pending.add(`melee boss type${a.specialType}`);return false;}
    if(this.winLock)return false;
    const vulnerable=a.specialType===1?a.state===0x20&&a.animationSlot===2&&a.frame<62:a.specialType===3?a.state===0x28:a.specialType===4?a.shieldVulnerableTicks>1:a.specialType===7?a.state===0x45:a.state===0x41&&a.animationSlot!==4;
    if(!vulnerable||!playerIntersectsActor(this.player,a,a.specialType===3?64:80,this.coordinateZ))return false;
    const p=this.player.position,relative=f(Math.atan2(a.position.x-p.x,(a.position.z-p.z)*this.coordinateZ)*180/Math.PI-(this.player.yawUnits&65535)*360/65535);
    if(!(relative>-260&&relative<-110)&&!playerIntersectsActor(this.player,a,12,this.coordinateZ))return false;
    if(a.specialType===7)return this.finalBoss.hit(a);
    const particles=[3,4].includes(a.specialType)?[4,7]:[];for(const classId of particles){const record=nativeEnemyParticleDescriptor(a,classId,{coordinateZ:this.coordinateZ});if(record)this.spawnParticle?.(record);}
    this.direct(a,a.specialType===3?5:4,a.specialType===1?0x20:a.specialType===3?0x30:a.specialType===4?0x23:0x41,0);this.hits++;this.emit('boss-hit',a,{hits:this.hits,requiredHits:this.requiredHits,sound:particles.length?undefined:'engine_punch',soundPosition:null,particles});
    if([1,3,4].includes(a.specialType))this.winLock=true;
    if(a.specialType===3){a.flyTimer=0;a.attackPower=0;}
    if(this.hits===this.requiredHits){this.winLock=true;if(a.motions[7]===-1)this.exit(a);else{this.enemies.transition(a,7);a.state=0x48;}}
    if(a.specialType===4&&this.hits!==this.requiredHits)a.attackPower=this.attackPower;return true;
  }
  /** Called after common contact/decisions and before animation interpolation. */
  state(a,tick=this.enemies.tick){
    if(a.specialType===4&&this.shield.state(a,tick))return true;
    if(a.specialType===3&&this.flying.state(a,tick))return true;
    if(a.specialType===7&&this.finalBoss.state(a,tick))return true;
    const count=a.model.motions[a.motion]?.frameCount||1;
    if(a.state===0x20){if(a.frame>=count-1){const cooldown=a.animationSlot===4?300:a.secondaryCooldown;this.returnToWalk(a,cooldown);this.winLock=false;a.attackPower=this.attackPower;a.collisionRadius=80;}return true;}
    if(a.state===0x41){if([3,4].includes(a.animationSlot)&&a.frame+1>=count-a.interpolation[0]){this.returnToWalk(a,512);a.attackPower=this.attackPower;this.anvilHitLock=false;}return true;}
    if(a.state===0x42||a.state===0x43){if(a.frame>=count-1)this.returnToWalk(a,200);return true;}
    if(a.state===0x48){a.attackPower=0;if(a.specialType===7&&a.frame===0)a.position.y=32;
      if(!this.celebrated&&(a.specialType===7?a.frame===70:a.frame>=49)){this.celebrated=true;this.player.bossVictoryPending=true;this.emit('boss-celebrate',a,{sound:'engine_enter',soundPosition:null});}
      if(a.specialType===7&&a.frame>=170){if(a.frame===170)this.exit(a);}else if(a.frame>=count-2){a.state=8;this.exit(a);}this.updateDeathPlume(a);return true;}
    return a.state===0x40||a.state===8;
  }
  exit(a){if(this.exited)return;this.exited=true;this.emit('boss-exit',a,{destination:' '});this.onExit?.(' ');}
  secondaryFinished(a,tick){if(a.specialType!==1)return false;
    const missed=!(this.player.enemyContactUntil>tick);this.direct(a,missed?2:3,0x20,0);a.attackPower=missed?0:this.attackPower;a.collisionRadius=missed?130:80;return true;
  }
  /**421b70 follows damage even when the player's hurt timer declines it.
   * Its sound position pointer is null; state changes are a separate call. */
  contactSound(a){if(a.specialType===1||a.specialType===6)this.emit('boss-contact',a,{sound:'charact_capatack',soundPosition:null});}
  afterContact(a){if(a.specialType===6)this.direct(a,2,0x43);}
  beforeState(a,tick){if(a.specialType===4)this.shield.contact(a,tick);}
  /** Native post-render phase; actors remain in original record order. */
  post(a,tick){
    if(a.specialType===7){this.finalBoss.post(a,tick);return;}
    if(a.specialType===3){this.flying.post(a,tick);return;}
    if(a.specialType===4){this.shield.post(a,tick);return;}
    if(a.specialType===5){this.anvil(a,tick);return;}
    if(a.specialType!==6)return;
    this.updateStunAnchor(a);
    a.bossChaseTicks=[2,4].includes(a.state)?(a.bossChaseTicks||0)+1:0;
    const timeout=Number(a.config['time beetwen reborn']??375);
    if(a.bossChaseTicks>timeout)this.returnToWalk(a,200);
    if(a.motion!==a.motions[4])this.winLock=false;
    if(a.bossChaseTicks>timeout)this.direct(a,5,0x42);
  }
  /**421900: only shield type4, from death frame10. +25c survives native
   * archive restore; unlike +24c/+250,40ef50 does not reset this field. */
  updateDeathPlume(a){if(a.specialType!==4||a.frame<10||!this.bossParticles)return;
    const origin=this.bossShotAnchors?.(a,0)?.[0];if(!origin){this.pending.add('boss4 death plume anchor');return;}
    if(a.frame===10){if(a.deathPlumeHandle===null||a.deathPlumeHandle===undefined)a.deathPlumeHandle=this.bossParticles.spawnEmitter({classId:52,position:[f(origin.x),f(origin.y-200),f(origin.z*this.coordinateZ)],color:0xff5050});}
    else if(a.deathPlumeHandle!==null&&a.deathPlumeHandle!==undefined)this.bossParticles.updateEmitter(a.deathPlumeHandle,{position:[f(a.position.x),f(origin.y-200),f(a.position.z*this.coordinateZ)],color:0xff5050});
  }
  updateStunAnchor(a){if(this.stunHandle===null||!this.stunParticles)return;
    if(!this.stunParticles.groups.has(this.stunHandle)){this.stunHandle=null;return;}
    const origin=this.bossShotAnchors?.(a,0)?.[0];if(origin)this.stunParticles.updateEmitter(this.stunHandle,{position:[f(origin.x),f(origin.y),f(origin.z*this.coordinateZ)]});
  }
  bounce(a,scale){
    const camera=this.cameraPosition?.();if(!camera){this.pending.add('anvil camera smooth position');return;}
    const p=this.player.position,dx=f(p.x-camera.x),dy=f(p.y-camera.y),dz=f(p.z-camera.z),length=Math.hypot(dx,dy,dz);
    a.anvilDirection={x:f((length?dx/length:dx)*scale),y:f((length?dy/length:dy)*scale),z:f((length?dz/length:dz)*scale)};
    a.anvilPush=scale;a.anvilVelocity=-2.5;
  }
  hitByAnvil(a){const boss=this.firstBoss;if(!boss)return false;const b=actorBounds(boss);if(!b)return false;
    if(!pointInBossBounds(a,{...boss.position,y:f(boss.position.y+b[4])},{coordinateZ:this.coordinateZ,scale:1.5}))return false;
    if(!this.anvilHitLock){
      if(boss.state!==0x41&&this.stunHandle===null&&this.stunParticles){const origin=this.bossShotAnchors?.(boss,0)?.[0];if(origin)this.stunHandle=this.stunParticles.spawnEmitter({classId:45,position:[f(origin.x),f(origin.y),f(origin.z*this.coordinateZ)],param2:1101,flags:0});else this.pending.add('boss1 stun anchor');}
      this.anvilHitLock=true;this.direct(boss,3,0x41);boss.attackPower=0;this.emit('boss-vulnerable',boss,{sound:'charact_100ton',soundPosition:null,particles:[0x2d]});}
    return true;
  }
  anvil(a,tick){
    if(a.state!==0x40){
      if(this.player.health<=0)return;
      const floor=this.floorAt?.(a.position,a);if(!Number.isFinite(floor)){this.pending.add('anvil floor query flags0');return;}
      const origin={...a.position,y:floor},point={...this.player.position,y:this.player.position.y+16};
      if(pointInBossBounds(a,point,{coordinateZ:this.coordinateZ,origin})){
        a.state=0x40;a.anvilFloor=floor;a.anvilVelocity=2;a.anvilPush=0;a.anvilWait=150;a.anvilFade=0;
        this.emit('anvil-trigger',a);
      }return;
    }
    if(--a.anvilWait>=1)return;
    a.position.y=f(a.position.y-a.anvilVelocity);a.anvilVelocity=f(a.anvilVelocity+.25);
    for(const axis of ['x','y','z'])a.position[axis]=f(a.position[axis]+a.anvilPush*a.anvilDirection[axis]);
    if(a.anvilPush>0)a.anvilPush=f(a.anvilPush+.05);
    if(a.position.y<=a.anvilFloor){a.anvilPush=0;a.position.y=f(a.anvilFloor+.01);
      if(!a.anvilFade){a.anvilFade=150;a.anvilFadeStart=100;this.spawnParticle?.({classId:28,position:[a.position.x,f(a.position.y+16),f(a.position.z*this.coordinateZ)],min:[0,0,0],max:[0,0,0]});this.emit('anvil-impact',a,{sound:'charact_100tonz',soundPosition:{x:0,y:0,z:0},soundNear:412,soundFar:700,particles:[0x1c]}); /*41df5c: actor+0x178, never written for the anvil (zero-initialised); the stale value left by earlier boss levels is not reproduced*/}}
    if(a.anvilFade>0){const fade=a.anvilFade,start=a.anvilFadeStart;
      if(fade<start&&fade>start-100)a.alpha=Math.trunc((fade-start+100)*.01*255);else if(fade<start-100)a.alpha=-8;
      if(fade===1){a.state=8;a.position={...a.anvilOrigin};}a.anvilFade--;
    }
    if(playerIntersectsActor(this.player,a,16,this.coordinateZ)&&!(this.player.enemyContactUntil>tick)&&!a.anvilFade&&a.alpha>0){
      this.player.enemyContactUntil=tick+260;damagePlayer(this.player,25,{tick,direction:a.yawIndex<<3});this.bounce(a,1);this.spawnParticle?.(nativePlayerHurtParticleDescriptor(this.player,{coordinateZ:this.coordinateZ}));this.emit('anvil-player-hit',a,{particles:[8],sound:'charact_100ton',soundPosition:{...this.player.position},soundNear:512,soundFar:1024});
    }
    if(this.hitByAnvil(a)){this.bounce(a,2);a.anvilFade=800;a.anvilFadeStart=750;}
  }
}
