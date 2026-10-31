import {clonePlain} from './clone-plain.js';
/** Evidence-based ordinary Kao controller.
 * Tick: 8 ms; animation state: every 4 ticks. See docs/original-behavior.md.
 * Native references: 00464b90 state graph, 00465740 input displacement,
 * 004644c0 / 00414910 root motion, 0045f4b0 gravity.
 * Collision, vehicles, edge grabs and combat are coordinated through separate
 * source-derived modules; an animation event alone is not a successful hit. */
import {NativePlayerLeave} from './player-leave.js';
import {NativePlayerSupport} from './player-support.js';
import {applyPlayerCollisionState} from './player-collision-state.js';
import {applyIceBodyRoot,clearIceInertia} from './player-ice.js';
import {nativeDeathRootSample,nativePlayerBodyFade} from './death-angel.js';
import {createPlayerInputState,resetPlayerInputState,playerStationary,advancePlayerFloorInput,samplePlayerInputState} from './player-input-state.js';
import {advanceDirectionDelay} from './player-direction-delay.js';
import {nativePlayerControlCache} from './player-control-cache.js';
import {nativeCameraRelativeAdapter,nativeCameraRelativeDisplacement,cameraRelativeActive,flagsToNativeBits,applyNativeBits} from './camera-relative-controls.js';
import {applyPlayerFloorBoarding} from './player-floor-boarding.js';
import {nativeSin,nativeCos} from './native-trig.js';
import {nativeEnemyCylinderPush} from './enemy-cylinder-push.js';
export const NATIVE_TICK_SECONDS = 0.008;
export const NATIVE_ANIMATION_TICKS = 4;
const TAU = Math.PI * 2;
const ACTION_FLAGS = {
  forward: 'FORW', backward: 'BACK', turnLeft: 'TRNL', turnRight: 'TRNR',
  strafeLeft: 'STRL', strafeRight: 'STRR', jump: 'JUMP', turnAround: 'TRNH',
  punch: 'FIRE1', tail: 'FIRE2', glove: 'FIRE3',
};
const OPPOSITES = [['FORW', 'BACK'], ['TRNL', 'TRNR'], ['STRL', 'STRR']];
const copy = p => ({ x: p.x, y: p.y, z: p.z });
const floatPosition = p => ({ x: Math.fround(p.x), y: Math.fround(p.y), z: Math.fround(p.z) });
const lerp = (a, b, t) => a + (b - a) * t;

export function parseAnimationDefinition(text) {
  const rules = [], config = {}, aliases = {};
  for (let line of text.split(/\r?\n/)) {
    line = line.replace(/\/\/.*$/, '').replace(/;.*/, '').trim();
    if (!line) continue;
    const alias = line.match(/^alias\s+(\S+)\s+(\S+)$/i);
    if (alias) { aliases[alias[1].toLowerCase()] = alias[2].toLowerCase(); continue; }
    const property = line.match(/^(\w+)\s*=\s*(.*)$/);
    if (property) {
      const value = property[2].trim();
      config[property[1]] = /^-?\d+(\.\d+)?$/.test(value) ? Number(value) : value;
      continue;
    }
    const fields = line.split(',').map(s => s.trim());
    if (fields.length !== 12) continue;
    // Original 0045e160 cases 6/7/8 store strafe/forward/backward, in
    // that order. 00464b90 reads those distinct addresses; run's forward
    // multiplier is zero because its displacement comes from root motion.
    const [source, at, target, targetFrame, blend, condition, strafe, forward, backward, turn, rootScale, interruptible] = fields;
    rules.push({ source: source.toLowerCase(), at: at.toLowerCase(), target: target.toLowerCase(),
      targetFrame: Number(targetFrame), blend: Number(blend), conditions: condition.toUpperCase().split('&'),
      multipliers: [Number(forward), Number(backward), Number(strafe), Number(turn)],
      rootScale: Number(rootScale), edgeCatchAllowed: !!Number(interruptible), interruptible: Number(interruptible), sourceLine: line });
  }
  if (!rules.length) throw new Error('Original animation definition has no transition rules.');
  return { rules, config, aliases };
}

/** Samples the original per-frame displacement table, not bone positions.
 * Native 00414910 linearly samples between adjacent entries with wrap. */
export function sampleRootMotion(motion, frame) {
  const values = motion?.rootMotion;
  if (!values?.length) throw new Error(`Missing original root motion for ${motion?.name ?? 'motion'}`);
  const f = ((frame % values.length) + values.length) % values.length;
  const a = Math.floor(f), b = (a + 1) % values.length, t = f - a;
  return values[a].map((v, i) => lerp(v, values[b][i], t));
}

export class NativePlayer {
  constructor(model, definition, options = {}) {
    this.definition = typeof definition === 'string' ? parseAnimationDefinition(definition) : definition;
    this.config = this.definition.config;
    this.motions = new Map(model.motions.map(m => [m.name.toLowerCase(), m]));
    this.releaseVersion=options.releaseVersion??1;
    this.leave=new NativePlayerLeave(this);
    this.support=new NativePlayerSupport(this);
    for (const name of ['stop', 'run', 'jmp1', 'jmp2', 'jmp3', 'jmp4']) {
      if (!this.motions.get(name)?.rootMotion) throw new Error(`Original motion ${name} is required.`);
    }
    this.position = copy(options.position || { x: 0, y: 0, z: 0 });
    // Prepared Three maps reflect native Z. Keep that storage convention
    // explicit; raw native trace replay uses the default +1.
    this.coordinateZ = options.coordinateZ === -1 ? -1 : 1;
    this.previousPosition = copy(this.position);
    this.yawUnits = (options.yawUnits || 0) & 65535;
    this.tick = 0;
    this.phase = 0; this.drawPhase = 0; this.quarterStep = false;
    this.completedDraw = null; this.retryDraw = null;
    this.animation = options.initialAnimation || 'enter'; this.sourceAnimation = this.animation;
    this.sourceFrame = 0; this.targetFrame = 1; this.frame = 0;
    this.blendFrames = 0; this.blendProgress = 0;
    this.multipliers = [.001, 0, 0, 0]; this.rootScale = 1;
    this.sampledFlags = new Set();
    this.animationBreak=false; //565fc8 starts in BSS; reset deliberately retains it.
    this.inputState=createPlayerInputState();this.inputPreviousPosition=copy(this.position);this.stationary=false;
    this.directionDelay={forward:0,backward:0};
    this.cachedControls={turn:0,forward:0,strafe:0};
    this.verticalVelocity = 0; this.descending = true;
    this.floorHeight = options.floorHeight ?? this.position.y;
    this.floorQueryFound=false;this.cameraKillLatched=false;this.cameraKill2Latched=false;
    this.floorPlane = null; this.surfaceFlags = 0;
    this.grounded = true; this.landed = true; this.airFrames = 0; this.noGndFrames = 0;
    this.health = this.config.Energy || 100;
    this.gloves = options.gloves || 0; this.invulnerableUntil = 0; this.enemyContactUntil = 0;
    this.events = []; this.totalTicks = 0;
    this.speedupFrames = 0;
    this.noCollision = new Set(String(this.config.NoCollisionAnims || '').split(',').map(s => s.trim()));
    this.noGravity = new Set(String(this.config.NoGravityAnims || '').split(',').map(s => s.trim()));
    this.noGndAnimations = new Set(String(this.config.NoGndXAnims || '').split(',').map(s => s.trim()));
    this.delayedAnimations = new Set(String(this.config.AnimsWithDelay || '').split(',').map(s => s.trim()));
    this.turnAroundAnimations = new Set(String(this.config.Turn180Anims || '').split(',').map(s => s.trim()));
    //00461220: PushAni (566244) and EdgeHangAni (5661d4, default 'hang').
    this.pushAnimation=String(this.config.PushAni||'').toLowerCase()||null;this.edgeHangAnimation=String(this.config.EdgeHangAni||'hang').toLowerCase();
    this.attackAvailability = { FIRE1: true, FIRE2: true, FIRE3: true };
    this.attackExplodeRange=0;
    this.externalFlags = new Set();
    this.cameraFollow = options.cameraFollow ?? true;
    this.cameraLookActive = false;
    //PD097 kao.ini CameraRelativeControll (0055a0d8) and its tick state:
    //5669e4 active, 578e0c magnitude, 578d60 strong sideways, 578d5c idle
    //samples, 566b44 last sampled bits. cameraYaw reads 57d776.
    this.cameraRelativeControls=!!options.cameraRelativeControls;this.cameraYaw=()=>0;
    this.cameraRelativeActive=false;this.cameraRelativeMagnitude=0;this.cameraRelativeStrongSideways=0;this.cameraRelativeIdleSamples=0;this.cameraRelativeBits=1;
    this.cameraInvertY=0;this.pitchUnits=0;this.rollUnits=0;
    this.deathTicks = 0;this.deathMode=0;this.fallTicks=0;
    // The native throw requires a qualifying target both at input and frame15.
    // Caller supplies original enemy eligibility/animated-bound selection.
    this.findGloveTarget = options.findGloveTarget || (() => null);
    this.gloveInFlight = false;
    this.cameraYawOverride = null;
    this.lavaActive = false; this.surfaceMaterial = 0;
    //45f4b0 keeps the named ANIMn booleans separate from565914 material.
    this.surfaceAnimationMaterial = null; this.iceInertiaActive = false; this.surfaceGrounded = false;this.iceInertia=[0,0,0];
    this.bossVictoryPending = false;
    this.edgeCatchAllowed = false;
    //00460600 consumes the shared4991b0 stream once after initial named
    //emitters are constructed. Callers without a stream retain trace-only use.
    this.random=options.random;
    this.isIdleBlocked=options.isIdleBlocked||(()=>this.cameraLookActive||this.idleVerticalBlocked);
    this.idleAnimations=String(this.config.IdleAnims||'').split(',').map(s=>{
      const[name,prop,frame]=s.trim().toLowerCase().split(':');return{name,prop:prop||null,frame:Number(frame||0)};
    }).filter(r=>r.name&&this.motions.has(r.name));
    this.resetIdle();
  }
  get rotationRadians() { return this.yawUnits * TAU / 65536; }
  get airFrames(){return this.inputState.airFrames;}
  set airFrames(value){this.inputState.airFrames=value;}
  get readyAnimation(){return this.releaseVersion?this.motions.keys().next().value:String(this.config.ReadyAni||'enter').toLowerCase();}
  // 0045e000 compares the target's alias with StopAnim, not its source frame.
  get lookEligible() {
    return (this.definition.aliases[this.animation] || this.animation) === String(this.config.StopAnim || 'stop').toLowerCase()
      && this.health > 0 && this.cameraFollow;
  }
  get visualState() {
    if(this.retryDraw)return this.drawAnimation(this.retryDraw);
    // 0046c3b0: steady playback blends integer adjacent keys. Only a
    // cross-animation transition samples fractional time in both motions.
    const subframe = this.drawPhase / 4, offset = this.blendFrames ? subframe : 0;
    return { source: this.sourceAnimation, sourceFrame: this.sourceFrame + offset,
      target: this.animation, targetFrame: this.targetFrame + offset,
      blend: this.blendFrames ? Math.min(1, (this.blendProgress + subframe) / this.blendFrames) : subframe };
  }
  drawAnimation(state) {
    const quarter=state.drawPhase/4,offset=state.blendFrames?quarter:0;
    return {source:state.sourceAnimation,sourceFrame:state.sourceFrame+offset,target:state.animation,targetFrame:state.targetFrame+offset,
      blend:state.blendFrames?Math.min(1,(state.blendProgress+quarter)/state.blendFrames):quarter};
  }
  /**4695f0 copies body keys/pose while its raw death fade is positive, before
   * hurt opacity is applied. Phase and opacity update even for a hidden body.
   * Particle controllers also read its retained animation keys. It never
   * feeds physics, the animation graph or native world archives. */
  snapshotDraw() {
    const deathAngel=this.deathAngel?.visualState;
    const publishBody=!this.completedDraw||(!this.deathMode&&(!this.deathTicks||nativePlayerBodyFade({
      deathTicks:this.deathTicks,deathFrames:this.deathAngel?.deathFrames??this.motions.get(String(this.config.DeathAni).toLowerCase()).frameCount,
    })>0));
    const body=publishBody?{
      position:copy(this.position),yawUnits:this.yawUnits,pitchUnits:this.pitchUnits||0,rollUnits:this.rollUnits||0,
      sourceAnimation:this.sourceAnimation,animation:this.animation,sourceFrame:this.sourceFrame,targetFrame:this.targetFrame,
      blendFrames:this.blendFrames,blendProgress:this.blendProgress,
    }:this.completedDraw;
    this.completedDraw={...body,drawPhase:this.drawPhase,deathAngel:deathAngel&&clonePlain(deathAngel)};
    return this.completedDraw;
  }
  /**State7 with a nonzero restored tick renders once before another player
   * call.60600 does not overwrite566028..56607f. The next real update releases
   * this latch; callers must not synthesize a simulation step just to draw. */
  retainRetryPresentation() {
    this.retryDraw=structuredClone(this.completedDraw??this.snapshotDraw());
    return this.retryPresentation;
  }
  get retryPresentation() { return this.retryDraw&&structuredClone(this.retryDraw); }
  captureDraw() { return structuredClone({completed:this.completedDraw,retry:this.retryDraw}); }
  restoreDraw(state) { this.completedDraw=structuredClone(state?.completed??null);this.retryDraw=structuredClone(state?.retry??null); }
  /** Live566b40 is independent of world557d3c.4695f0 snapshots it to566028
   * before46b664 increments it. Only the unsigned wrap advances the graph. */
  beginPhase() {
    this.quarterStep = (this.phase >>> 0) >= 4;
    if (this.quarterStep) this.phase = 0;
  }
  finishPhase() {
    this.drawPhase = this.phase;
    this.snapshotDraw();
    this.phase = (this.phase + 1) >>> 0;
    this.tick++; this.totalTicks++;
    return this;
  }
  capturePhase() { return {phase:this.phase,drawPhase:this.drawPhase,quarterStep:this.quarterStep}; }
  restorePhase(state) {
    this.phase=state.phase>>>0;this.drawPhase=state.drawPhase>>>0;this.quarterStep=!!state.quarterStep;
  }
  reset(position, yawUnits = this.yawUnits, animation = this.readyAnimation) {
    this.support.reset();this.groundMotion=undefined;this.groundObject=undefined;
    this.phase = 0; this.quarterStep = false; //60600 retains the old draw snapshot until4695f0.
    this.position = copy(position); this.previousPosition = copy(position); this.yawUnits = yawUnits & 65535;
    this.vehicles?.resetTransientPlayerAttachment();this.vehicle=null;
    this.pushables?.release(); this.pushStarted=false; this.pushBlocked=false;this.actionAudio?.reset();
    this.ledge?.reset(); this.edgeCatchAllowed=false;this.waterEffects?.reset();
    this.sliding?.reset(); this.groundNormal=null;this.effectEmitters?.reset();
    this.floorHeight = position.y; this.verticalVelocity = 0; this.descending = true;
    this.floorQueryFound=false;this.cameraKillLatched=false;this.cameraKill2Latched=false;this.fallVoice?.reset();
    this.floorPlane = null; this.surfaceFlags = 0;
    this.grounded = false; this.landed = false; this.noGndFrames = 0;
    resetPlayerInputState(this.inputState);this.inputPreviousPosition=copy(position);this.stationary=false;
    this.directionDelay.forward=this.directionDelay.backward=0;
    this.cachedControls={turn:0,forward:0,strafe:0};
    this.animation = this.sourceAnimation = animation; this.sourceFrame = 0; this.targetFrame = 1;
    this.blendFrames = 0; this.blendProgress = 0; this.sampledFlags.clear();
    this.multipliers = [.001, 0, 0, 0]; this.rootScale = 1;
    this.cameraLookActive = false;
    this.cameraRelativeIdleSamples=0;this.cameraRelativeMagnitude=0;this.cameraRelativeActive=false; //460600
    this.cameraInvertY=0;this.pitchUnits=0;this.rollUnits=0;
    this.deathTicks = 0;this.deathMode=0;this.deathAngel?.reset();this.fallRecovery?.reset();
    this.health = this.maxHealth ?? this.config.Energy ?? 100;
    this.lastDamageTick = -(this.config.NoHurtTime ?? 62) * 4;
    this.nextCheckpointTick=0;
    this.invulnerableUntil = 0; this.hurtDirection = 0; this.damageOwner = null; this.speedupFrames = 0; this.enemyContactUntil = 0;
    this.attackAvailability = { FIRE1: true, FIRE2: true, FIRE3: true };
    this.attackExplodeRange=0;
    this.gloveInFlight = false;
    this.cameraYawOverride = null;
    this.lavaActive = false; this.surfaceMaterial = 0;
    //460600 clears565a6c/566198, but retains the material ANIMn booleans.
    this.iceInertiaActive = false; this.surfaceGrounded = false;clearIceInertia(this);
    this.bossVictoryPending = false;
    this.gloves=0;this.resetIdle();this.bonePresentation?.reset();this.leave.reset();
  }
  resetIdle(){this.idleCount=0;this.idleVerticalBlocked=false;this.idleDelay=this.nextIdleDelay();}
  nextIdleDelay(){const min=Number(this.config.IdleCountMin??1),max=Number(this.config.IdleCountMax??min);return this.random?min+this.random.next()%((max-min)+1):min;}
  /**464b90 at a source animation wrap, before target-frame advancement.
   * An idle choice changes target/blend only: frame and movement multipliers
   * retain their native values. Aliased idle animations return to StopAnim. */
  advanceIdleAtWrap(){
    const alias=this.definition.aliases[this.animation]||this.animation;let target=alias,blend=this.config.FloorChangeIFrames??0;
    //464b90 substitutes SpeedUpAni at a completed RunAni alias cycle before
    //idle selection. Even an already-powered cycle starts this two-frame blend.
    if(this.speedupFrames>0&&alias===String(this.config.RunAni||'run').toLowerCase()){
      target=String(this.config.SpeedUpAni||'speedup').toLowerCase();blend=2;
    }else if(this.random&&this.idleCount>=0&&!this.isIdleBlocked()&&++this.idleCount===this.idleDelay&&this.idleAnimations.length){
      target=this.idleAnimations[this.random.next()%this.idleAnimations.length].name;blend=this.config.IdleNumIFrames??0;
      this.idleCount=0;this.idleDelay=this.nextIdleDelay();
    }else if(target===this.sourceAnimation)return;
    const previous=this.animation;this.animation=target;this.blendFrames=blend;
    if(previous!==target)this.events.push({type:'animation',name:target,previous,tick:this.tick});
  }
  get idleProp(){return this.idleAnimations.find(r=>r.name===this.animation&&r.prop)||null;}
  sampleInputs(input) {
    const flags = new Set(this.externalFlags);
    if(this.animationBreak)flags.add('ANIMBREAK');
    if(this.ledge?.broken)flags.add('EDGEBREAK');
    //4dab90/45dcef: ICE is prior material1 inertia while touching ground.
    //Material5 is ANIM5 (4dabc0/45dd6d), not the ICE animation condition.
    if(this.iceInertiaActive&&this.surfaceGrounded)flags.add('ICE');
    if(Number.isInteger(this.surfaceAnimationMaterial)&&this.surfaceAnimationMaterial>=0&&this.surfaceAnimationMaterial<=6)flags.add(`ANIM${this.surfaceAnimationMaterial}`);
    for (const [action, flag] of Object.entries(ACTION_FLAGS)) if (input.held?.has(action)) flags.add(flag);
    // 0045d6f0 diverts only arrow controls to the camera while eligible Look
    // is held. Jump, strafe and attacks remain available in native code.
    this.cameraLookActive = !!input.held?.has('look') && this.lookEligible;
    if (this.cameraLookActive) for (const flag of ['FORW', 'BACK', 'TRNL', 'TRNR']) flags.delete(flag);
    for (const [a, b] of OPPOSITES) if (flags.has(a) && flags.has(b)) { flags.delete(a); flags.delete(b); }
    if (!flags.has('FORW')) this.pushables?.release();
    for (const attack of ['FIRE1', 'FIRE2', 'FIRE3']) if (!this.attackAvailability[attack]) flags.delete(attack);
    if (flags.has('FIRE3') && (this.gloves < 1 || this.gloveInFlight || !this.findGloveTarget(this))) flags.delete('FIRE3');
    const groundFlags=samplePlayerInputState(this.inputState,{held:flags.has('JUMP'),grounded:this.grounded,
      normalY:this.groundNormal?.y??1,surfaceFlags:this.surfaceFlags,stationary:this.stationary,tick:this.tick,config:this.config});
    flags.delete('JUMP');for(const flag of groundFlags)flags.add(flag);
    if (![...flags].some(f => Object.values(ACTION_FLAGS).includes(f))) flags.add('STOP');
    flags.add('NONE');
    if(this.grounded)this.attackAvailability={FIRE1:true,FIRE2:true,FIRE3:true};
    if (this.noGndFrames > (this.config.NoGnd3Time || 1000)) flags.add('NOGND3');
    else if (this.noGndFrames > (this.config.NoGnd2Time || 1000)) flags.add('NOGND2');
    else if (this.noGndFrames > (this.config.NoGnd1Time || 15)) flags.add('NOGND1');
    this.landed = false;
    this.sampledFlags = flags;
  }
  matches(rule) {
    const source = this.sourceAnimation;
    const alias = this.definition.aliases[source];
    if (rule.source !== source && rule.source !== alias && rule.source !== '*') return false;
    //464b90's alias branch cannot select the current source motion again.
    if(rule.source!==source&&rule.source===alias&&source===rule.target)return false;
    if (this.blendFrames && rule.blend >= 0) return false;
    const count = this.motions.get(source).frameCount;
    if (rule.at === 'end' && this.sourceFrame !== count - 1) return false;
    if (/^\d+$/.test(rule.at) && this.sourceFrame !== Number(rule.at)) return false;
    return rule.conditions.every(c => c.startsWith('!') ? !this.sampledFlags.has(c.slice(1)) : this.sampledFlags.has(c));
  }
  transition(rule,eventTick=this.tick,{graph=false}={}) {
    if (!this.motions.has(rule.target)) { this.events.push({ type: 'unsupported-animation', name: rule.target }); return false; }
    const old = this.animation;
    this.animation = rule.target; this.targetFrame = rule.targetFrame;
    //Only the ordinary graph's RunAni selection gets this substitution;
    //death, lava, pain, portal, vehicle and scripted overrides retain priority.
    if(graph&&this.speedupFrames>0&&this.animation===String(this.config.RunAni||'run').toLowerCase()){
      const runCount=this.motions.get(this.animation).frameCount;
      this.animation=String(this.config.SpeedUpAni||'speedup').toLowerCase();
      this.targetFrame=Math.trunc(this.motions.get(this.animation).frameCount*this.targetFrame/runCount);
    }
    this.blendFrames = Math.max(0, rule.blend); this.blendProgress = 0;
    this.multipliers = rule.multipliers.slice(); this.rootScale = rule.rootScale;
    this.edgeCatchAllowed=!!rule.edgeCatchAllowed;
    if (!this.blendFrames) {
      this.sourceAnimation = this.animation; this.sourceFrame = this.targetFrame;
      this.targetFrame = (this.targetFrame + 1) % this.motions.get(this.animation).frameCount;
      this.rootScale = 1;
    }
    if (old !== this.animation) this.events.push({ type: 'animation', name: this.animation, previous: old, tick: eventTick });
    return true;
  }
  advanceAnimation(input,{inputSampled=false,tick=this.tick}={}) {
    if(!inputSampled)this.sampleInputs(input);
    // 00464b90 freezes the final target frame of DeathAni.
    const death = String(this.config.DeathAni || 'falldie').toLowerCase();
    if (this.deathTicks && this.animation === death && this.targetFrame === this.motions.get(death)?.frameCount - 1) return;
    { //464b90 advances whenever called, including world tick0.
      const originalTargetCount=this.motions.get(this.animation).frameCount,wasBlending=!!this.blendFrames;
      this.sourceFrame = (this.sourceFrame + 1) % this.motions.get(this.sourceAnimation).frameCount;
      if(!wasBlending&&this.sourceFrame===0&&(this.random||this.speedupFrames>0||this.animation===String(this.config.SpeedUpAni||'speedup').toLowerCase()))this.advanceIdleAtWrap();
      this.targetFrame = (this.targetFrame + 1) % originalTargetCount;
      if (wasBlending && ++this.blendProgress >= this.blendFrames) {
        this.sourceAnimation = this.animation; this.sourceFrame = (this.targetFrame + this.motions.get(this.animation).frameCount - 1) % this.motions.get(this.animation).frameCount;
        this.blendFrames = 0; this.blendProgress = 0; this.rootScale = 1;
      }
    }
    // Death has priority over every ordinary transition, after frame advancement.
    if (this.deathTicks) {
      if (this.animation !== death) this.transition({ target: death, targetFrame: 0,
        blend: this.config.DeathNumIFrames ?? 5, multipliers: [0, 0, 0, 0], rootScale: 0 },tick);
      return;
    }
    //00464b90 applies lava and pain overrides before the ordinary graph.
    if(this.lavaActive)this.transition({target:String(this.config.LavaJumpAnim||'lavajump').toLowerCase(),targetFrame:0,blend:0,multipliers:[1,1,1,1],rootScale:1,edgeCatchAllowed:true});
    //464b90: push start/stop (464ed2) precedes the boss-victory override (464ff9).
    const pushName=String(this.config.PushAni||'pusse').toLowerCase();
    if(this.pushables?.active&&this.pushStarted){this.pushStarted=false;this.transition({target:pushName,targetFrame:0,blend:this.config.PushNumIFrames??7,multipliers:[0,0,0,0],rootScale:1});}
    else if(!this.pushables?.active&&this.animation===pushName)this.transition({target:String(this.config.StopAnim||'stop').toLowerCase(),targetFrame:0,blend:this.config.PushNumIFrames??7,multipliers:[0,0,0,0],rootScale:1,edgeCatchAllowed:true});
    if(this.bossVictoryPending&&this.animation!==String(this.config.BossDieAni||'yupie').toLowerCase()){
      this.bossVictoryPending=false;this.transition({target:String(this.config.BossDieAni||'yupie').toLowerCase(),targetFrame:0,blend:4,multipliers:[0,0,0,0],rootScale:0});
    }
    const painF=String(this.config.PainFAni||'fallfrnt').toLowerCase(),painB=String(this.config.PainBAni||'fallback').toLowerCase();
    if(this.hurtDirection&&this.animation!==painF&&this.animation!==painB){
      this.pushables?.release();
      this.transition({target:this.hurtDirection===1?painF:painB,targetFrame:0,blend:this.config.PainNumIFrames??2,multipliers:[0,0,0,0],rootScale:0});
      this.hurtDirection=0;
    }
    if(this.leave.advanceAnimation())return;
    // The native reader retains file order; later immediate transitions may see
    // the new state. Bound by the finite source list, not an arbitrary loop.
    for (const rule of this.definition.rules) if (this.matches(rule)) {
      this.transition(rule,tick,{graph:true});
      //The rule branch—not arbitrary overrides—resets/reseeds idle counting.
      if(this.random){if(this.animation===String(this.config.StopAnim||'stop').toLowerCase()){this.idleCount=0;this.idleDelay=this.nextIdleDelay();}else this.idleCount=-1;}
    }
  }
  emitAttackWindows() {
    // 00465cb0 runs before input/graph advancement and tests source frame.
    for (const [n, name] of [[1, 'punch'], [2, 'tail'], [3, 'glove']]) {
      if (this.sourceAnimation === this.config[`Attack${n}Ani`] && this.sourceFrame === this.config[`Attack${n}Frm`]) {
        let target;
        if (name === 'glove') {
          if (this.gloves < 1 || this.gloveInFlight) continue;
          this.attackAvailability.FIRE3 = false;
          target = this.findGloveTarget(this);
          if (!target) continue;
          if (!this.cheats?.gloves) this.gloves--; //465cb0: 578d50
          this.gloveInFlight = true;
        }
        this.attackAvailability[`FIRE${n}`] = false;
        this.events.push({ type: 'attack-window', attack: name, tick: this.tick, frame: this.sourceFrame, ...(target ? { target } : {}) });
      }
    }
  }
  /**46a7b0 wrap-only order:465cb0 attack producer,4678f0 bonuses,
   * 45d6f0 input, then checkpoint admission before controls/animation. */
  sampleQuarterInput(input, collision, tick) {
    //46aeff decrements once at the local four-tick wrap, before pickups may
    //add a fresh duration and before this same step selects its animation.
    if(this.speedupFrames>0)this.speedupFrames--;
    this.stationary=playerStationary(this.inputPreviousPosition,this.position);this.inputPreviousPosition=copy(this.position);
    this.noGndFrames=this.noGndAnimations.has(this.animation)?this.noGndFrames+1:0;
    this.emitAttackWindows();
    collision.beforeInput?.(this,tick);
    this.sampleInputs(input);
    //46b031: 578d5c counts samples without directions (0x66) or jump (0x800).
    const bits=flagsToNativeBits(this.sampledFlags);this.cameraRelativeBits=bits;
    this.cameraRelativeIdleSamples=(bits&0x66)||this.sampledFlags.has('JUMP')?0:this.cameraRelativeIdleSamples+1;
    const adapted=this.cameraRelativeStep(input);if(adapted.bits!==bits)applyNativeBits(this.sampledFlags,adapted.bits);
    advanceDirectionDelay(this.directionDelay,this.sampledFlags);
    collision.afterInput?.(this,tick);
  }
  /**45f4b0 produces these latches before the ordinary body query. Floor
   * callbacks and trace-only adapters share this boundary, without a second
   * movement/gravity update. */
  recordFloorInput(surface,{preGravityPosition,velocity,noGravity=false}={}){
    const wasGrounded=this.grounded,floorHeight=surface&&Object.hasOwn(surface,'floorHeight')?surface.floorHeight:this.floorHeight;
    const contactHeight=(surface?.preGravityPosition??preGravityPosition??this.position).y;
    const result=advancePlayerFloorInput(this.inputState,{height:surface?.floorTailStartY??contactHeight,
      contactHeight,contactFloorHeight:floorHeight,velocity,descending:this.descending,noGravity,
      floorHeight:surface?.floorTailResolved?surface.floorTailHeight:floorHeight,grounded:this.grounded,config:this.config});
    if(noGravity){this.groundNormal={x:0,y:0,z:0};return result;}
    //566c7c stores444d60's result, including distant floors. NoGravity and
    //skipped floor passes retain it; an unrelated retained floorHeight is not
    //evidence that a query ran. Explicit floorHeight supports isolated adapters.
    if(surface&&Object.hasOwn(surface,'floorQueryFound'))this.floorQueryFound=!!surface.floorQueryFound;
    else if(surface&&Object.hasOwn(surface,'floorHeight'))this.floorQueryFound=Number.isFinite(surface.floorHeight);
    this.grounded=result.grounded;this.surfaceGrounded=result.grounded;
    this.groundNormal=surface?.normal??surface?.groundNormal??(Number.isFinite(floorHeight)?this.groundNormal:null)??{x:0,y:1,z:0};
    this.surfaceFlags=surface?.surfaceFlags??this.surfaceFlags;
    if(!wasGrounded&&this.grounded){this.landed=true;this.events.push({type:'land',tick:this.tick});}
    return result;
  }
  /**465740: run after the local-wrap graph, never on attachment itself. */
  /**565fdc/566b48/565d48: the ordinary forward, backward and turn scalars. */
  controlScalars(){
    const f=Math.fround,m=this.multipliers,turnBase=Math.trunc((this.config.TurnSpeed||1.08)*65536/360);
    return {forward:f(f(this.config.ForwardSpeed||2.3)*f(m[0])),backward:f(f(this.config.BackwardSpeed||2.3)*f(m[1])),turn:f(turnBase*f(m[3]))};
  }
  /**PD097 0046ba60: steer toward the stick/arrow direction relative to the
   * camera. Called every tick; the four-tick sample also uses its bits. */
  cameraRelativeStep(input){
    const speeds=this.controlScalars(),anchored=this.animation===this.pushAnimation||this.animation===this.edgeHangAnimation;
    const r=nativeCameraRelativeAdapter(this.cameraRelativeBits,{enabled:this.cameraRelativeActive,x:input.axes?.x|0,y:input.axes?.y|0,
      invertY:!!this.cameraInvertY,cameraYaw:this.cameraYaw()&65535,yaw:this.yawUnits,look:!!input.held?.has('look'),anchored,
      forwardSpeed:speeds.forward,backwardSpeed:speeds.backward,turnSpeed:speeds.turn});
    this.yawUnits=r.yaw;if(r.magnitude!==null)this.cameraRelativeMagnitude=r.magnitude;this.cameraRelativeStrongSideways=r.strongSideways;
    return r;
  }
  refreshControlCache() {
    const f=Math.fround,a=this.vehicles?.active,m=a?[a.profile.forw,a.profile.back,a.profile.strx,a.profile.trnx]:this.multipliers;
    //465740 returns early in the camera-relative mode: forward speed times 578e0c.
    if(this.cameraRelativeActive&&!a)return this.cachedControls=nativeCameraRelativeDisplacement(this.controlScalars().forward,this.cameraRelativeMagnitude);
    const turnBase=Math.trunc((this.config.TurnSpeed||1.08)*65536/360);
    this.cachedControls=nativePlayerControlCache(this.sampledFlags,{
      forwardSpeed:f(f(this.config.ForwardSpeed||2.3)*f(m[0])),backwardSpeed:f(f(this.config.BackwardSpeed||2.3)*f(m[1])),
      strafeSpeed:f(f(this.config.StrafeSpeed||.8)*f(m[2])),turnSpeed:f(turnBase*f(m[3])),
      objectTurn:a?Math.trunc(Number(a.definition['object.rotate.y']??0)*65536/360):0,
      objectStrafeTurn:a?Math.trunc(Number(a.definition['object.strafe.y']??0)*65536/360):0,
      delayed:this.delayedAnimations.has(this.sourceAnimation),directionDelay:this.directionDelay,
    });
    return this.cachedControls;
  }
  /**46aeb3: the target's Turn180 flag rotates only after movement/body
   * callbacks, before quarter input/graph and the final draw snapshot. */
  advanceTurnAround(){
    if(!this.turnAroundAnimations.has(this.animation))return;
    const count=this.motions.get(this.animation).frameCount;
    if(count>1)this.yawUnits=(this.yawUnits+Math.trunc(32768/(count*4-4)))&65535;
  }
  /**46a7b0 commits after quarter input/graph and portal interpolation. Input
   * release or pain may have cleared the owner since the pre-body probe. */
  commitPush(){if(this.pushables?.active&&!this.pushBlocked)this.pushables.advance([this.position.x,this.position.y,this.position.z],{testOnly:false});}
  update(input = {}, collision = {}) {
    this.retryDraw=null;
    const nativeTick=this.tick;
    //46a7e4: 5669e4 follows the setting except under ice inertia or a vehicle mode.
    this.cameraRelativeActive=cameraRelativeActive(this.cameraRelativeControls,{iceInertia:this.iceInertiaActive,vehicle:!!this.vehicles?.active});
    //46a904-46a923: the damaging animated owner (565a2c) is released once the hurt window ends.
    if(this.damageOwner&&nativeTick>=(this.lastDamageTick??0)+(this.config.NoHurtTime??62)*4)this.damageOwner=null;
    this.actionAudio?.beginTick();
    this.beginPhase();
    this.events = [];
    //46a7b0's fall voice runs before4671c0, movement and this tick's camera
    //policy. A newly-entered kill2 zone therefore gates the following tick.
    this.fallVoice?.update(nativeTick);
    this.support.begin(this.world??collision);
    this.previousPosition=copy(this.position);
    // 0046d5e0 queues Look yaw; 0046a7b0 applies it on the next player tick.
    if (this.cameraYawOverride !== null) { this.yawUnits = this.cameraYawOverride & 65535; this.cameraYawOverride = null; }
    this.deathAngel?.beforePlayerTick(nativeTick);
    if (this.vehicles?.active) {
      let inputSampled=false,turnApplied=false;
      const beforeControls=()=>{this.sampleQuarterInput(input,collision,nativeTick);inputSampled=true;};
      const afterMovement=()=>{this.actionAudio?.probePush(this.position,nativeTick);this.advanceTurnAround();turnApplied=true;};
      const previous=copy(this.previousPosition);this.vehicles.update(input,{playerTick:true,beforeControls,afterMovement});this.previousPosition=previous;
      if(this.health<=0){this.health=0;this.deathTicks++;}
      if(!turnApplied)afterMovement();
      if(this.quarterStep&&!inputSampled)beforeControls();
      //Fatal floor/obstacle/damage detach occurs before46a7b0's death clock
      //and fourth-tick DeathAni selection, even though its body is hidden.
      if(this.health<=0&&this.quarterStep){const wasNoGnd=this.noGndAnimations.has(this.animation);this.effectEmitters?.death();this.advanceAnimation(input,{tick:nativeTick,inputSampled:true});this.actionAudio?.impact(wasNoGnd,nativeTick);}
      if(this.quarterStep)this.refreshControlCache();
      this.leave.afterMovement();
      this.commitPush();
      this.bonePresentation?.advance(nativeTick);
      this.support.finish();this.deathAngel?.afterPlayerTick(nativeTick);this.bonePresentation?.snapshot();return this.finishPhase();
    }
    // 0046a7b0 skips the ordinary movement sphere when health is zero. The
    //separate death controller retains4644c0 body/angel root motion.
    if (this.health <= 0) {
      //45f4b0 continues the ordinary floor/gravity pass, but46a7b0 skips
      //the movement sphere after death. Nonzero death modes skip the floor.
      if(!this.deathMode){
        const preGravityPosition=copy(this.position),proposed=copy(this.position),noGravity=this.noGravity.has(this.animation),velocity=this.verticalVelocity;
        if(noGravity)clearIceInertia(this);
        if(!noGravity&&this.descending){proposed.y=Math.fround(proposed.y+this.verticalVelocity);this.verticalVelocity=Math.fround(this.verticalVelocity-(this.config.GravityDelta??.2));}
        let waterHandled=false,floorHandled=false;
        const afterFloor=(position,surface)=>{floorHandled=true;this.recordFloorInput(surface,{preGravityPosition,velocity,noGravity});waterHandled=true;this.waterEffects?.floor({position,preGravityPosition,surfaceFlags:surface.surfaceFlags,noGravity},nativeTick);this.waterEffects?.step(position,nativeTick);};
        const result=collision.move?.(this.previousPosition,proposed,this,{preGravityPosition,noGravity,noCollision:true,afterFloor});
        if(!floorHandled)this.recordFloorInput(result,{preGravityPosition,velocity,noGravity});
        if(this.waterEffects&&!waterHandled){this.waterEffects.floor({position:result?.position||proposed,preGravityPosition,surfaceFlags:result?.surfaceFlags,noGravity},nativeTick);this.waterEffects.step(result?.position||proposed,nativeTick);}
        this.position=floatPosition(result?.position||proposed);
        if(result&&'floorHeight'in result)this.floorHeight=result.floorHeight;
        if(result&&'floorPlane'in result)this.floorPlane=result.floorPlane;
        if(result&&'surfaceFlags'in result)this.surfaceFlags=result.surfaceFlags;
        if(!noGravity&&Number.isFinite(this.floorHeight)&&this.position.y<=this.floorHeight+1){this.position.y=this.floorHeight;this.verticalVelocity=0;}
      }
      this.health = 0; this.deathTicks++;
      this.actionAudio?.probePush(this.position,nativeTick);
      this.advanceTurnAround();
      if (!this.quarterStep) this.cameraRelativeStep(input); //46b52e: every non-sample tick
      if (this.quarterStep) { this.sampleQuarterInput(input,collision,nativeTick);const wasNoGnd=this.noGndAnimations.has(this.animation);this.effectEmitters?.death();this.advanceAnimation(input,{inputSampled:true});this.actionAudio?.impact(wasNoGnd,nativeTick); }
      if(this.quarterStep)this.refreshControlCache();
      this.leave.afterMovement();
      this.commitPush();
      this.bonePresentation?.advance(nativeTick);
      this.frame = this.sourceFrame + this.phase / 4;
      this.support.finish();
      this.deathAngel?.afterPlayerTick(nativeTick);
      this.bonePresentation?.snapshot();
      return this.finishPhase();
    }
    const subframe = this.phase / 4;
    const {turn,forward,strafe}=this.cachedControls;
    this.yawUnits=(this.yawUnits+turn)&65535;
    //46a7b0 and4644c0 read the same quantized, float32 native table.
    const sin=nativeSin(this.yawUnits),cos=nativeCos(this.yawUnits);
    const from = copy(this.position), to = copy(from);
    // Native map Z is retained by the controller. 0046a7b0 subtracts the
    // forward component on both X/Z; renderer conversions belong elsewhere.
    to.x -= sin * forward + cos * strafe; to.z -= this.coordinateZ * (cos * forward - sin * strafe);
    let rootA, rootB, blend;
    if (this.blendFrames) {
      rootA = sampleRootMotion(this.motions.get(this.sourceAnimation), this.sourceFrame + subframe);
      rootB = sampleRootMotion(this.motions.get(this.animation), this.targetFrame + subframe);
      blend = Math.min(1, (this.blendProgress + subframe) / this.blendFrames);
    } else {
      rootA = sampleRootMotion(this.motions.get(this.sourceAnimation), this.sourceFrame);
      rootB = sampleRootMotion(this.motions.get(this.animation), this.targetFrame);
      blend = subframe;
    }
    const root = rootA.map((v, i) => lerp(v, rootB[i], blend) * this.rootScale / 4);
    if(this.iceInertiaActive){
      const offset=this.blendFrames?subframe:0,weight=this.blendFrames?Math.fround(Math.fround(this.blendProgress+subframe)/this.blendFrames):subframe;
      const nativeRoot=nativeDeathRootSample(this.motions.get(this.sourceAnimation),this.sourceFrame+offset,this.motions.get(this.animation),this.targetFrame+offset,weight);
      root[2]=applyIceBodyRoot(this,to,nativeRoot);
    }else{
    clearIceInertia(this);
    to.x += cos * root[0] + sin * root[1];
    to.y += root[2];
    // 00414910 returns (-rawX, rawZ, -rawY); 004644c0 then subtracts
    // rotated X/Z. In terms of the retained raw table this becomes plus.
    to.z += this.coordinateZ * (cos * root[1] - sin * root[0]);
    }
    //004644c0 settles a grounded player down the steep support plane before
    //the separate sliding mode's displacement is added after the floor query.
    if(this.sliding&&this.grounded&&this.groundNormal?.y<=.8){const n=this.groundNormal,h=Math.hypot(n.x,n.z);to.y-=h;if(h>.00001){to.x+=n.x*n.y/h;to.z+=n.z*n.y/h;}}
    this.ledge?.applyCorrection(to);
    if (root[2] > 0) this.descending = false;
    else if (!this.descending) { this.verticalVelocity = root[2]; this.descending = true; }
    const preGravityPosition = floatPosition(to);
    const floorVelocity=this.verticalVelocity;
    if(this.noGravity.has(this.animation))clearIceInertia(this);
    if (!this.noGravity.has(this.animation)) {
      if (this.descending) {
        to.y += this.verticalVelocity;
        this.verticalVelocity -= this.config.GravityDelta ?? 0.2;
      }
    }
    // Original player globals are float32; rounding these stores is observable
    // at world coordinates around +/-6000 and matches measured XZ bit-for-bit.
    const proposed = floatPosition(to);
    let waterHandled=false,floorHandled=false,boardedThisTick=false;
    const beforeFloorTail=(position,surface)=>{
      boardedThisTick=applyPlayerFloorBoarding(this,position,surface,{velocity:floorVelocity,descending:this.descending})||boardedThisTick;
    };
    const afterFloor=(position,surface)=>{
      floorHandled=true;this.recordFloorInput(surface,{preGravityPosition,velocity:floorVelocity,noGravity:this.noGravity.has(this.animation)});
      waterHandled=true;
      this.waterEffects?.floor({position,preGravityPosition,surfaceFlags:surface.surfaceFlags,noGravity:this.noGravity.has(this.animation)},nativeTick);
      this.waterEffects?.step(position,nativeTick);
      if(boardedThisTick){this.vehicles.advanceMovement();Object.assign(position,this.position);}
      else this.sliding?.beforeCollision(position,surface);
    };
    const result = collision.move?.(from, proposed, this, { preGravityPosition, rootY: root[2], noGravity: this.noGravity.has(this.animation), noCollision: this.noCollision.has(this.animation),beforeFloorTail,afterFloor,beforeBody:position=>nativeEnemyCylinderPush(position,this.enemyCylinders?.()||[]) });
    if(!floorHandled)this.recordFloorInput(result,{preGravityPosition,velocity:floorVelocity,noGravity:this.noGravity.has(this.animation)});
    applyPlayerCollisionState(this,result,{bodyCollisionRan:result?.bodyCollisionRan??(!this.noCollision.has(this.animation)&&this.health>0)});
    // Custom adapters used for isolated traces may not expose a floor phase.
    if(this.waterEffects&&!waterHandled){this.waterEffects.floor({position:result?.position||proposed,preGravityPosition,surfaceFlags:result?.surfaceFlags,noGravity:this.noGravity.has(this.animation)},nativeTick);this.waterEffects.step(result?.position||proposed,nativeTick);}
    this.position = floatPosition(result?.position || proposed);
    if (result && 'floorHeight' in result) this.floorHeight = result.floorHeight;
    if(result&&'floorPlane'in result)this.floorPlane=result.floorPlane;
    if(result&&'surfaceFlags'in result)this.surfaceFlags=result.surfaceFlags;
    const floor = this.floorHeight;
    // An injected adapter may report no floor with -Infinity/null. No invented
    // global plane is added to source maps.
    if (!result?.floorTailResolved&&!this.vehicles?.active&&!this.noGravity.has(this.animation)&&Number.isFinite(floor) && this.position.y <= floor + 1 && root[2] <= 0) {
      this.position.y = floor; this.verticalVelocity = 0;
    }
    if(result?.vehicleCandidate!==undefined&&result.vehicleCandidate!==null)boardedThisTick=!!this.vehicles?.attach(result.vehicleCandidate)||boardedThisTick;
    //A ceiling callback only sets ANIMBREAK; it does not modify gravity.
    //The authored jmp2->jmp3 rule consumes it at the next local wrap.
    //Surface/obstacle damage can kill during this movement pass. The native
    //death clock observes that immediately, before the fourth-tick graph.
    if(this.health<=0){this.health=0;this.deathTicks++;}
    this.actionAudio?.probePush(this.position,nativeTick);
    this.advanceTurnAround();
    if (!this.quarterStep) this.cameraRelativeStep(input); //46b52e: every non-sample tick (PD097)
    // 0046a7b0 displaces/collides first, then at the fourth-tick boundary
    // emits attack windows, samples input, advances the graph, and computes
    // control deltas for the following ticks. This order is observable in the
    // reference: jmp1 frame0 starts with no displacement, then samples .25/.5/.75/0.
    if (this.quarterStep) {
      this.sampleQuarterInput(input,collision,nativeTick);
      const boarded=!!this.vehicles?.active;
      if(boarded)this.vehicles.advanceQuarter({floorHeight:this.floorHeight,material:this.surfaceMaterial});
      const sliding=!boarded&&this.sliding?.advance();
      const wasNoGnd=this.noGndAnimations.has(this.animation);
      if(this.health<=0)this.effectEmitters?.death();
      if(!boarded&&!sliding&&!this.ledge?.tryCatch())this.advanceAnimation(input,{inputSampled:true});
      this.actionAudio?.impact(wasNoGnd,nativeTick);
    }
    if(this.quarterStep)this.refreshControlCache();
    if(boardedThisTick)this.vehicles?.finishBoarding({normal:result?.groundNormal});
    this.leave.afterMovement();
    this.commitPush();
    this.bonePresentation?.advance(nativeTick);
    if (input.pressed?.has('checkpoint')) this.events.push({ type: 'checkpoint-request', tick: this.tick });
    if (input.pressed?.has('cameraHome')) this.events.push({ type: 'camera-home', tick: this.tick });
    this.frame = this.sourceFrame + subframe;
    this.support.finish();
    this.deathAngel?.afterPlayerTick(nativeTick);
    this.bonePresentation?.snapshot();
    return this.finishPhase();
  }
}
