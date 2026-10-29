/** Original class16 spark/glow:4809e0,4805b0,4806e0. */
import{nativeAdd as add}from'./native-float.js';
const f=Math.fround;
export class NativeSparkParticles{
 constructor({random,coordinateZ=-1,sounds,getPlayer,getTick=()=>0}={}){Object.assign(this,{random,coordinateZ,sounds,getPlayer,getTick});this.groups=new Map();this.nextId=0;this.lastBatch=-1;}
 uniform(){return f(this.random.next()/4294967296);}
 prepared(p){return p.map((v,k)=>k===2?v*this.coordinateZ:v);}
 initialize(g,p={size:0,rgba:0,rotation:[0,0,0],drawPosition:[0,0,0],drawFlags:1,drawn:false}){const r=g.record;if(r.flags){const player=this.getPlayer?.();if(player)r.position=[f(player.position.x),f(player.position.y+32),f(player.position.z*this.coordinateZ)];}
  p.position=r.position.slice();p.velocity=[f(4-f(this.uniform()*8)),4,f(4-f(this.uniform()*8))];p.acceleration=[0,f(-.1),0];p.age=0;p.lifetime=Math.trunc(f(f(this.uniform()*16)+4));p.growth=add(this.uniform(),.5);p.color=0x8080ff;return p;}
 spawnEmitter(record){if(record.classId!==16)return null;const r={flags:0,...structuredClone(record)};r.position=(r.position||[0,0,0]).map(f);const originalPosition=r.position.slice(),id=this.nextId++,g={id,record:r,age:0,counter:0,capacity:16,lifetime:0,spawnInterval:2,particles:[],soundId:`sparks:${id}`};this.groups.set(id,g);this.scheduler?.allocate(this.schedulerName,id,16);g.particles.push(this.initialize(g));this.sounds?.play('engine/iskry',this.getTick(),{id:g.soundId,position:this.prepared(originalPosition),near:128,far:512});return id;}
 updateEmitter(id,record){const g=this.groups.get(id);if(!g)return false;Object.assign(g.record,structuredClone(record));if(record.position)g.record.position=record.position.map(f);return true;}
 remove(id){const g=this.groups.get(id);if(!g)return;this.sounds?.stop(g.soundId,this.getTick());this.groups.delete(id);this.scheduler?.release(this.schedulerName,id);}
 stepGroup(id){const g=this.groups.get(id);if(!g)return;g.age++;if(g.particles.length<g.capacity&&g.counter>g.spawnInterval){g.particles.push(this.initialize(g));g.counter=0;}g.counter++;
  for(let i=0;i<g.particles.length;i++){const p=g.particles[i];if(i===0){p.size=128;p.drawPosition=g.record.position.slice();p.rgba=0xa0ffffff;}else{p.position=p.position.map((v,k)=>f(v+p.velocity[k]));p.velocity=p.velocity.map((v,k)=>f(v+p.acceleration[k]));p.age++;if(p.age>p.lifetime)this.initialize(g,p);p.size=f(f(p.growth*8)*3);p.drawPosition=p.position.slice();p.rgba=((Math.trunc(Math.max(0,f(f(1-f(p.age/p.lifetime))*255)))<<24)|p.color)>>>0;}
   p.rotation=[0,0,Math.trunc(f(this.uniform()*65535))&65535];p.drawFlags=(p.drawFlags&0xef)|0xc;p.drawn=true;
  }
 }
 update(tick){if(tick&3)return;const batch=tick>>>2;if(batch<=this.lastBatch)return;this.lastBatch=batch;for(const id of this.groups.keys())this.stepGroup(id);}
 capture(){return{groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
 restore(s){this.groups=new Map(structuredClone(s.groups));this.nextId=s.nextId;this.lastBatch=s.lastBatch;}
}
