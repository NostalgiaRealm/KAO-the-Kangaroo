const f=Math.fround;
const point=p=>Array.isArray(p)?p:[p.x,p.y,p.z];

/** Original class25:484820 constructs bubbles5, ring6, then16 droplets.
 * Each completed droplet creates47a180's existing ring/line splash. */
export class NativeWaterEntryParticles {
  constructor({random,coordinateZ=-1,getPlayer,spawn,spawnSplash,sounds,getTick=()=>0}={}) {
    Object.assign(this,{random,coordinateZ,getPlayer,spawn,spawnSplash,sounds,getTick});
    this.groups=new Map();this.nextId=0;this.lastBatch=-1;this.events=[];
  }
  uniform(){return f(this.random.next()/4294967296);}
  spawnEmitter(record){
    if(record.classId!==25)return null;
    const r={...structuredClone(record)},hero=r.heroPosition||point(this.getPlayer().position).map((n,k)=>k===2?n*this.coordinateZ:n),surface=r.max.map(f);
    // Five draws precede both child construction calls. Their initializers
    // consume the same stream before the droplet group reserves its slot.
    const min=[f(hero[0]-f(this.uniform()*32)),0,f(hero[2]-f(this.uniform()*32))];
    min[1]=f(hero[1]-f(16-f(this.uniform()*8)));
    const max=[f(f(this.uniform()*32)+hero[0]),surface[1],f(f(this.uniform()*32)+hero[2])];
    const bubbles={classId:5,name:'water-entry-bubbles',position:[0,0,0],min,max,param1:8,param2:1,param3:0,param4:1,flags:0,color:0};
    this.events.push(bubbles);this.spawn?.(bubbles);
    const ring={classId:6,name:'water-entry-ring',position:surface.slice(),min:[0,0,0],max:[0,0,0],param1:32,param2:240,param3:45,param4:1,flags:0,color:0};
    this.events.push(ring);this.spawn?.(ring);
    const id=this.nextId++,g={id,record:{...r,position:surface},capacity:16,age:0,counter:0,particles:[],bounds:{min:[-65553,-65553,-65553],max:[65553,65553,65553]}};
    this.groups.set(id,g);this.scheduler?.allocate(this.schedulerName,id,25,{phase:'simulation',fast:false});
    for(let i=0;i<16;i++){
      const angle=f(f(this.uniform()*360)*.017444444444444446),dx=f(this.uniform()*2),dz=f(this.uniform()*2);
      const vx=f(f(Math.sin(angle)+dx)-1),vy=f(f(this.uniform()*6)+10),vz=f(f(Math.cos(angle)+dz)-1),growth=f(f(this.uniform()*.25)+.45);
      g.particles.push({id:i,position:surface.slice(),velocity:[vx,vy,vz],acceleration:[0,-1,0],age:0,dead:false,growth,
        drawPosition:[0,0,0],size:0,rotation:[0,0,0],rgba:0,drawFlags:1,drawn:false});
    }
    const tick=this.getTick();
    this.sounds?.play('engine/splash',tick);
    this.sounds?.play('engine/babelki',tick,{position:surface.map((n,k)=>k===2?n*this.coordinateZ:n),near:256,far:500});
    return id;
  }
  stepGroup(id){
    const g=this.groups.get(id);if(!g)return;
    for(const p of g.particles){
      if(p.dead){p.rgba=0x8080a0;continue;}
      if(p.position[1]>=g.record.position[1]){
        p.position=p.position.map((n,k)=>f(n+p.velocity[k]));p.velocity=p.velocity.map((n,k)=>f(n+p.acceleration[k]));p.age++;
        p.size=f(f(p.growth*4)*2);p.drawPosition=p.position.slice();p.drawFlags=(p.drawFlags&0xef)|0xc;p.rotation=[0,0,0];p.rgba=0xff8080a0;p.drawn=true;
      }else{
        g.age++;p.dead=true;
        this.events.push({kind:'splash',position:p.position.slice(),scale:f(.6)});
        this.spawnSplash?.(p.position.slice(),f(.6));
      }
    }
    //The source removes at count-1, even if one droplet remains alive.
    if(g.age>=g.particles.length-1)this.remove(id);
  }
  remove(id){if(this.groups.delete(id))this.scheduler?.release(this.schedulerName,id);}
  update(tick){const batch=Math.floor(tick/4);if((tick&3)||batch<=this.lastBatch)return;this.lastBatch=batch;this.events.length=0;for(const id of this.groups.keys())this.stepGroup(id);}
  capture(){return {groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
  restore(s){this.groups=new Map(structuredClone(s?.groups||[]));this.nextId=s?.nextId||0;this.lastBatch=s?.lastBatch??-1;this.events.length=0;}
}
