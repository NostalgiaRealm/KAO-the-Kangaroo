import {NativeSoundPool} from './sound-pool.js';
import {nativeSoundFrequency} from './sound-events.js';

/** Browser adaptation: one original outer audio update per unpaused125Hz
 * logical tick, before physics. WebAudio presentation does not advance this.
 * Reference buffer format is used only for native byte-offset/pitch units. */
export class NativeSoundRuntime {
  constructor({mixerRate=22050,bitsPerSample=16}={}) {
    this.mixerRate=mixerRate;this.bitsPerSample=bitsPerSample;this.timeMilliseconds=0;
    this.epoch=0;this.idleRemainder=0;this.ownerSerial=0;this.voiceSerial=0;this.owners=new Map();this.physical=new Map();this.queue=[];this.observedEnded=new Set();
    this.pool=new NativeSoundPool({onEvent:e=>this.poolEvent(e)});
  }
  attach(owner,key=`owner:${++this.ownerSerial}`){if(owner.runtimeKey&&owner.runtimeKey!==key&&this.owners.get(owner.runtimeKey)===owner)this.owners.delete(owner.runtimeKey);owner.runtime=this;owner.runtimeKey=key;this.owners.set(key,owner);return key;}
  detachOwner(owner){
    const key=owner.runtimeKey;
    for(const e of this.pool.emitters)if(e.active&&e.ownerKey===key){
      const token=this.pool.voices[e.physical]?.token;this.pool.stop(e.id);
      if(token)this.queue.push({type:'cancel',id:token,nativeEpoch:this.epoch,tick:this.timeMilliseconds/8});
    }
    if(this.owners.get(key)===owner)this.owners.delete(key);
    if(owner.runtime===this){owner.runtime=null;delete owner.runtimeKey;}
  }
  detachOwners(){for(const owner of [...this.owners.values()])this.detachOwner(owner);}
  key(owner,id){return `${owner.runtimeKey}/${id}`;}
  command(owner,event){
    if(!this.owners.has(owner.runtimeKey))this.attach(owner,owner.runtimeKey);
    const id=this.key(owner,event.id);
    if(event.type==='play')this.pool.create(id,{...event,id,ownerKey:owner.runtimeKey,logicalId:event.id});
    else if(event.type==='stop')this.pool.stop(id);
    else if(event.type==='update'){
      const values={};for(const key of ['position','bounds','near','far','volume','pan','pitch'])if(event[key]!==undefined)values[key]=event[key];
      this.pool.change(id,values);
    }
  }
  poolEvent(event){
    if(event.type==='emitter-ended'){
      const e=this.pool.emitters[event.emitterSlot],owner=this.owners.get(e.ownerKey);
      owner?.active.delete(e.logicalId);return;
    }
    if(event.type==='voice-start'){
      const token=`native:${++this.voiceSerial}`,d=event.descriptor;
      // Native WAV loader requires mono; reference BPS/Rate determine the byte
      // seek only. Decode/output still retain source/device sample rates.
      const offset=event.offsetBytes/(Math.min(this.mixerRate,22050)*this.bitsPerSample/8);
      const voice={token,physicalSlot:event.physicalSlot,descriptor:d,playheadSeconds:offset,playbackRate:1,volume:0,pan:0};
      this.physical.set(token,voice);this.pool.voices[event.physicalSlot].token=token;
      this.queue.push({...this.describeVoice(token),type:'play'});return;
    }
    const native=this.pool.voices[event.physicalSlot],token=native?.token,voice=this.physical.get(token);
    if(!voice)return;
    if(event.type==='voice-stop'){
      this.physical.delete(token);this.observedEnded.delete(token);this.queue.push({type:'stop',id:token,nativeEpoch:this.epoch,tick:this.timeMilliseconds/8});return;
    }
    if(event.type==='voice-update'){
      const frequency=nativeSoundFrequency(event.pitch,this.mixerRate);
      if(frequency===0)voice.playbackRate=1;
      else if(frequency>=100&&frequency<=100000)voice.playbackRate=frequency/Math.min(this.mixerRate,22050);
      voice.volume=event.volume;voice.pan=event.pan;
      this.queue.push({type:'update',id:token,nativeEpoch:this.epoch,nativeMixVolume:voice.volume,nativeMixPan:voice.pan,playbackRate:voice.playbackRate,tick:this.timeMilliseconds/8});
    }
  }
  describeVoice(token){
    const voice=this.physical.get(token);if(!voice)return null;
    return {...voice.descriptor,id:token,nativeToken:token,nativeEpoch:this.epoch,nativeManaged:true,nativeMixVolume:voice.volume,nativeMixPan:voice.pan,
      tick:this.timeMilliseconds/8,offsetTick:this.timeMilliseconds/8,offsetSeconds:voice.playheadSeconds,playbackRate:voice.playbackRate};
  }
  /** Device onended is observation only. Metadata completion uses the source
   * duration and accepted rate, so asynchronous callbacks cannot change play. */
  observeEnded(token,epoch=this.epoch){if(epoch===this.epoch&&this.physical.has(token))this.observedEnded.add(token);}
  /**49e1d0 stops and marks the currently allocated buffers. Later menu cues
   * still allocate/play in the same pool; the marks are not a global mute. */
  pauseBuffers(){
    for(const voice of this.physical.values()){
      const slot=this.pool.voices[voice.physicalSlot];
      if(!slot||slot.paused)continue;
      slot.paused=true;
      this.queue.push({type:'pause',id:voice.token,nativeEpoch:this.epoch,tick:this.timeMilliseconds/8});
    }
  }
  /**49e250 resumes only the marked buffers, at their retained playheads. */
  resumeBuffers(){
    for(const voice of this.physical.values()){
      const slot=this.pool.voices[voice.physicalSlot];
      if(!slot?.paused)continue;
      slot.paused=false;
      this.queue.push({...this.describeVoice(voice.token),type:'play'});
    }
  }
  update(listener,elapsedMilliseconds=8){
    for(const voice of this.physical.values()){
      if(this.pool.voices[voice.physicalSlot]?.paused)continue;
      voice.playheadSeconds+=elapsedMilliseconds*.001*voice.playbackRate;
      const duration=voice.descriptor.duration??Infinity;
      if(voice.descriptor.loop){if(Number.isFinite(duration)&&duration>0)voice.playheadSeconds%=duration;}
      else if(voice.playheadSeconds>=duration)this.pool.complete(voice.physicalSlot);
    }
    this.timeMilliseconds+=elapsedMilliseconds;this.pool.update(this.timeMilliseconds,listener);
  }
  /** Idle world-map audio uses the same fixed clock without game physics. */
  updateIdle(listener,elapsedMilliseconds){
    this.idleRemainder+=Math.max(0,elapsedMilliseconds);
    while(this.idleRemainder>=8){this.update(listener,8);this.idleRemainder-=8;}
  }
  clear(){this.pool.clear();}
  drain(){const result=this.queue;this.queue=[];return result;}
  /** App disposal/hard output stop, unlike native49e9d0 scene reset. */
  stopAll(){this.epoch++;this.pool.clear();for(let i=0;i<32;i++)if(this.pool.voices[i])this.pool.release(i);this.queue=[];}
  capture(){return structuredClone({pool:this.pool.capture(),timeMilliseconds:this.timeMilliseconds,ownerSerial:this.ownerSerial,voiceSerial:this.voiceSerial,idleRemainder:this.idleRemainder,physical:[...this.physical]});}
  restore(snapshot,owner,ownerKey){
    this.epoch++;
    const stops=[...this.physical.keys()].map(id=>({type:'stop',id,nativeEpoch:this.epoch,tick:this.timeMilliseconds/8}));
    this.pool.restore(snapshot.pool);this.timeMilliseconds=snapshot.timeMilliseconds;this.ownerSerial=snapshot.ownerSerial;this.voiceSerial=snapshot.voiceSerial;this.idleRemainder=snapshot.idleRemainder??0;
    this.physical=new Map(structuredClone(snapshot.physical));this.observedEnded.clear();if(owner)this.attach(owner,ownerKey);
    // Canonical physical state already includes pending commands. Recreate it
    // once at its saved playhead; do not replay a second allocation history.
    this.queue=[...stops,...[...this.physical.values()].filter(v=>!this.pool.voices[v.physicalSlot]?.paused).map(v=>({...this.describeVoice(v.token),type:'play'}))];
  }
}
