/** Pooled class26:484e80/484b80/484c10. Mesh/light appearance is applied
 * on simulation batches, independently of the actor's render visibility. */
import{nativeShieldAppearance}from'./shield-appearance.js';
const f=Math.fround;
export class NativeShieldParticles{
 constructor({coordinateZ=-1}={}){this.coordinateZ=coordinateZ;this.groups=new Map();this.nextId=0;this.lastBatch=-1;}
 spawnEmitter(record){if(record.classId!==26)return null;const id=this.nextId++,r={position:[0,0,0],min:[0,0,0],param1:0,param2:0,...structuredClone(record)},group={id,record:r,capacity:1,age:0,particles:[],position:[0,0,0],scale:1,rgba:[0,0,0,0],drawn:false,dying:false};
  this.scheduler?.allocate(this.schedulerName,id,26);this.groups.set(id,group);this.scheduler?.allocateLight(this.schedulerName,id);return id;
 }
 updateEmitter(id,record){const group=this.groups.get(id);if(group)Object.assign(group.record,structuredClone(record));}
 stepGroup(id){const g=this.groups.get(id);if(!g)return;const appearance=nativeShieldAppearance(g.record.param1);g.age=Math.min((g.record.param1>>>0)>>>1,720);g.position=g.record.position.map(f);g.scale=appearance.scale;g.rgba=appearance.rgba;g.light={...appearance.light,position:g.position.map((v,k)=>k===2?v*this.coordinateZ:v)};g.drawn=true;}
 get lights(){return[...this.groups.values()].filter(g=>g.light).map(g=>g.light);}
 remove(id,immediate=false){const g=this.groups.get(id);if(!g)return;if(!immediate){g.dying=true;return;}this.groups.delete(id);this.scheduler?.release(this.schedulerName,id);}
 capture(){return{groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
 restore(s){this.groups=new Map(structuredClone(s.groups));this.nextId=s.nextId;this.lastBatch=s.lastBatch;}
}
