/** Boss4: 0041c330,0041c4e0,0041cb10,0041cf40,0041d240,0041d3d0.
 * Named emitter state belongs to the event/particle runtime. This module never
 * substitutes a timer for the shipped button/zone/electricity rules. */
import {damagePlayer} from './pickups.js';
import {nativeMultiply as mul,nativeAdd as add,nativeDivide as div} from './native-float.js';
const f=Math.fround,DEG=180/Math.PI,norm=x=>((x%360)+360)%360;
const BEAMS=['boss_elect1','boss_elect2','boss_elect3','boss_elect4'];
// Original particle/shield/shield.msh header+36, read by004964a0.
export const NATIVE_SHIELD_BOUNDS={min:[-124.63145446777344,-.00001626806079002563,-124.63145446777344],max:[124.63145446777344,175.88177490234375,124.63145446777344]};
export class NativeShieldBoss {
  constructor(owner,{particleActive,enableParticle,playObject,enableZone,shieldBounds=NATIVE_SHIELD_BOUNDS,sharedRandom,bossShotAnchors,spawnEffect,sparkParticles,particleLive,shieldParticles,sounds}={}){
    this.owner=owner;Object.assign(this,{particleActive,enableParticle,playObject,enableZone,shieldBounds,sharedRandom,bossShotAnchors,spawnEffect,sparkParticles,particleLive,shieldParticles,sounds});
    this.charge=160;this.draining=false;this.drainStep=0;this.buttonLatch=true;this.zoneLatch=true;this.maximum=2700;
    for(const a of owner.enemies.actors)if(a.specialType===4){
      a.shieldVulnerableTicks=-1;a.shieldHandle=null;a.shieldSparkHandle=null;a.shieldRayActive=false;a.shieldRecoveries=4;
      a.bossInertia=({1:f(.992),2:f(.99),4:f(.98)})[owner.difficulty]??Number(a.config.inertia??0);
      this.startHum(a,0);
    }
  }
  snapshot(){return {charge:this.charge,draining:this.draining,drainStep:this.drainStep,buttonLatch:this.buttonLatch,zoneLatch:this.zoneLatch};}
  restore(s){Object.assign(this,s);}
  pending(name){this.owner.pending.add(name);}
  enableBeams(){if(!this.enableParticle){this.pending('boss4 named emitter enable');return;}for(const name of BEAMS)this.enableParticle(name);}
  /** Caller executes this after common AI decisions, before state dispatch. */
  contact(a,tick){const o=this.owner,p=o.player;if(this.charge<320||a.shieldVulnerableTicks>=2||p.enemyContactUntil>tick)return;
    const b=typeof this.shieldBounds==='function'?this.shieldBounds():this.shieldBounds;
    if(!b){this.pending('boss4 shield mesh bounds');return;}
    const min=b.min,max=b.max,radius=Math.hypot(min[0]-max[0],min[1]-max[1],min[2]-max[2])*.4;
    if(Math.hypot(p.position.x-a.position.x,p.position.y-a.position.y,p.position.z-a.position.z)>=radius)return;
    const applied=damagePlayer(p,a.attackPower,{tick,direction:a.yawIndex<<3});p.enemyContactUntil=tick+260;
    //40b420 leaves this descriptor's flags uninitialized. Default red remains
    //a documented presentation residual until that caller's stack is captured.
    this.spawnEffect?.({classId:24,param1:16,flags:0},tick);
    a.state=1;a.cooldown=64;o.enemies.transition(a,0);o.emit('boss-shield-contact',a,{applied,particles:[0x18],particleParam1:16});
  }
  /** 0041cf40: retreat while draining, then freeze the frame during vulnerability. */
  state(a,tick){const o=this.owner,count=a.model.motions[a.motion]?.frameCount||1;
    if(a.state===0x23){if(a.animationSlot===4&&a.frame>=count-1){this.enableBeams();a.state=0x22;if(--a.shieldRecoveries===0)a.state=8;}return true;}
    if(a.state!==0x22)return false;
    a.attackPower=0;const p=o.player.position,desired=f(norm(Math.atan2(a.position.x-p.x,(a.position.z-p.z)*o.coordinateZ)*DEG+360));
    let turn=f(norm(Math.abs(desired-a.yawDegrees))),speed=f(this.charge*2/this.maximum);
    if(this.charge===0&&a.shieldVulnerableTicks===-1)a.shieldVulnerableTicks=240;
    if(speed===0)turn=0;
    if(a.shieldVulnerableTicks>0){a.shieldVulnerableTicks--;if(!(tick&3)){a.frame--;a.sourceFrame--;}}
    if(a.shieldVulnerableTicks===1){this.enableBeams();a.attackPower=o.attackPower;}
    if(speed<turn){speed=f(1/turn);turn=f(speed*turn);}
    let direction=a.yawDegrees<desired?1:a.yawDegrees>desired?-1:0;
    if(360-Math.abs(a.yawDegrees-desired)<Math.abs(a.yawDegrees-desired))direction=-direction;
    a.yawDegrees=f(a.yawDegrees+direction*turn);const radians=norm(a.yawDegrees)/DEG;
    a.position.x=f(a.position.x+f(f(Math.sin(radians)*speed)*.5));
    a.position.z=f(a.position.z+Math.cos(radians)*speed*.5*o.coordinateZ);
    a.yawDegrees=f(norm(a.yawDegrees));a.yawIndex=Math.trunc(a.yawDegrees*8192/360)&8191;return true;
  }
  /**0041cb10 runs after movement/animation, preserving the one-tick gate delay. */
  post(a,tick){if([8,0x48].includes(a.state))return;const o=this.owner;
    if(this.sharedRandom){if(this.sharedRandom.next()/4294967296*10000<20)o.emit('boss-random-sound',a,{sound:`charact_b4_r${Math.trunc(this.sharedRandom.next()/4294967296*3)+1}`,soundPosition:null});}
    else this.pending('boss4 shared visual/audio random stream');
    if(a.state===0x23)return;
    o.winLock=false;
    if(a.state===0x22){this.charge=f(this.charge-this.drainStep);this.draining=true;if(this.charge<=160)this.charge=0;}
    else if(!this.draining){this.charge=f(this.charge+1);
      if(this.charge===760&&!this.buttonLatch){if(this.playObject){this.playObject('button',0,40);this.buttonLatch=true;}else this.pending('boss4 button animation');}
      if(this.charge>=800&&!this.zoneLatch){if(this.enableZone){this.enableZone('zone_term');this.zoneLatch=true;}else this.pending('boss4 button zone enable');}
    }else this.charge=f(this.charge-this.maximum*.008888888888888889);
    const active=this.particleActive?.('boss_elect1');if(active===undefined){this.pending('boss4 named emitter active query');return;}
    if(!active){if(a.state!==0x22){a.state=0x22;this.drainStep=Math.max(1,f(f(this.charge-160+1)*f(.0021739129442721605)));this.buttonLatch=false;this.zoneLatch=false;
      if(a.shieldSparkHandle!==null&&a.shieldSparkHandle!==undefined)this.sparkParticles?.remove(a.shieldSparkHandle,true);a.shieldSparkHandle=null;
      o.emit('boss-shield-disconnected',a,{particlesRemoved:[0x16]});}}
    else{if(a.state===0x22){this.draining=false;this.charge=160;a.shieldVulnerableTicks=-1;o.direct(a,0,1);}
      const origin=this.bossShotAnchors?.(a,0)?.[0];o.emit('boss-electricity-anchor',a,{emitterNames:BEAMS,origin});this.updateSparks(a,origin);}
    this.updateCharge(a,tick);
    if(o.player.health<1&&a.state===2){a.shieldVulnerableTicks=-1;o.direct(a,0,1);}
  }
  /**41c930 updates all four live beam targets before the persistent sparks. */
  updateSparks(a,origin){if(!this.sparkParticles)return;if(!this.particleLive){this.pending('boss4 live named beam query');return;}if(!BEAMS.every(name=>this.particleLive(name)))return;if(!origin){this.pending('boss4 spark anchor');return;}
    if(a.shieldSparkHandle===null||a.shieldSparkHandle===undefined)a.shieldSparkHandle=this.sparkParticles.spawnEmitter({classId:16,position:[0,0,0],min:[0,0,0],max:[0,0,0],param1:0,param2:0,flags:0});
    this.sparkParticles.updateEmitter(a.shieldSparkHandle,{position:[f(origin.x),f(origin.y),f(origin.z*this.owner.coordinateZ)],flags:0});
  }
  /**41d470 starts the looping charact/b4_shild voice at the boss (near1204 = 0x44968000,
   * far2048) and keeps its handle at +0x2b0 for the whole scene. */
  startHum(a,tick){this.sounds?.play('charact/b4_shild',tick,{id:`boss4-shield:${a.index}`,position:a.position,near:1204,far:2048});}
  /**41c56d-41c64a: r=trunc(charge)/2700 clamped to [0,1]; position with
   * near1024/far2048, volume (r*.29+.7)*min(1,r*10), pitch r*.1+1. */
  updateHum(a,charge,tick){const sounds=this.sounds;if(!sounds)return;const id=`boss4-shield:${a.index}`;
    if(!sounds.active.has(id))this.startHum(a,tick);
    let r=div(charge,this.maximum);if(r<0)r=0;if(r>1)r=1;
    const fade=r<.1?mul(r,10):1;
    sounds.move(id,a.position,tick,{near:1024,far:2048});
    sounds.volume(id,f(add(mul(r,.29),.7)*fade),tick);
    sounds.pitch(id,add(mul(r,.1),1),tick);
  }
  updateCharge(a,tick){const o=this.owner;if(this.shieldParticles){if(a.shieldHandle===null||a.shieldHandle===undefined)a.shieldHandle=this.shieldParticles.spawnEmitter({classId:26,position:[0,0,0],param1:0,param2:0});if(!this.shieldParticles.groups.has(a.shieldHandle))return;}let charge=Math.trunc(this.charge);
    this.updateHum(a,charge,tick);
    if(charge>this.maximum&&!this.draining){charge=this.maximum;this.charge=this.maximum;this.draining=true;o.direct(a,6,a.state);
      if(!a.shieldRayActive){a.shieldRayActive=true;a.shieldVulnerableTicks=-1;o.emit('boss-electricity-fire',a,{particles:[10],parameters:[32,0,1,400,0xff00ff,1],origin:this.bossShotAnchors?.(a,1)?.[0],target:{...o.player.position}});}}
    if(charge<=this.maximum-1800&&this.draining&&a.shieldRayActive){a.shieldRayActive=false;o.player.enemyContactUntil=tick+260;const removeBeam=o.player.health>0;
      const applied=damagePlayer(o.player,a.attackPower,{tick,direction:a.yawIndex<<3});o.emit('boss-electricity-hit',a,{applied,removeBeam});}
    if(charge<161&&this.draining&&charge!==0){this.charge=160;this.draining=false;charge=160;o.direct(a,0,a.state);}
    this.shieldParticles?.updateEmitter(a.shieldHandle,{position:[f(a.position.x),f(a.position.y),f(a.position.z*o.coordinateZ)],param1:charge});o.emit('boss-shield-charge',a,{charge,maximum:this.maximum,particles:[0x1a]});
  }
}
