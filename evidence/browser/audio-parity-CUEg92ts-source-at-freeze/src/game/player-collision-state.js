/** 46ad73 clears565fc8 only before an eligible ordinary body query.
 * 469ed0(mode2) and a failed423820 set it;45d6f0 samples without clearing.
 * Skipped queries and460600 retain the latch. */
export function applyPlayerCollisionState(player,result,{bodyCollisionRan=true}={}){
  if(!bodyCollisionRan)return;
  const failed=result?.collisionSucceeded===false;
  if(player.inputState){player.inputState.forcedGround=failed?1:0;if(failed)player.inputState.gravityTicks=0;}
  player.animationBreak=failed||!!result?.ceiling||!!result?.contacts?.some(c=>c.mode===2);
  if(failed){
    //46adb6/46ae21: the collision adapter already restores the previous XYZ.
    //The descending latch is retained; only its velocity and fall count clear.
    player.verticalVelocity=0;player.noGndFrames=0;
  }
}
