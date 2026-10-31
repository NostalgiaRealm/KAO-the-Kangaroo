/** Original teleportB38 and its six star39 children:48be00/48bb40/48b710/48b830.
 * Coordinates remain native inside groups; renderer and light adapters reflect Z.
 * These kernels consume neither of the original random streams. */
import {nativeMultiply} from './native-float.js';
const f=Math.fround,phases=[[15,0,1],[25,150,0],[35,300,0],[45,600,1],[10,780,0],[20,750,0]];
export class NativeTeleportBParticles {
  constructor({coordinateZ=-1,sounds,getTick=()=>0}={}){
    Object.assign(this,{coordinateZ,sounds,getTick});this.groups=new Map();this.nextId=0;this.lastBatch=-1;
  }
  spawnEmitter(record){
    const r={param1:0,param2:0,flags:0,...structuredClone(record)};r.min=r.min.map(f);r.max=r.max.map(f);
    const id=this.nextId++,parent=r.classId===38;
    const group={id,record:r,age:parent?0:r.param2>>>0,counter:0,capacity:parent?1:30,period:r.param1>>>0,
      position:r.min.slice(),previousPosition:parent?[0,0,0]:r.min.slice(),children:[],particles:[],light:null,
      bounds:parent?null:{min:r.min.map(v=>f(v-256)),max:r.min.map(v=>f(v+256))}};
    this.scheduler?.allocate(this.schedulerName,id,r.classId,{whileSuspended:parent});this.groups.set(id,group);
    if(parent){
      for(const [period,phase,flags]of phases)group.children.push(this.spawnEmitter({...r,classId:39,param1:period,param2:phase,flags}));
      group.soundId=`teleportB:${id}`;
      this.sounds?.play('engine/telepb',this.getTick(),{id:group.soundId,position:r.min.map((v,k)=>k===2?v*this.coordinateZ:v),near:16,far:600});
    }else{
      this.initializeParticle(group,{id:0});
      if(r.flags)this.scheduler?.allocateLight(this.schedulerName,id);
      if(r.flags)group.light={position:{x:r.min[0],y:r.min[1],z:r.min[2]*this.coordinateZ},color:[64,512,64],radius:128};
    }
    return id;
  }
  initializeParticle(group,p){
    Object.assign(p,{position:group.position.slice(),origin:group.position.slice(),velocity:group.position.map((v,k)=>f(f(v-group.previousPosition[k])*f(.1))),
      acceleration:[0,0,0],age:0,lifetime:60,growth:15,color:0xff00ff00});
    if(p.drawn===undefined){Object.assign(p,{size:0,rgba:0,rotation:[0,0,0],drawPosition:[0,0,0],drawFlags:1,drawn:false});group.particles.push(p);}
    return p;
  }
  remove(id){
    const group=this.groups.get(id);if(!group)return;
    for(const child of group.children)this.remove(child);
    if(group.soundId)this.sounds?.stop(group.soundId,this.getTick());
    this.groups.delete(id);this.scheduler?.release(this.schedulerName,id);
  }
  stepGroup(id){
    const group=this.groups.get(id);if(!group||group.record.classId===38)return;
    group.age=(group.age+1)>>>0;
    if(group.particles.length<group.capacity&&group.counter>=2){this.initializeParticle(group,{id:group.particles.length});group.counter=0;}
    group.counter=(group.counter+1)>>>0;group.previousPosition=group.position.slice();
    const angle=f(nativeMultiply(group.age,3.14)/group.period),anchor=group.record.min;
    group.position=[f(f(Math.sin(angle)*48)+anchor[0]),f(f(f(f(Math.sin(nativeMultiply(group.age,.052333333333333336))+1)*.5)*100)+anchor[1]),f(f(Math.cos(angle)*48)+anchor[2])];
    for(const p of group.particles){
      for(let k=0;k<3;k++){p.position[k]=f(p.position[k]+p.velocity[k]);p.velocity[k]=f(p.velocity[k]+p.acceleration[k]);}
      p.age++;const ratio=Math.min(1,f(p.age/p.lifetime)),alpha=f(f(1-ratio)*255);
      let size=f(f(alpha*p.growth)*.00390625);if(ratio<.1)size=f(f(size*ratio)*10);
      const angle=(p.id+p.age*2)*1024;
      //PD145: written in place; capture and restore copy these records.
      p.size=size;p.rgba=((Math.trunc(alpha)<<24)|0xffffff)>>>0;if(p.rotation){p.rotation[0]=0;p.rotation[1]=0;p.rotation[2]=angle&65535;}else p.rotation=[0,0,angle&65535];
      p.drawFlags=(p.drawFlags&0xef)|0xc|(angle===-65536?16:0);if(p.drawPosition){p.drawPosition[0]=p.position[0];p.drawPosition[1]=p.position[1];p.drawPosition[2]=p.position[2];}else p.drawPosition=p.position.slice();p.drawn=true;
      if(p.age>=p.lifetime)this.initializeParticle(group,p);
    }
    if(group.light)group.light.position={x:group.position[0],y:group.position[1],z:group.position[2]*this.coordinateZ};
  }
  update(tick){const batch=Math.floor(tick/4);if((tick&3)||batch<=this.lastBatch)return;this.lastBatch=batch;for(const id of this.groups.keys())this.stepGroup(id,tick);}
  get lights(){return [...this.groups.values()].map(g=>g.light).filter(Boolean);}
  capture(){return {groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
  restore(s){this.groups=new Map(structuredClone(s.groups));this.nextId=s.nextId;this.lastBatch=s.lastBatch;}
}
