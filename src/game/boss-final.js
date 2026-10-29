/** Final boss path/cork/cage phases. Native0041d470,00420500..004212b0.
 * Projectile anchors and collision tests are explicit engine adapters. */
import {sampleEnemyPath} from './enemies.js';
const f=Math.fround,TAU=2*Math.PI,DEG=180/Math.PI,norm=x=>((x%360)+360)%360;
export function closestBossPath(path,position){let index=0,t=0,minimum=Infinity;
  for(let i=0;i<=path.length;i++)for(let sample=0;sample<20;sample++){const fraction=f(sample*.05),q=sampleEnemyPath(path,i,fraction),distance=f(Math.hypot(q[0]-position.x,q[2]-position.z));
    if(distance<minimum){minimum=distance;index=i;t=fraction;}}return {index,t,distance:minimum};}
export class NativeFinalBoss {
  constructor(owner,{bossShotAnchors,shootBlocked,playAnimatedObject,projectileCollision=false,particleRenderPool}={}){this.owner=owner;Object.assign(this,{bossShotAnchors,shootBlocked,playAnimatedObject,projectileCollision,particleRenderPool});
    this.shots=0;this.shotCooldown=0;this.corkScale=1;this.corkVisible=true;this.cageTicks=-1;this.selectedPath=0;
    const actors=owner.enemies.actors.filter(a=>a.specialType===7);this.paths=new Map(actors.map(a=>[Number(a.name),a.path.map(v=>[...v])]));this.actor=actors.find(a=>a.name==='0');
    this.shotLimit=({1:4,2:5,4:6})[owner.difficulty]??0;this.projectileSpeed=({1:f(.7),2:f(.8),4:f(.9)})[owner.difficulty]??0;
    if(actors.length&&(!this.actor||actors.length!==6||[0,1,2,3,4,5].some(i=>!this.paths.has(i))))owner.pending.add('boss5 six named path records');
    for(const a of actors)if(a!==this.actor)a.flags&=~3;
    if(this.actor){this.selectPath(({1:3,2:2,4:1})[owner.difficulty]??0);this.actor.pathIndex=0;this.actor.pathFraction=0;const p=this.actor.path[0];this.actor.position={x:p[0],y:p[1],z:p[2]};this.resetRenderGroup();}
  }
  snapshot(){return {shots:this.shots,shotCooldown:this.shotCooldown,corkScale:this.corkScale,corkVisible:this.corkVisible,cageTicks:this.cageTicks,selectedPath:this.selectedPath};}
  restore(s,{mode,reset=false}={}){Object.assign(this,s);if(this.actor)this.selectPath(s.selectedPath);if(mode==='native-world'&&reset)this.resetRenderGroup();}
  /**41d88c/41d899: after named emitter reset, boss init frees the old held
   *cork group and first-free allocates its replacement.40ef50 checkpoint
   *restore does not call this. Component replay restores the pool separately. */
  resetRenderGroup(){if(!this.actor||!this.particleRenderPool)return;this.particleRenderPool.release('boss5-held-cork',0);this.particleRenderPool.allocate('boss5-held-cork',0);}
  get renderSlot(){return this.particleRenderPool?.slot('boss5-held-cork',0)??-1;}
  selectPath(index){if(!this.actor||!this.paths.has(index))return;this.selectedPath=index;this.actor.path=this.paths.get(index).map(v=>[...v]);}
  rotated(a,x,z){const theta=((a.yawIndex+4096)&8191)*TAU/8192,c=f(Math.cos(theta)),s=f(Math.sin(theta));return {x:f(x*c+z*s),z:f(z*c-x*s)*this.owner.coordinateZ};}
  turn(a,target,offset=0){const desired=f(norm(Math.atan2(target.x-a.position.x,(target.z-a.position.z)*this.owner.coordinateZ)*DEG+360));
    const turn=Math.min(1,f(norm(Math.abs(desired-a.yawDegrees)))),aim=f(desired-offset);
    let direction=a.yawDegrees<aim?1:a.yawDegrees>aim?-1:0;if(360-Math.abs(a.yawDegrees-aim)<Math.abs(a.yawDegrees-aim))direction=-direction;
    a.yawDegrees=f(norm(a.yawDegrees+f(direction*turn)));a.yawIndex=Math.trunc(a.yawDegrees*8192/360)&8191;
  }
  post(a,tick){if(a!==this.actor)return;const o=this.owner,p=o.player;
    if(this.cageTicks<0||this.cageTicks>39){if(this.cageTicks===-1&&Math.hypot(178-a.position.x,-217*o.coordinateZ-a.position.z)<210){
        this.cageTicks=0;if(this.playAnimatedObject)this.playAnimatedObject('trap',1,0);else o.pending.add('boss5 animated trap object');
        a.position={x:178,y:f(a.position.y+32),z:-217*o.coordinateZ};o.enemies.transition(a,7);a.state=0x48;o.emit('boss-cage-enter',a);}}
    else if(++this.cageTicks===40){if(this.playAnimatedObject)this.playAnimatedObject('trap',2,0);else o.pending.add('boss5 animated trap object');}
    o.emit('boss-cork',a,{renderSlot:this.renderSlot,visible:this.corkVisible,scale:this.corkScale,anchors:this.bossShotAnchors?.(a,0,true),model:'charact/boss5/korek/output.bin'});
    if(a.state===1&&!a.cooldown&&Math.hypot(a.position.x-p.position.x,a.position.y-p.position.y,a.position.z-p.position.z)<1000){
      if(!this.shootBlocked){o.pending.add('boss5 firing clearance sphere200 flags1');return;}
      if(!this.shootBlocked({...a.position,y:a.position.y+210},200)&&p.health>0){a.state=0x47;o.enemies.transition(a,4);}}
  }
  hit(a){if(a!==this.actor||a.state!==0x45)return false;const o=this.owner;o.enemies.transition(a,3);a.state=0x46;a.frame=0;a.collisionRadius=1;o.emit('boss-hit',a,{sound:'engine_punch',soundPosition:null});return true;}
  state(a,tick){if(a!==this.actor)return false;const o=this.owner,p=o.player,count=a.model.motions[a.motion]?.frameCount||1;
    if(a.state===0x47){this.turn(a,p.position,3.5);if(a.frame===count-1){a.state=0x44;o.enemies.transition(a,1);this.shots=0;this.shotCooldown=0;}return true;}
    if(a.state===0x44){this.shoot(a,tick);return true;}
    if(a.state===0x45){this.turn(a,p.position);a.attackPower=0;if(a.frame===count-1){a.state=1;o.enemies.transition(a,0);a.cooldown=600;this.corkScale=1;this.corkVisible=true;a.attackPower=o.attackPower;}return true;}
    if(a.state===0x46){if(a.frame===count-1){const d=this.rotated(a,0,192);a.position.x=f(a.position.x+d.x);a.position.z=f(a.position.z+d.z);
        let nearest=Infinity,index=1;for(let i=1;i<=5;i++){const found=closestBossPath(this.paths.get(i),a.position);if(found.distance<nearest){nearest=found.distance;index=i;}}
        this.selectPath(index);const found=closestBossPath(a.path,a.position);a.pathIndex=found.index;a.pathFraction=found.t;
        o.enemies.transition(a,0);a.state=1;a.cooldown=900;this.corkScale=1;this.corkVisible=true;a.collisionRadius=90;a.attackPower=o.attackPower;}return true;}
    return false;
  }
  shoot(a,tick){const o=this.owner,p=o.player,prior=o.enemies.previousPlayerPosition||p.position,delta=this.rotated(a,-32,256);
    const origin={x:a.position.x+delta.x,y:a.position.y+128,z:a.position.z+delta.z};
    const distance=-Math.hypot(a.position.x-p.position.x,a.position.y-p.position.y,a.position.z-p.position.z);
    const target={x:f(p.position.x+f((prior.x-p.position.x)*f(.1))*distance),y:p.position.y+128,z:f(p.position.z+f((prior.z-p.position.z)*f(.1))*distance)};
    // Native aim is measured from an offset gun point, while turning the actor.
    const adjusted={x:a.position.x+target.x-origin.x,z:a.position.z+target.z-origin.z};this.turn(a,adjusted);
    const count=a.model.motions[a.motion]?.frameCount||1,frame=a.frame%count;
    if(frame===0&&!this.shotCooldown){const anchors=this.bossShotAnchors?.(a);let velocity;
      if(anchors){const [start,end]=anchors,length=Math.hypot(end.x-start.x,end.y-start.y,end.z-start.z);velocity={x:f((length?(end.x-start.x)/length:0)*this.projectileSpeed),y:f((length?(end.y-start.y)/length:0)*this.projectileSpeed),z:f((length?(end.z-start.z)/length:0)*this.projectileSpeed)};}
      else o.pending.add('boss5 projectile animation anchors');
      o.emit('boss-projectile',a,{particles:[0x32],origin:anchors?.[0],velocity,power:a.attackPower});this.shots++;this.shotCooldown=8;if(!this.projectileCollision)o.pending.add('boss5 class50 projectile collision');}
    if((frame>4||frame<2)&&this.shots<5){if(frame>4)this.corkScale=f((frame-4)/(count-4));this.corkVisible=true;}
    else{this.corkVisible=false;this.corkScale=0;}
    if(p.enemyContactUntil>tick){a.state=1;o.enemies.transition(a,0);a.cooldown=600;this.corkScale=1;this.corkVisible=true;this.shots=5;return;}
    if(this.shots===this.shotLimit||p.health<1){a.state=0x45;o.enemies.transition(a,2);this.corkVisible=false;}
    if(this.shotCooldown)this.shotCooldown--;
  }
}
