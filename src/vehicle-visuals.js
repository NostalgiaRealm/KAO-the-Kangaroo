import {loadText} from './assets.js';
import {NativeVehicles,nativeVehicleObjectFlags} from './game/vehicles.js';
const angle=units=>(units&65535&~7)*Math.PI/32768;
/** 0045f4b0 also acquires a flat vehicle from the floor owner. The second
 * query excludes runtime flag16 so the material comes from beneath the ride. */
export function floorVehicleCandidate(player,result,objects,world){
  if(player.vehicle||player.phase||!result.grounded||result.groundObject===undefined||result.groundCategory!==1)return null;
  const owner=objects.get(result.groundObject),flags=owner?.nativeFlags??owner?.flags??0;
  if(!(flags&0x2000)||(flags&0x80000000))return null;
  //444d60 has already replaced the query point's Y with the first floor.
  //Its second result also changes the later snap, even on a wrong material.
  const point={...result.floorProbePosition,y:result.floorHeight};
  result.floorAdmissionQueried=true;result.floorTailHeight=result.floorHeight;
  const floor=world.floorAt(point,{above:50,objectMask:16});
  if(floor)result.floorTailHeight=floor.y;
  const material=(floor?.surfaceFlags??0)&0x3c;
  return material===8||material===12?result.groundObject:null;
}
/** Attach the recovered ride controller to its existing original world model.
 * Pose updates run before the next collision-world refresh. No new artwork. */
export async function createVehicleRuntime(scene,player,{signal}={}){
  const models=new Map(),definitions=new Map();
  for(const p of scene.data.proxies)if(p.flags&0x2000){const id=p.model.toLowerCase(),actor=scene.proxyActors.get(p.name.toLowerCase());
    if(!actor)throw new Error(`Missing original vehicle ${p.name}`);models.set(id,actor.data);
    if(!definitions.has(id))definitions.set(id,await loadText(`text/objects/${id}/control.def`,signal));
  }
  const world=player.world;
  const vehicles=new NativeVehicles(player,scene.data.proxies,{models,definitions,difficulty:scene.difficulty,sceneId:scene.id,
    zones:()=>scene.events.zones.values(),
    floorAt:(point,options)=>world.floorAt(point,options),sphereContacts:(point,radius,options)=>world.sphereQuery(point,radius,options),
    onSurface:result=>scene.playerEffects.applySurface(result),
    onObstacle:contact=>scene.objectStates.activate(contact.sourceOffset,{flags:0x8000}),
    onObjectState:(record,event)=>{
      const flags=event==='attach'||event==='leave'?scene.objectStates.get(record.sourceOffset):null;
      if(flags){flags.runtimeFlags=nativeVehicleObjectFlags(flags.runtimeFlags,event,scene.id);scene.objectStates.apply(flags);}
      if(event==='destroy'){const state=scene.objectStates.get(record.sourceOffset);if(state){scene.objectStates.activate(state,{flags:0});state.visible=false;scene.objectStates.apply(state);}}
      if(event==='update'||event==='attach')renderOne(record);
    },
  });
  function renderOne(record){const actor=scene.proxyActors.get(record.name.toLowerCase());if(!actor)return;
    const visual=vehicles.active===record?vehicles.visualState:{...record.animation.visualState(player.tick),position:record.position,yawUnits:record.yawUnits,pitchUnits:0,rollUnits:0};
    actor.mesh.position.set(visual.position.x,visual.position.y,visual.position.z);
    actor.mesh.rotation.set(-angle(visual.pitchUnits),-angle(visual.yawUnits),angle(visual.rollUnits),'ZYX');
    if(visual.source&&visual.target)actor.animation.blend(visual.source,visual.sourceFrame,visual.target,visual.targetFrame,visual.blend);
  }
  scene.vehicles=vehicles;
  return {floorCandidate:result=>floorVehicleCandidate(player,result,scene.objectStates,world),update(){for(const r of vehicles.records)if(!r.dead)renderOne(r);},dispose(){}};
}
