/** Class37: original constructor0048b550 and update0048b200. Geometry
 * updates each particle batch; rotating beams test damage on phase%4==0
 * and increment that phase a second time after the test. */
import {electricityHitsSphere} from './electricity.js';
import {damagePlayer} from './pickups.js';
const f=Math.fround;
const sin=u=>{const i=(u&65535)>>>3;return !(i&2047)?[0,1,0,-1][i>>>11]:f(Math.sin(i*.0007669904152862728));};
const cos=u=>sin(u+16384);
export class NativeLasers {
  constructor({random,coordinateZ=-1,spawnEffect}={}){this.random=random;this.coordinateZ=coordinateZ;this.spawnEffect=spawnEffect;this.beams=new Map();this.nextId=0;this.lastBatch=-1;this.events=[];}
  spawnEmitter(r){const convert=a=>({x:f(a[0]),y:f(a[1]),z:f(a[2]*this.coordinateZ)}),id=this.nextId++;
    this.scheduler?.allocate(this.schedulerName,id,37,{fast:!!r.flags});
    this.beams.set(id,{id,name:r.name,origin:convert(r.min),target:convert(r.max),renderTarget:convert(r.max),texture:r.param2?1:0,rotating:!!r.flags,phase:0,age:this.random?this.random.range(128):0,visible:false,uvPhase:0});return id;}
  remove(id){this.beams.delete(id);this.scheduler?.release(this.schedulerName,id);}
  update(tick,player,enemies){this.events.length=0;const batch=Math.floor((tick+1)/4);if((tick+1)&3||batch<=this.lastBatch)return;this.lastBatch=batch;
    for(const b of this.beams.values())this.stepGroup(b.id,tick,player,enemies);
  }
  stepGroup(id,tick,player,enemies){const b=this.beams.get(id);if(!b)return;
      b.age++;b.phase++;
      const end={...b.target};
      if(b.rotating){const x=f(end.x-b.origin.x),z=f((end.z-b.origin.z)*this.coordinateZ),yaw=(b.phase<<8)&65535,s=sin(yaw),c=cos(yaw);
        end.x=f(b.origin.x+f(x*c+z*s));end.z=f(b.origin.z+f(z*c-x*s)*this.coordinateZ);}
      b.renderTarget=end;
      if(b.rotating&&(b.phase&3))return;
      b.visible=true;b.uvPhase=b.age%128;
      for(const actor of enemies?.actors||[])if(actor.state!==5&&actor.state!==255&&actor.state!==-1&&actor.destroyable&&electricityHitsSphere(b.origin,end,{...actor.position,y:f(actor.position.y+32)},40)){
        actor.state=5;enemies?.spawnActorParticle?.(actor,4);enemies?.spawnActorParticle?.(actor,7);actor.noRespawn=true;this.events.push({type:'laser-enemy-hit',actor,particles:[4,7]});}
      if(player&&!(player.enemyContactUntil>tick)&&electricityHitsSphere(b.origin,end,{...player.position,y:f(player.position.y+64)},32)){
        const applied=damagePlayer(player,20,{tick,direction:player.yawUnits});
        this.spawnEffect?.({classId:24,param1:16,flags:0},tick);player.enemyContactUntil=tick+260;
        this.events.push({type:'laser-contact',beam:b.id,applied,particles:[24]});}
      b.phase++;
  }
  capture(){return {beams:structuredClone([...this.beams]),nextId:this.nextId,lastBatch:this.lastBatch};}
  restore(s){this.beams=new Map(structuredClone(s.beams));this.nextId=s.nextId;this.lastBatch=s.lastBatch;this.events.length=0;}
}
