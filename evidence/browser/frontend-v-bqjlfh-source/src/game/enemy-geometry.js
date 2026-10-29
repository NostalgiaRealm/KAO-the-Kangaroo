/** Ordinary enemy geometry adapters:00409840 floor/avoidance/sphere query and
 * 00408000 visibility rays, using the shared native source-polygon queries. */
import {nativeSegmentIntersection} from './native-camera-collision.js';
const f=Math.fround;
export function nativeEnemyBlocked(world,position,actor,player,radius){
  if(actor.useGravity){const floor=world.floorAt(position,{above:0,objectMask:1});
    if(!floor||Math.abs(f(floor.y-position.y))>100||floor.normalY<.5)return 2;
  }
  //00492270 includes contact equality and adds BOTH sphere radii.
  if(player.health<=0||player.enemyContactUntil>player.tick){
    const dx=f(position.x-player.position.x),dy=f(position.y-f(player.position.y+64)),dz=f(position.z-player.position.z),sum=f(radius+64);
    if(f(f(f(dy*dy)+f(dz*dz))+f(dx*dx))<=f(sum*sum))return 1;
  }
  return world.sphereBlocked(position,radius,{objectMask:1})?1:0;
}
export function nativeEnemyGeometry(world,player){return {
  patrolBlocked:(position,actor)=>nativeEnemyBlocked(world,position,actor,player,8),
  chaseBlocked:(position,actor)=>nativeEnemyBlocked(world,position,actor,player,28),
  traceRay:(from,to)=>!nativeSegmentIntersection(world,from,to,{objectMask:1}),
  visibilityFloor:position=>world.floorAt(position,{above:0,objectMask:1})?.y,
};}
