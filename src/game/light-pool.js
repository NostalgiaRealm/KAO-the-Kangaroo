/** 499e10/499eb0: independent first-free128 light handles, not particle slots.
 * PD006 deliberately clears freed light state. Original+9c release leaves+34
 * enabled and stale geometry lit; that reproduced original defect is fixed. */
export class NativeLightPool {
  constructor(){this.reset();}
  reset(){this.slots=Array(128).fill(null);this.highWater=0;this.legacyOrder=false;}
  allocate(name,id){
    let slot=0;while(slot<this.highWater&&this.slots[slot])slot++;
    if(slot===this.highWater){if(this.highWater===128)return -1;this.highWater++;}
    this.slots[slot]={name,id,enabled:true};return slot;
  }
  release(handle){
    if(handle<0||handle>=128)return;
    this.slots[handle]=null;
    // Original shrinks once, not through every preceding free hole.
    if(handle===this.highWater-1)this.highWater--;
  }
  enable(handle,enabled){if(this.slots[handle])this.slots[handle].enabled=!!enabled;}
  lights(resolve){
    const lights=[];
    for(let slot=0;slot<this.highWater;slot++){
      const owner=this.slots[slot];if(!owner?.enabled)continue;
      const light=resolve(owner);if(!light||!(light.radius>0)||!Number.isFinite(light.radius))continue;
      const p=Array.isArray(light.position)?light.position:[light.position?.x,light.position?.y,light.position?.z];
      if(p.length!==3||!p.every(Number.isFinite)||light.color?.length!==3||!light.color.every(Number.isFinite))continue;
      lights.push(light);
    }return lights;
  }
  capture(){return structuredClone({slots:this.slots,highWater:this.highWater,legacyOrder:this.legacyOrder});}
  restore(snapshot){this.slots=structuredClone(snapshot.slots);this.highWater=snapshot.highWater;this.legacyOrder=!!snapshot.legacyOrder;}
}

/** Constructor request predicates, also used only to migrate old diagnostic
 * replays lacking a light ledger. Native checkpoints rerun real constructors.
 * Class11 retains its independent ring constructor predicate. */
export function nativeParticleRequestsLight(classId,record={}){
  if([4,7,13,15,26,32,49].includes(classId))return true;
  if(classId===10)return !!record.param4;
  if(classId===11)return !!record.param2;
  if(classId===14||classId===17)return !!record.param3;
  if(classId===21||classId===22)return !!record.param4;
  if(classId===39)return !!record.flags;
  return false;
}
