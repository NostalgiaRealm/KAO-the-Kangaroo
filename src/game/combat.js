import {nativeEnemyParticleDescriptor} from './enemy-particles.js';
import {nativeSin,nativeCos} from './native-trig.js';
import {nativeAdd as add,nativeMultiply as mul,nativeDivide as div} from './native-float.js';
/** Original combat queries: 00407b50, 0040cca0, 0040f010, 00465cb0,
 * 00466300. All public positions use the caller's coordinateZ convention. */
const f = Math.fround, TAU = 2*Math.PI, DEG = 180/Math.PI;
const vec = a => Array.isArray(a) ? { x:a[0],y:a[1],z:a[2] } : a;
const native = (p,z) => ({x:p.x,y:p.y,z:p.z*z});
//466840: native table entries, each product and sum rounded (PC24).
const rotate = (p,units) => {const c=nativeCos(units),s=nativeSin(units);return {x:add(f(p.x*c),f(p.z*s)),y:p.y,z:add(f(p.z*c),-f(p.x*s))};};
//469fb9/465ea6: FPATAN, then PC24 FMUL 65536 and FMUL +/-1/(2pi) before truncation.
const angleUnits = (radians,scale=.15915493866300567) => Math.trunc(mul(f(radians*65536),scale));
const inside=(p,b)=>p.x>=b[0]&&p.x<=b[3]&&p.y>=b[1]&&p.y<=b[4]&&p.z>=b[2]&&p.z<=b[5];
export function actorBounds(actor) {
  if(actor.bounds) return actor.bounds;
  const motion=actor.model?.motions[actor.motion];
  return motion?.frameBoundsRaw[(actor.frame>>>0)%motion.frameCount]?.slice(0,6) || null;
}
/** The file's bounds are already native local Y-up (0040fb60 reads unchanged).
 * Reach moves a sample toward the box centre; negative reach tests deeper contact. */
export function playerIntersectsActor(player, actor, reach, coordinateZ=player.coordinateZ??1) {
  const b=actorBounds(actor);if(!b)return false;
  const pp=native(vec(player.position),coordinateZ),ep=native(vec(actor.position),coordinateZ);
  const inverse=Math.trunc((720-((actor.yawDegrees??0)+180))*(65535/360));
  const center={x:f((b[0]+b[3])*.5),y:f((b[1]+b[4])*.5),z:f((b[2]+b[5])*.5)};
  return [64,100].some(height=>{
    const p=rotate({x:f(pp.x-ep.x),y:f(f(pp.y+height)-ep.y),z:f(pp.z-ep.z)},inverse);
    //407c47-407cc8: (z2+y2)+x2, FSQRT, FDIVR 1.0, component*reciprocal*reach+point.
    let dx=f(center.x-p.x),dy=f(center.y-p.y),dz=f(center.z-p.z);const length=f(Math.sqrt(add(add(f(dz*dz),f(dy*dy)),f(dx*dx))));
    if(length>0){const r=div(1,length);dx=f(dx*r);dy=f(dy*r);dz=f(dz*r);}
    return inside({x:add(f(dx*reach),p.x),y:add(f(dy*reach),p.y),z:add(f(dz*reach),p.z)},b);
  });
}
/** First qualifying ordinary enemy in native record order, not nearest. */
export function findMeleeTarget(player,actors,{coordinateZ=player.coordinateZ??1,onBoss}={}) {
  const p=native(player.position,coordinateZ);
  for(const a of actors){
    if(a.specialType){if([1,4,6,3,7].includes(a.specialType)){onBoss?.(a);return null;}}
    else if(a.state>4||a.enemyType===1)continue;
    if(!(a.flags&1)||!a.destroyable||!playerIntersectsActor(player,a,80,coordinateZ))continue;
    const q=native(a.position,coordinateZ),relative=f(Math.atan2(q.x-p.x,q.z-p.z)*DEG-(player.yawUnits&65535)*(360/65535));
    if((relative>-260&&relative<-110)||playerIntersectsActor(player,a,12,coordinateZ))return a;
  }return null;
}
/** 00465970 tests the attack point against expanded world AABBs; visibility
 * and collision flags do not gate setting the object's consumable hit flag. */
export function findWorldMeleeTargets(player,objects,{getBounds=o=>o.bounds,extraRadius=0,coordinateZ=player.coordinateZ??1}={}) {
  //465970: native table entries times 20.
  const point={x:add(player.position.x,-f(nativeSin(player.yawUnits)*20)),y:f(player.position.y+64),z:add(player.position.z,-f(nativeCos(player.yawUnits)*20)*coordinateZ)};
  const radius=[f(extraRadius+10),f(extraRadius+30),f(extraRadius+10)];
  return objects.filter(object=>{const b=getBounds(object);return b&&['x','y','z'].every((axis,i)=>point[axis]>=f(b.min[i]-radius[i])&&point[axis]<=f(b.max[i]+radius[i]));});
}
export function gloveTargetPoint(actor,coordinateZ=1) {
  if(actor.state===6||actor.state===255||(actor.flags&3)!==3||!actor.destroyable)return null;
  const b=actorBounds(actor);if(!b)return null;const p=native(actor.position,coordinateZ);
  // Original deliberately does not rotate the bounds midpoint for this query.
  return {x:f(p.x+f((b[0]+b[3])*.5)),y:f(p.y+f((b[1]+b[4])*.5)+50),z:f(p.z+f((b[2]+b[5])*.5))};
}
export function gloveOrigin(player,coordinateZ=player.coordinateZ??1) {
  const p=native(player.position,coordinateZ),c=player.config||{},v=[c.Attack3PosX??0,c.Attack3PosY??60,c.Attack3PosZ??-15];
  const offset=rotate({x:v[0],y:v[1],z:v[2]},(player.yawUnits+16384)&65535);
  return {x:f(p.x+offset.x),y:f(p.y+offset.y),z:f(p.z+offset.z)};
}
export function findGloveTarget(player,actors,{coordinateZ=player.coordinateZ??1}={}) {
  const origin=gloveOrigin(player,coordinateZ),yaw=(player.yawUnits+16384)&65535;
  let target=null,nearest=3.37e38;
  for(const a of actors){const p=gloveTargetPoint(a,coordinateZ);if(!p)continue;
    const dx=f(p.x-origin.x),dy=f(p.y-origin.y),dz=f(p.z-origin.z);
    const angle=angleUnits(Math.atan2(-dz,dx))&65535;
    if(Math.abs(((angle-yaw+32768)&65535)-32768)>8192)continue;
    const distance=Math.hypot(dx,dy,dz);if(distance<nearest){target=a;nearest=distance;}
  }return target;
}
/** Stable form of00466044..0046610b's quadratic arc length.
 * Original log(0)/cancellation collapses straight flights to5ticks; the explicit
 * zero-axis limit and asinh form correct that proved defect. See native-glove-launch.md. */
export function gloveFlightTicks(a,b){
  const s=a*a+b*b,root=Math.sqrt(s);
  const length=!a||!b?a+b:(a*a*a+b*b*b)/s+a*a*b*b/(s*root)*(Math.asinh(b/a)+Math.asinh(a/b));
  return Math.max(5,Math.trunc(length*.05)*4);
}
export class NativeCombat {
  constructor(player,enemies,{coordinateZ=player.coordinateZ??1,projectileBlocked,onWorldAttack,onBossAttack,spawnParticle=enemies.spawnParticle,gloveParticles}={}){
    this.spawnParticle=spawnParticle;this.player=player;this.enemies=enemies;this.coordinateZ=coordinateZ;this.projectileBlocked=projectileBlocked;
    this.onWorldAttack=onWorldAttack;this.onBossAttack=onBossAttack;this.gloveParticles=gloveParticles;this.events=[];this.projectile=null;this.pending=new Set();
    player.findGloveTarget=()=>this.findGloveTarget();
  }
  get actors(){return this.enemies.actors??this.enemies;}
  findGloveTarget(){return findGloveTarget(this.player,this.actors,{coordinateZ:this.coordinateZ});}
  defeat(actor,permanent=false){actor.state=permanent?6:5;if(permanent)actor.noRespawn=true;
    if(!permanent)for(const classId of[4,7]){const record=nativeEnemyParticleDescriptor(actor,classId,{coordinateZ:this.coordinateZ});if(record)this.spawnParticle?.(record);}
    this.events.push({type:'enemy-hit',actor,permanent,particles:permanent?[]:[4,7]});}
  update(playerEvents=this.player.events){
    this.beginTick();this.consumeAttacks(playerEvents);return this.finishTick();
  }
  beginTick(){this.events=[];}
  /**46a7b0 resolves its attack windows before pickup collection and input.
   * Keep projectile movement in the later once-per-tick completion phase. */
  consumeAttacks(playerEvents=this.player.events){
    for(const e of playerEvents||[])if(e.type==='attack-window'){
      if(e.attack==='glove')this.launch(e.target);
      else {const a=findMeleeTarget(this.player,this.actors,{coordinateZ:this.coordinateZ,onBoss:this.onBossAttack});
        this.events.push({type:'hero-hit',attack:e.attack});if(a)this.defeat(a);this.onWorldAttack?.(this.player,e.attack);}
    }
    return this.events;
  }
  finishTick(){this.updateProjectile();return this.events;}
  launch(target){if(!target||!gloveTargetPoint(target,this.coordinateZ)){this.player.gloveInFlight=false;return;}
    if(!this.projectileBlocked)this.pending.add('glove collision sphere query');
    const origin=gloveOrigin(this.player,this.coordinateZ),yaw=(this.player.yawUnits+16384)&65535;
    const targetPoint=gloveTargetPoint(target,this.coordinateZ),d=rotate({x:targetPoint.x-origin.x,y:targetPoint.y-origin.y,z:targetPoint.z-origin.z},-yaw);
    this.projectile={target,origin,yaw,tick:0,duration:gloveFlightTicks(Math.abs(d.x),Math.hypot(d.y,d.z)),position:{...origin}};
    //465cb0 constructs the trail before466300 writes the first flight pose.
    this.projectile.trailHandle=this.gloveParticles?.startGlove()??null;
    this.events.push({type:'glove-launch',actor:target});
  }
  updateProjectile(){const g=this.projectile;if(!g)return;
    if(g.tick>g.duration){this.defeat(g.target,true);this.endProjectile('hit');return;}
    const p=gloveTargetPoint(g.target,this.coordinateZ);if(!p){this.endProjectile('lost-target');return;}
    const d=rotate({x:p.x-g.origin.x,y:p.y-g.origin.y,z:p.z-g.origin.z},-g.yaw);
    const forward=rotate({x:d.x,y:0,z:0},g.yaw),side=rotate({x:0,y:d.y,z:d.z},g.yaw);
    const t=g.tick===0?0:(g.tick-1)/g.duration,ta=1-(1-t)*(1-t),tb=t*t;
    g.position={x:f(g.origin.x+forward.x*ta+side.x*tb),y:f(g.origin.y+forward.y*ta+side.y*tb),z:f(g.origin.z+forward.z*ta+side.z*tb)};
    const nextT=(g.tick||1)/g.duration,nextA=1-(1-nextT)*(1-nextT),nextB=nextT*nextT;
    const delta={x:f(g.origin.x+forward.x*nextA+side.x*nextB)-g.position.x,y:f(g.origin.y+forward.y*nextA+side.y*nextB)-g.position.y,z:f(g.origin.z+forward.z*nextA+side.z*nextB)-g.position.z};
    const pitch=(16384-angleUnits(Math.atan2(delta.y,Math.hypot(delta.x,delta.z))))&65535,yaw=angleUnits(Math.atan2(delta.x,delta.z))&65535;
    g.angles=[pitch,yaw,0];g.rotation={x:this.coordinateZ*(pitch&~7)*TAU/65536,y:this.coordinateZ*(yaw&~7)*TAU/65536,z:0,order:'YXZ'};
    g.animationFrame=(g.tick+1)/4;g.scale=1;
    const out={...g.position,z:g.position.z*this.coordinateZ};g.renderPosition=out;
    this.gloveParticles?.moveGlove(g.position);
    if(this.projectileBlocked?.(out,5)){this.endProjectile('blocked');return;}g.tick++;
  }
  endProjectile(reason){this.gloveParticles?.finishGlove(this.projectile?.trailHandle,reason);this.events.push({type:'glove-end',reason});this.projectile=null;this.player.gloveInFlight=false;}
  reset(){this.projectile=null;this.player.gloveInFlight=false;}
  /** 0046d2f0 archives player pose then calls00460600 on world restore.
   * That resets glove-in-flight. Native checkpoint/bonus archives therefore
   * deliberately contain no projectile state. Replay snapshots are explicit. */
  snapshot({mode='native-world'}={}){
    if(mode==='native-world')return {schema:1,mode,projectile:null};
    if(mode!=='replay')throw new Error(`Unknown combat snapshot mode ${mode}`);
    const g=this.projectile;
    return {schema:1,mode,projectile:g?structuredClone({...g,target:undefined,targetIndex:this.actors.indexOf(g.target)}):null};
  }
  restore(snapshot){
    this.reset();this.events=[];
    if(!snapshot||snapshot.mode==='native-world')return;
    if(snapshot.schema!==1||snapshot.mode!=='replay')throw new Error('Unsupported combat snapshot');
    if(snapshot.projectile){const g=structuredClone(snapshot.projectile),target=this.actors[g.targetIndex];
      if(!target)throw new Error('Combat replay target is missing');delete g.targetIndex;this.projectile={...g,target};this.player.gloveInFlight=true;}
  }
}
