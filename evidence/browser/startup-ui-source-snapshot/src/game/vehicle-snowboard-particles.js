/** Attached snowboard35 spray/ribbon.48a850/489800/48a170 share original
 * ground/history/loops with42 but use emitter normals and surface marks. */
import {NativeSnowboardParticles} from './snowboard-particles.js';
import {nativeMultiply as mul,nativeAdd as add} from './native-float.js';
const f=Math.fround,angle=2047*.0007669904152862728,s=f(Math.sin(angle)),c=f(Math.sin(4095*.0007669904152862728));
export class NativeVehicleSnowboardParticles extends NativeSnowboardParticles {
 constructor(options={}){super(options);this.pending=new Set();this.diagnostics=[];}
 remove(id){super.remove(id);if(![...this.groups.values()].some(g=>g.invalidVehicle))this.pending.delete('class35 requires attached vehicle');}
 spawnEmitter(record){if(record.classId!==35)return null;const state=this.state(),r=structuredClone(record);r.position=(r.position||r.min).map(f);r.min=state.position.slice();
  const id=this.nextId++,capacity=this.vendor===0x1002&&[0x4742,0x4744,0x4749,0x4750].includes(this.device)?7:17,g={id,record:r,capacity,age:0,counter:0,renderMarks:r.renderMarks??0,particles:[],bounds:{min:[-65553,-65553,-65553],max:[65553,65553,65553]}};
  this.groups.set(id,g);this.scheduler?.allocate(this.schedulerName,id,35,{fast:true});
  for(const [key,name]of[['loopSound','engine/snowbord'],['secondLoopSound','engine/snowb1']])if(this.shared[key]===null){this.shared[key]=`vehicle:${key}`;this.audio.push({kind:'play',name});this.sounds?.play(name,this.getTick(),{id:this.shared[key],position:state.position.map((n,k)=>k===2?n*this.coordinateZ:n),near:1024,far:1024});}
  const origin=(r.position||r.min).map(f);this.history=Array.from({length:52},()=>({vertices:[origin.slice(),origin.slice()],position:origin.slice(),alpha:-1}));
  const ribbon=this.initialize(g,state);Object.assign(ribbon,{kind:'ribbon',drawFlags:0,vertices:[],rgba:[],drawn:false});g.particles.push(ribbon);this.play('engine/snowbl',state);return id;
 }
 updateEmitter(id,record){const g=this.groups.get(id);if(g)g.record=structuredClone(record);}
 initialize(g,state,previous){const normal=(g.record.normal||[0,0,0]).map(f),side=[f(f(normal[0]*c)+f(normal[2]*s)),normal[1],f(f(normal[2]*c)-f(normal[0]*s))],factor=f(f(8-f(this.uniform()*16))*4);
  const position=[f(f(side[0]*factor)-f(normal[0]*5)),6,f(f(side[2]*factor)-f(normal[2]*5))];
  const vy=mul(this.uniform(),.6000000238418579),vx=mul(this.uniform(),1.600000023841858),vz=mul(this.uniform(),1.600000023841858);
  const velocity=[f(f(add(.8,-vx)+normal[0])*3),f(Math.max(f(.1),f(add(vy,.2)+normal[1]))*3),f(f(add(.8,-vz)+normal[2])*3)];
  const lifetime=Math.trunc(f(f(this.uniform()*16)+32)),gray=Math.trunc(f(f(this.uniform()*20)+230));let color=((gray<<16)|(gray<<8)|gray)>>>0,growth=this.globals.air?0:8;if(!g.renderMarks){color=0x603000;growth=f(growth*1.5);}
  return {position,velocity,age:0,lifetime,growth,color,size:previous?.size??0,rgba:previous?.rgba??0x80ffffff,rotation:previous?.rotation??[0,0,0],drawPosition:previous?.drawPosition??[0,0,0],drawFlags:previous?.drawFlags??1,drawn:previous?.drawn??false};
 }
 stepGroup(id,tick,player){const g=this.groups.get(id);if(!g)return;const state=this.state(player||this.getPlayer()),ground=this.globals;this.ground(state);
  //The original reads an uninitialized local if invoked without an attached
  //vehicle; authored selector enables35 only while riding. Keep that invalid
  //path explicit rather than assigning arbitrary native behavior.
  if(!state.vehicle){if(!g.invalidVehicle){this.diagnostics.push({id,tick,reason:'Native48a170 uninitialized RenderMarks after detach; skipped invalid update'});if(this.diagnostics.length>64)this.diagnostics.shift();}g.invalidVehicle=true;this.pending.add('class35 requires attached vehicle');return;}
  g.invalidVehicle=false;if(![...this.groups.values()].some(group=>group.invalidVehicle))this.pending.delete('class35 requires attached vehicle');
  const p=state.vehicle,hit=this.probe([p[0],f(p[1]+16),p[2]],1);g.renderMarks=!!hit&&!((hit.surfaceFlags??hit.flags??0)&1);
  if(!ground.previousAir&&ground.air&&!ground.jumpCooldown){this.play('engine/snowbj',state);ground.jumpCooldown=40;}
  if(Math.abs(ground.yawDelta)>200&&!ground.slideCooldown&&!ground.air&&g.renderMarks){this.play('engine/snowbs',state);ground.slideCooldown=80;}
  if(ground.previousAir&&!ground.air&&!ground.landCooldown&&!ground.jumpCooldown){this.play('engine/snowbl',state);ground.landCooldown=40;}
  if(ground.jumpPhase===2)ground.jumpPhase=3;const factor=Math.max(0,Math.min(1,mul(this.getSpeed?.()??this.speed,.1)));
  if(g.particles.length<g.capacity&&g.counter>2){g.particles.push(this.initialize(g,state));g.counter=0;}g.counter++;g.age++;
  const origin=(g.record.position||g.record.min).map(f);
  for(let i=1;i<g.particles.length;i++){let p=g.particles[i];p.position=p.position.map((v,k)=>f(v+p.velocity[k]));p.age++;if(p.age>p.lifetime)g.particles[i]=p=this.initialize(g,state,p);
   const alpha=mul(Math.max(0,Math.min(255,f(f(1-f(p.age/p.lifetime))*255))),.7);p.size=p.growth?mul(f(p.age*3+p.growth),.8):0;p.rgba=((Math.trunc(alpha)<<24)|p.color)>>>0;p.rotation=[0,0,(p.age<<8)&65535];p.drawPosition=p.position.map((v,k)=>f(v+origin[k]));p.drawFlags=(p.drawFlags&0xef)|0xc;p.drawn=true;
  }
  const a=this.shared.loopSound,b=this.shared.secondLoopSound;
  if(a!==null&&b!==null){const position=[state.position[0],f(state.position[1]+100),state.position[2]],move=(id,p)=>{this.audio.push({kind:'position',position:p});this.sounds?.move?.(id,p.map((n,k)=>k===2?n*this.coordinateZ:n),this.getTick(),{near:1024,far:1024});},volume=(id,v)=>{this.audio.push({kind:'volume',volume:v});this.sounds?.volume?.(id,v,this.getTick());};
   move(b,position);move(a,ground.air?[0,0,0]:position);if(g.renderMarks){volume(a,f(f(factor+1)*.5));volume(b,0);}else{volume(b,1);volume(a,0);}if(ground.air){volume(b,0);volume(a,0);}
  }
  this.ribbon(g,state,{position:origin,width:1.2,enabled:g.renderMarks});
 }
}
