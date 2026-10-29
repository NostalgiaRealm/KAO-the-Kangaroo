/** Native ordinary-enemy records and patrol/death lifecycle. References:
 * 0040d160 loader,0040e5f0 reset,0040c800 dispatch,0040b420 animation/lifecycle,
 * 004099c0 patrol,004a3260/004a33c0/004a3520 path interpolation.
 * Boss handlers and collision avoidance require additional source adapters. */
import { playerIntersectsActor } from './combat.js';
import { damagePlayer } from './pickups.js';
import {nativeEnemyParticleDescriptor,nativePlayerHurtParticleDescriptor} from './enemy-particles.js';
import {applyNativeEnemyFloor} from './enemy-floor.js';
import {nativeEnemyColor} from './enemy-color.js';
const f=Math.fround,TAU=2*Math.PI,DEG=180/Math.PI;
const vector=a=>({x:f(a[0]),y:f(a[1]),z:f(a[2])});
const get=(map,id)=>map instanceof Map?map.get(id):map?.[id];
const key=s=>s.toLowerCase().replace(/\s+/g,' ').trim();
const norm=d=>((d%360)+360)%360;
export function parseEnemyDefinition(text){const out={};for(let line of text.split(/\r?\n/)){
  line=line.replace(/\/\/.*$/,'').replace(/;.*$/,'');const m=line.match(/^\s*([^=]+)=\s*(.*?)\s*$/);if(!m)continue;
  out[key(m[1])]=/^-?(?:\d+\.?\d*|\.\d+)$/.test(m[2])?Number(m[2]):m[2];}return out;}
/** Enemy AI uses a different RNG from pickups. The range-dependent result is
 * fed back into the stream (0040e5f0,0040b420); do not substitute Math.random. */
export class EnemyRandom {constructor(seed=0x8c016377){this.state=seed>>>0;}range(count){
  const product=Math.imul(this.state,0xbb40e64e)>>>0,result=Math.trunc((product>>>16)*count/65536);
  this.state=(product+result+7)>>>0;return result;}}
// The native Direct3D gameplay capture uses x87 24-bit arithmetic. Round each
// basic operation, including Hermite intermediates, rather than just stores.
// See enemy-precision-replay.json: PC53 changes patrol threshold crossings.
const distanceXZ=(a,b)=>{const x=f(a[0]-b[0]),z=f(a[2]-b[2]);return f(Math.sqrt(f(f(x*x)+f(z*z))));};
/**40c800 bypasses fog-distance culling when denis.enable is zero. */
export function nativeEnemyWithinUpdateRange(position,playerPosition,{culling=false,farClip=Infinity,playerEnabled=true}={}) {
  if(!culling||!playerEnabled)return true;
  const x=f(position.x-playerPosition.x),z=f(position.z-playerPosition.z);
  return f(Math.sqrt(f(f(x*x)+f(z*z))))<=f(f(farClip)*f(1.3));
}
export function sampleEnemyPath(path,index,t){const n=path.length;if(!n)return null;index=((index%n)+n)%n;
  const a=path[index],b=path[(index+1)%n],prev=path[(index+n-1)%n],next=path[(index+2)%n];
  if(!t)return [...a];const t2=f(t*t),t3=f(t2*t),twice=f(t3+t3),thrice=f(t2*3);
  const h0=f(f(twice-thrice)+1),h1=f(thrice-twice),h2=f(t3-t2),h3=f(f(t3-f(t2+t2))+t);
  return a.map((v,i)=>{const start=f(f(f(v-prev[i])+f(b[i]-v))*.5),end=f(f(f(b[i]-v)+f(next[i]-b[i]))*.5);
    return f(f(f(f(h3*start)+f(h2*end))+f(h1*b[i]))+f(h0*v));});}
/** Native00513bd4/d8/dc: process globals, only40c800 writes them. */
export function createEnemyHistory(){return{previousPlayerPosition:{x:0,y:0,z:0}};}
export class NativeEnemies {
  constructor(placements,{models,definitions,coordinateZ=1,difficulty=2,floorAt,patrolBlocked,chaseBlocked,traceRay,visibilityFloor,canSeePlayer,spawnParticle,history,random=new EnemyRandom()}={}){
    this.spawnParticle=spawnParticle;this.coordinateZ=coordinateZ===-1?-1:1;this.difficulty=difficulty;this.floorAt=floorAt;this.patrolBlocked=patrolBlocked;
    this.canSeePlayer=canSeePlayer;this.chaseBlocked=chaseBlocked;this.traceRay=traceRay;this.visibilityFloor=visibilityFloor;this.history=history||createEnemyHistory();this.random=random;this.events=[];this.tick=0;this.actors=[];this.pending=new Set();
    for(const placement of placements){if(!placement.enabledWin||(placement.flags&255)||placement.id==='none')continue;
      const model=get(models,placement.id),text=get(definitions,placement.id);if(!model||!text){this.pending.add(`missing enemy assets: ${placement.id}`);continue;}
      const config=typeof text==='string'?parseEnemyDefinition(text):text;
      const motionFor=value=>typeof value==='number'?value:model.motions.findIndex(m=>m.name.toLowerCase()===String(value).toLowerCase());
      const names=['walk','attack','attack failed','rand1','rand2','rand3','attack1','death'];
      const motions=names.map(n=>motionFor(config[`anim ${n}`]??-1));
      const actor={index:this.actors.length,sourceIndex:placements.indexOf(placement),id:placement.id,name:placement.enemyname,placement,model,config,motions,
        //40d160 reads death speed as "Anim of death speed" and never reads a
        //death interpolation: +0xc0 keeps its constant8 (40d6a0).
        speeds:names.map(n=>Number(config[n==='death'?'anim of death speed':`anim ${n} speed`]??0)),interpolation:names.map(n=>n==='death'?8:Number(config[`anim ${n} interpolation`]??8)),
        //"Enemy height"/"Enemy radius" (+0x2d8/+0x2dc) default to80/16.
        collisionHeight:f(Number(config['enemy height']??80)),collisionRadius:f(Number(config['enemy radius']??16)),
        enemyType:Number(config.enemytype??0),specialType:Number(config.boss??0),destroyable:Number(config.destroyable??0),useGravity:!!config.usegravity,
        useCollisions:config['use collisions']!==0,attackPower:Number(config['enemy attack power']??0),path:placement.path.map(a=>a.map(f)),
        center:vector(placement.position),range:placement.range,attackRange:Number(config['enemy attack range']??0),alternativeRange:Number(config['enemy alternative range']??0),
        attackCooldown:Math.trunc(Number(config['time beetwen attacks']??0)*.25),secondaryCooldown:Number(config['time to next attack1']??0),randomProbability:Math.trunc(Number(config['anim rand probability']??0)*1.5)};
      this.actors.push(actor);this.resetActor(actor);this.animationStep(actor,0);
    }
    this.initial=this.snapshot();
  }
  get previousPlayerPosition(){return this.history.previousPlayerPosition;}
  set previousPlayerPosition(value){this.history.previousPlayerPosition=value;}
  resetActor(a){Object.assign(a,{position:vector(a.path[0]||a.placement.position),yawDegrees:a.placement.angle,yawIndex:0,state:1,flags:(a.placement.difficultyMask&this.difficulty)?3:0,
    alpha:(a.placement.difficultyMask&this.difficulty)?255:0,health:100,scale:1,motion:a.motions[0],sourceMotion:a.motions[0],frame:0,sourceFrame:0,
    animationSlot:0,sourceSlot:0,blendFrames:0,blendProgress:0,speed:a.speeds[0],speedDelta:0,cooldown:0,contactCooldown:0,
    pathIndex:0,pathFraction:0,pathDirection:1,pathBlockedTicks:2,clock:this.random.range(1000),bobScale:1,randomReady:false,noRespawn:false,avoidTicks:0,avoidAngle:0,chaseBlockedTicks:0});a.color=nativeEnemyColor(a.config.randomcolor,this.random);}
  reset(){this.restore(this.initial,{mode:'native-world',reset:true});this.tick=0;}
  snapshot(){const omit=new Set(['model','config','placement','path','motions','speeds','interpolation']);return {tick:this.tick,randomState:this.random.state,previousPlayerPosition:structuredClone(this.previousPlayerPosition),
    actors:this.actors.map(a=>structuredClone(Object.fromEntries(Object.entries(a).filter(([k])=>!omit.has(k)))))};}
  restore(snapshot,{mode='replay',reset=false}={}){this.tick=snapshot.tick;if(mode==='replay'||reset)this.random.state=snapshot.randomState;if(mode==='replay')this.previousPlayerPosition=structuredClone(snapshot.previousPlayerPosition);for(let i=0;i<this.actors.length;i++){const a=this.actors[i];Object.assign(a,structuredClone(snapshot.actors[i]));if(mode==='native-world'&&a.specialType===4){a.shieldHandle=null;a.shieldSparkHandle=null;}}}
  transition(a,slot,frame=0){if(a.motions[slot]<0){this.pending.add(`missing motion ${a.id}:${slot}`);return;}
    a.pendingMotion={slot,frame};}
  animationStep(a,subtick){
    if(!subtick&&a.pendingMotion){const {slot,frame}=a.pendingMotion;a.pendingMotion=null;a.motion=a.motions[slot];a.animationSlot=slot;a.frame=frame;}
    if(a.sourceSlot!==a.animationSlot&&!a.blendFrames){a.blendFrames=a.interpolation[a.animationSlot];a.blendProgress=0;
      a.speedDelta=a.blendFrames?(a.speeds[a.animationSlot]-a.speeds[a.sourceSlot])/a.blendFrames:0;a.speed=a.blendFrames?a.speeds[a.sourceSlot]:a.speeds[a.animationSlot];}
    if(!subtick){a.blendProgress++;a.speed=f(a.speed+a.speedDelta);if(a.blendProgress>=a.blendFrames){a.blendFrames=0;a.blendProgress=0;a.sourceMotion=a.motion;a.sourceSlot=a.animationSlot;}}
    const count=a.model.motions[a.motion]?.frameCount||1;if(!a.blendFrames)a.frame%=count;
    const quarter=subtick*.25;
    a.visualState=a.blendFrames?{sourceAnimation:a.model.motions[a.sourceMotion]?.name,targetAnimation:a.model.motions[a.motion]?.name,
      sourceFrame:a.sourceFrame%(a.model.motions[a.sourceMotion]?.frameCount||1)+quarter,targetFrame:a.frame%count+quarter,blend:(a.blendProgress+quarter)/a.blendFrames}:
      {sourceAnimation:a.model.motions[a.motion]?.name,targetAnimation:a.model.motions[a.motion]?.name,sourceFrame:a.frame,targetFrame:(a.frame+1)%count,blend:quarter};
    a.visualState.source=a.visualState.sourceAnimation;a.visualState.target=a.visualState.targetAnimation;
    a.rotationY=this.coordinateZ===-1?-(a.yawIndex*8+32768)*TAU/65536:(a.yawIndex*8+32768)*TAU/65536;
  }
  patrol(a,subtick=0){let speed=a.state===3?0:a.speed;
    let target=sampleEnemyPath(a.path,a.pathIndex,a.pathFraction);if(!target)return;
    target[1]=a.position.y; //004a3d20 only replaces X/Z when approaching the path.
    if(distanceXZ(target,[a.position.x,a.position.y,a.position.z])<4){
      const square=f(speed*speed),desired=f(Math.sqrt(f(f(square+square)+square)));if(desired<.001)target=[a.position.x,a.position.y,a.position.z];
      else if(a.path.length>1){let distance=0,last=[a.position.x,a.position.y,a.position.z],steps=0;
        do{a.pathFraction=f(a.pathFraction+f(.0025)*a.pathDirection);
          if(a.pathFraction<=0&&a.pathDirection<0){a.pathIndex=(a.pathIndex+a.path.length-1)%a.path.length;a.pathFraction=f(a.pathFraction+1);}
          if(a.pathFraction>=1&&a.pathDirection>0){a.pathIndex=(a.pathIndex+1)%a.path.length;a.pathFraction=0;}
          target=sampleEnemyPath(a.path,a.pathIndex,a.pathFraction);distance=f(distance+distanceXZ(target,last));last=target;
        }while(distance<=desired&&++steps<100000);
        if(steps>=100000)this.pending.add('degenerate patrol path');}
    }
    if(!a.useGravity)a.position.y=f(target[1]);
    const degrees=f(f(Math.atan2(f(target[0]-a.position.x),f(target[2]-a.position.z)*this.coordinateZ)*DEG)+360);
    const desired=f(degrees-Math.trunc(f(degrees*(1/360)))*360);
    let turn=f(Math.abs(desired-a.yawDegrees));
    if(speed>=.01){if(2*speed<turn&&a.config['slow down turning']!==0){speed=f(2/turn);turn=f(turn*speed);}}else turn=0;
    let direction=a.yawDegrees<desired?1:a.yawDegrees>desired?-1:0;if(360-Math.abs(a.yawDegrees-desired)<Math.abs(a.yawDegrees-desired))direction=-direction;
    const yawDegrees=f(a.yawDegrees+turn*direction);
    const angle=f(yawDegrees*(Math.PI/180)),scale=f(speed*.5),dx=f(scale*Math.sin(angle)),dz=f(scale*Math.cos(angle))*this.coordinateZ;
    //4099c0 decrements the reset/reversal grace on every call, but only
    //queries on quarter zero. A blocked step leaves the stored yaw intact.
    if(a.pathBlockedTicks)a.pathBlockedTicks--;
    else if(!subtick&&a.useCollisions&&this.patrolBlocked?.({x:f(a.position.x+dx*16),y:f(a.position.y+45),z:f(a.position.z+dz*16)},a)){
      a.pathBlockedTicks=300;a.pathDirection=-a.pathDirection;return;}
    a.position.x=f(a.position.x+dx);a.position.z=f(a.position.z+dz);a.yawDegrees=yawDegrees;a.yawIndex=Math.trunc(f(norm(a.yawDegrees)*(8192/360)))&8191;
  }
  /** 0040f180: zone enable tests the current spline sample, not actor position. */
  enableInZone(zone,enabled){for(const a of this.actors){const p=sampleEnemyPath(a.path,a.pathIndex,a.pathFraction);if(p&&p.every((v,i)=>v>=zone.min[i]&&v<=zone.max[i]))a.flags=enabled?a.flags&~32:a.flags|32;}}
  /** Character script handlers0043e8a0..0043ea30. Player c_denis is owned by
   * the scene adapter. Native bEnable/vHurt(enemy) report unimplemented errors. */
  resolve(command){
    const object=String(command.object||'').toLowerCase();if(!object.startsWith('c_'))return;
    const a=this.actors.find(actor=>actor.name.toLowerCase()===object.slice(2));if(!a)return;
    const method=command.method.toLowerCase(),args=command.args||[];
    if(method==='balive')return ()=>a.state!==6&&a.state!==255;
    if(method==='bvisible')return ()=>!!(a.flags&1);
    if(method==='vactivate')return ()=>{if(args[0]){a.flags|=2;a.motion=a.motions[0];a.animationSlot=0;a.frame=0;this.characterParticles?.on(a.index);}else{a.flags&=~2;this.characterParticles?.off(a.index);}return true;};
    if(method==='vvisible')return ()=>{if(args[0]){a.flags|=1;this.characterParticles?.on(a.index);}else{a.flags=0;a.alpha=0;this.characterParticles?.off(a.index);}return true;};
    if(method==='vkill')return ()=>{a.state=5;return true;};
    if(method==='vremove')return ()=>true;
    if(method==='benable'||method==='vhurt')this.pending.add(`native unimplemented c_.${method}`);
  }
  /** 00408000 returns blocked bits for centre/left/right rays. */
  visibilityMask(a,player,height=40,scale=1){
    if(!this.traceRay){if(this.canSeePlayer)return this.canSeePlayer(a,player,height,scale)?0:7;this.pending.add('enemy visibility rays');return 7;}
    const start={...player.position,y:f(player.position.y+height)},base={...a.position,y:f(a.position.y+height)};
    //The lowest chase ray (height20) starts on the floor when the native
    //zero-offset floor query succeeds; the other three heights remain raised.
    if(height<30){const floor=this.visibilityFloor?.(start);if(Number.isFinite(floor))start.y=floor;}
    const theta=((a.yawIndex+4096)*8&65535)*TAU/65536,c=f(Math.cos(theta)),sn=f(Math.sin(theta));
    let mask=0;for(const [i,x] of [0,-32*scale,32*scale].entries()){
      const end={x:f(base.x+x*c),y:base.y,z:f(base.z-x*sn*this.coordinateZ)};if(!this.traceRay(start,end))mask|=1<<i;}
    return mask;
  }
  returnToPath(a){let nearest=Infinity;for(let i=0;i<a.path.length;i++){const p=a.path[i],d=Math.hypot(p[0]-a.position.x,p[1]-a.position.y,p[2]-a.position.z);if(d<nearest){nearest=d;a.pathIndex=i;}}a.pathFraction=0;}
  stateDecisions(a,player,tick){
    const count=a.model.motions[a.motion]?.frameCount||1;
    if(!a.randomReady&&a.state===1)a.randomReady=this.random.range(a.randomProbability)===Math.trunc(a.randomProbability/2);
    if(a.randomProbability>0&&a.state===1&&a.randomReady&&a.enemyType===0&&a.frame%count===0&&
      Math.hypot(a.position.x-a.center.x,a.position.y-a.center.y,a.position.z-a.center.z)>=a.range*2){
      a.randomReady=false;const slots=[3,4,5].filter(i=>a.motions[i]!==-1);if(slots.length){const slot=slots[this.random.range(100)%slots.length];a.state=3;a.cooldown=5;this.transition(a,slot);}}
    if(a.frame+1>=count&&a.state===3&&!a.cooldown){a.state=1;a.cooldown=100;this.transition(a,0);}
    const centerDistance=Math.hypot(a.center.x-player.position.x,a.center.z-player.position.z),distance=Math.hypot(a.position.x-player.position.x,a.position.y-player.position.y,a.position.z-player.position.z);
    if(a.state===1&&!a.cooldown&&a.enemyType===0&&player.health>0&&
      (centerDistance<=a.range*1.2||a.alternativeRange>1)&&!(player.enemyContactUntil>tick)&&Math.abs(a.center.y-player.position.y)<256&&
      (centerDistance<a.range||distance<=a.attackRange*1.2||distance<=a.alternativeRange)&&this.visibilityMask(a,player)===0){
      a.state=2;a.chaseBlockedTicks=0;this.transition(a,1);}
    if(a.enemyType===1&&!a.cooldown){
      if(Math.hypot(a.position.x-player.position.x,a.position.z-player.position.z)>=256||Math.abs(a.position.y-player.position.y)>=128){
        a.state=7;a.cooldown=50;this.transition(a,1);if(this.random.range(100)<10){a.state=1;a.cooldown=this.random.range(150)+100;this.transition(a,0);}}
      else{a.state=1;a.cooldown=200;this.transition(a,0);}}
    if(a.specialType===1&&a.state===4&&a.animationSlot===6)a.collisionRadius=130;
    if(a.frame>=count-1&&a.state===4&&a.animationSlot===6&&!this.bosses?.secondaryFinished(a,tick)){a.state=1;a.cooldown=a.secondaryCooldown;this.transition(a,0);}
  }
  /** Ordinary chase branches of00409dc0. Geometry decisions are supplied by
   * native-shaped callbacks; missing callbacks remain visible in pending. */
  chase(a,player,tick){
    const originalSpeed=a.speed;let speed=originalSpeed;if(a.avoidTicks)a.avoidTicks--;
    const prior=this.previousPlayerPosition||player.position,advance=Number(a.config['trace denis in advance']??.05);
    const distance=Math.hypot(a.position.x-player.position.x,a.position.y-player.position.y,a.position.z-player.position.z);
    const dx=player.position.x-(prior.x-player.position.x)*advance*distance-a.position.x;
    const dz=(player.position.z-(prior.z-player.position.z)*advance*distance-a.position.z)*this.coordinateZ;
    let desired=f(Math.atan2(dx,dz)*DEG),mask=0;
    if(speed>.01){mask=this.visibilityMask(a,player,80-(tick&3)*20,1.1);
      if(180-Math.abs(desired)<6||a.avoidTicks)desired=180;
      let changed=false;
      if((mask&2)&&!(mask&4)){a.avoidTicks=32;a.avoidAngle=Math.trunc(originalSpeed*35);changed=true;}
      if((mask&4)&&!(mask&2)){a.avoidTicks=32;a.avoidAngle=Math.trunc(originalSpeed*-35);changed=true;}
      if(a.avoidTicks)desired+=a.avoidAngle;if(!changed)a.avoidTicks=Math.trunc(a.avoidTicks*.9);}
    desired=f(norm(desired+360));
    let turn=f((1-Number(a.bossInertia??a.config.inertia??0))*norm(Math.abs(desired-a.yawDegrees)));
    if(speed>=.01){if(speed*.5<turn){speed=(1/turn)*speed*.5;turn=f(turn*speed);}}
    else if(turn>1)turn=1;
    speed=Math.max(speed,originalSpeed*.5);
    if(Math.hypot(a.position.x-player.position.x,a.position.z-player.position.z)<16&&Math.abs(a.position.y-player.position.y)<512)turn=0;
    let direction=a.yawDegrees<desired?1:a.yawDegrees>desired?-1:0;if(360-Math.abs(a.yawDegrees-desired)<Math.abs(a.yawDegrees-desired))direction=-direction;
    a.yawDegrees=f(norm(a.yawDegrees+turn*direction));
    const theta=a.yawDegrees/DEG,stepX=f(f(Math.sin(theta)*speed)*.5),stepZ=f(Math.cos(theta)*speed*.5)*this.coordinateZ;
    if(a.useCollisions){
      if(!this.chaseBlocked)this.pending.add('enemy chase geometry');
      const blocked=this.chaseBlocked?.({x:a.position.x+stepX*20,y:a.position.y+45,z:a.position.z+stepZ*20},a)||0;
      if(blocked||Math.abs(player.position.y-a.position.y)>200){
        if(mask!==7&&mask!==6&&blocked!==2&&a.chaseBlockedTicks<61){a.chaseBlockedTicks++;a.yawIndex=Math.trunc(a.yawDegrees*8192/360)&8191;return;}
        a.state=1;a.cooldown=400;this.transition(a,0);this.returnToPath(a);}}
    else a.chaseBlockedTicks=0;
    a.position.x=f(a.position.x+stepX);a.position.z=f(a.position.z+stepZ);
    const fromCenter=Math.hypot(a.position.x-a.center.x,a.position.y-a.center.y,a.position.z-a.center.z);
    const playerCenter=Math.hypot(player.position.x-a.center.x,player.position.z-a.center.z);
    const horizontal=Math.hypot(a.position.x-player.position.x,a.position.z-player.position.z),height=Math.abs(a.position.y-player.position.y);
    if((fromCenter>=a.range*2&&playerCenter>=a.range*2&&a.alternativeRange<1)||(a.config['out of zone attack']===1&&playerCenter>=a.range)){
      if(horizontal>=a.attackRange||height>=128||a.motions[6]===-1){
        if(a.motions[2]===-1){a.state=1;a.cooldown=a.config['out of zone attack']?100:600;this.transition(a,0);}
        else{a.state=3;a.cooldown=0;this.transition(a,2);}this.returnToPath(a);}}
    if(player.health>0&&horizontal<a.attackRange&&height<128&&!(player.enemyContactUntil>tick)&&!a.cooldown&&a.motions[6]!==-1&&a.state!==4&&a.attackPower){
      const angle=norm(Math.atan2(player.position.x-a.position.x,(player.position.z-a.position.z)*this.coordinateZ)*DEG-a.yawIndex/8192*360+360);
      if(angle>310||angle<50){a.state=4;this.transition(a,6);}}
    if(!(player.enemyContactUntil>tick)&&a.attackPower&&playerIntersectsActor(player,a,-16,this.coordinateZ)){
      if(!a.cooldown||a.state===4){const primary=!a.cooldown,secondary=a.state===4;
        if(!primary||!secondary){a.state=1;a.cooldown=primary?a.attackCooldown:a.secondaryCooldown;this.transition(a,0);}
        a.contactCooldown=50;player.enemyContactUntil=tick+260;const applied=damagePlayer(player,a.attackPower,{tick,direction:a.yawIndex<<3});this.bosses?.contactSound(a);
        this.spawnPlayerParticle(player);this.events.push({type:'enemy-contact',actor:a,power:a.attackPower,applied,particles:[8]});if(primary)this.bosses?.afterContact(a);
        //40ab7c and the state4 branch's40ac5a both return to the path.
        this.returnToPath(a);}}
    a.yawIndex=Math.trunc(a.yawDegrees*8192/360)&8191;
  }
  /** 40e5f0 runs this once after every actor and boss/model helper has reset.
   * No dispatcher clock, distance/flag gate, alpha or afterActor pass occurs.
   * Before it, 408570 (40e9dd) puts each gravity-bound, non-flying enemy on the
   * floor below its path sample (the kernel's own probe, 16 units up), so an
   * enemy admitted here chases from the ground. */
  initialize(player,{tick=0}={}){
    if(this.initialized)return this.events;
    this.events=[];
    for(const a of this.actors)if(a.useGravity&&a.enemyType!==1){const y=this.floorAt?.(a.position,a);if(Number.isFinite(y))a.position.y=f(y);}
    for(const a of this.actors)this.stepActor(a,player,tick,0);
    this.initialized=true;this.initial=this.snapshot();return this.events;
  }
  /** Shared 40b420 kernel, also used by the pre-loop reset pass. */
  stepActor(a,player,tick,sub){
  if(!sub&&a.state!==8){a.frame++;a.sourceFrame++;}
  if(a.sourceSlot===a.animationSlot&&!a.blendFrames){a.sourceFrame=a.frame;a.speed=a.speeds[a.animationSlot];}
  //40b420 tests the current unscaled frame bounds before lifecycle dispatch.
  //State6 (glove defeat) can still contact during shrink;5/255 are excluded
  //inside contact. Keep this after frame advance and before scale changes.
  this.contact(player,a,tick,false);
  if(a.specialType&&!this.bosses?.supports(a))this.pending.add(`boss behavior type${a.specialType}`);
  else if([5,6].includes(a.state)){
    a.scale=f(a.scale-.05);if(a.scale<=0){a.scale=0;a.state=255;a.flags&=~1;a.alpha=0;
      a.cooldown=Math.trunc(({1:5,2:3.75,4:2.5,8:2.5}[this.difficulty]??2)*375*2);}
  }else if(a.state===255){
    if(a.noRespawn)a.cooldown++;
    if(a.cooldown<100&&a.scale<1)a.scale=f(a.scale+.01);
    if(a.cooldown===0){a.flags|=1;a.state=1;a.cooldown=100;a.scale=1;this.transition(a,0);this.spawnActorParticle(a,8);this.events.push({type:'enemy-respawn',actor:a,particles:[8],sound:'engine_appear',soundNear:512,soundFar:1024});}
  }else {
    this.stateDecisions(a,player,tick);
    this.bosses?.beforeState(a,tick);
    if(this.bosses?.supports(a)&&this.bosses.state(a,tick)){}
    else if([1,3,7].includes(a.state)){
    if(a.state===7){if(a.bobScale>.005){a.bobScale=f(a.bobScale-.005);this.patrol(a,sub);}}
    else{if(a.bobScale<1)a.bobScale=f(a.bobScale+.005);this.patrol(a,sub);}
    }else if([2,4].includes(a.state))this.chase(a,player,tick);
  }
  this.animationStep(a,sub);
  a.cooldown=Math.max(0,a.cooldown-2);a.contactCooldown=Math.max(0,a.contactCooldown-2);
  const ground=applyNativeEnemyFloor(a,this.floorAt,sub);
  if(ground.missing)this.pending.add(a.enemyType===1?'flying enemy ground query':'enemy ground query');
  if(a.specialType&&this.bosses?.supports(a))this.bosses.post(a,tick);
  }
  /**00408430, from40ca81 after40b420 when tick&3 is0: a destroyable live
   * enemy dies without respawn when a radius32 sphere at y+48 (mask1, first
   * eight contacts) touches an owner with damage (+0x80) or a face with flag
   * 0x1000 (byte +0x19 bit0x10). Particles4 and7 follow (409560). */
  hazardDeath(a){
    if(a.state===5||a.state===255||!a.destroyable||!this.hazardContacts)return;
    const contacts=this.hazardContacts({x:a.position.x,y:f(a.position.y+48),z:a.position.z},32)||[];
    if(!contacts.some(c=>c.ownerDamage||(c.faceFlags&0x1000)))return;
    a.state=5;a.noRespawn=true;this.spawnActorParticle(a,4);this.spawnActorParticle(a,7);
    this.events.push({type:'enemy-hazard-death',actor:a,particles:[4,7]});
  }
  update(player,{tick=this.tick,freezeTicks=0,farClip=Infinity,culling=false,playerEnabled=true}={}){
    this.events=[];const sub=tick&3;
    for(const a of this.actors){
      const frozen=freezeTicks>0&&a.destroyable&&![5,6,255].includes(a.state);
      if(frozen){this.contact(player,a,tick,true);continue;}
      if(a.flags&32)continue;
      const nearby=nativeEnemyWithinUpdateRange(a.position,player.position,{culling,farClip,playerEnabled});
      if((a.flags&2)&&nearby){
        //0040c800 stores yaw+360 as float before the range-reduction branch.
        //Rounding only after modulo changes tight patrol-path thresholds.
        a.yawDegrees=f(norm(f(a.yawDegrees+360)));a.clock=(a.clock+1)%1024;
        this.stepActor(a,player,tick,sub);
        if(!sub)this.hazardDeath(a);
      }
      //40c800 uploads alpha0 for hidden models but retains the stored fade
      //counter. vVisible(false) separately clears that counter in its handler.
      if(a.flags&1)a.alpha=a.alpha<245?a.alpha+8:255;
      this.characterParticles?.afterActor(a);this.bosses?.afterActor(a);
    }
    this.previousPlayerPosition={...player.position};this.tick=tick+1;return this.events;
  }
  spawnActorParticle(actor,classId){const record=nativeEnemyParticleDescriptor(actor,classId,{coordinateZ:this.coordinateZ});if(record)this.spawnParticle?.(record);return record;}
  spawnPlayerParticle(player){const record=nativePlayerHurtParticleDescriptor(player,{coordinateZ:this.coordinateZ});this.spawnParticle?.(record);return record;}
  contact(player,a,tick,frozen){
    if(!a.attackPower||a.enemyType!==0||a.contactCooldown||player.enemyContactUntil>tick||[5,255].includes(a.state))return;
    if(frozen&&(![1,3].includes(a.state)||a.cooldown||!(a.flags&1)))return;
    if(!playerIntersectsActor(player,a,-16,this.coordinateZ))return;
    this.spawnPlayerParticle(player);
    a.contactCooldown=frozen?200:50;a.cooldown+=100;player.enemyContactUntil=tick+260;
    const applied=damagePlayer(player,a.attackPower,{tick,direction:(a.yawIndex<<3)&65535});
    if(!frozen)this.bosses?.contactSound(a);
    this.events.push({type:'enemy-contact',actor:a,power:a.attackPower,applied,particles:[8]});
  }
}
