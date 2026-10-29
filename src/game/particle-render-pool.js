/** The independent1024-slot renderer pool at005b4bd8 (stride0x50).
 *4969b0 takes the first freed slot, including zero-capacity groups;496b10
 *releases it without shrinking the high-water count. Common4794d0 owns one
 *renderer slot per simulation group. Boss5's held cork owns an extra slot. */
export class NativeParticleRenderPool {
 constructor(){this.slots=Array(1024).fill(null);this.highWater=0;}
 slot(name,id){return this.slots.findIndex(s=>s?.name===name&&s.id===id);}
 allocate(name,id){
  if(this.slot(name,id)>=0)throw new Error(`Duplicate particle renderer owner ${name}:${id}`);
  const slot=this.slots.indexOf(null);if(slot<0)throw new RangeError('Original particle renderer capacity1024 exceeded');
  this.slots[slot]={name,id};this.highWater=Math.max(this.highWater,slot+1);return slot;
 }
 release(name,id){const slot=this.slot(name,id);if(slot>=0)this.slots[slot]=null;return slot;}
 /**496d80 scene teardown; native checkpoint4922e0 instead releases each
  *simulation-owned group, retaining renderer-only allocations and count. */
 reset(){this.slots.fill(null);this.highWater=0;}
 capture(){return structuredClone({slots:this.slots,highWater:this.highWater});}
 restore(s){this.slots=structuredClone(s.slots);this.highWater=s.highWater;}
}
