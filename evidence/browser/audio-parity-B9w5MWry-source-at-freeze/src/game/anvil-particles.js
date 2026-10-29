/** Native class28:4856c0/485400/485540. The anvil caller leaves constructor
 * phase fields uninitialized; zero-filled port fields retain that diagnostic,
 * but non-finite sprites stay hidden until the source update defines them. */
import{nativeMultiply as mul,nativeAdd as add}from'./native-float.js';
const f=Math.fround;
export class NativeAnvilParticles{
 constructor({coordinateZ=-1}={}){this.coordinateZ=coordinateZ;this.groups=new Map();this.nextId=0;this.lastBatch=-1;}
 initialize(g,p){const r=g.record,t=add(f((r.param1>>>0)/(r.param4|0)),.5),angle=mul(f((r.param1>>>0)+f(mul(r.param2>>>0,360)/f(r.param3>>>0))),.017444444444444446),radius=f(t*128);
  p.position=[f(f(radius*Math.sin(angle))+r.position[0]),r.position[1],f(f(radius*Math.cos(angle))+r.position[2])];p.age=0;p.lifetime=0;p.growth=f(t*32);p.color=0x808080;return p;}
 spawnEmitter(record){if(record.classId!==28)return null;const r={param2:0,param3:0,param4:0,...structuredClone(record),param1:100};r.position=(r.position||[0,0,0]).map(f);const id=this.nextId++,g={id,record:r,age:0,capacity:16,lifetime:90,particles:[]};this.groups.set(id,g);this.scheduler?.allocate(this.schedulerName,id,28);
  for(let i=0;i<16;i++)g.particles.push(this.initialize(g,{size:0,rgba:0,rotation:[0,0,0],drawPosition:[0,0,0],drawFlags:1,drawn:false}));return id;}
 remove(id){if(this.groups.delete(id))this.scheduler?.release(this.schedulerName,id);}
 stepGroup(id){const g=this.groups.get(id);if(!g)return;for(let i=0;i<g.particles.length;i++){const p=g.particles[i];p.size=p.growth;p.drawPosition=p.position.slice();p.rotation=[0,0,0];p.drawFlags|=0x1c;p.rgba=((Math.trunc(mul(f(1-f(g.age/g.lifetime)),255))<<24)|p.color)>>>0;
   //Native undefined first-batch inputs can produceNaN/Infinity. No invented
   //replacement pose: suppress only this invalid draw, then run source reset.
   p.drawn=Number.isFinite(p.size)&&p.drawPosition.every(Number.isFinite);Object.assign(g.record,{param1:g.age,param2:i,param3:g.particles.length,param4:g.lifetime});this.initialize(g,p);}
  g.age+=5;if(g.age>=g.lifetime)this.remove(id);}
 update(tick){if(tick&3)return;const batch=tick>>>2;if(batch<=this.lastBatch)return;this.lastBatch=batch;for(const id of this.groups.keys())this.stepGroup(id);}
 capture(){return{groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
 restore(s){this.groups=new Map(structuredClone(s.groups));this.nextId=s.nextId;this.lastBatch=s.lastBatch;}
}
