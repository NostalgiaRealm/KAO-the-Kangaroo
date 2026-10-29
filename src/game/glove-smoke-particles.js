import {nativeMultiply as mul} from './native-float.js';
const f=Math.fround,point=p=>Array.isArray(p)?p:[p.x,p.y,p.z];

/** Original glove49 (4903a0/48fd70/48fe60) and RunAni smoke51
 * (490f50/490c40/490d50). Particle and retained glove XYZ are native. */
export class NativeGloveSmokeParticles {
  constructor({random,coordinateZ=-1,getPlayer,sounds,getTick=()=>0,spawn,sharedState={}}={}){
    Object.assign(this,{random,coordinateZ,getPlayer,sounds,getTick,spawn,sharedState});
    this.groups=new Map();this.nextId=0;this.lastBatch=-1;this.events=[];
    // Process globals survive scene unload/load as well as checkpoint/retry.
    sharedState.glovePosition??=[0,0,0];sharedState.runSmokeCount??=0;
  }
  get glovePosition(){return this.sharedState.glovePosition;}
  set glovePosition(position){this.sharedState.glovePosition=position;}
  get runSmokeCount(){return this.sharedState.runSmokeCount;}
  set runSmokeCount(count){this.sharedState.runSmokeCount=count;}
  uniform(){return f(this.random.next()/4294967296);}
  prepared(p){return p.map((v,k)=>k===2?v*this.coordinateZ:v);}
  init(g,id,previous){
    const glove=g.record.classId===49;
    const p={id,position:g.record.position.slice(),velocity:[0,0,0],acceleration:[0,0,0],age:0,
      drawPosition:previous?.drawPosition.slice()||[0,0,0],size:previous?.size||0,rgba:previous?.rgba||0,
      rotation:previous?.rotation.slice()||[0,0,0],drawFlags:previous?.drawFlags||1,drawn:previous?.drawn||false};
    if(glove){
      p.velocity=[f(1.5-f(this.uniform()*3)),0,f(1.5-f(this.uniform()*3))];p.acceleration[1]=f(-.16);
      p.lifetime=Math.trunc(f(f(this.uniform()*32)+20));p.growth=f(f(this.uniform()+.5)*8);p.color=0xff2020;
    }else{
      const player=this.getPlayer();g.record.position=point(player.position).map((n,k)=>f(k===2?n*(player.coordinateZ??this.coordinateZ):n));
      g.record.position[1]=f(g.record.position[1]+8);p.position=g.record.position.slice();p.velocity[1]=3;
      p.lifetime=Math.trunc(f(f(this.uniform()*15)+5));p.growth=f(f(this.uniform()*.5)+1);p.color=0x808080;
    }
    return p;
  }
  spawnEmitter(record){
    if(![49,51].includes(record.classId))return null;
    const r={param1:0,param2:0,param3:0,param4:0,flags:0,...structuredClone(record)};r.position=(r.position||r.min||[0,0,0]).map(f);
    const id=this.nextId++,glove=r.classId===49,g={id,record:r,capacity:glove?128:1,age:0,counter:0,spawnInterval:glove?1:0,particles:[],light:null,
      bounds:{min:[-65553,-65553,-65553],max:[65553,65553,65553]}};
    if(glove)r.param3=512;
    this.scheduler?.allocate(this.schedulerName,id,r.classId,{phase:'simulation',fast:false});this.groups.set(id,g);g.particles.push(this.init(g,0));if(glove)this.scheduler?.allocateLight(this.schedulerName,id);
    if(glove)this.sounds?.play('engine/rekawica',this.getTick());return id;
  }
  startGlove(){return this.spawnEmitter({classId:49,name:'glove-trail',position:this.glovePosition.slice(),flags:0});}
  moveGlove(position){this.glovePosition=point(position).map(f);}
  finishGlove(id,reason){const g=this.groups.get(id);if(g){g.record.position=this.glovePosition.slice();g.record.flags=reason==='hit'?1:2;}}
  stepGroup(id){
    const g=this.groups.get(id);if(!g)return;const glove=g.record.classId===49;g.age++;
    if(glove){
      if(g.particles.length<g.capacity&&g.counter>=g.spawnInterval&&!g.record.flags){
        for(let n=0;n<3&&g.particles.length<g.capacity;n++)g.particles.push(this.init(g,g.particles.length));g.counter=0;
      }g.counter++;
    }
    let alive=0;
    for(let i=0;i<g.particles.length;i++){
      let p=g.particles[i];p.position=p.position.map((v,k)=>f(v+p.velocity[k]));p.velocity=p.velocity.map((v,k)=>f(v+p.acceleration[k]));p.age++;
      if(glove&&p.age>p.lifetime){if(g.record.flags)continue;p=this.init(g,i,p);g.particles[i]=p;}
      alive++;
      p.size=glove?f(p.growth-mul(p.age,.01)):f(f(f(p.age*p.growth)*6)+8);
      p.rotation=[0,0,glove?(p.age<<6)&65535:(p.age&127)<<9];p.drawPosition=p.position.slice();p.drawFlags=(p.drawFlags&0xef)|0xc;
      p.rgba=((Math.trunc(Math.max(0,f(f(1-f(p.age/p.lifetime))*255)))<<24)|p.color)>>>0;p.drawn=true;
    }
    if(glove){
      if(g.record.flags&&g.record.flags!==0xffffffff){
        g.record.flags=0xffffffff;const center=this.glovePosition.slice();center[1]=f(center[1]-32);
        const event={classId:30,position:[0,0,0],min:center.map(v=>f(v-20)),max:center.map(v=>f(v+20)),param1:0,param2:0,flags:1};
        this.events.push(event);this.spawn?.(event);this.sounds?.play('engine/glove',this.getTick(),{position:this.prepared(center),near:512,far:1024});
      }
      const radius=g.record.flags?f(f(1-f((g.particles.length-alive)/g.particles.length))*512):512;
      g.light={position:this.prepared(g.record.position),color:[510,64,64],radius};
      if(!alive&&g.record.flags)this.remove(id);
      g.record.position=this.glovePosition.slice();
    }else if(g.age>g.particles[0].lifetime)this.remove(id);
  }
  /**477610 calls this after pool traversal; these producers run even during
   * checkpoint suspension. Newly created smoke waits until the next batch. */
  afterSimulationBatch(tick,player=this.getPlayer()){
    if((tick&3)||!player||player.enabled===false)return;
    const names=[...player.motions.keys()],index=value=>typeof value==='number'?value:names.indexOf(String(value).toLowerCase());
    const source=index((player.completedDraw??player).sourceAnimation),run=index(player.config.RunAni);
    if(source===run&&!(tick&7)&&this.runSmokeCount<6){this.spawnEmitter({classId:51,name:'run-smoke',position:[0,0,0]});this.runSmokeCount++;}
    if(source===2)this.runSmokeCount=0;
  }
  get lights(){return [...this.groups.values()].flatMap(g=>g.light?[g.light]:[]);}
  remove(id){if(this.groups.delete(id))this.scheduler?.release(this.schedulerName,id);}
  update(tick,player){if((tick&3)||Math.floor(tick/4)<=this.lastBatch)return;this.lastBatch=Math.floor(tick/4);this.events.length=0;for(const id of this.groups.keys())this.stepGroup(id);this.afterSimulationBatch(tick,player);}
  capture(){return structuredClone({groups:[...this.groups],nextId:this.nextId,lastBatch:this.lastBatch,glovePosition:this.glovePosition,runSmokeCount:this.runSmokeCount});}
  restore(s){s=structuredClone(s);this.groups=new Map(s.groups);for(const key of ['nextId','lastBatch','glovePosition','runSmokeCount'])this[key]=s[key];this.events=[];}
}
