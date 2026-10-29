import {NativeParticleRenderPool} from './particle-render-pool.js';
import {NativeLightPool,nativeParticleRequestsLight} from './light-pool.js';
/** The native512-slot group pool (0058d5a8, stride0xe0). Constructors reserve
 * the first free slot; 00477610/00478f30 and00477270 traverse slot order,
 * including groups created later in the same traversal. */
export class NativeParticleScheduler {
  constructor(){this.managers=new Map();this.renderPool=new NativeParticleRenderPool();this.lightPool=new NativeLightPool();this.slots=Array(512).fill(null);this.highWater=-1;this.lastSimulation=-1;this.lastRenderBatch=-1;}
  register(name,manager){
    if(this.managers.has(name))throw new Error(`Duplicate particle manager ${name}`);
    this.managers.set(name,manager);manager.scheduler=this;manager.schedulerName=name;return manager;
  }
  allocate(name,id,classId,{phase='simulation',fast=false,always=false,whileSuspended=false}={}){
    if(!this.managers.has(name))throw new Error(`Unknown particle manager ${name}`);
    const slot=this.slots.indexOf(null);
    if(slot<0)throw new RangeError('Original particle group capacity512 exceeded');
    const renderSlot=this.renderPool.allocate(name,id);
    this.slots[slot]={name,id,classId,phase,fast,always,whileSuspended,renderSlot};this.highWater=Math.max(this.highWater,slot);return slot;
  }
  allocateLight(name,id){
    const owner=this.slots.find(s=>s?.name===name&&s.id===id);if(!owner)throw new Error('Light owner has no particle slot');
    const handle=this.lightPool.allocate(name,id);(owner.lightHandles??=[]).push(handle);return handle;
  }
  lightFor({name,id}){
    const manager=this.managers.get(name);if(manager?.lightFor)return manager.lightFor(id);
    const group=manager?.groups?.get?.(id);return group?.light??null;
  }
  get lights(){return this.lightPool.lights(owner=>this.lightFor(owner));}
  release(name,id){const slot=this.slots.findIndex(s=>s?.name===name&&s.id===id);if(slot>=0){this.renderPool.release(name,id);for(const handle of this.slots[slot].lightHandles||[])this.lightPool.release(handle);this.slots[slot]=null;}}
  visit(phase,tick,player,enemies,{suspended=false,visible=()=>true}={}){
    for(let slot=0;slot<=this.highWater;slot++){
      const item=this.slots[slot];if(!item)continue;
      //478f30's three intervening ticks ignore visibility and phase, and
      // suspend every fast group;477610 has explicit initializer exceptions.
      if(phase==='simulation'&&(tick&3)){
        if(!item.fast||suspended)continue;
        this.managers.get(item.name).stepGroup(item.id,tick,player,enemies);continue;
      }
      if(item.phase!==phase)continue;
      if(suspended&&!item.whileSuspended)continue;
      const manager=this.managers.get(item.name);
      //477610 permits a dying (+0xdc) group to finish outside the view.
      //477270 deliberately lacks that exception for render-phase groups.
      const finishing=phase==='simulation'&&manager.groups?.get?.(item.id)?.dying;
      if(!item.always&&!finishing&&!visible(item))continue;
      this.managers.get(item.name).stepGroup(item.id,tick,player,enemies);
    }
  }
  updateSimulation(tick,player,enemies,options){
    if(tick<=this.lastSimulation)return;this.lastSimulation=tick;
    for(const manager of this.managers.values()){if(manager.events)manager.events.length=0;manager.beginTick?.(tick);}
    this.visit('simulation',tick,player,enemies,options);
  }
  updateRender(tick,player,enemies,options){
    const batch=Math.floor((tick+1)/4);if(((tick+1)&3)||batch<=this.lastRenderBatch)return;this.lastRenderBatch=batch;
    for(const manager of this.managers.values())manager.beginRenderBatch?.(tick);
    this.visit('render',tick,player,enemies,options);
    // Original477270 regenerates shared electricity geometry tables after
    // every render batch, even when there are no active beam groups.
    for(const manager of this.managers.values())manager.endRenderBatch?.(tick);
  }
  /** Renderers may split/spread records. Publish the independent slot before
   * those adapters run; some constructors allocate before publishing a group. */
  syncRenderSlots(){
    for(const item of this.slots){if(!item)continue;const manager=this.managers.get(item.name);
      const collection=manager.groups??manager.beams??manager.items;
      const group=collection?.get?.(item.id)??(Array.isArray(collection)?collection.find(g=>g.id===item.id):null);
      if(group)group.renderSlot=item.renderSlot;
    }
  }
  capture(){return structuredClone({slots:this.slots,highWater:this.highWater,lastSimulation:this.lastSimulation,lastRenderBatch:this.lastRenderBatch,renderPool:this.renderPool.capture(),lightPool:this.lightPool.capture()});}
  restore(s){
    this.slots=structuredClone(s.slots);this.highWater=s.highWater;this.lastSimulation=s.lastSimulation;this.lastRenderBatch=s.lastRenderBatch;
    if(s.renderPool)this.renderPool.restore(s.renderPool);
    else{ // Legacy component fixtures predate the independent render ledger.
      this.renderPool.reset();for(const item of this.slots)if(item)item.renderSlot=this.renderPool.allocate(item.name,item.id);
    }
    if(s.lightPool)this.lightPool.restore(s.lightPool);
    else{
      // Old diagnostic replay snapshots cannot recover historical light order.
      // Reconstruct retained owners deterministically and keep that qualification.
      this.lightPool.reset();this.lightPool.legacyOrder=true;
      for(const item of this.slots){if(!item)continue;delete item.lightHandles;
        const manager=this.managers.get(item.name),group=(manager.groups??manager.beams)?.get?.(item.id);
        const record=group?.record??{param4:group?.light};
        if(nativeParticleRequestsLight(item.classId,record))this.allocateLight(item.name,item.id);
      }
    }
    // renderSlot is presentation metadata. Refresh it at render time only:
    // restoring must not add fields absent from a component replay snapshot.
  }
  /**004922e0 load visits all512 slots in ascending order and immediately
   * destroys active groups. Manager globals (wind, RNG, jitter, foot history)
   * survive; a manager.restore(empty) would incorrectly reset some of them.
   * tick is the restored logical clock; scheduling cursors are port bookkeeping. */
  clearNative(tick=0,{resetLights=false}={}){
    for(let slot=0;slot<this.slots.length;slot++){
      const item=this.slots[slot];if(item)this.managers.get(item.name).remove(item.id,true);
    }
    this.slots.fill(null);this.highWater=0;this.lastSimulation=tick-1;this.lastRenderBatch=Math.floor(tick/4)-1;
    if(resetLights)this.lightPool.reset();
    for(const manager of this.managers.values()){
      if(manager.events)manager.events.length=0;
      if('lastBatch'in manager)manager.lastBatch=Math.floor(tick/4)-1;
      if('lastRenderBatch'in manager)manager.lastRenderBatch=Math.floor(tick/4)-1;
    }
  }
}
