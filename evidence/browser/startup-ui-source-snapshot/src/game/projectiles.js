/** Original final-boss corks:00490a80 constructor,00490960 initializer,
 * 00490570 update,00420f10 oriented transform. Physics runs every8ms. */
import {damagePlayer} from './pickups.js';
const f=Math.fround,axes=['x','y','z'],TAU=2*Math.PI;
export function nativeCorkPose(start,end,scale=1,coordinateZ=-1){
  const dx=f(start.x-end.x),dy=f(start.y-end.y),dz=f((start.z-end.z)*coordinateZ);
  const pitch=Math.trunc((1.5707963705062866-Math.atan2(dy,Math.hypot(dx,dz)))*10430.37806021874)&65535;
  const yaw=Math.trunc(Math.atan2(dx,dz)*10430.37806021874)&65535;
  return {position:{...start},scale:f(scale*.9),angles:[pitch,yaw,0],rotation:{x:coordinateZ*(pitch&~7)*TAU/65536,y:coordinateZ*(yaw&~7)*TAU/65536,z:0,order:'YXZ'}};
}
export class NativeProjectiles {
  constructor({blocked,coordinateZ=-1,sounds,getTick=()=>0,spawnEffect=()=>{},applyDamage=damagePlayer}={}){Object.assign(this,{blocked,coordinateZ,sounds,getTick,spawnEffect,applyDamage});this.items=new Map();this.nextId=0;this.events=[];this.pending=new Set();}
  spawn({origin,velocity,power=20}){if(!origin||!velocity){this.pending.add('boss5 projectile animation anchors');return;}
    const item={id:this.nextId++,position:{...origin},velocity:Object.fromEntries(axes.map(k=>[k,f(velocity[k]*5)])),acceleration:{x:f(velocity.x*f(-.0015)),y:f(-.003),z:f(velocity.z*f(-.0015))},power,age:0,pose:nativeCorkPose(origin,{x:origin.x+velocity.x,y:origin.y+velocity.y,z:origin.z+velocity.z},1,this.coordinateZ)};
    this.scheduler?.allocate(this.schedulerName,item.id,50,{fast:true});this.items.set(item.id,item);this.sound({type:'cork-fired',sound:'engine/korek',position:null},this.getTick());return item;
  }
  sound(event,tick){this.events.push(event);this.sounds?.play(event.sound,tick,{position:event.position,near:event.near,far:event.far});}
  impact(item,position,classId,tick){
    //490570 reuses cork bounds even when class7's origin is the hero center.
    //All callback coordinates are prepared;485960 derives class30's actual
    //particle position from the bounds, not this descriptor's origin.
    const offset=[20,20,20*this.coordinateZ],center=axes.map(k=>item.position[k]);
    this.spawnEffect({classId,position:axes.map(k=>position[k]),min:center.map((v,i)=>f(v-offset[i])),max:center.map((v,i)=>f(v+offset[i])),param1:0,param2:0,param3:0,param4:3,flags:classId===7?1:0},tick);
  }
  consume(events){for(const event of events)if(event.type==='boss-projectile')this.spawn(event);}
  update(tick,player){this.events.length=0;
    for(const item of this.items.values())this.stepGroup(item.id,tick,player);
  }
  remove(id){this.items.delete(id);this.scheduler?.release(this.schedulerName,id);}
  stepGroup(id,tick,player){const item=this.items.get(id);if(!item)return;
      item.age++;const previous={...item.position};
      for(const k of axes){item.position[k]=f(item.position[k]+item.velocity[k]);item.velocity[k]=f(item.velocity[k]+item.acceleration[k]);}
      item.pose=nativeCorkPose(previous,item.position,1,this.coordinateZ);
      if(this.blocked?.(item.position,32)){
        this.sound({type:'cork-wall-impact',sound:'engine/xplode',position:null,near:600,far:1500,particles:[0x1e]},tick);this.impact(item,item.position,30,tick);this.remove(item.id);return;
      }
      const center={...player.position,y:f(player.position.y+32)},distance=axes.reduce((n,k)=>n+(center[k]-item.position[k])**2,0);
      if(distance>9216){if(item.age>350)this.remove(item.id);}
      else if(this.applyDamage(player,item.power,{tick,direction:player.yawUnits})){
        this.sound({type:'cork-player-impact',sound:'engine/xplode',position:{x:f(item.position.x+20),y:f(item.position.y+20),z:f(item.position.z+20*this.coordinateZ)},near:2048,far:3500,particles:[7,0x1e]},tick);
        this.impact(item,center,7,tick);this.impact(item,center,30,tick);this.remove(item.id);player.enemyContactUntil=tick+260;
      }
  }
  capture(){return {items:structuredClone([...this.items]),nextId:this.nextId};}
  restore(s){this.items=new Map(structuredClone(s.items));this.nextId=s.nextId;this.events.length=0;}
}
