/** Globals shared by native vehicle effects33–36/48 and player ice42.
 * 477610/478f30 sample horizontal speed once before traversing the pool;
 *474910 ground/yaw bookkeeping instead runs once for each effect update. */
const f=Math.fround;
export function createVehicleParticleState(){return {
 ground:{air:0,previousAir:0,jumpPhase:0,jumpCooldown:0,landCooldown:0,yawDelta:0,previousYaw:0,olderYaw:0,slideCooldown:0,historyPhase:0,water:0,previousWater:0,lastVehicleY:0},
 loopSound:null,secondLoopSound:null,previousPosition:[0,0,0],speed:0,lastSpeedTick:null,
 pan:0,engineAirBoost:0,snowboardHistory:[],wakeHistory:[],wakeCount:40,
 };}
export function updateVehicleParticleSpeed(shared,position,tick){
 if(Number.isFinite(tick)&&shared.lastSpeedTick===tick)return shared.speed;
 const dx=f(shared.previousPosition[0]-position[0]),dz=f(shared.previousPosition[2]-position[2]);
 shared.speed=f(Math.sqrt(f(f(dx*dx)+f(dz*dz))));shared.previousPosition=position.slice();shared.lastSpeedTick=Number.isFinite(tick)?tick:null;return shared.speed;
}
/**475b10 stops both shared voices;475bd0 clears only the airborne motor
 * pitch boost among these effect globals. Quick checkpoint reload omits it. */
export function resetVehicleParticleStateForLevel(shared,sounds,tick){
 for(const key of['loopSound','secondLoopSound'])if(shared[key]!==null){sounds?.stop(shared[key],tick);shared[key]=null;}
 shared.engineAirBoost=0;shared.lastSpeedTick=null;
}
