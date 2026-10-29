/** Authored vehicle effect selection:42a950/42b970/42a550/42bf60.
 * The caller samples the original source-motion integer frame in world-native
 * coordinates. Geometry interpolation is deliberately outside this selector. */
import {PARTICLE_CLASSES} from './particle-emitters.js';
import {nativeEmitterFaces} from './actor-anchors.js';
const f=Math.fround,states=['wait','enter','leave','normal.gnd','normal.fly','speedup','slowdown'];
const triple=value=>String(value??'0,0,0').split(',').map(n=>f(Number(n.trim())));
export function vehicleParticleConfiguration(definition){
 const classId=PARTICLE_CLASSES[String(definition['particle.class']||'NONE').toUpperCase().replace(/^CLASS_/,'')];
 const names=String(definition['particle.anims']||'').toLowerCase().split(',').map(s=>s.trim());
 const enabled=Array.from({length:15},(_,slot)=>{if(slot===14)return names.includes('fire');const name=states[slot%7],bank=slot<7?'1':'2';return names.some(s=>[name,`object.${name}`,`${bank}.${name}`,`${bank}.object.${name}`].includes(s));});
 return {classId:classId??-1,enabled,param1:Number(definition['particle.param1']||0)>>>0,param2:Number(definition['particle.param2']||0)>>>0,param3:Number(definition['particle.param3']||0)>>>0,param4:Number(definition['particle.param4']||0)>>>0,color:Number(definition['particle.color']||0)>>>0,min:triple(definition['particle.min']),max:triple(definition['particle.max'])};
}
export function vehicleEmitterDescriptor(configuration,vertices){
 const [a,b,c]=vertices.map(p=>p.map(f)),u=c.map((n,k)=>f(n-a[k])),v=b.map((n,k)=>f(n-a[k]));
 let normal=[f(f(u[1]*v[2])-f(u[2]*v[1])),f(f(u[2]*v[0])-f(u[0]*v[2])),f(f(u[0]*v[1])-f(u[1]*v[0]))];
 const length=f(Math.sqrt(f(f(f(normal[0]*normal[0])+f(normal[1]*normal[1]))+f(normal[2]*normal[2]))));
 if(length>0){const inverse=f(1/length);normal=normal.map(n=>f(n*inverse));}
 const position=a.map((n,k)=>f(f(f(b[k]+n)+c[k])*f(1/3)));
 return {classId:configuration.classId,position,min:position.map((n,k)=>f(n+configuration.min[k])),max:position.map((n,k)=>f(n+configuration.max[k])),normal,
  param1:configuration.param1,param2:configuration.param2,param3:configuration.param3,param4:configuration.param4,color:configuration.color,flags:0};
}
export class NativeVehicleEffectEmitters {
 constructor(vehicles,{spawn=()=>null,update=()=>{},remove=()=>{},sampleEmitter,getObjectState}={}){Object.assign(this,{vehicles,spawn,updateEmitter:update,remove,sampleEmitter,getObjectState});this.records=new Map();this.pending=new Set();this.lastBatch=-1;
  for(const vehicle of vehicles.records)this.records.set(vehicle.sourceOffset,{configuration:vehicleParticleConfiguration(vehicle.definition),handles:Array(Math.min(8,nativeEmitterFaces(vehicle.model).length)).fill(null)});
 }
 update(tick){const batch=tick;if(batch<=this.lastBatch)return;this.lastBatch=batch;this.pending.clear();
  for(const vehicle of this.vehicles.records){const r=this.records.get(vehicle.sourceOffset),object=this.getObjectState?.(vehicle)||vehicle,c=r.configuration;
   const enabled=c.classId>=0&&c.enabled[vehicle.animation.state]&&(object.activatedTick??-1)<0&&(object.visible??!vehicle.dead);
   for(let i=0;i<r.handles.length;i++){
    if(!enabled){if(r.handles[i]!==null)this.remove(r.handles[i],c.classId,true);r.handles[i]=null;continue;}
    const source=vehicle.animation.table[vehicle.animation.sourceSlot],vertices=this.sampleEmitter?.(vehicle,i,source.motion,vehicle.animation.sourceFrame);
    if(!vertices){this.pending.add(`vehicle emitter vertices ${vehicle.name}:${i}`);continue;}
    const descriptor=vehicleEmitterDescriptor(c,vertices);descriptor.name=`${vehicle.name}:${i}`;
    if(r.handles[i]===null)r.handles[i]=this.spawn(descriptor);else this.updateEmitter(r.handles[i],descriptor,c.classId);
   }
  }
 }
 capture(){return {records:structuredClone([...this.records]),lastBatch:this.lastBatch};}
 restore(s){this.records=new Map(structuredClone(s.records));this.lastBatch=s.lastBatch;this.pending.clear();}
 /**42bc90 initializes these transient handles; native vehicle archive42c4a0
  * stores the enable flag but not the live particle handles. */
 resetHandles(){for(const r of this.records.values())r.handles.fill(null);this.lastBatch=-1;this.pending.clear();}
}
