/** Dynamic boss effects at421560,41ea20,4200c0,41f1f0/41f6c0.
 * Descriptors remain in original native XYZ. Geometry callbacks use the
 * prepared coordinate system, with an already-positioned floor probe. */
const f=Math.fround,sin=q=>!(q&2047)?[0,1,0,-1][q>>>11]:f(Math.sin(q*.0007669904152862728));
export function nativeBossImpactDescriptor(actor,{coordinateZ=1,offset=[0,0,0],scale=0,params=[25,128,512,8]}={}){
 const q=(actor.yawIndex+4096)&8191,c=sin((q+2048)&8191),s=sin(q),[x,y,z]=offset,p=actor.position;
 return{classId:46,position:[f(p.x+f(f(x*c)+f(z*s))),f(p.y+y),f(f(p.z*coordinateZ)+f(f(z*c)-f(x*s)))],scale:f(scale),param1:params[0],param2:params[1],param3:params[2],param4:params[3]};
}
export class NativeBossEffectEmitters{
 constructor(owner,{rainParticles,bossRainFloorAt}={}){this.owner=owner;this.rainParticles=rainParticles;this.floorAt=bossRainFloorAt;this.cooldowns=[0,0,0];this.rainHandle=null;}
 impact(actor,options){const record=nativeBossImpactDescriptor(actor,{coordinateZ:this.owner.coordinateZ,...options});this.owner.spawnParticle?.(record);return record;}
 /**421560 runs once per non-frozen/non-suppressed actor, even when far away
  * or inactive. The two emission cooldowns are shared across all actors. */
 afterActor(a){for(let i=0;i<3;i++)if(this.cooldowns[i])this.cooldowns[i]=(this.cooldowns[i]-1)|0;
  if(!this.cooldowns[0]&&a.specialType===1&&a.animationSlot===4&&a.frame===10){this.impact(a);this.cooldowns[0]=32;}
  if(this.cooldowns[1])return;
  if(a.specialType===1&&a.animationSlot===6&&a.frame===32)this.impact(a,{offset:[45,0,-208],params:[8,20,400,1]});
  else if(a.specialType===6&&a.animationSlot===4&&a.frame===5)this.impact(a,{offset:[0,0,128],params:[15,128,512,8]});
  else if(a.specialType===3&&a.animationSlot===5&&a.frame===8)this.impact(a,{offset:[0,0,-128],params:[15,128,512,8]});
  else return;this.cooldowns[1]=32;
 }
 rainRecord(a,old){const p=[f(a.position.x),f(a.position.y),f(a.position.z*this.owner.coordinateZ)],min=[f(p[0]-64),p[1],f(p[2]-64)],max=[f(p[0]+64),p[1],f(p[2]+64)];
  const hit=this.floorAt?.({x:min[0],y:min[1],z:min[2]*this.owner.coordinateZ},{above:0,objectMask:old?0:1});const height=typeof hit==='number'?hit:hit?.y;if(Number.isFinite(height))min[1]=f(height);
  return{classId:0,min,max,param1:128,color:0xc8c8f0,flags:1,...(old?{velocity:p.map((v,i)=>f(f(v-[old.x,old.y,old.z*this.owner.coordinateZ][i])*4))}:{})};
 }
 startRain(a){if(!this.rainParticles){this.owner.pending.add('boss3 rain particle manager');return;}this.rainHandle=this.rainParticles.spawnEmitter(this.rainRecord(a));}
 updateRain(a,old){if(this.rainHandle===null)return;const group=this.rainParticles?.groups.get(this.rainHandle);if(group)Object.assign(group.record,this.rainRecord(a,old));}
 stopRain(){if(this.rainHandle!==null)this.rainParticles?.remove(this.rainHandle,true);this.rainHandle=null;}
 capture(){return{cooldowns:this.cooldowns.slice(),rainHandle:this.rainHandle};}
 restore(s,{mode='replay',reset=false}={}){if(mode==='replay'||reset){this.cooldowns=s.cooldowns.slice();this.rainHandle=s.rainHandle;}}
}
