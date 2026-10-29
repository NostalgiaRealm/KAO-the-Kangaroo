/** 0041fc00..0041fd5a. Beam X/Z remain at the descriptor's endpoint, while
 * its Y is refreshed from the boss before the mask0 query. A miss leaves Y
 * unchanged; the original deliberately ignores the query's return value. */
const f=Math.fround;
export function nativeFlyingBeamTarget(position,player,{previousTarget,random,floorAt,coordinateZ=1}={}){
 let target;
 if(previousTarget)target={...previousTarget,y:position.y};
 else{
  if(!random)return{missing:'random'};
  const jitter=()=>f(64-f(f(random.next()/4294967296)*128));
  target={x:f(position.x+jitter()),y:position.y,z:f(position.z+jitter()*coordinateZ)};
 }
 const dx=f(player.x-position.x),dz=f(player.z-position.z);
 if(f(Math.sqrt(f(f(dx*dx)+f(dz*dz))))<=64)return{target:{...player}};
 if(!floorAt)return{missing:'floor'};
 const floor=floorAt(target);
 if(Number.isFinite(floor))target.y=f(floor);
 return{target};
}
