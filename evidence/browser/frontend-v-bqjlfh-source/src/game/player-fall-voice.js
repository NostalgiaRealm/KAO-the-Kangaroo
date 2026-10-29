import {nativeSeaHeight} from './fall-recovery.js';

/** 46a7b0 prefix: engine_fall is separate from the animation sound table.
 * The managed sound owner supplies the original emitter-counter lifetime;
 * source duration, rendering cadence and device completion are not guessed here. */
export class NativePlayerFallVoice {
  constructor(player,{sounds,sea={}}={}){
    this.player=player;this.sounds=sounds;this.sea=sea;
    this.handle=null;this.attempted=false;player.fallVoice=this;
  }
  get active(){return this.handle!==null&&!!this.sounds?.active.has(this.handle);}
  /** 460600 retains the live emitter and handle; world/audio cleanup owns it. */
  reset(){this.attempted=false;}
  update(tick=this.player.tick){
    const p=this.player;
    if(p.enabled===false||p.enabled===0||p.health<=0||p.cameraKill2Latched)return;
    if(p.animation===String(p.config?.FallAni??'fly').toLowerCase()){
      if(this.active)this.sounds.move(this.handle,p.position,tick,{near:512,far:1024});
      else if(!this.attempted&&nativeSeaHeight(p.position,{...this.sea,tick})===null){
        this.handle=this.sounds?.play('engine/fall',tick,{position:{...p.position},near:512,far:1024})??null;
        this.attempted=true;
      }
    }else{
      if(this.active)this.sounds.stop(this.handle,tick);
      this.attempted=false;
    }
  }
  capture(){return {handle:this.handle,attempted:this.attempted};}
  restore(snapshot){this.handle=snapshot.handle;this.attempted=!!snapshot.attempted;}
}
