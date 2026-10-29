const f=Math.fround,copy=a=>a.slice();

/**485960 uses the descriptor bounds even if its separate origin differs.
 * This boundary accepts prepared XYZ, including reflected unsorted endpoints. */
export function nativeFlashDescriptor(record){
  const delta=record.max.map((v,i)=>f(v-record.min[i]));
  return {...record,type:30,position:record.min.map((v,i)=>f(f(v+record.max[i])*.5)),growth:f(f(Math.sqrt(f(f(f(delta[0]*delta[0])+f(delta[1]*delta[1]))+f(delta[2]*delta[2]))))*.005)}; //4859fe: FMUL double0.005
}

/** 004ab350 samples every max(1,faceCount>>3) original collision face.
 * Inputs use prepared world axes; the Y-up ballistic formulas are unchanged. */
export function nativeExplosionParticleDescriptors(state,bounds,faces) {
  if(state.nativeFlags&0x80000)return [{type:30,position:bounds.min.map((n,i)=>f((n+bounds.max[i])*.5)),growth:f(Math.hypot(...bounds.min.map((n,i)=>n-bounds.max[i]))*.005)}];
  const origin=[f((bounds.min[0]+bounds.max[0])*.5),f(bounds.min[1]-100),f((bounds.min[2]+bounds.max[2])*.5)],result=[];
  const stride=faces.length<9?1:faces.length>>>3;
  for(let i=0;i<faces.length;i+=stride) {
    const polygon=faces[i],coefficient=polygon.length===4?.25:f(1/3);
    const position=[0,1,2].map(axis=>f(polygon.reduce((sum,p)=>sum+p[axis],0)*coefficient));
    let direction=position.map((n,k)=>f(n-origin[k]));const length=f(Math.hypot(...direction));
    if(length>0){const reciprocal=f(1/length);direction=direction.map(n=>f(n*reciprocal));}
    direction=direction.map(n=>f(n*10));
    result.push({type:19,position,direction,...state.explosion});
  }
  return result;
}

/** Particle19 smoke00481c20/00481da0 and particle30 flash00485960/00485ac0.
 * All random draws use the scene's existing LCG; update once per4 native ticks. */
export class NativeObjectExplosionParticles {
  constructor(random){this.random=random;this.groups=[];this.nextId=0;this.lastBatch=-1;}
  smoke(group) {
    const d=group.descriptor,t=group.age*4,velocity=d.direction.map(n=>f(n*f(-.01)));
    return {id:group.particles.length,position:[f(t*d.direction[0]*d.speed+d.position[0]),f((t*d.direction[1]-t*t*d.gravity*.5)*d.spread+d.position[1]),f(t*d.direction[2]*d.speed+d.position[2])],
      velocity,age:0,lifetime:Math.trunc(this.random.next()/4294967296*10+8),growth:f(this.random.next()/4294967296*.5+.7),drawn:false};
  }
  spawn(descriptors) {
    for(const descriptor of descriptors) {
      const group={id:this.nextId++,descriptor:structuredClone(descriptor),age:0,counter:0,particles:[]};
      this.scheduler?.allocate(this.schedulerName,group.id,descriptor.type);
      for(const key of ['speed','spread','gravity','rate','growth'])if(group.descriptor[key]!==undefined)group.descriptor[key]=f(group.descriptor[key]);
      for(const key of ['position','direction'])if(group.descriptor[key])group.descriptor[key]=group.descriptor[key].map(f);
      if(descriptor.type===19)group.particles.push(this.smoke(group));
      else group.particles.push({id:0,position:copy(group.descriptor.position),age:0,lifetime:30,growth:group.descriptor.growth,drawn:false});
      this.groups.push(group);
    }
  }
  updateNativeTicks(tick) {
    const batch=Math.floor((tick+1)/4);if(((tick+1)&3)||batch<=this.lastBatch)return;this.lastBatch=batch;
    for(const group of [...this.groups])this.stepGroup(group.id,tick);
  }
  stepGroup(id,tick){const group=this.groups.find(g=>g.id===id);if(!group)return;
      const smoke=group.descriptor.type===19;
      if(smoke&&group.particles.length<2&&group.counter>2){group.particles.push(this.smoke(group));group.counter=0;}
      group.counter++;
      const rate=group.descriptor.rate??1;group.age=smoke&&Math.trunc(rate)!==0?Math.trunc(group.age+rate):group.age+1;
      if(group.age>(smoke?128:30)){this.remove(group.id);return;}
      for(let i=0;i<group.particles.length;i++) {
        let p=group.particles[i];
        if(smoke){p.position=p.position.map((n,k)=>f(n+p.velocity[k]));p.velocity[1]=f(p.velocity[1]+f(.05));}
        p.age++;
        if(smoke&&p.age>p.lifetime){const id=p.id;p=this.smoke(group);p.id=id;group.particles[i]=p;}
        p.size=f(p.age*p.growth*(smoke?8:16)+(smoke?16:64));
        p.alpha=Math.trunc(Math.max(0,(1-p.age/p.lifetime)*255*(1-group.age/128)));
        p.rotation=smoke?(p.age&127)*512:0;p.frame=smoke?0:Math.trunc(group.age/2);p.drawn=true;
      }
  }
  remove(id){this.groups=this.groups.filter(g=>g.id!==id);this.scheduler?.release(this.schedulerName,id);}
  capture(){return structuredClone({groups:this.groups,nextId:this.nextId,lastBatch:this.lastBatch});}
  restore(snapshot){this.groups=structuredClone(snapshot?.groups||[]);this.nextId=snapshot?.nextId||0;this.lastBatch=snapshot?.lastBatch??-1;}
}
