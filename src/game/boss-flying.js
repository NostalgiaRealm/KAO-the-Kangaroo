/** Boss3 phase controller: 0041ea20..004203c0. The four ordered crossing
 * volumes and vertical motion are native gameplay, not animation heuristics. */
import {playerIntersectsActor} from './combat.js';
import {damagePlayer} from './pickups.js';
import {nativeFlyingDebrisDescriptor} from './boss-particles.js';
import {nativeFlyingBeamTarget} from './flying-boss-floor.js';
import {nativeMultiply as mul,nativeAdd as add} from './native-float.js';
const f=Math.fround,DEG=180/Math.PI,TAU=2*Math.PI,norm=x=>((x%360)+360)%360;
// 4a56a0 initializes the lookup table before the runtime switches to PC24.
// Cosine is the table's quarter-turn offset, not a separate Math.cos call.
const sine=q=>!(q&2047)?[0,1,0,-1][(q>>>11)&3]:f(Math.sin((q&8191)*.0007669904152862728));
/** 41ea20 stores the rotated volume origin before 407a60 subtracts it from
 * the player. 466840 rounds each product and sum at runtime PC24 precision. */
export function nativeFlyingCrossingGeometry(position,player,yawIndex,offset,coordinateZ=1){
  const yaw=(yawIndex+4096)&8191,origin=[f(position.x+f(offset*sine(yaw))),position.y,f(position.z*coordinateZ+f(offset*sine(yaw+2048)))];
  const yawDegrees=f(f((yawIndex*8+32768)/65536)*360),units=Math.trunc(f(f(yawDegrees*65535)*(1/360)))&65535,index=units>>>3;
  const x=f(player.x-origin[0]),y=f(player.y-origin[1]),z=f(player.z*coordinateZ-origin[2]),s=sine(index),c=sine(index+2048);
  return {origin,yawDegrees,local:[f(f(x*c)+f(z*s)),y,f(f(z*c)-f(x*s))]};
}
export class NativeFlyingBoss {
  constructor(owner,{sharedRandom,beamFloorAt,fallFloorAt,electricityCollision=false,previousFlyingAttackDelay=2000,bossShotAnchors}={}){this.owner=owner;this.sharedRandom=sharedRandom;this.beamFloorAt=beamFloorAt;this.fallFloorAt=fallFloorAt;this.electricityCollision=electricityCollision;this.bossShotAnchors=bossShotAnchors;
    this.crossStage=0;this.returning=false;this.returnAnimation=false;this.beamActive=false;this.beamTarget=null;this.dustActive=false;
    this.attackDelay=({1:3000,2:2000,4:1500})[owner.difficulty]??previousFlyingAttackDelay;
    for(const a of owner.enemies.actors)if(a.specialType===3)Object.assign(a,{flyTimer:-1,flyDiveTick:-1,flyCrossTicks:-1,flyAge:-1,pitchIndex:0});}
  snapshot(){return {crossStage:this.crossStage,returning:this.returning,returnAnimation:this.returnAnimation,beamActive:this.beamActive,beamTarget:this.beamTarget?{...this.beamTarget}:null,dustActive:this.dustActive};}
  restore(s){Object.assign(this,s);this.beamTarget=s.beamTarget?{...s.beamTarget}:null;}
  rotated(a,z){const angle=((a.yawIndex+4096)&8191)*TAU/8192;return {x:f(z*f(Math.sin(angle))),y:0,z:f(z*f(Math.cos(angle)))*this.owner.coordinateZ};}
  /**0041ea20 uses positive model yaw in both the origin and point transforms. */
  crossingContains(a,z){const [x,y,dz]=nativeFlyingCrossingGeometry(a.position,this.owner.player.position,a.yawIndex,z,this.owner.coordinateZ).local;
    return x>=-48&&x<=48&&y>=-1024&&y<=1024&&dz>=-48&&dz<=48;}
  crossing(a){const o=this.owner;if(this.crossStage===0){if(a.flyCrossTicks!==0)return false;
      if(this.crossingContains(a,-96)){this.crossStage=1;a.flyCrossTicks=70;}}
    if(this.crossStage===1&&this.crossingContains(a,0))this.crossStage=2;
    if(this.crossStage===2&&this.crossingContains(a,72))this.crossStage=3;
    if(this.crossStage===3&&a.flyCrossTicks>0&&this.crossingContains(a,96)){
      if(!this.fallFloorAt){o.pending.add('boss3 fall floor query flags1');return false;}
      const floor=this.fallFloorAt(a.position,a);
      o.direct(a,2,0x27);a.flyTimer=0;a.flyFloor=f((Number.isFinite(floor)?floor:a.position.y)+8);a.attackPower=0;this.crossStage=0;
      o.effects?.impact(a,{scale:1.5,params:[20,200,400,64]});o.emit('boss-fall-start',a,{particles:[0x2e],parameters:[1.5,20,200,400,64]});return true;}return false;}
  cloud(a){const o=this.owner,hidden=[0x27,0x28,0x30].includes(a.state);let alpha=255,offset=-12;
    if(a.state===0x29){const speed=a.speeds[4],threshold=128/speed;if(a.flyTimer<threshold){offset=f(-76+speed*a.flyTimer*.5);alpha=Math.trunc(a.flyTimer/threshold*255);}}
    a.attackPower=hidden||a.state===0x29?0:20;
    const anchor=this.bossShotAnchors?.(a,0)?.[0];o.emit('boss-cloud',a,{visible:!hidden,anchor,anchorYOffset:offset,alpha,modelName:'chmurka'});
  }
  post(a,tick){if([8,0x48].includes(a.state))return;const o=this.owner,p=o.player;
    if(a.state!==0x30)o.winLock=false;this.cloud(a);
    if(![3,5,2].includes(a.motion)&&!(p.enemyContactUntil>tick)&&playerIntersectsActor(p,a,32,o.coordinateZ)){
      p.enemyContactUntil=tick+260;const applied=damagePlayer(p,30,{tick,direction:a.yawIndex<<3});o.emit('boss-flying-contact',a,{applied});}
    // Decorative debris consumes the shared native RNG even when a phase
    // prevents emission. Its particle class collision is owned by the runtime.
    if(this.sharedRandom){const record=nativeFlyingDebrisDescriptor(a,this.sharedRandom,{difficulty:o.difficulty,coordinateZ:o.coordinateZ});if(record){o.spawnParticle?.(record);o.emit('boss-debris',a,{particles:[47],descriptor:record});}}
    else o.pending.add('boss3 shared particle random stream');
    if([0x26,0x27,0x28,0x29,0x30].includes(a.state))return;
    if(a.flyCrossTicks<1){this.crossStage=0;a.flyCrossTicks=0;}else a.flyCrossTicks--;
    if(!this.crossing(a)){a.flyTimer++;a.flyAge++;if(a.flyTimer>this.attackDelay){o.direct(a,1,0x26);a.flyDiveTick=0;a.flyDiveOrigin={...a.position};
        this.beamActive=false;this.beamTarget=null;this.returning=false;this.dustActive=true;o.effects?.startRain(a);o.emit('boss-dive-start',a,{particles:[0],parameters:[128,0xc8c8f0,1]});}}
  }
  state(a,tick){const o=this.owner,count=a.model.motions[a.motion]?.frameCount||1;
    if(a.state===0x26){this.dive(a,tick);return true;}
    if(a.state===0x27){a.flyTimer++;if(a.position.y>a.flyFloor)a.position.y=add(a.position.y,-mul(a.flyTimer,.3333333333333333)); //4200e9: PC24 FMUL double then FSUBP
      else{a.flyTimer=0;o.direct(a,3,0x28);o.effects?.impact(a,{scale:.5,params:[25,128,512,8]});o.emit('boss-fall-impact',a,{particles:[0x2e],parameters:[.5,25,128,512,8],sound:'charact_100tonz',soundPosition:{...a.position},soundNear:2048,soundFar:4000});}return true;}
    if(a.state===0x28||a.state===0x30){if(a.frame>=count-1){if(a.animationSlot!==3){const d=this.rotated(a,-64);a.position.x=f(a.position.x+d.x);a.position.z=f(a.position.z+d.z);}
      o.direct(a,4,0x29);a.flyTimer=0;}return true;}
    if(a.state===0x29){a.flyTimer++;const speed=a.speeds[4];if(a.position.y<292&&a.flyTimer>128/speed)a.position.y=f(a.position.y+speed*.5);
      if(a.position.y>=292){o.direct(a,0,1);a.flyTimer=0;a.attackPower=o.attackPower;}return true;}return false;
  }
  dive(a,tick){const o=this.owner,previousPosition={...a.position};let phase=++a.flyDiveTick,dip,bank;
    if(phase<=300){dip=f(phase*f(.0033333334140479565));bank=dip>=.5?f(dip-1):-dip;}else{dip=1;bank=0;}
    if(o.player.enemyContactUntil>tick&&phase<500&&!this.beamActive&&phase>300){phase=a.flyDiveTick=500;this.returning=true;}
    if(phase>800){this.returnAnimation=false;a.flyTimer=0;a.state=1;a.motion=a.motions[0];a.animationSlot=0;
      this.beamActive=false;this.beamTarget=null;this.dustActive=false;o.effects?.stopRain();o.emit('boss-dive-end',a,{particlesRemoved:[10,0]});return;}
    if(phase>500){dip=f(1-(phase-500)*f(.0033333334140479565));bank=dip>.5?f(1-dip):dip;
      if(!this.returnAnimation){o.direct(a,0,a.state);this.returnAnimation=true;}this.returning=true;}
    dip=Math.max(0,Math.min(1,dip));
    const p=this.returning?{x:a.path[0][0],y:a.path[0][1],z:a.path[0][2]}:o.player.position,prior=o.enemies.previousPlayerPosition||o.player.position;
    const distance=-Math.hypot(a.position.x-p.x,a.position.y-p.y,a.position.z-p.z),advance=Number(a.config['trace denis in advance']??0);
    const targetX=f((prior.x-p.x)*advance*distance+p.x),targetZ=f((prior.z-p.z)*advance*distance+p.z);
    const desired=f(norm(Math.atan2(targetX-a.position.x,(targetZ-a.position.z)*o.coordinateZ)*DEG+360));
    const original=a.speeds[1];let speed=original,turn=f(norm(Math.abs(desired-a.yawDegrees)));
    if(original>=.01){if(original*.5<turn){speed=f(original*.5/turn);turn=f(turn*speed);}}else if(turn>1)turn=1;
    speed=Math.max(speed,original*.5);
    if(Math.hypot(a.position.x-o.player.position.x,a.position.z-o.player.position.z)<32&&Math.abs(a.position.y-o.player.position.y)<512)turn=0;
    let direction=a.yawDegrees<desired?1:a.yawDegrees>desired?-1:0;if(360-Math.abs(a.yawDegrees-desired)<Math.abs(a.yawDegrees-desired))direction=-direction;
    a.yawDegrees=f(a.yawDegrees+turn*direction);const radians=norm(a.yawDegrees)/DEG;
    a.position.x=f(a.position.x+f(f(Math.sin(radians)*speed)*.5));a.position.z=f(a.position.z+Math.cos(radians)*speed*.5*o.coordinateZ);
    a.position.y=f(a.flyDiveOrigin.y-Math.sin(dip*1.5700000000000003)*128);a.yawDegrees=f(norm(a.yawDegrees));a.yawIndex=Math.trunc(a.yawDegrees*8192/360)&8191;
    a.pitchIndex=Math.trunc(Math.sin(bank*1.5700000000000003)*1024);
    const beam=phase%48<32&&!this.returning;
    if(beam){const {target,missing}=nativeFlyingBeamTarget(a.position,o.player.position,{previousTarget:this.beamActive?this.beamTarget:null,random:this.sharedRandom,
        floorAt:this.beamFloorAt?(position=>this.beamFloorAt(position,a)):undefined,coordinateZ:o.coordinateZ});
      if(missing)o.pending.add(missing==='random'?'boss3 shared particle random stream':'boss3 electricity floor endpoint');
      if(target)this.beamTarget={...target};
      o.emit('boss-flying-beam',a,{active:true,origin:{...a.position},target,parameters:[16,0,2,400,0xffa000,0]});
    }else{if(this.beamActive)o.emit('boss-flying-beam',a,{active:false});this.beamTarget=null;}
    o.effects?.updateRain(a,previousPosition);this.beamActive=beam;if(beam&&!this.electricityCollision)o.pending.add('boss3 class10 electricity collision');
  }
}
