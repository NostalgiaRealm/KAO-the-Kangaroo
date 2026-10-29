import {nativeMultiply} from './native-float.js';
import {PICKUP_SAMPLES} from './sound-events.js';
const f=Math.fround;
/** Original class15:480110/47fd20/47fdc0. Native XYZ internally; the dynamic
 * producer adapter converts prepared coordinates once. No random draws. */
export class NativePickupParticles {
 constructor({coordinateZ=-1,sounds,getTick=()=>0}={}){Object.assign(this,{coordinateZ,sounds,getTick});this.groups=new Map();this.nextId=0;this.lastBatch=-1;}
 spawnEmitter(record){
  if(record.classId!==15)return null;
  const r=structuredClone(record);r.min=r.min.map(f);
  const id=this.nextId++,g={id,record:r,capacity:6,age:0,counter:0,particles:[],light:null,bounds:{min:[-65553,-65553,-65553],max:[65553,65553,65553]}};
  this.scheduler?.allocate(this.schedulerName,id,15);this.groups.set(id,g);this.initializeParticle(g);this.scheduler?.allocateLight(this.schedulerName,id);
  const sample=r.param1===254?'engine/flaga':PICKUP_SAMPLES[r.param1];
  if(sample)this.sounds?.play(sample,r.tick??this.getTick());
  return id;
 }
 initializeParticle(g){g.particles.push({id:g.particles.length,position:g.record.min.slice(),velocity:[0,3,0],acceleration:[0,f(.2),0],age:0,size:0,rgba:0,rotation:[0,0,0],drawPosition:[0,0,0],drawFlags:1,drawn:false});}
 remove(id){if(this.groups.delete(id))this.scheduler?.release(this.schedulerName,id);}
 stepGroup(id){const g=this.groups.get(id);if(!g)return;g.age++;
  g.light={position:{x:g.record.min[0],y:g.record.min[1],z:g.record.min[2]*this.coordinateZ},color:[400,256,168],radius:g.age<8?(8-g.age)*100:0};
  if(g.age>=30){this.remove(id);return;}
  if(g.particles.length<6&&g.counter>2){this.initializeParticle(g);g.counter=0;}g.counter++;
  for(const p of g.particles){for(let k=0;k<3;k++){p.position[k]=f(p.position[k]+p.velocity[k]);p.velocity[k]=f(p.velocity[k]+p.acceleration[k]);}p.age++;
   const alpha=Math.trunc(Math.max(0,f(f(1-f(p.age/30))*255)));
   Object.assign(p,{size:20-p.id*3,rgba:((alpha<<24)|0xffffff)>>>0,drawFlags:p.drawFlags|0x1c,drawn:true,
    drawPosition:[f(f(Math.cos(nativeMultiply(p.age,.20933333333333334))*(p.age*3))+p.position[0]),p.position[1],f(f(Math.sin(nativeMultiply(p.age,.12560000000000002))*(p.age*3))+p.position[2])]});
  }
 }
 update(tick){const batch=Math.floor(tick/4);if((tick&3)||batch<=this.lastBatch)return;this.lastBatch=batch;for(const id of this.groups.keys())this.stepGroup(id);}
 get lights(){return [...this.groups.values()].map(g=>g.light).filter(Boolean);}
 capture(){return {groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
 restore(s){this.groups=new Map(structuredClone(s?.groups||[]));this.nextId=s?.nextId||0;this.lastBatch=s?.lastBatch??-1;}
}
