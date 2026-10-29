/** Original ring-mesh teleport13:47f400/47ef60/47f040. Particle and color
 * randomness use the two distinct native streams; color shares enemy RNG. */
import {nativeMultiply} from './native-float.js';
const f=Math.fround,colors=[0xff8080,0x8080ff,0x80ff80,0xff80ff,0xffff80,0x80ffff];
export class NativeTeleportParticles {
  constructor({random,colorRandom,coordinateZ=-1,sounds,getTick=()=>0}={}) {
    Object.assign(this,{random,colorRandom,coordinateZ,sounds,getTick});this.groups=new Map();this.nextId=0;this.lastBatch=-1;
  }
  uniform(){return f(this.random.next()/4294967296);}
  spawnEmitter(record){
    const r={param1:0,flags:0,...structuredClone(record)};r.min=r.min.map(f);r.max=r.max.map(f);
    const id=this.nextId++,group={id,record:r,age:0,counter:0,elapsed:0,particles:[],light:null,soundId:`teleport:${id}`};
    this.scheduler?.allocate(this.schedulerName,id,13,{whileSuspended:true});this.groups.set(id,group);
    for(let i=0;i<8;i++)group.particles.push({id:i,position:r.min.slice(),growth:f(1.5-this.uniform()),age:Math.trunc(f(this.uniform()*1024)),
      color:colors[this.colorRandom.range(6)],drawPosition:[0,0,0],scale:1,rgba:0xffffffff,rotation:[0,0,0],drawFlags:5,drawn:false});
    this.scheduler?.allocateLight(this.schedulerName,id);
    this.sounds?.play('engine/teleport',this.getTick(),{id:group.soundId,position:r.min.map((v,k)=>k===2?v*this.coordinateZ:v),near:128,far:1024});return id;
  }
  remove(id){const group=this.groups.get(id);if(!group)return;this.sounds?.stop(group.soundId,this.getTick());this.groups.delete(id);this.scheduler?.release(this.schedulerName,id);}
  stepGroup(id,tick){
    const group=this.groups.get(id);if(!group)return;const r=group.record;
    group.light={position:{x:r.min[0],y:r.min[1],z:r.min[2]*this.coordinateZ},
      color:[.052333333333333336,.10466666666666667,.20933333333333334].map(factor=>Math.trunc(f(f(f(Math.sin(nativeMultiply(group.age,factor))+1)*128)*2))&65535),
      radius:f(f(f(Math.cos(nativeMultiply(group.age,.017444444444444446))+1)+1)*(r.param1>>>0))};
    group.age++;group.counter++;
    const alpha=f(f(1-f(group.elapsed/(r.param1|0)))*255),volume=Math.min(1,Math.max(0,f(f(alpha*.001953125)+.5)));
    this.sounds?.volume(group.soundId,volume,tick);
    for(const p of group.particles){
      p.age++;p.drawPosition=[p.position[0],f(f(f(Math.cos(nativeMultiply(f(p.age*p.growth),.06977777777777779))+1)*64)+p.position[1]),p.position[2]];
      const angle=Math.trunc(f(this.uniform()*65535));p.rotation=[0,angle&65535,0];p.drawFlags=(p.drawFlags&0x87)|(angle===-65536?16:0);
      p.scale=f(f(f(f(Math.cos(nativeMultiply(p.age,.03488888888888889))+1)*.125)+.25)*1.5);
      p.rgba=((Math.trunc(alpha)<<24)|(p.color&0xffffff))>>>0;p.drawn=true;
    }
    if(r.flags&&++group.elapsed>(r.param1>>>0))this.remove(id);
  }
  update(tick){const batch=Math.floor(tick/4);if((tick&3)||batch<=this.lastBatch)return;this.lastBatch=batch;for(const id of this.groups.keys())this.stepGroup(id,tick);}
  get lights(){return [...this.groups.values()].map(g=>g.light).filter(Boolean);}
  capture(){return {groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
  restore(s){this.groups=new Map(structuredClone(s.groups));this.nextId=s.nextId;this.lastBatch=s.lastBatch;}
}
