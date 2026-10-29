/** Source-backed sound scheduling, independent of the browser audio backend.
 * Events use the original 8ms simulation clock. Native addresses are recorded
 * in evidence/assets-sound-events.json and docs/asset-formats.md. */
export const PICKUP_SAMPLES = Object.freeze([
  'engine/coin', 'engine/serce', 'engine/zycie', 'engine/chckpnt', 'engine/serce',
  'engine/pglove', 'engine/coin_big', 'engine/freeze', 'engine/qmark', 'engine/speedup', 'engine/speedup',
]);
const clamp = (value, low, high) => Math.max(low, Math.min(high, value));
const vector = value => Array.isArray(value) ? value : [value.x, value.y, value.z];
/** 49d800 caps effect buffers at 22050Hz; 49de80 rounds at PC24 before
 * truncating to DirectSound's integer frequency. The supplied INI uses22050.
 * This is a pitch-reference calculation, never a cap on browser audio data
 * or AudioContext output. Prepared WAVs retain their original sample rates. */
export function nativeSoundFrequency(pitch, mixerRate = 22050) {
  return Math.trunc(Math.fround(Math.fround(pitch) * Math.min(mixerRate, 22050)));
}
export function nativeSoundOffset(sound, tick) {
  return (sound.offsetSeconds ?? 0) + Math.max(0, tick - (sound.offsetTick ?? sound.tick)) * .008 * (sound.playbackRate ?? 1);
}
const sine = new Float32Array(10240);
for (let i = 0; i < 8192; i++) sine[i] = Math.sin(i * 0.0007669904152862728);
for (const [i, value] of [[0, 0], [2048, 1], [4096, 0], [6144, -1]]) sine[i] = value;
sine.set(sine.subarray(0, 2048), 8192);

/**43cb50 ->4161c0 uses the first/source integer animation frame even
 * during blending, then midpoint ->466840 yaw rotation -> world translation.
 * This sound center deliberately has no actor scale, pitch or roll. */
export function nativeEnemySoundPosition(actor,{coordinateZ=-1}={}) {
  const v=actor.visualState,motion=actor.model.motions.find(m=>m.name===(v.source??v.sourceAnimation));
  const bounds=motion?.frameBoundsRaw?.[Math.trunc(v.sourceFrame)%motion.frameCount];
  if(!bounds)throw new Error(`Missing original character sound bounds: ${actor.id}`);
  const f=Math.fround,center=[0,1,2].map(k=>f(f(bounds[k]+bounds[k+3])*.5));
  const q=(actor.yawIndex+4096)&8191,s=sine[q],c=sine[q+2048],p=actor.position;
  const x=f(f(center[0]*c)+f(center[2]*s)),z=f(f(center[2]*c)-f(center[0]*s));
  return [f(x+p.x),f(center[1]+p.y),f(f(z+f(p.z*coordinateZ))*coordinateZ)];
}

/** 0x49fe20 global slider, 0x49df90 DirectSound hundredth-dB conversion. */
export function nativeEffectGain(slider, spatialVolume = 1) {
  const value = clamp(slider, 0, 1);
  const global = value < 0.1 ? 0 : 0.2 + 0.8 * value;
  const hundredthDb = Math.trunc(-10000 * (1 - global * clamp(spatialVolume, 0, 1)) ** 2.5);
  return 10 ** (hundredthDb / 2000);
}

/** DirectSound balance attenuates only one side; StereoPanner equal-power
 * behavior is different. The native panning value has the opposite sign. */
export function nativeChannelGains(pan) {
  const hundredthDb = Math.trunc(-10000 * clamp(pan, -1, 1));
  const quiet = 10 ** (-Math.abs(hundredthDb) / 2000);
  return hundredthDb < 0 ? [1, quiet] : [quiet, 1];
}

/** 49f060/49f540 inspect32 physical buffers, including the current buffer.
 * +8 is allocation, +18 sample, +0c the last raw volume passed to49df90.
 * The strict comparison is float32 storage versus the original double0.1. */
export function nativeSoundCopyCount(voices, sample) {
  let count = 0, slot = 0;
  for (const voice of voices) {
    if (slot++ === 32) break;
    if (voice.allocated !== false && voice.sample === sample && Math.fround(voice.volume ?? 0) > 0.1) count++;
  }
  return count;
}

/** Original point/zone falloff, rear attenuation and angular pan. Inputs are
 * prepared Three coordinates; listener.yawUnits is the original native yaw. */
export function nativeSpatialSound(sound, listener, copies = 0) {
  // +44 fade and +4c user volume are distinct.49f880 applies +4c after
  //49f060; only the outside-zone branch deliberately bypasses +44 fade.
  const userVolume=sound.volume??1, baseVolume=(sound.fade??1)*userVolume;
  if (!sound.position && !sound.bounds) return {volume: baseVolume, pan: 0, audible: true};
  const origin = vector(listener.position || listener);
  if (sound.bounds) {
    const {min, max} = sound.bounds;
    const distance = Math.hypot(...origin.map((v, i) => Math.max(min[i] - v, 0, v - max[i])));
    const far = (sound.far || 0) + 700;
    return {volume: distance===0?baseVolume:clamp((far - distance) / far, 0, 1)*userVolume, pan: 0, audible: distance <= far};
  }
  const p = vector(sound.position), dx = p[0] - origin[0], dy = p[1] - origin[1], dz = -(p[2] - origin[2]);
  const distance = Math.hypot(dx, dy, dz), near = sound.near ?? 0, far = sound.far ?? 100000;
  if (distance > far) return {volume: 0, pan: 0, audible: false};
  const angle = ((listener.yawUnits || 0) & 65535) >>> 3;
  const sin = sine[angle], cos = sine[angle + 2048];
  const localX = dx * cos + dz * sin, localZ = dz * cos - dx * sin;
  let volume = (distance <= near ? 1 : 1 - (distance - near) / (far - near))*baseVolume;
  volume *= localZ < -100 ? 0.9 : localZ < 0 ? 1 + localZ * 0.001 : 1;
  volume *= 1 - copies * 0.02;
  let pan = 0;
  if (Math.hypot(localX, localZ) >= 64) {
    let theta = Math.atan2(localX, Math.abs(localZ));
    const deadZone = 0.3141592741012573;
    if (Math.abs(theta) >= deadZone) {
      theta += theta > 0 ? -deadZone : deadZone;
      pan = -((distance / far) * 0.8 + 0.2) * theta * 0.31830987732601135;
    }
  }
  //49f370 adds49f7a0's per-voice offset only for point sources. Native zone
  //and nonpositional flags return zero before reading that stored offset.
  return {volume: clamp(volume, 0, 1), pan: clamp(Math.fround(pan+Math.fround(sound.pan??0)), -1, 1), audible: true};
}

/** Queue contract: play={id,url,loop,position?,bounds?,near,far,tick};
 * stop={id,tick}; update={id,position,tick}. Drain once after simulation work.
 * Playback completion may be reported with ended(id) to match backend timing. */
export class NativeSoundEvents {
  constructor(audioAssets, {difficulty = 2, mixerRate = 22050} = {}) {
    this.assets = new Map(audioAssets.filter(a => a.source.startsWith('waves.win/')).map(a => [a.source.slice(10, -4).toLowerCase(), a]));
    this.difficulty = difficulty;
    this.mixerRate = mixerRate;
    this.queue = []; this.active = new Map(); this.animations = new Map(); this.objects = new Map();
    this.serial = 0; this.seen = new Set(); this.seenTick = null; this.getPosition = null;
  }
  /** Attach before scene constructors emit cues. Migrating an existing raw
   * queue also preserves its creation/update/stop order. */
  attachRuntime(runtime) {
    if(this.runtime===runtime)return;
    if(this.runtime)throw new Error('Sound events already belong to another runtime');
    runtime.attach(this);
    for(const event of this.drain())runtime.command(this,event);
    for(const sound of this.active.values())sound.endSeconds=Infinity;
  }
  enqueue(event){if(this.runtime)this.runtime.command(this,event);else this.queue.push(event);}
  drain() { const result = this.queue; this.queue = []; return result; }
  ended(id) { if(!this.runtime)this.active.delete(id); }
  stop(id, tick) {
    if (!this.active.has(id)) return;
    this.active.delete(id); this.enqueue({type: 'stop', id, tick});
  }
  /**0049f750 stores+4c;49f880 multiplies it after49f060 spatial falloff. */
  volume(id,value,tick){const sound=this.active.get(id);if(!sound)return;value=Math.fround(value);sound.volume=value;this.enqueue({type:'update',id,volume:value,tick});}
  /**49f7a0 stores an offset;49f370 adds it to positional pan, then clamps. */
  pan(id,value,tick){const sound=this.active.get(id);if(!sound)return;value=Math.fround(value);sound.pan=value;this.enqueue({type:'update',id,pan:value,tick});}
  /** 49f7f0 records pitch; 49f880 applies49de80 during the sound update.
   * Invalid DirectSound frequencies leave playback unchanged; zero restores
   * the buffer's original frequency. Preserve that behavior without clamping. */
  pitch(id, value, tick) {
    const sound = this.active.get(id); if (!sound) return;
    const pitch = Math.fround(value), frequency = nativeSoundFrequency(pitch, this.mixerRate);
    sound.pitch = pitch;
    if(this.runtime){this.enqueue({type:'update',id,pitch,tick});return;}
    if (frequency !== 0 && (frequency < 100 || frequency > 100000)) return;
    sound.offsetSeconds = nativeSoundOffset(sound, tick); sound.offsetTick = tick;
    sound.playbackRate = frequency === 0 ? 1 : frequency / Math.min(this.mixerRate, 22050);
    sound.endSeconds = tick * .008 + Math.max(0, sound.duration - sound.offsetSeconds) / sound.playbackRate;
    this.enqueue({type:'update', id, pitch, playbackRate:sound.playbackRate, tick});
  }
  move(id, position, tick, {near, far} = {}) {
    const sound = this.active.get(id); if (!sound) return;
    const update = {position:vector(position).map(Math.fround)};
    if (near !== undefined) update.near = Math.fround(near);
    if (far !== undefined) update.far = Math.fround(far);
    Object.assign(sound, update); this.enqueue({type:'update', id, ...update, tick});
  }
  play(sample, tick, {id = `effect:${this.serial++}`, ...options} = {}) {
    const asset = this.assets.get(sample.toLowerCase());
    if (!asset) throw new Error(`Original sound asset is missing: ${sample}`);
    const previous = this.active.get(id);
    if (previous && (this.runtime || previous.loop || tick * 0.008 < previous.endSeconds)) return id;
    const descriptor = {type: 'play', id, sample, url: asset.url, duration:asset.duration??Infinity, loop: Boolean(asset.loop), near: 0, far: 100000, ...options, tick};
    this.active.set(id, {...descriptor, duration:asset.duration ?? Infinity, endSeconds: this.runtime?Infinity:tick * 0.008 + (asset.duration ?? Infinity)});
    this.enqueue(descriptor); return id;
  }
  update(tick) {
    for (const [id, sound] of this.active) {
      if (!this.runtime && !sound.loop && tick * 0.008 >= sound.endSeconds) { this.active.delete(id); continue; }
      if (sound.object && this.getPosition && !sound.bounds) {
        const position = this.getPosition(sound.object, this.objects.get(sound.object));
        if (position) { sound.position = vector(position); this.enqueue({type: 'update', id, position: sound.position, tick}); }
      }
    }
  }
  /** 0x45ada0 uses target while transition duration is nonzero, else source.
   * The frame is floor(frame), with wrap; blend weight itself is ignored. */
  animation(id, model, state, tick, {near = 0, far = 100000} = {}) {
    if (state.disabled) return;
    const name = String(state.blendFrames ? state.target : state.source).toLowerCase();
    const motion = model.motions.find(m => m.name.toLowerCase() === name);
    if (!motion) return;
    const raw = state.blendFrames ? state.targetFrame : state.sourceFrame;
    const frame = ((Math.floor(raw) % motion.frameCount) + motion.frameCount) % motion.frameCount;
    for (const sound of this.active.values()) if (sound.actor === id && state.position) {
      sound.position = vector(state.position); this.enqueue({type: 'update', id: sound.id, position: sound.position, tick});
    }
    const last = this.animations.get(id);
    if (last?.name === name && last.frame === frame) return;
    this.animations.set(id, {name, frame});
    for (let i = 0; i < (model.soundEvents || []).length; i++) {
      const cue = model.soundEvents[i];
      if (cue.motion.toLowerCase() !== name || cue.frame !== frame) continue;
      const asset = this.assets.get(cue.sample);
      if (!asset) throw new Error(`Original animation sound asset is missing: ${cue.sample}`);
      const voiceId = asset.loop ? `animation:${id}:loop:${i}` : `animation:${id}:oneShot:${this.serial++}`;
      if (asset.loop) {
        if (this.active.has(voiceId)) continue;
        const other = [...this.active.values()].find(v => v.actor === id && v.loop && v.sample === cue.sample);
        if (other) { this.stop(other.id, tick); continue; }
      } else {
        //45af4b ->49f840 clears the previous completion-link, not playback.
        //Its tail retains this call's position; only the newest cue follows
        //the actor on later calls. Every live tail still occupies its emitter
        //and physical buffer, including the original same-sample attenuation.
        for (const prior of this.active.values()) if (prior.actor === id && !prior.loop) delete prior.actor;
      }
      this.play(cue.sample, tick, {id: voiceId, actor: id, position: state.position && vector(state.position), near, far});
    }
  }
  /**4564b0 ->45b020 assigns animated map actors360/1200, separately
   * from461220's hero0/100000. Named object-sound radii remain authored. */
  proxyAnimation(id,model,state,tick){this.animation(id,model,state,tick,{near:360,far:1200});}
  /**43bac0 initializes every chr animation voice256/1200. Hero and map
   * proxies have separate native constructors and retain their own ranges. */
  enemyAnimation(actor,tick,{coordinateZ=-1}={}) {
    const v=actor.visualState;if(!v||!(actor.flags&1)||(actor.flags&32))return;
    this.animation(`enemy:${actor.index}`,actor.model,{source:v.source,sourceFrame:v.sourceFrame,target:v.target,targetFrame:v.targetFrame,
      blendFrames:actor.blendFrames,position:nativeEnemySoundPosition(actor,{coordinateZ}),disabled:!(actor.flags&1)||!!(actor.flags&32)},tick,{near:256,far:1200});
  }
  pickupEvents(events) {
    for (const event of events) {
      if(event.soundHandled)continue;
      if (this.seenTick !== event.tick) { this.seenTick = event.tick; this.seen.clear(); }
      const key = `${event.type}:${event.item ?? event.coins ?? ''}`;
      if (this.seen.has(key)) continue;
      this.seen.add(key);
      if (event.type === 'pickup') this.play(PICKUP_SAMPLES[event.sourceType], event.tick);
      else if (event.type === 'extra-life') this.play('engine/zycie', event.tick);
      else if (event.type === 'checkpoint-placed') this.play('engine/flaga', event.tick);
    }
  }
  setScene(scene, {getPosition} = {}) {
    this.getPosition = getPosition;
    this.objects = new Map((scene.soundObjects || []).map(o => [o.object, o]));
    //4a8810 world reset starts sample-bearing zones with type bit0x10.
    //Existing activation/full-reset hooks own timing; checkpoint loads do not.
    for (const zone of scene.zones || []) if (zone.sample >= 0) {
      const sample = scene.ambientSamples[zone.sample]?.name.toLowerCase();
      if (sample) this.objects.set(`z_${zone.name.toLowerCase()}`, {sample, bounds: {min: zone.min, max: zone.max}, far: 0, autoPlay:!!(zone.type & 0x10)});
    }
  }
  playObject(name, tick) {
    const sound = this.objects.get(name);
    if (!sound) throw new Error(`Original script object has no sound: ${name}`);
    if (sound.flags !== undefined && !(sound.flags & this.difficulty)) return;
    let position;
    if (!sound.bounds) {
      position = this.getPosition?.(name, sound) || (!sound.local && sound.center);
      if (!position) throw new Error(`Current world bounds center is required for sound: ${name}`);
    }
    return this.play(sound.sample, tick, {id: `object:${name}`, object: name, position: position && vector(position), bounds: sound.bounds, near: sound.near, far: sound.far});
  }
  /** Native accepts the legacy integer argument but ignores it. */
  resolveScript(command, getTick) {
    if (!['vplaysound', 'vstopsound'].includes(command.method) || !/^[aozx]_/.test(command.object || '')) return;
    const name = command.object.toLowerCase();
    if (!this.objects.has(name)) return;
    return command.method === 'vplaysound' ? () => this.playObject(name, getTick()) : () => this.stop(`object:${name}`, getTick());
  }
  startAutoPlay(tick) { for (const [name, sound] of this.objects) if (sound.autoPlay) this.playObject(name, tick); }
  capture(tick) {
    return structuredClone({tick, serial: this.serial, active: [...this.active], animations: [...this.animations], queue: this.queue, ...(this.runtime?{runtime:this.runtime.capture(),runtimeKey:this.runtimeKey}:{}), seenTick: this.seenTick, seen: [...this.seen]});
  }
  /** The backend stops its current voices, then consumes the returned queue.
   * Restored play events retain their original start ticks so the backend can
   * seek to (currentTick-event.tick)*.008. A new timeline shifts both equally.
   * Pending commands are captured for evidence; their effects are already in
   * active state, so replaying that canonical state avoids duplicate starts. */
  restore(snapshot, tick = snapshot.tick, {stopCurrent = true} = {}) {
    if(this.runtime&&snapshot.runtime){
      const shift=tick-snapshot.tick;
      this.active=new Map(structuredClone(snapshot.active).map(([id,sound])=>{
        sound.tick+=shift;if(sound.offsetTick!==undefined)sound.offsetTick+=shift;
        return [id,sound];
      }));
      this.serial=snapshot.serial;this.animations=new Map(structuredClone(snapshot.animations));
      this.seenTick=snapshot.seenTick===null?null:snapshot.seenTick+shift;this.seen=new Set(snapshot.seen);
      this.queue=[];this.runtime.restore(snapshot.runtime,this,snapshot.runtimeKey);return;
    }
    this.queue = [];
    if (stopCurrent) for (const id of this.active.keys()) this.enqueue({type: 'stop', id, tick});
    const shift = tick - snapshot.tick;
    this.active = new Map();
    for (const [id, saved] of snapshot.active) {
      const sound = structuredClone(saved);
      sound.tick += shift; sound.endSeconds += shift * 0.008;
      if (sound.offsetTick !== undefined) sound.offsetTick += shift;
      if (!this.runtime && !sound.loop && tick * 0.008 >= sound.endSeconds) continue;
      this.active.set(id, sound);
      const {endSeconds, ...event} = sound;
      this.enqueue({...event, type: 'play'});
    }
    this.serial = snapshot.serial;
    this.animations = new Map(structuredClone(snapshot.animations));
    this.seenTick = snapshot.seenTick === null ? null : snapshot.seenTick + shift;
    this.seen = new Set(snapshot.seen);
  }
  dispose(){
    this.runtime?.detachOwner(this);this.active.clear();this.queue=[];
    this.animations.clear();this.objects.clear();this.getPosition=null;
  }
  reset(tick = 0) {
    for (const id of [...this.active.keys()]) this.stop(id, tick);
    this.animations.clear(); this.seen.clear(); this.seenTick = null;
  }
}
