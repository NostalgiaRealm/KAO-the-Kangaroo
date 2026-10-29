/** Portal departure: 0046d750, 00464b90, 0046b569 and 0046c3dc.
 * Named emitter minima use native XYZ; player positions use coordinateZ.
 * The graph and final position hooks are deliberately separate: native
 * collision still executes before the departure position override. */
const f = Math.fround;
const copy = p => ({x:p.x,y:p.y,z:p.z});
const xyz = a => ({x:a[0],y:a[1],z:a[2]});

export function nativeLeaveTarget(position, records = [], coordinateZ = 1) {
  const native = {x:position.x,y:position.y,z:position.z*coordinateZ};
  let target=copy(position), nearest=f(3.37e38);
  // 46d7d2 computes (Z² + X²) + Y² in the live PC24 arithmetic mode.
  for (const record of records instanceof Map ? records.values() : records) {
    if (record.classId!==13 && record.classId!==38) continue;
    const p=xyz(record.min), x=f(native.x-p.x),y=f(native.y-p.y),z=f(native.z-p.z);
    const distance=f(Math.sqrt(f(f(f(z*z)+f(x*x))+f(y*y))));
    if (distance<nearest && distance<300) {
      nearest=distance; target={x:p.x,y:p.y,z:p.z*coordinateZ};
    }
  }
  return target;
}

export class NativePlayerLeave {
  constructor(player) { this.player=player;this.state=0;this.elapsed=0;this.duration=0;this.origin={x:0,y:0,z:0};this.target={x:0,y:0,z:0}; }
  //460600 clears only the state latch; begin overwrites the remaining fields.
  reset() { this.state=0; }
  begin(frames=31, records=[]) {
    if(this.state!==0)return false;
    this.origin=copy(this.player.position);
    this.target=nativeLeaveTarget(this.origin,records,this.player.coordinateZ??1);
    this.state=1;this.elapsed=0;this.duration=(frames*4)|0;return true;
  }
  /** Call after frame advancement and death/lava/push/pain overrides, before
   * scanning the ordinary graph. True means native bypasses that graph.
   * This override does NOT reset rootScale or blendProgress (46512a..51a8). */
  advanceAnimation() {
    if(this.state===0)return false;
    if(this.state===1){
      const p=this.player,name=String(p.config.LeaveAni||'leave').toLowerCase();
      const count=p.motions.get(name)?.frameCount;
      if(!count)throw new Error(`Original leave animation is missing: ${name}`);
      this.state=2;p.blendFrames=p.config.LeaveNumIFrames??0;
      p.targetFrame=p.blendFrames?0:1%count;
      if(!p.blendFrames){p.sourceAnimation=name;p.sourceFrame=0;}
      const previous=p.animation;p.animation=name;p.edgeCatchAllowed=false;
      p.multipliers=[0,0,0,0];
      if(previous!==name)p.events?.push({type:'animation',name,previous,tick:p.tick});
    }
    return this.state===2;
  }
  /** Once per125Hz player update, after movement and the optional graph step.
   * Do not turn this into collision-free movement: source overwrites the
   * already processed position here, and later native contacts still run. */
  afterMovement() {
    if(this.state!==2 || this.elapsed>=this.duration)return false;
    const weight=f(f(++this.elapsed)/f(this.duration));
    const p={};for(const axis of ['x','y','z'])p[axis]=f(f(f(this.target[axis]-this.origin[axis])*weight)+this.origin[axis]);
    this.player.position=p;return true;
  }
  get renderScale() {
    return this.state===2?f(f((this.duration-this.elapsed)|0)/f(this.duration)):1;
  }
  // Component replay only. Native460600 resets state on world/checkpoint load.
  capture() { return {state:this.state,elapsed:this.elapsed,duration:this.duration,origin:this.origin&&copy(this.origin),target:this.target&&copy(this.target)}; }
  restore(saved) { this.state=saved.state;this.elapsed=saved.elapsed;this.duration=saved.duration;this.origin=saved.origin&&copy(saved.origin);this.target=saved.target&&copy(saved.target); }
}
