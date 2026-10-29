/** Original class21 torch and class23 flamer. Particle coordinates stay in
 * native world axes; conversion occurs at collision/render boundaries. */
import { electricityHitsSphere } from './electricity.js';
import { damagePlayer } from './pickups.js';
const f=Math.fround,point=a=>({x:a[0],y:a[1],z:a[2]});
const length=a=>f(Math.sqrt(f(f(f(a[2]*a[2])+f(a[1]*a[1]))+f(a[0]*a[0]))));
export class NativeFlameHazards {
  constructor({random,coordinateZ=-1,sounds,getTick=()=>0}={}) {
    this.random=random;this.coordinateZ=coordinateZ;this.sounds=sounds;this.getTick=getTick;
    this.groups=new Map();this.nextId=0;this.lastBatch=-1;this.torchIndex=0;this.events=[];
  }
  uniform(){return f(this.random.next()/4294967296);}
  init(group,id) {
    const r=group.record,torch=r.classId===21,p={id,age:0,fade:0,drawn:false,active:!torch};
    if(torch) {
      p.position=[f(f(r.min[0]+5)-f(this.uniform()*10)),f(f(r.min[1]+6)-f(this.uniform()*12)),f(f(r.min[2]+5)-f(this.uniform()*10))];
      p.velocity=[0,1,2].map(()=>f(2*f(2-f(this.uniform()*4))));p.lifetime=Math.trunc(f(f(this.uniform()*15)+10));p.growth=f(this.uniform()+.2);
    } else {
      const delta=r.max.map((n,i)=>f(n-r.min[i])),distance=length(delta),inverse=distance>0?f(1/distance):1;
      p.position=r.min.slice();p.velocity=delta.map(n=>f(f(n*inverse)*4));
      p.lifetime=Math.trunc(f(distance/length(p.velocity)));p.growth=0;
    }
    return p;
  }
  spawnEmitter(record) {
    if(record.classId!==21&&record.classId!==23)return null;
    const r={flags:0,param1:0,param2:0,param3:0,param4:0,color:0xffffff,...structuredClone(record)};r.min=r.min.map(f);r.max=r.max.map(f);
    const distance=length(r.min.map((n,i)=>f(n-r.max[i]))),torch=r.classId===21,id=this.nextId++;
    this.scheduler?.allocate(this.schedulerName,id,r.classId,{whileSuspended:r.classId===21});
    const group={id,record:r,capacity:torch?r.param1:Math.min(16,Math.trunc(f(distance/16))),age:0,counter:0,particles:[],light:null,soundStarted:false,soundId:`flame:${id}`};
    if(group.capacity<1)throw new RangeError('Original flame particle capacity is zero');
    group.particles.push(this.init(group,0));
    if(torch){group.age=Math.trunc(f(this.uniform()*10000));group.soundThreshold=group.age+(this.torchIndex++%10)*2;}
    else group.soundThreshold=group.capacity;
    this.groups.set(id,group);if(torch&&r.param4)this.scheduler?.allocateLight(this.schedulerName,id);
    if(!torch)this.startSound(group,'engine/flamer',r.min.map((n,i)=>f((n+r.max[i])*.5)),f(distance*.1),f(distance*4));
    else if(r.flags===1)this.startSound(group,'engine/lont',r.min,0,512); //4829b9-4829d6: handle-1 of engine/torch is engine/lont (fuse)
    return id;
  }
  startSound(group,sample,position,near,far) {
    group.soundStarted=true;const prepared=position.map((n,i)=>i===2?n*this.coordinateZ:n),tick=this.getTick();
    this.sounds?.play(sample,tick,{id:group.soundId,position:prepared,near,far});
  }
  remove(id) {const group=this.groups.get(id);if(!group)return;this.sounds?.stop(group.soundId,this.getTick());this.groups.delete(id);this.scheduler?.release(this.schedulerName,id);}
  updateLight(group) {
    const r=group.record,t=group.age;if(!r.param4||(t&1))return;
    const amplitude=r.param3,sin=n=>Math.sin(f(t*n)),cos=n=>Math.cos(f(t*n));
    const position=[f(f(f(sin(.314)*cos(.3925))*amplitude)+r.min[0]),
      f(f(f(f(sin(.17444444444444446)*sin(.22428571428571428))*amplitude)+r.min[1])+128),
      f(f(f(cos(.24153846153846154)*cos(.20933333333333334))*amplitude)+r.min[2])];
    group.light={position:position.map((n,i)=>i===2?n*this.coordinateZ:n),color:[(r.color>>>16)&255,(r.color>>>8)&255,r.color&255],
      radius:f(r.param4*f(f(f(f(cos(.157)*cos(.314))*sin(.20933333333333334))*.25)+1))};
  }
  flameDamage(group,tick,player,enemies) {
    const last=group.particles.at(-1),ratio=f(last.age/last.lifetime);group.volume=f(1-ratio);
    const min=[65535,65535,65535],max=[-65535,-65535,-65535];
    for(const p of group.particles)if(p.active)for(let i=0;i<3;i++){min[i]=Math.min(min[i],p.position[i]);max[i]=Math.max(max[i],p.position[i]);}
    if(!(ratio<f(.8)))return;
    const a=point(min),b=point(max),native=p=>({x:p.x,y:p.y,z:p.z*this.coordinateZ});
    for(const actor of enemies?.actors||[])if(actor.state!==5&&actor.state!==255&&actor.state!==-1&&actor.destroyable) {
      const center=native(actor.position);
      if([40,70].some(height=>electricityHitsSphere(a,b,{...center,y:f(center.y+height)},40))){actor.state=5;enemies?.spawnActorParticle?.(actor,4);enemies?.spawnActorParticle?.(actor,7);actor.noRespawn=true;this.events.push({type:'flamer-enemy-hit',actor,particles:[4,7]});}
    }
    if(player&&group.record.flags!==1) {
      const center=native(player.position);
      if(electricityHitsSphere(a,b,{...center,y:f(center.y+40)},48)||electricityHitsSphere(a,b,{...center,y:f(center.y+80)},40)) {
        const applied=damagePlayer(player,20,{tick,direction:player.yawUnits});this.events.push({type:'flamer-contact',group:group.id,applied});
      }
    }
  }
  update(tick,player,enemies) {
    this.events.length=0;const batch=Math.floor((tick+1)/4);if(((tick+1)&3)||batch<=this.lastBatch)return;this.lastBatch=batch;
    for(const group of this.groups.values())this.stepGroup(group.id,tick,player,enemies);
  }
  stepGroup(id,tick,player,enemies){const group=this.groups.get(id);if(!group)return;
      const torch=group.record.classId===21;
      if(torch){group.age++;if(!group.soundStarted&&group.age>group.soundThreshold)this.startSound(group,'engine/torch',group.record.min,16,1024);this.updateLight(group);}
      if(group.particles.length<group.capacity&&group.counter>3){group.particles.push(this.init(group,group.particles.length));group.counter=0;}
      group.counter++;if(!torch){group.age++;this.flameDamage(group,tick,player,enemies);}
      let lastAlpha=0;
      for(let i=0;i<group.particles.length;i++) {
        let p=group.particles[i];p.position=p.position.map((n,k)=>f(n+p.velocity[k]));if(torch)p.velocity[1]=f(p.velocity[1]+f(-.15));p.age++;
        if(torch?p.age>p.lifetime:p.age>=p.lifetime) {
          if(torch||group.age<20){p=this.init(group,p.id);group.particles[i]=p;}else p.active=false;
        }
        let alpha;
        if(torch){alpha=f(f(1-f(p.age/p.lifetime))*255);if(group.record.param4===1)alpha=f(alpha*f(1-f(group.age/(group.record.param2>>>0))));alpha=alpha>127?255:Math.max(0,f(alpha*2));
          p.size=f(p.age*.5+p.growth*4);p.rotation=Math.trunc(f(this.uniform()*65535))&65535;
        } else {
          if(p.active){p.fade=p.fade>.9?1:f(p.fade+.1);alpha=f(f(f(1-f(p.age/p.lifetime))*p.fade)*255);}else alpha=0;
          p.size=f(p.age+32);p.rotation=(((i&1)*2-1)*p.age&63)*1024;
        }
        p.alpha=Math.trunc(alpha);lastAlpha=alpha;p.drawn=true;
      }
      if(!torch){this.sounds?.volume?.(group.soundId,group.volume,tick);if(lastAlpha===0)this.remove(group.id);}
  }
  get lights(){return [...this.groups.values()].map(g=>g.light).filter(Boolean);}
  capture(){return {groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch,torchIndex:this.torchIndex};}
  restore(snapshot){this.groups=new Map(structuredClone(snapshot?.groups||[]));this.nextId=snapshot?.nextId||0;this.lastBatch=snapshot?.lastBatch??-1;this.torchIndex=snapshot?.torchIndex||0;this.events.length=0;}
}
