const f=Math.fround;
/** Native smoke3, bubbles5 and their surface ripple6. Particle XYZ remain
 * native; all rendering converts to prepared coordinates at the boundary. */
export class NativeAmbientParticles {
 constructor({random,coordinateZ=-1}={}){this.random=random;this.coordinateZ=coordinateZ;this.groups=new Map();this.nextId=0;this.lastBatch=-1;this.events=[];}
 uniform(){return f(this.random.next()/4294967296);}
 init(group,id,previous){const r=group.record,p={id,position:r.min.slice(),velocity:[0,0,0],acceleration:[0,0,0],age:0,lifetime:0,growth:0,height:0,fade:0,dead:false,
  rgba:previous?.rgba||0,rotation:previous?.rotation?.slice()||[0,0,0],size:previous?.size||0,drawPosition:previous?.drawPosition?.slice()||[0,0,0],drawFlags:previous?.drawFlags||1,drawn:previous?.drawn||false};
  if(r.classId===3){p.velocity[1]=f(f((r.param2>>>0)*f(f(this.uniform()*.4000000059604645)+1.5))*.01);p.lifetime=Math.trunc(f(Math.abs(f(r.max[1]-r.min[1]))/p.velocity[1]));}
  else if(r.classId===5){const u=this.uniform();p.position[0]=f(f(u*f(r.max[0]-r.min[0]))+r.min[0]);p.position[2]=f(f((r.flags===1?u:this.uniform())*f(r.max[2]-r.min[2]))+r.min[2]);p.growth=f(f(this.uniform()+.5)*.7);p.age=Math.trunc(f(this.uniform()*600));
   p.height=r.max[1];p.velocity[1]=f(f(f(p.growth*.14285714285714285)+.1)*4);p.acceleration[1]=f(.000004);if(!previous)p.rgba=0xc8787878;
  }else{p.position=r.position.slice();p.position[1]=f(p.position[1]+4);p.growth=f(r.param1>>>0);p.rgba=0x0fffffff;}
  return p;
 }
 spawnEmitter(record){if(![3,5,6].includes(record.classId))return null;const r={param1:0,param2:0,param3:0,param4:0,flags:0,color:0,...structuredClone(record)};r.min=r.min.map(f);r.max=r.max.map(f);r.position=(r.position||r.min).map(f);
  const id=this.nextId++,smoke=r.classId===3,ripple=r.classId===6,capacity=ripple?1:smoke?Math.trunc(f(f(Math.abs(f(r.max[1]-r.min[1]))*.015625)+(r.param1>>>0))):r.param1;
  const group={id,record:r,capacity,age:0,counter:0,spawnInterval:ripple?0:smoke?Math.trunc(f(3500/(r.param2>>>0))):r.param2,lifetime:ripple?Math.trunc(f(((r.param2-r.param1)>>>0)/f((r.param3>>>0)*.1))):0,particles:[]};
  this.scheduler?.allocate(this.schedulerName,id,r.classId,{phase:'simulation',fast:false});this.groups.set(id,group);
  const initial=ripple?1:smoke?capacity>>>1:r.param2===0?capacity:1;for(let i=0;i<initial;i++)group.particles.push(this.init(group,i));return id;
 }
 spawnRipple(position,size){const event={classId:6,position:position.slice(),param1:2,param2:Math.trunc(f(f(size*f(1/3))*128)),param3:10};this.events.push(event);return this.spawnEmitter({...event,min:[0,0,0],max:[0,0,0]});}
 remove(id){if(this.groups.delete(id))this.scheduler?.release(this.schedulerName,id);}
 stepGroup(id){const g=this.groups.get(id);if(!g)return;const r=g.record,smoke=r.classId===3,ripple=r.classId===6;if(ripple&&++g.age>=g.lifetime){this.remove(id);return;}
  if(g.particles.length<g.capacity&&g.counter>g.spawnInterval){g.particles.push(this.init(g,g.particles.length));g.counter=0;}g.counter++;if(smoke)g.age++;
  let deadBefore=0;for(let i=0;i<g.particles.length;i++){let p=g.particles[i];if(p.dead){deadBefore++;continue;}p.position=p.position.map((n,k)=>f(n+p.velocity[k]));p.velocity=p.velocity.map((n,k)=>f(n+p.acceleration[k]));p.age++;
   if(smoke){if(p.age>=p.lifetime){p=this.init(g,p.id,p);g.particles[i]=p;}p.fade=p.fade>.9?1:f(p.fade+.05);p.size=f(f((r.param2>>>0)*f(f(p.age*1.8)+16))*.01);
    p.rgba=((Math.trunc(f(f(f(1-f(p.age/p.lifetime))*p.fade)*255))<<24)|(r.color&0xffffff))>>>0;p.rotation=[0,0,(((i&1)*2-1)*p.age&255)<<8];p.drawPosition=p.position.slice();p.drawFlags=(p.drawFlags&0xef)|0xc;
   }else if(!ripple){if(p.position[1]>=p.height){if(r.flags===0)this.spawnRipple([p.position[0],p.height,p.position[2]],p.growth);if(r.param4===0){p=this.init(g,p.id,p);g.particles[i]=p;}else{p.dead=true;p.drawn=false;continue;}}
    const offset=f(f(p.growth*16)*Math.cos(f(p.age*.13955555555555557)));p.drawPosition=p.position.slice();const axis=(i&1)?0:2;p.drawPosition[axis]=f(p.drawPosition[axis]+offset);p.size=f(p.growth*8);p.rotation=[0,0,0];p.drawFlags|=0x1c;
   }else{const alpha=Math.max(0,f(f(1-f(p.age/g.lifetime))*255));p.size=f(f(f((r.param3>>>0)*.1)*p.age)+p.growth);p.drawPosition=p.position.slice();p.rotation=[0x3fff,0,0];p.drawFlags&=0xe3;p.rgba=((Math.trunc(alpha)<<24)|0x4b4b50)>>>0;}
   p.drawn=true;
  }if(!smoke&&!ripple&&r.param4===1&&deadBefore===g.capacity)this.remove(id);
 }
 update(tick){const batch=Math.floor(tick/4);if((tick&3)||batch<=this.lastBatch)return;this.lastBatch=batch;this.events.length=0;for(const id of this.groups.keys())this.stepGroup(id);}
 capture(){return {groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
 restore(snapshot){this.groups=new Map(structuredClone(snapshot?.groups||[]));this.nextId=snapshot?.nextId||0;this.lastBatch=snapshot?.lastBatch??-1;this.events.length=0;}
}
