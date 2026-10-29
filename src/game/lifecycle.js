/** Native ordinary death/checkpoint sequencing (004485b0, 0044aad0,
 * 00443340, 0041bc60, 0046d2f0). World completeness is the caller's scope:
 * capture/restore must include every implemented system; component sequencing
 * tests alone do not establish full-scene restoration parity. */
const clone = value => value === undefined ? undefined : structuredClone(value);
import { NativeCheckpointSuspension } from './checkpoint-suspension.js';
import { NativeTransitionPresentation } from './transition-presentation.js';

export class NativeLifecycle {
  constructor(player, pickups, { sceneId, menuEnabled = false, captureWorld = () => ({}), restoreWorld = () => {}, resetWorld = () => {}, startWorld = () => {}, onRetryCommit = () => {}, saveCollected = () => null, presentation = new NativeTransitionPresentation() } = {}) {
    this.player = player; this.pickups = pickups; this.sceneId = sceneId;
    this.captureWorld = captureWorld; this.restoreWorld = restoreWorld; this.resetWorld = resetWorld; this.startWorld = startWorld;
    this.onRetryCommit = onRetryCommit; this.saveCollected = saveCollected;
    this.initial = null; this.events = []; this.fadeRequested = false; this.gameOver = false; this.pendingRetry = null;
    this.suspension = new NativeCheckpointSuspension({menuEnabled});
    this.presentation = presentation;
  }
  /** Pass as NativePickups.commitCheckpoint({captureCheckpoint:()=>life.captureCheckpoint()}).
   * Native archives pose/angles/tick, not the animation state or health. */
  captureCheckpoint() {
    const p = this.player;
    return { sceneId: this.sceneId, tick: p.tick, position: { ...p.position }, yawUnits: p.yawUnits,
      items: this.pickups.items.map(({ active, hidden, resolvedType }) => ({ active, hidden, resolvedType })),
      freezeTicks: this.pickups.freezeTicks,
      world: clone(this.captureWorld()) };
  }
  captureInitial() { this.initial = this.captureCheckpoint(); return this.initial; }
  /**44aad0 state1/state12 call41b9a0(0) after prog_ini. This is an actual
   * loadable checkpoint, separate from the pre-prog_ini reset template.
   * The zero argument hides the placement graphic without spending an item
   * or creating an effect.46d8b0 sets the entry cooldown separately. */
  captureInitialArchive() {
    const world=this.captureCheckpoint(),p=this.player;
    this.pickups.checkpoint={tick:world.tick,sceneId:world.sceneId,position:{...p.position},yawUnits:p.yawUnits,
      world,items:this.pickups.items.map(({active,hidden})=>({active,hidden})),automatic:true};
    this.pickups.checkpointGraphic=null;
    return this.pickups.checkpoint;
  }
  /** Call after player and camera updates. transitionBlocked corresponds to
   * native pending state/menu gates. Fade timing is351..359; retry also waits
   * for the appropriate presentation state to finish, not merely counter501. */
  update({ transitionBlocked = false, infiniteLives = false, tick = this.player.tick - 1, deferRetry = false } = {}) {
    let presentationTick=tick;
    try {
    this.events = [];
    const p = this.player;
    const fallTicks=p.fallTicks||0,deathTicks=p.deathTicks||0;
    if (this.gameOver || (!deathTicks&&!fallTicks)) return this.events;
    const falling=fallTicks>125&&fallTicks<135,deathWindow=deathTicks>350&&deathTicks<360;
    const presentationActive=p.lives<1?this.presentation.mask.mode!==0:this.presentation.fade.mode!==0;
    if (!transitionBlocked && !presentationActive && !this.fadeRequested && (deathWindow||falling)) {
      this.fadeRequested = true;
      const black=!deathWindow&&falling&&p.lives>0,color=black?0xff000000:0xffffffff,durationTicks=black?125:500;
      this.presentation.fadeTo(color,durationTicks,tick);
      if(p.lives===0)this.presentation.close(tick,{duration:500,model:1});
      this.events.push({type:'death-fade',color,durationTicks,startTick:tick,mask:p.lives===0?1:null});
    }
    if ((deathTicks < 501&&fallTicks < 501) || transitionBlocked || (p.lives<1?this.presentation.mask.mode!==0:this.presentation.fade.mode!==0)) return this.events;
    //4485b0 only arms state7 here. Camera has run; AI and attachment updates
    //still run with7 pending.44aad0 later commits, unless vNext replaced it.
    this.pendingRetry={tick,infiniteLives};
    if(deferRetry){this.events.push({type:'retry-pending',tick});return this.events;}
    const result=this.commitRetry({advancePresentation:false});presentationTick=this.player.tick;return result;
    } finally {
      //Native clears these flags during rendering, after dispatcher decisions.
      //Normalize that boundary to one8ms tick so display rate cannot alter it.
      this.presentation.advance(presentationTick);
    }
  }
  cancelRetry() { const pending=!!this.pendingRetry;this.pendingRetry=null;return pending; }
  /**Outer transition consumption, after the complete old-tick world tail and
   * its request guards, before the normalized particle render pass. Snapshot
   * inventory/collections here, not at the earlier eligibility test. */
  commitRetry({advancePresentation=true}={}) {
    this.events=[];
    if(!this.pendingRetry)return this.events;
    const {infiniteLives}=this.pendingRetry;this.pendingRetry=null;
    const p=this.player;
    try {
    //44aad0 consumes state7 before inventory capture or the last-life test.
    this.onRetryCommit();
    // 0044aad0 saves the decremented value temporarily, tests the original
    // value, then reapplies the saved value after world reset/restore.
    const canRetry = p.lives > 0 || infiniteLives;
    const inventory = { coins: p.coins, gloves: p.gloves, lives: p.lives - (infiniteLives ? 0 : 1), checkpoints: p.checkpoints };
    //44ab2d runs TempSaveBonuses (4b0880) before the last-life test. Its
    //bitmap only gains bits, so an item consumed at an earlier save stays
    //consumed after a script revives it; 4b06b0 restores from that bitmap.
    const collected = this.saveCollected() ?? this.pickups.getCollectedWords();
    if (!canRetry) {
      this.gameOver = true;
      this.events.push({ type: 'game-over', inventory: { ...inventory } });
      return this.events;
    }
    const saved = this.pickups.checkpoint?.world || this.initial;
    if (!saved?.position || !Number.isInteger(saved.tick)) throw new Error('Checkpoint lifecycle snapshot is missing');
    p.retainRetryPresentation?.();
    //443340 first resets the level and constructs its initial emitters, then
    //60600 resets the hero, then prog_ini executes. A checkpoint subsequently
    //loads its own archive and resets the hero a second time (41bc60).
    this.resetWorld();
    this.restoreWorld(clone(this.initial.world), {reset:true});
    p.reset(this.initial.position, this.initial.yawUnits, p.readyAnimation || 'enter');
    p.tick = this.initial.tick;
    this.startWorld();
    if(this.pickups.checkpoint){
      this.restoreWorld(clone(saved.world), {reset:false});
      p.reset(saved.position, saved.yawUnits, p.readyAnimation || 'enter');
      p.tick = saved.tick;
    }
    if(this.pickups.checkpoint)this.suspension.loaded(saved.tick);else this.suspension.clear();
    p.nextCheckpointTick = 0; // 00460600 clears 00566bb0 on archive load.
    Object.assign(p, inventory);
    this.pickups.freezeTicks = saved.freezeTicks; // 0040ef50 archives 0051f444.
    for (let i = 0; i < this.pickups.items.length; i++) Object.assign(this.pickups.items[i], saved.items[i]);
    this.pickups.applyCollectedState(collected);
    this.fadeRequested = false;
    this.presentation.open(p.tick);
    this.events.push({ type: 'respawn', sceneId: saved.sceneId, tick: saved.tick,
      position: { ...saved.position }, checkpoint: !!this.pickups.checkpoint,
      //44aad0 renders T before incrementing; only its generic T0 branch
      //dispatches first. The browser outer loop owns that bootstrap/clock.
      renderTick:saved.tick,nextTick:(saved.tick+1)>>>0,bootstrap:saved.tick===0 });
    return this.events;
    } finally {
      if(advancePresentation)this.presentation.advance(p.tick);
    }
  }
}
