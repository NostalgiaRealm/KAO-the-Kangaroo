import {nativeSoundCopyCount,nativeSpatialSound} from './sound-events.js';
const f=Math.fround;
const clone=structuredClone;

/** Original49e620/49e790 logical emitters and49db40 physical buffers.
 * This is device-independent state: callers supply an explicit elapsed clock
 * and completed physical slots. It never advances from a browser render call.
 * Positions use the same prepared coordinates as nativeSpatialSound. */
export class NativeSoundPool {
  constructor({onEvent=()=>{},onError=message=>{throw new Error(message);},timeMilliseconds=0}={}) {
    this.emitters=Array.from({length:300},()=>({active:false,near:0,far:0,linkedPlaying:false}));
    this.voices=Array(32).fill(null);this.ids=new Map();this.offsetCounter=0;
    this.timeMilliseconds=timeMilliseconds;this.onEvent=onEvent;this.onError=onError;
  }
  create(id,descriptor) {
    const slot=this.emitters.findIndex(e=>!e.active);
    if(slot<0){this.onError('Original sound emitter capacity exceeded (300)');return -1;}
    const old=this.emitters[slot],zone=!!descriptor.bounds;
    const e={...clone(descriptor),id,slot,active:true,physical:-1,linkedPlaying:false,fade:1,pan:0,pitch:1,volume:descriptor.volume??1,
      flags:zone?1:descriptor.position?4:2,near:zone?old.near:f(descriptor.near??0),far:zone?old.far:f(descriptor.far??100000)};
    this.emitters[slot]=e;this.ids.set(id,slot);return slot;
  }
  get(id){const slot=this.ids.get(id),e=this.emitters[slot];return e?.active&&e.id===id?e:null;}
  change(id,values){const e=this.get(id);if(!e)return;for(const [key,value]of Object.entries(values))e[key]=typeof value==='number'?f(value):clone(value);}
  complete(slot){const v=this.voices[slot];if(v)v.devicePlaying=false;}
  stop(id){const e=this.get(id);if(!e)return;if(e.physical!==-1)this.release(e.physical);this.deactivate(e);}
  /**49e9d0 removes active emitters. Already orphaned physical voices survive
   * until completion; ambient phase counter and reused range fields survive. */
  clear(){for(const e of this.emitters)if(e.active){if(e.physical!==-1)this.release(e.physical);this.deactivate(e);}}
  deactivate(e){e.active=false;this.ids.delete(e.id);this.onEvent({type:'emitter-ended',id:e.id,emitterSlot:e.slot});}
  release(slot){
    const v=this.voices[slot];if(!v)return;
    this.onEvent({type:'voice-stop',id:v.id,physicalSlot:slot});
    // Original buffer owns a pointer to emitter+34, even after slot reuse.
    this.emitters[v.ownerSlot].linkedPlaying=false;this.voices[slot]=null;
  }
  copies(sample){return nativeSoundCopyCount(this.voices.map(v=>v??{allocated:false}),sample);}
  admitted(e,listener){return (e.physical!==-1||this.copies(e.sample)<7)&&nativeSpatialSound(e,listener).audible;}
  allocate(e){
    const slot=this.voices.findIndex(v=>v===null);if(slot<0)return -1;
    let offsetBytes=0;
    if(e.loop&&(e.flags&1)){const c=this.offsetCounter>>>0;offsetBytes=((c&3)*512+c%20)*4;this.offsetCounter=(c+1)>>>0;}
    const voice={id:e.id,ownerSlot:e.slot,slot,sample:e.sample,allocated:true,playing:true,devicePlaying:true,paused:false,volume:0,pan:0,pitch:1,offsetBytes,descriptor:clone(e)};
    this.voices[slot]=voice;e.linkedPlaying=true;
    this.onEvent({type:'voice-start',id:e.id,physicalSlot:slot,emitterSlot:e.slot,offsetBytes,descriptor:clone(e)});return slot;
  }
  /**49f880: completion cleanup, one-shot admission prepass, then sequential
   * emitter updates. timeMilliseconds is an explicit unpaused clock. */
  update(timeMilliseconds,listener){
    for(const v of this.voices)if(v&&!v.paused&&!v.devicePlaying)this.release(v.slot);
    for(const e of this.emitters)if(e.active&&!e.loop&&((e.physical!==-1&&!this.voices[e.physical]?.playing)||!this.admitted(e,listener))){
      // Source drops the emitter without stopping a still-playing buffer.
      this.deactivate(e);e.physical=-1;
    }
    const elapsed=(timeMilliseconds-this.timeMilliseconds)>>>0;this.timeMilliseconds=timeMilliseconds;
    for(const e of this.emitters){
      if(!e.active||(e.physical!==-1&&this.voices[e.physical]?.paused))continue;
      const delta=f(elapsed*.001);
      if(e.flags&8){if(e.fade>0)e.fade=Math.max(0,f(e.fade-delta));}
      else if(e.fade<1)e.fade=Math.min(1,f(e.fade+delta));
      if(!this.admitted(e,listener)){
        if(e.physical!==-1)this.release(e.physical);e.physical=-1;
        if(!e.loop)this.deactivate(e);
        continue;
      }
      if(e.physical===-1){e.physical=this.allocate(e);if(e.physical===-1)continue;}
      // Allocation occurs before the second one-shot admission check.
      if(!e.loop&&!this.admitted(e,listener)){this.release(e.physical);e.physical=-1;this.deactivate(e);continue;}
      const v=this.voices[e.physical],spatial=nativeSpatialSound(e,listener,this.copies(e.sample));
      const volume=f(spatial.volume),pan=f(spatial.pan),pitch=f(e.pitch??1);
      if(volume!==v.volume||pan!==v.pan||pitch!==v.pitch){v.volume=volume;v.pan=pan;v.pitch=pitch;this.onEvent({type:'voice-update',id:v.id,physicalSlot:v.slot,volume,pan,pitch});}
    }
  }
  capture(){return clone({emitters:this.emitters,voices:this.voices,offsetCounter:this.offsetCounter,timeMilliseconds:this.timeMilliseconds});}
  restore(snapshot){const data=clone(snapshot);Object.assign(this,data);this.ids=new Map(this.emitters.filter(e=>e.active).map(e=>[e.id,e.slot]));}
}
