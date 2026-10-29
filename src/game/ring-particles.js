import {nativeMultiply} from './native-float.js';
const f=Math.fround;
/** CLASS_RING11:47ea50/47e670/47e730, one rising ring model. This is distinct
 * from class10 electricity and class13's eight orbiting teleport rings. */
export class NativeRingParticles {
 constructor({random,coordinateZ=-1}={}){Object.assign(this,{random,coordinateZ});this.groups=new Map();this.nextId=0;this.lastBatch=-1;}
 initialize(g,p){const r=g.record;Object.assign(p,{position:r.min.slice(),velocity:[0,4,0],acceleration:[0,f(.0004),0],ceiling:r.max[1],age:0,color:r.color>>>0});return p;}
 spawnEmitter(record){
  if(record.classId!==11)return null;
  const r={param1:0,param2:0,param3:0,param4:0,color:0,flags:0,...structuredClone(record)};r.min=r.min.map(f);r.max=r.max.map(f);
  const id=this.nextId++,g={id,record:r,age:0,capacity:1,particles:[],light:null,lightHandle:-1,
   bounds:{min:r.min.map((v,k)=>k===1?v:f(v-64)),max:r.max.map((v,k)=>k===1?v:f(v+64))}};
  this.scheduler?.allocate(this.schedulerName,id,11);this.groups.set(id,g);
  g.particles.push(this.initialize(g,{id:0,scale:1,drawPosition:[0,0,0],rgba:0xffffffff,rotation:[0,0,0],drawFlags:5,drawn:false}));
  if(r.param2)g.lightHandle=this.scheduler?this.scheduler.allocateLight(this.schedulerName,id):0;
  return id;
 }
 updateEmitter(id,record){const g=this.groups.get(id);if(g)Object.assign(g.record,structuredClone(record));}
 remove(id){this.groups.delete(id);this.scheduler?.release(this.schedulerName,id);}
 stepGroup(id){
  const g=this.groups.get(id);if(!g)return;const r=g.record,p=g.particles[0];g.age=(g.age+1)>>>0;
  if(g.lightHandle!==-1)g.light={position:p.position.map((v,k)=>k===2?f(v*this.coordinateZ):v),color:[p.color>>>16&255,p.color>>>8&255,p.color&255],radius:p.age<10?f(nativeMultiply(r.param2>>>0,.1)*(p.age|0)):f(r.param2>>>0)};
  p.position=p.position.map((v,k)=>f(v+p.velocity[k]));p.velocity=p.velocity.map((v,k)=>f(v+p.acceleration[k]));p.age=(p.age+1)>>>0;
  if(p.position[1]>=p.ceiling){if(r.flags===1){this.remove(id);return;}this.initialize(g,p);}
  const height=f(r.max[1]-r.min[1]),offset=f(p.position[1]-r.min[1]);
  const scale=f(f(f(((r.param4-r.param3)>>>0)/height)*offset)+(r.param3|0));
  const angle=Math.trunc(f(f(this.random.next()/4294967296)*65535));
  p.scale=f(scale*.0078125);p.drawPosition=p.position.slice();p.rotation=[0,angle&65535,0];p.drawFlags=(p.drawFlags&0x87)|(angle===-65536?16:0);
  const alphaStep=Math.trunc(f(f(256/height)*offset))|0;p.rgba=((-(alphaStep+1)<<24)|(p.color&0xffffff))>>>0;// PD008: the original equal-height descriptor divides by zero. Keep its
  // kernel state but prevent a non-finite transform entering the renderer.
  p.drawn=Number.isFinite(p.scale);
 }
 update(tick){const batch=Math.floor(tick/4);if((tick&3)||batch<=this.lastBatch)return;this.lastBatch=batch;for(const id of this.groups.keys())this.stepGroup(id);}
 get lights(){return [...this.groups.values()].map(g=>g.light).filter(Boolean);}
 capture(){return {groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
 restore(s){this.groups=new Map(structuredClone(s.groups));this.nextId=s.nextId;this.lastBatch=s.lastBatch;}
}
