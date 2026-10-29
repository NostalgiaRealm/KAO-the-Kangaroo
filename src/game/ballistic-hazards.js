import {damagePlayer} from './pickups.js';
const f=Math.fround;
const lengthXYZ=a=>f(Math.sqrt(f(f(f(a[0]*a[0])+f(a[1]*a[1]))+f(a[2]*a[2]))));
const lengthZXY=a=>f(Math.sqrt(f(f(f(a[2]*a[2])+f(a[0]*a[0]))+f(a[1]*a[1]))));
const reciprocalSinPi3=f(1/Math.sin(1.0471975803375244));

/** Original classes22/31 and their class17 children. Native world coordinates
 * remain intact until the audio, damage, light and renderer boundaries. */
export class NativeBallisticHazards {
 constructor({random,coordinateZ=-1,sounds,getTick=()=>0,applyDamage=damagePlayer,spawnEffect=()=>{}}={}){
  this.random=random;this.coordinateZ=coordinateZ;this.sounds=sounds;this.getTick=getTick;this.applyDamage=applyDamage;this.spawnEffect=spawnEffect;
  this.groups=new Map();this.nextId=0;this.lastBatch=-1;this.events=[];
 }
 uniform(){return f(this.random.next()/4294967296);}
 prepared(p){return [p[0],p[1],p[2]*this.coordinateZ];}
 sound(sample,position,near,far,options={}){this.sounds?.play(sample,this.getTick(),{position:this.prepared(position),near,far,...options});}
 init(group,id,previous){
  const r=group.record,p={id,position:r.min.slice(),velocity:[0,0,0],acceleration:[0,0,0],age:0,lifetime:0,growth:0,height:0,color:r.color,
   drawPosition:previous?.drawPosition?.slice()||[0,0,0],size:previous?.size||0,rgba:previous?.rgba||0,rotation:previous?.rotation?.slice()||[0,0,0],drawFlags:previous?.drawFlags||1,drawn:previous?.drawn||false};
  if(r.classId===7){
   p.position=r.position.slice();p.velocity=[f(5-f(this.uniform()*10)),f(f(this.uniform()*8)+5),f(5-f(this.uniform()*10))];p.acceleration[1]=f(-.22);p.growth=f(f(this.uniform()*2.4000000953674316)+.5);
   const discarded=Math.trunc(f(this.uniform()*3));if(discarded!==0){if(discarded!==1&&discarded!==2){this.uniform();this.uniform();}this.uniform();}p.color=0xffffffff;p.texture=(index=>index>3?2:2+index)(Math.trunc(f(this.uniform()*4))) /*47c2c9: an index above3 selects star2*/;
  }else if(r.classId===17){
   p.position=r.position.slice();p.velocity=[f(3-f(this.uniform()*6)),f(2-f(this.uniform()*4)),f(3-f(this.uniform()*6))];p.acceleration[1]=f(-.12);
   p.lifetime=Math.trunc(f(f(this.uniform()*(r.param4===1?40:32))+(r.param4===1?20:10)));p.growth=f(this.uniform()+.5);
   if(r.param2===2){p.growth=f(this.uniform()+24);p.lifetime=Math.trunc(f(f(this.uniform()*5)+5));}
  }else{
   const delta=r.max.map((n,i)=>f(n-r.min[i])),distance=lengthXYZ(delta),inverse=distance>0?f(1/distance):1,speed=r.classId===31?f((r.param1>>>0)+16):5;
   p.height=delta[1];p.velocity=delta.map(n=>f(f(n*inverse)*speed));p.lifetime=Math.trunc(f(distance/lengthXYZ(p.velocity)));p.velocity[1]=0;
   p.growth=r.classId===31?48:f(f(this.uniform()*16)+16);r.param3=1;
   if(r.classId===22)this.sound('engine/lavaspark',r.min,512,1024);
  }
  return p;
 }
 spawnEmitter(record){
  if(![7,17,22,31].includes(record.classId))return null;
  const r={flags:0,param1:0,param2:0,param3:0,param4:0,color:0,...structuredClone(record)};r.min=r.min.map(f);r.max=r.max.map(f);r.position=(r.position||r.min).map(f);
  const id=this.nextId++,trail=r.classId===17,impact=r.classId===7,group={id,record:r,age:0,counter:0,capacity:impact?70:trail?(r.param2===2?12:r.param2===1?16:32):1,spawnInterval:trail?r.param4:3,particles:[],light:null,child:null};
  //4811c0 seeds this box; every 480d30 update then rebuilds it at position+-256.
  if(trail)group.bounds={min:r.position.map((v,k)=>k===1?v:f(v-256)),max:r.position.map(v=>f(v+256))};
  this.scheduler?.allocate(this.schedulerName,id,r.classId,{phase:'simulation',fast:false,always:trail&&r.param1===99,whileSuspended:trail||r.classId===22});this.groups.set(id,group);for(let i=0;i<(impact?70:1);i++)group.particles.push(this.init(group,i));
  if(impact||trail&&r.param3||r.classId===22&&r.param4)this.scheduler?.allocateLight(this.schedulerName,id);
  if(impact){if(r.flags!==99)this.sounds?.play('engine/punch',this.getTick());return id;}
  if(r.classId===22)group.age=Math.trunc(f(this.uniform()*10000));
  if(!trail){group.child=this.spawnEmitter({...r,classId:17,name:`${r.name||id}-trail`,param1:r.color,param2:r.classId===31?2:1,param3:0,param4:r.classId===31?3:5});
   if(r.classId===31){group.soundId=`bomb:${id}`;this.sound('engine/bomba',r.min,128,512,{id:group.soundId});}}
  return id;
 }
 spawnImpact(event){const position=Array.isArray(event.position)?event.position:[event.position.x,event.position.y,event.position.z];return this.spawnEmitter({...event,classId:7,position:this.prepared(position),min:[0,0,0],max:[0,0,0]});}
 remove(id,immediate=true){const group=this.groups.get(id);if(!group)return;if(group.record.classId===17&&!immediate){group.dying=true;return;}if(group.child!==null)this.remove(group.child,true);if(group.soundId)this.sounds?.stop(group.soundId,this.getTick());this.groups.delete(id);this.scheduler?.release(this.schedulerName,id);}
 updateLight(group){const r=group.record,p=group.particles[0];if(r.classId===17){if(r.param3)group.light={position:this.prepared(r.position),color:[p.color>>>16&255,p.color>>>8&255,p.color&255].map(n=>n*2),radius:386};return;}
  if(r.classId===22&&r.param4){const angle=f(f(3.14/p.lifetime)*p.age),amplitude=f(f(Math.sin(angle)*p.growth)*.0625);
   group.light={position:this.prepared(p.position),color:[p.color>>>16&255,p.color>>>8&255,p.color&255].map(n=>n*2),radius:f(f((r.param4>>>0)*amplitude)*.5)};}
 }
 stepTrail(group){const r=group.record;group.age++;this.updateLight(group);
  if(group.particles.length<group.capacity&&group.counter>=group.spawnInterval){group.particles.push(this.init(group,group.particles.length));group.counter=0;}group.counter++;
  let expired=0;for(let i=0;i<group.particles.length;i++){let p=group.particles[i];p.position=p.position.map((n,k)=>f(n+p.velocity[k]));p.velocity=p.velocity.map((n,k)=>f(n+p.acceleration[k]));p.age++;
   if(p.age>p.lifetime&&!group.dying){p=this.init(group,p.id,p);group.particles[i]=p;}
   let alpha=f(f(1-f(p.age/p.lifetime))*255);if(alpha<0){expired++;alpha=0;}p.size=r.param2===2?f(f(p.age*3)+p.growth):f(f(p.age*.5)+f(p.growth*4));
   p.rotation=[0,0,r.param2===2?(p.age<<6)&65535:Math.trunc(f(this.uniform()*65535))&65535];p.drawPosition=p.position.slice();p.drawFlags=(p.drawFlags&0xef)|0xc;p.rgba=((Math.trunc(alpha)<<24)|(p.color&0xffffff))>>>0;p.drawn=true;
  }
  //481011-481091: the renderer box follows the trail's current position +-256 on all axes.
  group.bounds={min:r.position.map(v=>f(v-256)),max:r.position.map(v=>f(v+256))};
  if(group.dying&&expired===group.particles.length)this.remove(group.id,true);
 }
 contact(group,p,player,tick){if(!player||!group.record.param3)return false;const origin=[player.position.x,f(player.position.y+32),player.position.z*this.coordinateZ],d=origin.map((n,i)=>f(n-p.position[i]));
  const distance2=f(f(f(d[2]*d[2])+f(d[1]*d[1]))+f(d[0]*d[0])),radius=f(p.growth+48);
  if(distance2>f(radius*radius))return false;const applied=this.applyDamage(player,20,{tick,direction:player.yawUnits});this.events.push({type:'ballistic-contact',classId:group.record.classId,group:group.id,applied});return applied;
 }
 stepImpact(group,player){group.light={position:this.prepared(group.record.position),color:[510,64,64],radius:0};if(++group.age>=60){this.remove(group.id,true);return;}
  for(const p of group.particles){p.position=p.position.map((n,k)=>f(n+p.velocity[k]));p.velocity=p.velocity.map((n,k)=>f(n+p.acceleration[k]));p.age++;
   const alpha=Math.max(0,f(f(1-f(p.age/60))*255));p.size=f(f(f(alpha*.00392156862745098)*p.growth)*12);p.rotation=[0,0,(group.age&63)*1024];p.drawFlags=(p.drawFlags&0xef)|0xc;p.drawPosition=p.position.slice();p.rgba=((Math.trunc(alpha)<<24)|0xffffff)>>>0;p.drawn=true;
  }group.light.radius=group.age<15?(15-group.age)*48:0;
  if(group.age===5&&group.record.flags===99&&player)this.sound('charact/ouch',[player.position.x,player.position.y,player.position.z*this.coordinateZ],1024,2048);
 }
 stepGroup(id,tick,player){const group=this.groups.get(id);if(!group)return;if(group.record.classId===17){this.stepTrail(group);return;}if(group.record.classId===7){this.stepImpact(group,player);return;}
  const r=group.record,bomb=r.classId===31;let p=group.particles[0];group.age++;this.updateLight(group);
  const child=this.groups.get(group.child);if(child){let position=p.position.slice();if(bomb){const delta=child.record.position.map((n,i)=>f(n-p.position[i])),distance=lengthZXY(delta),inverse=distance>0?f(1/distance):1;position=position.map((n,i)=>f(n+f(f(delta[i]*inverse)*16)));}
   child.record.position=position;child.record.param3=0;child.record.param4=0;child.record.color=bomb?0x909090:0xffffff;}
  if(bomb)this.sounds?.pitch?.(group.soundId,f(1-f(group.age*.005555555555555556)),tick);
  p.position=p.position.map((n,k)=>f(n+p.velocity[k]));p.velocity=p.velocity.map((n,k)=>f(n+p.acceleration[k]));p.age++;const ratio=f(p.age/p.lifetime);
  p.position[1]=bomb?f(f(f(f(r.min[1]-r.max[1])*Math.sin(f(f(ratio*2.094395160675049)+1.0471975803375244)))*reciprocalSinPi3)+r.max[1]):f(f(Math.sin(f(ratio*3.1415927410125732))*p.height)+r.min[1]);
  if(bomb){this.sounds?.move?.(group.soundId,this.prepared(p.position),tick,{near:128,far:2000});this.sounds?.volume?.(group.soundId,ratio,tick);}
  if(this.contact(group,p,player,tick)){if(bomb)p.age=p.lifetime;else{const origin=[player.position.x,f(player.position.y+32),player.position.z*this.coordinateZ];this.spawnEffect({classId:7,position:this.prepared(origin),flags:99},tick);r.param3=0;this.sound('charact/rozen',[player.position.x,player.position.y,player.position.z*this.coordinateZ],512,1024);}}
  if(p.age>=p.lifetime){
   if(bomb){const position=p.position.slice();this.spawnEffect({classId:30,type:30,position:this.prepared(position),min:this.prepared(position.map(n=>f(n-32))),max:this.prepared(position.map(n=>f(n+32))),growth:f(f(Math.sqrt(f(3*64*64)))*.005),param1:0,param2:0,param3:0,param4:3,flags:0},tick);this.remove(id);this.sound('engine/xplode',position.map(n=>f(n+32)),600,1500);return;}
   if(r.flags){this.remove(id);return;}p=this.init(group,p.id,p);group.particles[0]=p;
  }
  let alpha=f(f(1-f(p.age/p.lifetime))*255);if(r.param4===1)alpha=f(alpha*f(1-f(group.age/(r.param2|0))));alpha=alpha>63?255:Math.max(0,f(alpha*4));
  p.size=bomb?p.growth:f(p.growth*1.5);p.rotation=[0,0,bomb?0:Math.trunc(f(this.uniform()*65535))&65535];p.drawFlags=bomb?p.drawFlags|0x1c:(p.drawFlags&0xef)|0xc;p.drawPosition=p.position.slice();p.rgba=((Math.trunc(alpha)<<24)|0xffffff)>>>0;p.drawn=true;
  if(!bomb&&p.age===p.lifetime-8)this.sound('engine/lavaspark',r.min,512,1204); //483123: 0x44968000
 }
 update(tick,player){const batch=Math.floor(tick/4);if((tick&3)||batch<=this.lastBatch)return;this.lastBatch=batch;this.events.length=0;for(const id of this.groups.keys())this.stepGroup(id,tick,player);}
 get lights(){return [...this.groups.values()].map(g=>g.light).filter(Boolean);}
 capture(){return {groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
 restore(snapshot){this.groups=new Map(structuredClone(snapshot?.groups||[]));this.nextId=snapshot?.nextId||0;this.lastBatch=snapshot?.lastBatch??-1;this.events.length=0;}
}
