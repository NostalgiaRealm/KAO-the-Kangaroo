/** Hypothetical controller, not yet validated in an earned fight. Only returns
 * ordinary held keys. Arena floor support is checked by the outer CPU study. */
export class ObservedBoss02Candidate {
  constructor({retreatDistance=310,approachDistance=142,maxTicks=12000}={}){
    Object.assign(this,{retreatDistance,approachDistance,maxTicks});
    this.start=null;this.last=null;this.initialHealth=null;this.anchor=null;
  }
  update(o){
    const stop=reason=>({done:true,reason,held:[]});
    if(o.scene!=='boss.02'||o.mode!=='playing'||!o.player||!o.boss)return stop('wrong context');
    if(!Number.isInteger(o.tick)||!Array.isArray(o.pending)||!o.meleeNow||
      ![o.player.health,o.player.yawUnits,o.player.position?.x,o.player.position?.z,o.boss.position?.x,o.boss.position?.z].every(Number.isFinite))return stop('incomplete observation');
    if(this.last!==null&&(o.tick<this.last||o.tick-this.last>32))return stop('clock gap');
    this.start??=o.tick;this.last=o.tick;this.initialHealth??=o.player.health;
    if(o.tick-this.start>this.maxTicks)return stop('tick budget');
    if(o.player.health<this.initialHealth||o.player.health<=0||o.player.fallTicks>0||o.player.deathTicks>0)return stop('damage or fall');
    if(o.pending.length)return stop('pending subsystem');
    if(o.exited)return stop('hypothetical exit dispatched');
    if(o.phase==='dying')return {done:false,held:[],phase:o.phase};
    if(o.phase==='unclassified'||o.phase==='inactive')return stop('unknown phase');
    const p=o.player.position,b=o.boss.position;
    const distance=Math.hypot(b.x-p.x,b.z-p.z);
    const retreating=['attack1','attack1-pending','hit-recovery','successful-attack-recovery','missed-attack-recovery','patrol-cooldown'].includes(o.phase);
    if(retreating&&!this.anchor){const length=distance||1;this.anchor={x:b.x+(p.x-b.x)/length*this.retreatDistance,z:b.z+(p.z-b.z)/length*this.retreatDistance};}
    if(!retreating)this.anchor=null;
    const target=retreating?this.anchor:b;
    const dx=target.x-p.x,dz=target.z-p.z,targetDistance=Math.hypot(dx,dz);
    const desired=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535;
    const delta=((desired-o.player.yawUnits)<<16)>>16,held=[];
    if(['run180','stp180'].includes(o.player.animation))return {done:false,held:['forward'],phase:o.phase,distance,delta,target:{...target}};
    if(Math.abs(delta)>24576&&['run','stop'].includes(o.player.animation))return {done:false,
      held:o.player.animation==='run'?['turnAround','forward']:['turnAround'],phase:o.phase,distance,delta,target:{...target}};
    if(Math.abs(delta)>500)held.push(delta<0?'turnLeft':'turnRight');
    if(retreating){
      // Turn and run: backward root motion was too slow in the bounded seed1
      // study. This radial target remains an unvalidated candidate choice.
      if(targetDistance>10&&Math.abs(delta)<4096)held.push('forward');
    }else if(o.phase==='missed-attack-vulnerable'){
      if(!o.meleeNow.eligible&&Math.abs(delta)<4096)held.push('forward');
      if(o.meleeNow.eligible&&o.boss.frame<55)held.push('punch');
    }else if(distance>this.approachDistance&&Math.abs(delta)<4096)held.push('forward');
    return {done:false,held,phase:o.phase,distance,delta,target:{...target}};
  }
}
