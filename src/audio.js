import { assetURL } from './assets.js';
import {NativeSoundRuntime} from './game/sound-runtime.js';
import { nativeEffectGain, nativeSpatialSound, nativeChannelGains, nativeSoundOffset, nativeSoundCopyCount } from './game/sound-events.js';

/**4070e0 maps music directly to DirectSound hundredths of a dB. Unlike the
 * effects slider, it does not first apply49fe20's0.2+0.8 remap. */
export function nativeMusicGain(slider){
  const value=Math.max(0,Math.min(1,slider));
  return 10**(Math.trunc(-10000*(1-value)**2.5)/2000);
}

/**45d210 reduces a track above 1000 to its thousand (IDIV remainder) before
 * opening it; bonus scenes name 1001-5003 but only 1000-5000.adp ship. */
export function nativeMusicTrack(track){return track>1000?track-track%1000:track;}
/**45d2a0 opens the film tracks 80 and 81 without looping (406b00 argument 0). */
export function nativeMusicLoops(track){return track!==80&&track!==81;}
export function nativeMusicURL(manifest,sceneTrack){
  const track=nativeMusicTrack(sceneTrack);
  return manifest.music?.find?.(m=>m.track===track||m.id===track)?.url||manifest.audio?.find?.(a=>a.source.endsWith(`/${track}.adp`))?.url;
}

/** A rejected fetch/decode belongs only to its own cache entry. A later
 * scene may retry; an older rejection must not evict a replacement promise. */
export function cachedAudioBuffer(cache,url,load){
  if(!cache.has(url)){
    const pending=Promise.resolve().then(load).catch(error=>{
      if(cache.get(url)===pending)cache.delete(url);
      throw error;
    });
    cache.set(url,pending);
  }
  return cache.get(url);
}

/** Browser audio backend. Native cue scheduling and attenuation live in
 * sound-events.js. Predecoded scene buffers avoid per-cue network startup. */
export class GameAudio {
  constructor(settings) {
    this.settings = settings; this.music = new Audio(); this.music.loop = true;
    this.track = null; this.context = null; this.buffers = new Map(); this.voices = new Map(); this.generation = 0; this.musicGeneration=0; 
  }
  /** Process-owned original pools survive scene changes. Attach before any
   * scene cue producers; NativeSoundEvents can also migrate its queued cues. */
  attachSounds(sounds){
    this.nativeRuntime ||= new NativeSoundRuntime({mixerRate:sounds.mixerRate});
    sounds.attachRuntime(this.nativeRuntime);return this.nativeRuntime;
  }
  tickNative(listener,elapsedMilliseconds=8){
    if(listener)this.listener=listener;
    this.nativeRuntime?.update(this.listener,elapsedMilliseconds);
  }
  tickIdle(elapsedMilliseconds,listener){
    if(listener)this.listener=listener;
    this.nativeRuntime?.updateIdle(this.listener,elapsedMilliseconds);
  }
  /** Keep source-time history until presentation, including voices which
   * begin and end in one catch-up batch. Delivery may add latency, never omit
   * the short cue or seek away its unpresented beginning. */
  collectNativeHistory(){
    const runtime=this.nativeRuntime;if(!runtime)return;
    this.nativeHistories ||= new Map();
    if(this.nativePresentationEpoch!==runtime.epoch){
      for(const [id,voice]of this.voices)if(voice.descriptor.nativeManaged)this.stop(id);
      this.nativeHistories.clear();this.nativePresentationEpoch=runtime.epoch;this.nativeAudioOrigin=null;
    }
    for(const event of runtime.drain()){
      if(event.nativeEpoch!==runtime.epoch)continue;
      if(event.type==='cancel'||event.type==='pause'){this.nativeHistories.delete(event.id);this.stop(event.id);continue;}
      if(event.type==='play')this.nativeHistories.set(event.id,{descriptor:event,epoch:event.nativeEpoch,updates:[],stopTick:null,pending:null,done:false});
      else{
        const history=this.nativeHistories.get(event.id);if(!history)continue;
        if(event.type==='update')history.updates.push(event);
        else if(event.type==='stop')history.stopTick=event.tick;
      }
    }
    // Failure recovery is not delayed first delivery: keep only the currently
    // live phase/mix, preventing indefinite moving-loop automation buildup.
    for(const [id,history]of this.nativeHistories)if(history.failures){
      const current=runtime.describeVoice(id);
      if(current){history.descriptor={...current,type:'play'};history.updates=[];}
    }
  }
  presentNative(){
    if(!this.nativeRuntime)return Promise.resolve();
    this.collectNativeHistory();
    if(!this.audioUnlocked&&this.context?.state==='suspended'){
      this.compactBeforeUnlock();return Promise.resolve();
    }
    if(this.context?.state==='running')this.markAudioUnlocked();
    const pending=[];
    for(const [id,history]of this.nativeHistories){
      const voice=this.voices.get(id);
      if(voice){this.applyNativeHistory(voice);continue;}
      if(history.done||history.stopTick===history.descriptor.tick||(history.failures&&!this.nativeRuntime.physical.has(id))){this.nativeHistories.delete(id);continue;}
      if(!history.pending){
        if((history.retryAt??0)>this.nativeRuntime.timeMilliseconds)continue;
        history.pending=this.play({...history.descriptor,nativeHistory:history},history.descriptor.tick)
          .catch(error=>{
            history.failures=(history.failures??0)+1;
            history.retryAt=this.nativeRuntime.timeMilliseconds+Math.min(2000,250*2**Math.min(history.failures-1,3));
            // A failed cue which has already ended is reported and retired;
            // it must not accumulate or burst much later after network repair.
            if(!this.nativeRuntime.physical.has(id)&&this.nativeHistories.get(id)===history)this.nativeHistories.delete(id);
            throw error;
          })
          .finally(()=>{history.pending=null;});
      }
      pending.push(history.pending);
    }
    // An unavailable sample must not discard later commands or strand other
    // allocated voices. Still-live failed voices retry after250/500/1000/2000ms
    //of logical audio time; failed completed cues are retired after reporting.
    return Promise.allSettled(pending).then(results=>{
      const errors=results.filter(r=>r.status==='rejected').map(r=>r.reason);
      if(errors.length)throw new AggregateError(errors,errors.map(e=>e.message).join('; '));
    });
  }
  /** Schedule derived values without recomputing original allocation/mixing.
   * Completed past automation is compacted to one baseline per live voice. */
  applyNativeHistory(voice){
    const history=voice.history;if(!history)return;
    const now=this.context.currentTime??0,origin=voice.audioOrigin;
    let baseline={nativeMixVolume:voice.descriptor.nativeMixVolume??0,nativeMixPan:voice.descriptor.nativeMixPan??0,playbackRate:voice.descriptor.playbackRate??1},lastPast=-1;
    const future=[];
    for(let i=0;i<history.updates.length;i++){
      const event=history.updates[i],when=origin+event.tick*.008;
      if(when<=now){baseline=event;lastPast=i;}else future.push([event,when]);
    }
    const params=[voice.left.gain,voice.right.gain,voice.source.playbackRate];
    for(const param of params)param.cancelScheduledValues?.(now);
    const apply=(event,when)=>{
      const volume=Math.fround(event.nativeMixVolume??0),pan=event.nativeMixPan??0;
      const gain=this.settings.masterVolume*(this.settings.effectsVolume===0?0:nativeEffectGain(this.settings.effectsVolume,volume));
      const [left,right]=nativeChannelGains(pan),values=[gain*left,gain*right,event.playbackRate??1];
      params.forEach((param,i)=>{if(param.setValueAtTime)param.setValueAtTime(values[i],when);else param.value=values[i];});
    };
    apply(baseline,now);for(const[event,when]of future)apply(event,when);
    if(lastPast>0)history.updates.splice(0,lastPast);
    if(history.stopTick!==null){
      const when=Math.max(voice.startTime,now,origin+history.stopTick*.008);
      if(voice.scheduledStop!==when){voice.source.stop(when);voice.scheduledStop=when;}
    }
  }
  /**49e9d0 clears active emitters only: orphaned physical one-shots finish. */
  sceneReset(){
    const runtime=this.nativeRuntime;if(!runtime)return;
    const active=runtime.pool.emitters.filter(e=>e.active&&e.physical!==-1).map(e=>runtime.pool.voices[e.physical]?.token).filter(Boolean);
    runtime.clear();runtime.detachOwners();this.collectNativeHistory();
    // Native49e9d0 stops these active voices immediately at the scene boundary.
    // Their as-yet unpresented history must not start in the next scene. Orphan
    // buffers are deliberately absent from this list and finish normally.
    for(const id of active){this.nativeHistories.delete(id);this.stop(id);}
    // A scene change leaves the gameplay pause. Active voices were cancelled
    // above; surviving native orphans must not remain permanently stopped.
    runtime.resumeBuffers();this.gameplayPaused=false;this.pausedMusicPreview=false;
  }
  /** Before browser permission, advance native audio normally but present only
   * its current live phase when permission arrives. Never replay an intro's
   * expired cues in a burst. Once unlocked, catch-up remains lossless. */
  compactBeforeUnlock(){
    this.startupHistoryBlocked=true;this.nativeAudioOrigin=null;
    for(const [id,history]of this.nativeHistories??[]){
      const physical=this.nativeRuntime.physical.get(id),current=this.nativeRuntime.describeVoice(id);
      if(!current||this.nativeRuntime.pool.voices[physical.physicalSlot]?.paused){this.nativeHistories.delete(id);continue;}
      history.descriptor={...current,type:'play'};history.updates=[];history.stopTick=null;
    }
  }
  markAudioUnlocked(){
    if(this.audioUnlocked)return;
    if(this.startupHistoryBlocked){this.collectNativeHistory();this.compactBeforeUnlock();}
    this.audioUnlocked=true;
  }
  // Leave sampleRate unspecified: use the browser/device rate. Creating a
  // suspended context permits decoding without waiting for user activation.
  ensureContext(){
    this.context ||= new AudioContext();
    if(this.context.state==='running')this.markAudioUnlocked();
    else if(this.context.state==='suspended'&&!this.audioUnlocked)this.startupHistoryBlocked=true;
    return this.context;
  }
  async unlock(){
    const context=this.ensureContext();
    // Invoke both APIs in the trusted event, before either promise is awaited.
    const resumed=context.state==='suspended'?context.resume():Promise.resolve();
    const music=this.track&&!this.outputPaused&&(!this.gameplayPaused||this.pausedMusicPreview)?this.playCurrentMusic():Promise.resolve();
    await Promise.all([Promise.resolve(resumed).then(()=>{
      this.markAudioUnlocked();
      // Focus may have been lost while the browser was granting permission.
      if(this.outputPaused)return context.suspend();
    }),music]);
  }
  volumes(settings) { this.settings = settings; this.music.volume = settings.masterVolume * (settings.musicVolume===0?0:nativeMusicGain(settings.musicVolume)); this.spatial(this.listener); }
  /**406b00 rewinds the stream to sample0 on every45d2a0 call, including a
   * scene load of the already-open track; restart keeps that behavior. */
  async playMusic(url,{start=true,restart=false,loop=true}={}) {
    this.musicGeneration++;
    if (!url) { this.music.pause(); this.music.removeAttribute('src'); this.music.load(); this.track = null; return; }
    if (url !== this.track) { this.music.pause(); this.music.src = assetURL(url); this.track = url; }
    else if(restart)this.music.currentTime=0;
    this.music.loop=loop;
    this.volumes(this.settings); if(start)await this.playCurrentMusic();
  }
  /**44aad0's retry branch calls45d2a0: the current track restarts at sample0
   * while playback continues. Pause and focus-loss state are left unchanged. */
  restartMusic(){if(this.track)this.music.currentTime=0;}
  async playCurrentMusic(){
    const generation=this.musicGeneration;
    for(let attempt=0;attempt<2;attempt++){
      try{await this.music.play();if(generation===this.musicGeneration)this.musicBlocked=false;return;}
      catch(error){
        if(error.name==='NotAllowedError'){if(generation===this.musicGeneration)this.musicBlocked=true;return;}
        if(error.name!=='AbortError')throw error;
        // A deliberate pause/track replacement cancels pending HTMLMedia playback.
        // PD156: so can something outside the game, such as a browser add-on that
        // moves the element. Music never stops the game; if it is still wanted, try again.
        if(generation!==this.musicGeneration||!this.music.paused)return;
      }
    }
  }
  async buffer(url, signal) {
    const context=this.ensureContext();
    return cachedAudioBuffer(this.buffers,url,async()=>{
      const response=await fetch(assetURL(url),{signal});
      if(!response.ok)throw new Error(`Sound load failed: ${url} (${response.status})`);
      return context.decodeAudioData(await response.arrayBuffer());
    });
  }
  async prepare(urls, signal) { await Promise.all([...new Set(urls)].map(url => this.buffer(url, signal))); }
  stop(id) {
    const voice = this.voices.get(id); if (!voice) return;
    voice.source.onended = null; voice.source.stop();
    for (const node of voice.nodes) node.disconnect(); this.voices.delete(id);
  }
  async play(descriptor, currentTick, ended) {
    const generation = this.generation, buffer = await this.buffer(descriptor.url);
    if (generation !== this.generation) return;
    const history=descriptor.nativeHistory;
    if(descriptor.nativeManaged){
      this.collectNativeHistory();
      if(descriptor.nativeEpoch!==this.nativeRuntime?.epoch)return;
      if(history){
        if(this.nativeHistories.get(descriptor.id)!==history||history.stopTick===history.descriptor.tick)return;
        descriptor={...history.descriptor};currentTick=descriptor.tick;history.failures=0;
      }else{
        descriptor=this.nativeRuntime.describeVoice(descriptor.nativeToken);
        if(!descriptor)return;
        currentTick=this.nativeRuntime.timeMilliseconds/8;
      }
    }
    this.stop(descriptor.id);
    let offset = nativeSoundOffset(descriptor, currentTick);
    if (descriptor.loop) offset %= buffer.duration;
    else if (offset >= buffer.duration) { if(!descriptor.nativeManaged)ended?.(descriptor.id); return; }
    const context = this.context, source = context.createBufferSource(); source.buffer = buffer; source.loop = descriptor.loop;
    source.playbackRate.value = descriptor.playbackRate ?? 1;
    // Force mono sources to dual mono before independent DirectSound channels.
    const stereo = context.createGain(); stereo.channelCount = 2; stereo.channelCountMode = 'explicit';
    const split = context.createChannelSplitter(2), merge = context.createChannelMerger(2), left = context.createGain(), right = context.createGain();
    source.connect(stereo); stereo.connect(split); split.connect(left,0); split.connect(right,1); left.connect(merge,0,0); right.connect(merge,0,1); merge.connect(context.destination);
    let startTime=0,audioOrigin=0;
    if(history){
      const now=context.currentTime??0;
      if(this.nativeAudioOrigin===null||this.nativeAudioOrigin===undefined)this.nativeAudioOrigin=now-descriptor.tick*.008;
      startTime=Math.max(now,this.nativeAudioOrigin+descriptor.tick*.008);
      this.nativeAudioOrigin=startTime-descriptor.tick*.008;audioOrigin=this.nativeAudioOrigin;
    }
    const voice = { source, history, startTime, audioOrigin, descriptor:{...descriptor}, nativeState:{sample:descriptor.sample,volume:0,allocated:true}, left, right, nodes:[source,stereo,split,left,right,merge] }; this.voices.set(descriptor.id,voice);
    source.onended = () => { if (this.voices.get(descriptor.id)===voice) { for (const node of voice.nodes) node.disconnect(); this.voices.delete(descriptor.id);if(history){history.done=true;if(history.stopTick!==null)this.nativeHistories.delete(descriptor.id);} if(descriptor.nativeManaged)this.nativeRuntime?.observeEnded(descriptor.nativeToken,descriptor.nativeEpoch);else ended?.(descriptor.id); } };
    left.gain.value=right.gain.value=0;source.start(startTime, offset);this.spatial(this.listener);
  }
  async dispatch(events, currentTick, listener, ended) {
    const generation = this.generation;
    if(listener)this.listener = listener;
    for (const event of events) {
      if (generation !== this.generation) return;
      if(event.nativeEpoch!==undefined&&event.nativeEpoch!==this.nativeRuntime?.epoch)continue;
      if (event.type === 'stop') this.stop(event.id);
      else if (event.type === 'update') {
        let update=event;
        if(event.nativeEpoch!==undefined){
          update=this.nativeRuntime.describeVoice(event.id);
          if(!update){this.stop(event.id);continue;}
        }
        const voice=this.voices.get(event.id);
        if (voice) {
          for (const key of ['position','volume','pan','near','far','pitch','playbackRate','nativeMixVolume','nativeMixPan']) if (update[key] !== undefined) voice.descriptor[key]=update[key];
          if (update.playbackRate !== undefined) voice.source.playbackRate.value=update.playbackRate;
        }
      }
      else if (event.type === 'play') await this.play(event,currentTick,ended);
    }
    this.spatial(listener);
  }
  spatial(listener) {
    if (listener) this.listener = listener;

    // Native49f060 counts allocated copies using their last49df90 volumes.
    // Update those values in voice order, just as49f880's emitter traversal.
    const states=[...this.voices.values()].map(voice=>voice.nativeState ||= {sample:voice.descriptor.sample,volume:0,allocated:true});
    for (const voice of this.voices.values()) {
      const d=voice.descriptor;
      if(voice.history){this.applyNativeHistory(voice);continue;}
      if(!d.nativeManaged&&!this.listener)continue;
      const count=d.nativeManaged?0:nativeSoundCopyCount(states,d.sample);
      const spatial=d.nativeManaged?{volume:d.nativeMixVolume??0,pan:d.nativeMixPan??0,audible:true}:nativeSpatialSound(d,this.listener,count);
      voice.nativeState.volume=Math.fround(spatial.audible?spatial.volume:0);
      const gain=this.settings.masterVolume * (this.settings.effectsVolume === 0 || !spatial.audible ? 0 : nativeEffectGain(this.settings.effectsVolume,voice.nativeState.volume));
      const [left,right]=nativeChannelGains(spatial.pan); voice.left.gain.value=gain*left;voice.right.gain.value=gain*right;
    }
  }
  pause() { this.outputPaused=true;this.musicGeneration++; this.music.pause(); this.context?.suspend().catch(()=>{}); }
  /** Ordinary game pause preserves existing buffers but permits new menu
   * sounds. Focus loss still uses pause() to suspend every output source. */
  pauseGameplay(){
    if(this.gameplayPaused)return;
    this.gameplayPaused=true;this.pausedMusicPreview=false;
    this.musicGeneration++;this.music.pause();
    this.nativeRuntime?.pauseBuffers();this.collectNativeHistory();
  }
  resumeGameplay(){
    this.nativeRuntime?.resumeBuffers();this.gameplayPaused=false;this.pausedMusicPreview=false;
  }
  /**449b50 previews music only while its original Options row is selected. */
  async previewPausedMusic(enabled){
    if(!this.gameplayPaused)return;
    this.pausedMusicPreview=enabled;
    if(enabled&&this.track)await this.playCurrentMusic();
    else{this.musicGeneration++;this.music.pause();}
  }
  async resume() {
    this.outputPaused=false;const context=this.ensureContext();
    // A pre-gesture resume promise may stay pending indefinitely. Scene loading
    // must not await it; the trusted listener calls unlock() when permitted.
    await Promise.all([...(context.state!=='suspended'||this.audioUnlocked?[context.resume()]:[]),
      ...(this.track&&(!this.gameplayPaused||this.pausedMusicPreview)?[this.playCurrentMusic()]:[])]);
  }
  stopEffects() { this.generation++; this.nativeRuntime?.stopAll(); this.nativeHistories?.clear();this.nativeAudioOrigin=null; for (const id of [...this.voices.keys()]) this.stop(id); this.buffers.clear(); }
  dispose() { this.musicGeneration++;this.music.pause(); this.music.removeAttribute('src'); this.music.load(); this.track=null;this.stopEffects();this.context?.close(); }
}
