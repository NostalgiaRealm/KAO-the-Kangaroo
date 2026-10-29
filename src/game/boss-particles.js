/** Flying-boss debris47 and shield-boss death plume52. Native48f1f0,
 *48f380,48f8d0 and4910d0,491230,4914b0. Descriptor/particle XYZ native. */
import{nativeMultiply as mul,nativeAdd as add}from'./native-float.js';
const f=Math.fround,sin=q=>!(q&2047)?[0,1,0,-1][q>>>11]:f(Math.sin(q*.0007669904152862728));
/**41f1f0 consumes its chance draw before rejecting an ineligible phase. */
export function nativeFlyingDebrisDescriptor(actor,random,{difficulty=2,coordinateZ=-1}={}){
 const draw=n=>f(f(random.next()/4294967296)*n),limit=difficulty===1?4:difficulty===2?6:8;
 if(!(draw(1000)<limit)||[0x27,0x28,0x29,0x30].includes(actor.state))return null;
 const position=[f(actor.position.x),f(f(actor.position.y-8)+16),f(actor.position.z*coordinateZ)],z=f(draw(256)+256),x=f(128-draw(256)),q=(Math.trunc(draw(65535))&65535)>>>3,c=sin((q+2048)&8191),ss=sin(q),dx=f(f(x*c)+f(z*ss)),dz=f(f(z*c)-f(x*ss));
 return{classId:47,min:position,max:[f(position[0]-dx),f(position[1]-250),f(position[2]-dz)],param1:Math.trunc(draw(2))};
}
export class NativeBossParticles{
 constructor({random,coordinateZ=-1,getPlayer,floorAt,sphereBlocked,damage}={}){Object.assign(this,{random,coordinateZ,getPlayer,floorAt,sphereBlocked,damage});this.groups=new Map();this.nextId=0;this.lastBatch=-1;}
 uniform(){return f(this.random.next()/4294967296);}
 prepared(p){return{x:p[0],y:p[1],z:p[2]*this.coordinateZ};}
 initialize(g,p){const r=g.record;p.age=0;
  if(r.classId===47){p.position=r.min.slice();p.velocity=r.max.map((v,k)=>f(v-r.min[k]));p.height=p.velocity[1];let length=f(Math.sqrt(f(f(f(p.velocity[2]*p.velocity[2])+f(p.velocity[1]*p.velocity[1]))+f(p.velocity[0]*p.velocity[0]))));if(length>0){const inv=f(1/length);p.velocity=p.velocity.map(v=>f(v*inv));}p.velocity[1]=0;p.acceleration=p.velocity.map(v=>f(v*f(-.03)));const speed=f(f(this.uniform()*4)+8);p.velocity=p.velocity.map(v=>f(v*speed));p.acceleration[1]=f(-1.3079999685287476);p.growth=48;p.color=r.color>>>0;r.param3=1;p.mode=1;
  }else{p.position=r.position.slice();p.velocity=[f(8-f(this.uniform()*16)),f(2-f(this.uniform()*4)),f(8-f(this.uniform()*16))];p.acceleration=[0,.5,0];p.lifetime=Math.trunc(f(f(this.uniform()*10)+10));p.growth=f(f(this.uniform()*30)+30);if(!p.allocated){p.mode=f(this.uniform()*100)<99?1:2;p.color=p.mode===1?0x909090:0x101010;}}
  p.allocated=true;return p;
 }
 spawnEmitter(record){if(![47,52].includes(record.classId))return null;const r={param1:0,param2:0,param3:0,param4:0,color:0,flags:0,...structuredClone(record)};for(const key of['position','min','max'])r[key]=(r[key]||[0,0,0]).map(f);const id=this.nextId++,g={id,record:r,age:0,counter:0,capacity:r.classId===47?1:640,spawnInterval:r.classId===47?3:1,lifetime:0,dying:false,particles:[]};this.groups.set(id,g);this.scheduler?.allocate(this.schedulerName,id,r.classId);g.particles.push(this.newParticle(g));return id;}
 newParticle(g){return this.initialize(g,{allocated:false,age:0,lifetime:0,growth:0,color:0,size:0,rgba:0,rotation:[0,0,0],drawPosition:[0,0,0],drawFlags:1,drawn:false});}
 updateEmitter(id,r){const g=this.groups.get(id);if(!g)return false;Object.assign(g.record,structuredClone(r));for(const key of['position','min','max'])if(r[key])g.record[key]=r[key].map(f);return true;}
 remove(id,immediate=false){const g=this.groups.get(id);if(!g)return;if(g.record.classId===52&&!immediate){g.dying=true;return;}this.groups.delete(id);this.scheduler?.release(this.schedulerName,id);}
 stepGroup(id){const g=this.groups.get(id);if(!g)return;g.age++;if(g.record.classId===47){this.debris(g);return;}
  if(g.particles.length<g.capacity&&g.counter>=g.spawnInterval){g.particles.push(this.newParticle(g));g.counter=0;}g.counter++;let dead=0;
  for(const p of g.particles){p.position=p.position.map((v,k)=>f(v+p.velocity[k]));p.velocity=p.velocity.map((v,k)=>f(v+p.acceleration[k]));p.age++;if(p.age>p.lifetime&&!g.dying)this.initialize(g,p);let alpha=f(f(1-f(p.age/p.lifetime))*255);if(alpha<0){alpha=0;dead++;}p.size=f(f(p.age*10)+p.growth);p.drawPosition=p.position.slice();const roll=p.age<<6;p.rotation=[0,0,roll&65535];p.drawFlags=(p.drawFlags&0xef)|0xc|(roll===-65536?16:0);p.rgba=((Math.trunc(alpha)<<24)|p.color)>>>0;p.drawn=true;}
  if(g.dying&&dead===g.particles.length)this.remove(id,true);
 }
 debris(g){const p=g.particles[0];p.position=p.position.map((v,k)=>f(v+p.velocity[k]));p.velocity=p.velocity.map((v,k)=>f(v+p.acceleration[k]));p.age++;
  if(!(g.age&1)){let x=p.velocity[0],z=p.velocity[2],length=f(Math.sqrt(f(f(x*x)+f(z*z))));if(length>0){const inv=f(1/length);x=f(x*inv);z=f(z*inv);}const probe=[f(f(x*16)+p.position[0]),f(p.position[1]+40),f(f(z*16)+p.position[2])];
   if(this.sphereBlocked?.(this.prepared(probe),16,{objectMask:1})&&this.sphereBlocked?.(this.prepared(probe),4,{objectMask:2})){p.velocity[2]=mul(p.velocity[2],-.9);p.velocity[0]=mul(p.velocity[0],-.9);p.acceleration[2]=f(-p.acceleration[2]);p.acceleration[0]=f(-p.acceleration[0]);}
  }else{const hit=this.floorAt?.(this.prepared([p.position[0],f(p.position[1]+16),p.position[2]]),{objectMask:1}),floor=typeof hit==='number'?hit:hit?.y??f(p.position[1]+16);if(Number.isFinite(floor)&&p.position[1]<=f(floor+32)){p.velocity[1]=f(p.velocity[1]*-.5);p.position[1]=add(floor,32.1);}}
  const player=this.getPlayer?.();if(player){const dx=f(player.position.x-p.position[0]),dy=f(f(player.position.y+32)-p.position[1]),dz=f(f(player.position.z*this.coordinateZ)-p.position[2]);if(f(f(f(dz*dz)+f(dy*dy))+f(dx*dx))<=f(f(p.growth+16)**2)&&g.record.param3&&this.damage?.(20,player.yawUnits,0))p.age=p.lifetime;}
  const speed=f(Math.sqrt(f(f(p.velocity[2]*p.velocity[2])+f(p.velocity[0]*p.velocity[0]))));if(speed<=1){this.remove(g.id,true);return;}const alpha=speed>1.5?255:mul(f(f(speed*2)-2),255),roll=Math.trunc(f(mul(alpha,.00390625)*(g.age<<12)));p.size=48;p.drawPosition=p.position.slice();p.rotation=[0,0,roll&65535];p.drawFlags=(p.drawFlags&0xef)|0xc|(roll===-65536?16:0);p.rgba=((Math.trunc(alpha)<<24)|0x909090)>>>0;p.drawn=true;
 }
 update(tick){if(tick&3)return;const batch=tick>>>2;if(batch<=this.lastBatch)return;this.lastBatch=batch;for(const id of this.groups.keys())this.stepGroup(id);}
 capture(){return{groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
 restore(s){this.groups=new Map(structuredClone(s.groups));this.nextId=s.nextId;this.lastBatch=s.lastBatch;}
}
