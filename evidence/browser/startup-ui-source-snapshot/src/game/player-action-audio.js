const f=Math.fround;

/**46a7b0's push and NoGndX-exit cues are separate from model sound events.
 * Active managed emitters represent the original push counter's lifetime. */
export class NativePlayerActionAudio {
  constructor(player,{sounds}={}){
    this.player=player;this.sounds=sounds;this.pushHandle=null;this.pushProcessed=false;
    player.actionAudio=this;
  }
  get pushActive(){return this.pushHandle!==null&&!!this.sounds?.active.has(this.pushHandle);}
  beginTick(){this.pushProcessed=false;}
  /**After466de0's test/rollback, before new body-contact acquisition/commit. */
  updatePush(tick=this.player.tick){
    this.pushProcessed=true;
    const p=this.player;if(p.enabled===false||p.enabled===0)return;
    const push=p.pushables;
    if(!push?.active||p.pushBlocked){
      if(this.pushActive)this.sounds.stop(this.pushHandle,tick);
      return;
    }
    // Blending retains an already-live emitter without moving it.
    if(p.blendFrames)return;
    const bounds=push.records.get(push.active.id).bounds;
    const position=bounds.min.map((v,i)=>f(f(v+bounds.max[i])*.5));
    if(this.pushActive)this.sounds.move(this.pushHandle,position,tick,{near:256,far:1024});
    else this.pushHandle=this.sounds?.play('engine/push',tick,{position,near:256,far:1024})??null;
  }
  /**Vehicles and death modes can skip ordinary body callbacks. Their common
   * push test still precedes quarter input, which may release the owner. */
  probePush(position=this.player.position,tick=this.player.tick){
    const p=this.player;if(this.pushProcessed||p.enabled===false||p.enabled===0)return;
    p.pushBlocked=!!p.pushables?.advance([position.x,position.y,position.z],{testOnly:true});
    this.updatePush(tick);
  }
  /**Capture after681e0 controls; compare after the graph or ledge branch.
   * This includes jmp4->fly and death, without requiring ground contact. */
  impact(wasNoGnd,tick=this.player.tick){
    const p=this.player;
    if(p.enabled===false||p.enabled===0||!wasNoGnd||p.noGndAnimations.has(p.animation))return;
    const handle=this.sounds?.play('engine/impact',tick,{position:{...p.position},near:512,far:1024});
    if(handle!==undefined&&handle!==null)this.sounds.volume(handle,p.noGndFrames<10?f(f(p.noGndFrames)*f(.1)):1,tick);
  }
  /**460600 stops the counter-backed push cue but retains its handle value. */
  reset(){
    const p=this.player;if(p.enabled===false||p.enabled===0)return;
    if(this.pushActive)this.sounds.stop(this.pushHandle,p.tick);this.pushProcessed=false;
  }
  capture(){return {pushHandle:this.pushHandle};}
  restore(snapshot){this.pushHandle=snapshot.pushHandle;this.pushProcessed=false;}
}
