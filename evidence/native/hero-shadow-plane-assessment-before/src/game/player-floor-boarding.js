/**45fb6e reuses the floor query point;45ff48..460065 applies gravity to
 * the pose copied by45f320. The first floor's material/contact are retained. */
const f=Math.fround;
export function applyPlayerFloorBoarding(player,position,surface,{velocity=0,descending=true}={}){
 const candidate=surface.floorVehicleCandidate;
 const boarded=candidate!==undefined&&candidate!==null&&!!player.vehicles?.attach(candidate);
 if(boarded)Object.assign(position,player.position);
 if(surface.floorAdmissionQueried){
  const startY=f(boarded?position.y:surface.preGravityPosition.y),floor=f(surface.floorTailHeight);
  const delta=descending?(player.config.GravityLinear?-f(player.config.GravityDelta??.2):f(velocity)):0;
  surface.floorTailStartY=startY;surface.floorTailResolved=true;
  if(startY<=f(floor+1)){position.y=floor;player.verticalVelocity=0;}
  else position.y=Math.max(floor,f(startY+delta));
  if(boarded)Object.assign(player.position,position);
 }
 return boarded;
}
