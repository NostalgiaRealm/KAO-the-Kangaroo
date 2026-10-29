/** Original enemy death4 (47b040/47b1c0) and appearance/hurt8
 * (47c800/47c9c0). Constructor fields come from4764e0/477a10.
 * Class4 intentionally restores the constructor's intended100 lifetime AFTER
 * generic allocation: native4794d0 accidentally overwrites that field to0.
 * Original and corrected paths have separate x86 fixtures; see docs. */
import {nativeMultiply as mul,nativeAdd as add} from './native-float.js';
import {actorBounds} from './combat.js';
const f=Math.fround;
const sin=q=>!(q&2047)?[0,1,0,-1][q>>>11]:f(Math.sin(q*.0007669904152862728));
/**409560 stores a native world center, and class4 receives it as min rather
 * than position. Input actor position is prepared; descriptors are native. */
export function nativeEnemyParticleDescriptor(actor,classId,{coordinateZ=-1}={}){
 if(![4,7,8].includes(classId))return null;const bounds=actorBounds(actor);if(!bounds)return null;
 const center=[0,1,2].map(k=>f(f(bounds[k]+bounds[k+3])*.5)),q=((actor.yawIndex+4096)&8191),s=sin(q),c=sin((q+2048)&8191),p=actor.position;
 const position=[f(f(f(center[0]*c)+f(center[2]*s))+p.x),f(center[1]+p.y),f(f(f(center[2]*c)-f(center[0]*s))+f(p.z*coordinateZ))];
 return {classId,position:classId===4?[0,0,0]:position,min:classId===4?position:[0,0,0],max:[0,0,0]};
}
export function nativePlayerHurtParticleDescriptor(player,{coordinateZ=player.coordinateZ??-1}={}){const p=player.position;return{classId:8,position:[f(p.x),f(p.y+64),f(p.z*coordinateZ)],min:[0,0,0],max:[0,0,0]};}
export class NativeEnemyParticles {
 constructor({random,coordinateZ=-1}={}){Object.assign(this,{random,coordinateZ});this.groups=new Map();this.nextId=0;this.lastBatch=-1;}
 uniform(){return f(this.random.next()/4294967296);}
 color(){const kind=Math.trunc(f(this.uniform()*3));if(kind===0)return 0xffff6464;if(kind===1)return((Math.trunc(f(this.uniform()*255))<<8)|0xff640064)>>>0;if(kind===2)return(Math.trunc(f(this.uniform()*255))|0xff646400)>>>0;
  const green=Math.trunc(f(this.uniform()*255)),blue=Math.trunc(f(this.uniform()*255)),red=Math.trunc(f(this.uniform()*255));return((red<<16)|(green<<8)|blue|0xff000000)>>>0;}
 initialize(g){const four=g.record.classId===4;this.uniform();const p={position:(four?g.record.min:g.record.position).slice(),velocity:four?[0,f(5.6),0]:[f(4-f(this.uniform()*8)),5,f(4-f(this.uniform()*8))],acceleration:[0,f(four?.036:-1.2),0],age:0,lifetime:four?75:0,growth:four?0:add(this.uniform(),.5),color:this.color(),size:0,rgba:0,rotation:[0,0,0],drawPosition:[0,0,0],drawFlags:1,drawn:false};return p;}
 spawnEmitter(record){if(![4,8].includes(record.classId))return null;const r=structuredClone(record);r.position=(r.position||r.min||[0,0,0]).map(f);r.min=(r.min||r.position).map(f);r.max=(r.max||r.position).map(f);const four=r.classId===4,id=this.nextId++,g={id,record:r,age:0,counter:0,capacity:four?8:64,lifetime:four?100:25,spawnInterval:four?4:0,particles:[],light:four?{position:[0,0,0],color:[255,255,255],radius:0}:null};
  this.groups.set(id,g);this.scheduler?.allocate(this.schedulerName,id,r.classId);for(let i=0;i<(four?1:64);i++)g.particles.push(this.initialize(g));if(four)this.scheduler?.allocateLight(this.schedulerName,id);return id;}
 remove(id){if(this.groups.delete(id))this.scheduler?.release(this.schedulerName,id);}
 stepGroup(id){const g=this.groups.get(id);if(!g)return;if(++g.age>=g.lifetime){this.remove(id);return;}const four=g.record.classId===4;
  if(four){if(g.particles.length<g.capacity&&g.counter>g.spawnInterval){g.particles.push(this.initialize(g));g.counter=0;}g.counter++;}
  for(let i=0;i<g.particles.length;i++){const p=g.particles[i];p.position=p.position.map((v,k)=>f(v+p.velocity[k]));p.velocity=p.velocity.map((v,k)=>f(v+p.acceleration[k]));p.age++;
   const alpha=Math.max(0,f(f(1-f(p.age/(four?p.lifetime:g.lifetime)))*255));p.rgba=((Math.trunc(alpha)<<24)|(p.color&0xffffff))>>>0;p.drawn=true;
   if(four){const angle=mul(p.age,.157),radius=p.age*2;p.size=radius;p.drawPosition=[f(mul(Math.cos(angle),radius)+p.position[0]),p.position[1],f(mul(Math.sin(angle),radius)+p.position[2])];p.rotation=[0,0,Math.trunc(f(this.uniform()*65535))&65535];p.drawFlags=(p.drawFlags&0xef)|0xc;
    if(i===0)g.light={position:p.position.slice(),color:[p.color>>>16&255,p.color>>>8&255,p.color&255],radius:128};
   }else{p.size=mul(f(mul(alpha,.00392156862745098)*p.growth),12);p.drawPosition=p.position.slice();p.rotation=[0,0,0];p.drawFlags|=0x1c;}
  }
 }
 lightFor(id){const g=this.groups.get(id);return g?.light?{...g.light,position:g.light.position.map((v,k)=>k===2?v*this.coordinateZ:v)}:null;}
 get lights(){return [...this.groups.values()].filter(g=>g.light).map(g=>({...g.light,position:g.light.position.map((v,k)=>k===2?v*this.coordinateZ:v)}));}
 update(tick){if(tick&3)return;const batch=tick>>>2;if(batch<=this.lastBatch)return;this.lastBatch=batch;for(const id of this.groups.keys())this.stepGroup(id,tick);}
 capture(){return{groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
 restore(s){this.groups=new Map(structuredClone(s.groups));this.nextId=s.nextId;this.lastBatch=s.lastBatch;}
}
