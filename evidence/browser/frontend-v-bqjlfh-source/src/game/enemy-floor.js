const f=Math.fround;
/**40b420: ordinary gravity adopts a successful probe; flying type1 always
 * adds bob height, even when44d60 returns0 and leaves the input Y untouched. */
export function applyNativeEnemyFloor(actor,floorAt,subtick=0){
  if(subtick||(!actor.useGravity&&actor.enemyType!==1))return {queried:false};
  if(typeof floorAt!=='function')return {queried:false,missing:true};
  const floor=floorAt(actor.position,actor),found=Number.isFinite(floor);
  if(actor.enemyType!==1){if(found)actor.position.y=f(floor);return {queried:true,found};}
  const cosine=f(Math.cos(f(actor.clock*.05017755681818182))),sine=f(Math.sin(f(actor.clock*.024531250000000004)));
  const offset=f(f(f(f(sine*cosine)*32)+64)*f(actor.bobScale));
  actor.position.y=f((found?floor:actor.position.y)+offset);
  return {queried:true,found};
}
