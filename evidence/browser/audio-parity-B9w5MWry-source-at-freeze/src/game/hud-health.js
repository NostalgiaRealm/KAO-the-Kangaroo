const f=Math.fround;
const clampHealth=health=>Math.max(0,Math.min(100,health|0));

/**454010's process-owned displayed health and damage timestamp. The caller
 * supplies a sampling cadence; this kernel deliberately retains the original
 * cumulative elapsed/20 decrement and unsigned tick subtraction. */
export function nativeHudHealthStep(state,health,tick){
 health=clampHealth(health);
 if(state.displayed<health)state.displayed=health;
 else if(state.displayed>health){
  if(state.damageTick<0)state.damageTick=tick|0;
  else{
   state.displayed=(state.displayed-Math.floor(((tick-state.damageTick)>>>0)/20))|0;
   if(state.displayed<=health){state.displayed=health;state.damageTick=-1;}
  }
 }else state.damageTick=-1;
 return state;
}

/**Original integer destination rectangle and PC24 texture crop. The conditional
 * gate is recovered, but no live producer of55a900 has been established. */
export function nativeHudHeartDraw(displayed,health,blink=0){
 const height=f(displayed*48*.01);
 return{visible:!blink||clampHealth(health)>40,y:Math.trunc(f(56-height)),height:Math.trunc(height),v:f(1-f(displayed*.01))};
}

/**Frame-independence adaptation: sample the original render-driven kernel at
 * the existing4-tick visual cadence. Initial player entry is sampled once
 * immediately. Process-owned state survives scene and checkpoint replacement;
 * render-only calls cannot change depletion speed. */
export class NativeHudHealth{
 constructor(){this.state={displayed:0,damageTick:0};this.players=new WeakSet();this.initialized=false;}
 update(player,tick){
  if(!player)return;
  if(!this.players.has(player)||(tick&3)===3)this.sample(player,tick);
 }
 sample(player,tick){if(player){nativeHudHealthStep(this.state,player.health,tick);this.initialized=true;this.players.add(player);}}
 draw(health){return nativeHudHeartDraw(this.initialized?this.state.displayed:clampHealth(health),health);}
}
