/** Native follow and scripted camera. 004264b0 input, 004273e0 candidate
 * search, 00426aa0 path tracking, 00426eb0 smoothing, 004262b0 composition. */
import{NativeScriptedCamera,nativeCameraOriginPosition}from'./scripted-camera.js';
import{nativeZoneRecord}from'./zone-types.js';
import{nativeSin,nativeCos}from'./native-trig.js';
import{nativeAdd}from'./native-float.js';
const TAU = Math.PI * 2;
const ANGLE_SCALE = 65536 * 0.15915493866300567; // Original 004c7620 double.
const f = Math.fround;
const copy = p => ({ x: p.x, y: p.y, z: p.z });
const fp = p => ({ x: f(p.x), y: f(p.y), z: f(p.z) });
const signed16 = n => ((n + 32768) & 65535) - 32768;
const step = (current, target, amount) => current < target ? Math.min(target, current + amount) : Math.max(target, current - amount);
const bool = value => !['0', 'false', 'f'].includes(String(value).toLowerCase());

/**426eb0 uses4a6260: inclusive XZ only, regardless of zone enabled or hero Y.
 * The caller excludes scripted tracking and the falling-camera freeze. */
export function nativeCameraHoleHeight(position, endpointY, zones) {
  let height = endpointY;
  for (const zone of zones) {
    if ((zone.type & 0x100) && position.x >= zone.min[0] && position.x <= zone.max[0] &&
        position.z >= zone.min[2] && position.z <= zone.max[2] && height < zone.max[1]) height = zone.max[1];
  }
  return height;
}
/**0046d050: target/origin production and endpoint-search admission. These
 * latches belong to the player globals, not the archived camera. Bounds and
 * player positions share either native or reflected map coordinates. */
export function nativePlayerCameraTarget(player,zones,targetHeight,originHeight,{enabled=player.enabled!==false&&player.enabled!==0}={}) {
  if(!enabled)return {target:{x:0,y:0,z:0},originHeight:0,allowEndpointSearch:false};
  const angel=player.deathAngel;
  if(angel?.active){const p=angel.cameraPosition;return {target:{...p,y:f(p.y+targetHeight)},originHeight:f(p.y+originHeight),allowEndpointSearch:true};}
  const p=player.position,baseY=player.underwater?Math.max(p.y,f(player.waterHeight-Number(player.config?.HeadY??0))):p.y;
  const result={target:{...p,y:f(baseY+targetHeight)},originHeight:f(baseY+originHeight),allowEndpointSearch:false};
  if(player.cameraKillLatched)return result;
  if(!player.floorQueryFound)for(const zone of zones){
    if((zone.type&0x40)&&p.x>=zone.min[0]&&p.x<=zone.max[0]&&p.y>=zone.min[1]&&p.y<=zone.max[1]&&p.z>=zone.min[2]&&p.z<=zone.max[2]){
      player.cameraKillLatched=true;return result;
    }
  }
  if(!player.cameraKill2Latched)for(const zone of zones){
    if((zone.type&0x200)&&p.x>=zone.min[0]&&p.x<=zone.max[0]&&p.z>=zone.min[2]&&p.z<=zone.max[2]){
      player.cameraKill2Latched=true;return result;
    }
  }
  const fall=String(player.config?.FallAni??'fly').toLowerCase();
  if(!player.floorQueryFound&&(player.sourceAnimation===fall||player.animation===fall))return result;
  result.allowEndpointSearch=!player.fallTicks;return result;
}
// Native 004cf690 table: angle, distance, height direction (+ toward, - away).
const CANDIDATES = [[1,1,1],[0,0,0],[1,1,0],[1,0,1],[0,1,1],[1,0,0],[0,1,0],[0,0,1],
  [1,1,-1],[1,-1,1],[-1,1,1],[1,-1,-1],[-1,1,-1],[-1,-1,1],[0,0,-1],[0,-1,0],[-1,0,0],
  [0,-1,-1],[-1,0,-1],[-1,-1,0],[-1,-1,-1]];
function directedStep(current, target, amount, direction) {
  if (!direction) return current;
  if (direction > 0) return step(current, target, amount);
  return current + (target < current ? amount : -amount);
}
function directedAngle(current, target, direction) {
  if (!direction) return current;
  const delta = signed16(target - current);
  if (direction > 0 && Math.abs(delta) < 256) return target & 65535;
  return (current + (delta < 0 ? -256 : 256) * direction) & 65535;
}

/** Isolated 004262b0 compositor, all arguments in native map coordinates.
 * Pitch uses twice the horizontal camera-target distance, not lookAt(target).
 * Unsigned interpolation plus truncation is retained for the original wraps. */
export function composeNativeCameraPose({ playerPosition, smoothPosition, target, smoothYaw, desiredYaw,
  lookTicks = 0, lookPitch = 0, lookOrigin = 80 }) {
  const blend = lookTicks / 32;
  const look = { ...playerPosition, y: f(playerPosition.y + lookOrigin) };
  const position = fp(Object.fromEntries(['x', 'y', 'z'].map(axis => [axis,
    (look[axis] - smoothPosition[axis]) * blend + smoothPosition[axis]])));
  const dx = smoothPosition.x - target.x, dy = f(smoothPosition.y - target.y), dz = f(smoothPosition.z - target.z);
  const pitch = Math.trunc(-Math.atan2(dy, Math.hypot(dx * 2, f(dz * 2))) * ANGLE_SCALE) & 65535;
  const angles = [Math.trunc(pitch + signed16(lookPitch - pitch) * blend) & 65535,
    Math.trunc((smoothYaw & 65535) + signed16(desiredYaw - smoothYaw) * blend) & 65535, 0];
  return { position, angles };
}

export class NativeCamera {
  constructor(player, config = {}, { coordinateZ = player.coordinateZ ?? 1, isSafe, intersectSegment, zones = [], smoothing = true, authoredState, initialState, paths = [], cameraRelativeControls = false } = {}) {
    this.coordinateZ = coordinateZ === -1 ? -1 : 1; this.isSafe = isSafe; this.intersectSegment = intersectSegment;
    this.zones = zones.map(nativeZoneRecord); this.smoothing = smoothing;this.player=player;this.cameraRelativeControls=!!cameraRelativeControls;this.scripted=new NativeScriptedCamera(paths);
    this.playerEnabled=bool(config['denis.enable']??1);
    this.follow = bool(config['cma.follow'] ?? 1);
    this.config = { distance: Number(config['cma.dist'] ?? 200), target: Number(config['cma.target'] ?? 60),
      origin: Number(config['cma.origin'] ?? 200), angle: Number(config['cma.angle'] ?? 0),
      lookOrigin: Number(config['cma.look.origin'] ?? 80), lookDisabled: bool(config['cma.look.disable'] ?? 0) };
    this.reset(player);
    if (authoredState) this.restoreAuthored(authoredState);
    if (initialState) this.restore(initialState);
    this.compose(player);
  }
  toNative(p) { return { x: p.x, y: p.y, z: p.z * this.coordinateZ }; }
  fromNative(p) { return { x: p.x, y: p.y, z: p.z * this.coordinateZ }; }
  /**004a4310/00429a10 load world/savegame.bin before428ac0/428c20
   * apply level camera configuration. Preserve its authored orbit/smoothing
   * state, while retaining config follow/angle/target and cleared Look state.
   * These vectors are native XYZ; prepared scene Z reflection belongs only
   * at the public camera output boundary. */
  restoreAuthored(state) {
    for(const key of ['endpoint','smooth'])this[key]=Object.fromEntries(['x','y','z'].map((axis,i)=>[axis,state[key][i]]));
    for(const key of ['endpointYaw','smoothYaw','currentYaw','currentDistance','currentHeight'])this[key]=state[key];
    this.smoothing=!!state.smoothing;
  }
  /**0043ebf0..0043ed20 use smooth target setters (param2=1). */
  resolve(command){
    if(command.object&&!command.object.startsWith('s_'))return;
    const method=command.method,value=Number(command.args[0]);
    if(method==='vforcecamerahome')return()=>{this.forceHome=true;return true;};
    if(method==='vcamerafollowangle')return()=>{const next=!!value;if(next!==this.follow)this.currentAngle=(this.currentAngle+(this.follow?-this.player.yawUnits:this.player.yawUnits))&65535;this.follow=next;return true;};
    //0043ef20/0043ef60 act only with kao.ini CameraRelativeControll (PD097).
    if(method==='vcamerainverty')return()=>{if(this.relativeControls)this.player.cameraInvertY=value|0;return true;};
    if(method==='vcamerainvertinverty')return()=>{if(this.relativeControls)this.player.cameraInvertY=this.player.cameraInvertY?0:1;return true;};
    if(method==='vcameraattachpath'||method==='vcameraattachpath1')return()=>{this.scripted.attach(method==='vcameraattachpath'?null:command.args[0],this.toNative(this.player.position));return true;};
    if(method==='vcameradetachpath')return()=>{this.scripted.detach();return true;};
    if(method==='vcameraoriginpos'){const name=command.args[0]?.reference?.slice(2),zone=this.zones.find(z=>z.name.toLowerCase()===name);if(!zone)return;return()=>{if(this.player)this.player.cameraRelativeIdleSamples=0; //00429f50 clears578d5c.
      const values=zone.min.map((v,i)=>f(f(v+zone.max[i])*.5)),point=this.toNative({x:values[0],y:values[1],z:values[2]});const state=nativeCameraOriginPosition(this.toNative(this.player.position),point,this.originBase,this.distance);Object.assign(this,state);this.smooth=copy(state.endpoint);return true;};}
    if(method==='vcameraangle')return ()=>{this.config.angle=value;this.configAngle=Math.trunc(value*182.04444444444445)&65535;return true;};
    const field={vcameradist:'distance',vcameraorigin:'origin',vcameratarget:'target'}[method];
    if(field)return ()=>{this.config[field]=Math.fround(value);return true;};
    if(method==='vcamerafollow')return ()=>{this.follow=!!value;return true;};
  }
  reset(player) {
    const p = this.toNative(player.position);this.player=player;this.scripted?.detach();
    this.targetHeight = this.config.target; this.originHeight = this.config.origin; this.distance = this.config.distance;
    this.configAngle = Math.trunc(this.config.angle * 65536 / 360) & 65535;
    this.currentAngle = this.configAngle; this.desiredYaw = (this.currentAngle - (this.follow ? player.yawUnits : 0) - 32768) & 65535;
    this.lookTicks = 0; this.lookPitch = 0; this.forcedFollowTicks = 0; this.forceHome = false;
    this.sampledInput = new Set(); this.failTicks = 0; this.currentYaw = this.desiredYaw;
    this.currentHeight = f(p.y + this.originHeight); this.currentDistance = f(this.distance + 28);
    this.endpoint = this.candidatePosition(p, this.currentYaw, this.currentHeight, this.currentDistance);
    this.smooth = copy(this.endpoint); this.smoothYaw = this.currentYaw;
    this.target = { ...p, y: f(p.y + this.targetHeight) };
    this.endpointYaw = this.currentYaw;this.originBase={...p,y:f(p.y+this.originHeight)};
    this.collisionFallbackPending = !this.isSafe;
  }
  candidatePosition(p, yaw, height, distance) {
    //4275e5-42761a: table sine/cosine, PC24 product then sum.
    return { x: nativeAdd(f(nativeSin(yaw) * distance), p.x), y: f(height), z: nativeAdd(p.z, -f(nativeCos(yaw) * distance)) };
  }
  safePosition(candidate, desiredHeight) {
    return candidate.y <= desiredHeight + 100 && (!this.isSafe ||
      this.isSafe(this.fromNative(candidate), this.fromNative(this.target), 28));
  }
  /** 0042764c..00427dd8. On this path the native code changes the orbital
   * state, but leaves endpoint X/Z in place until the next ordinary search.
   * The segment callback uses prepared coordinates, like isSafe. */
  recoverBlockedCamera(p, candidateYaw, desiredHeight, desiredDistance, lastDistance) {
    this.endpoint.y = desiredHeight;
    const mode = this.failTicks < 4 ? 2 : (this.failTicks - 4) % 3;
    let yaw = candidateYaw, distance = desiredDistance, candidate;
    this.collisionFallbackPending = false;
    if (mode === 0) candidate = this.candidatePosition(p, yaw, desiredHeight, distance);
    else if (mode === 1) {
      distance = 20;
      candidate = this.candidatePosition(p, yaw, f(desiredHeight + 30), distance);
    } else {
      // The source reuses distance from the last failed table entry; this
      // need not equal currentDistance (the first four failures use -5).
      yaw = this.currentYaw; distance = lastDistance;
      const base = this.candidatePosition(p, yaw, this.currentHeight, distance);
      candidate = base;
      if (!this.intersectSegment) {
        this.collisionFallbackPending = true; this.failTicks++; return;
      }
      const hit = this.intersectSegment(this.fromNative(this.target), this.fromNative(base), { objectMask: 3 });
      if (hit) {
        const point = this.toNative(hit.point), [nx, ny, nz, d] = hit.plane;
        const planeDistance = nx*this.target.x + ny*this.target.y + nz*this.coordinateZ*this.target.z + d;
        if (Math.abs(planeDistance) > .001) {
          const delta = { x: f(this.target.x-point.x), y: f(this.target.y-point.y), z: f(this.target.z-point.z) };
          const length = f(Math.hypot(delta.x, delta.y, delta.z));
          const scale = f(((length * 28) / f(Math.abs(planeDistance))) / length);
          candidate = { x: f(point.x+delta.x*scale), y: f(point.y+delta.y*scale), z: f(point.z+delta.z*scale) };
        }
      }
      const horizontal = f(Math.hypot(candidate.x-this.target.x, candidate.z-this.target.z));
      if (distance <= horizontal) candidate = base;
      else distance = horizontal;
    }
    if (this.safePosition(candidate, desiredHeight)) {
      this.currentYaw = yaw; this.currentHeight = candidate.y; this.currentDistance = distance;
      // The binary retries table entry 1 (0,0,0) for diagnostics. It ignores
      // that second result and does not copy either candidate to endpoint.
      this.safePosition(this.candidatePosition(p, yaw, candidate.y, distance), desiredHeight);
      this.failTicks = 0;
    } else this.failTicks++;
  }
  /** kao.ini CameraRelativeControll: a construction option or the player's live setting. */
  get relativeControls() { return this.cameraRelativeControls || !!this.player?.cameraRelativeControls; }
  update(input = {}, player, { tick = player.tick - 1, allowFollow = true } = {}) {
    this.player=player;player.cameraFollow = this.follow;
    const hero = this.toNative(player.position), angel = player.deathAngel;
    //46a7b0/429810 set the smooth angle target every dead logical tick.
    if (player.deathTicks && angel) this.configAngle = angel.cameraAngleUnits;
    if (!this.config.lookDisabled && (tick & 3) === 0) {
      this.sampledInput = new Set(input.held || []);
      if (this.follow && (this.sampledInput.has('cameraHome') || this.forceHome)) {
        this.currentHeight = f(hero.y + 100); this.currentDistance = 100; this.forcedFollowTicks = 125; this.forceHome = false;
      }
    }
    if (this.config.lookDisabled) this.lookPitch = 0;
    else {
      if (this.sampledInput.has('look') && player.lookEligible) {
        if (!this.lookTicks) { this.currentHeight = f(hero.y + 100); this.currentDistance = 100; this.forcedFollowTicks = 125; }
        this.lookTicks = Math.min(32, this.lookTicks + 1);
      } else this.lookTicks = Math.max(0, this.lookTicks - 1);
      if (this.lookTicks === 32) {
        // 0046d5e0 writes a pending angle; the following player update applies
        // it. If both arrows are held, the later right call wins.
        if (this.sampledInput.has('turnLeft')) player.cameraYawOverride = (player.yawUnits - 128) & 65535;
        if (this.sampledInput.has('turnRight')) player.cameraYawOverride = (player.yawUnits + 128) & 65535;
        if (this.sampledInput.has('forward')) this.lookPitch = Math.max(-8192, this.lookPitch - 128);
        if (this.sampledInput.has('backward')) this.lookPitch = Math.min(8192, this.lookPitch + 128);
      } else this.lookPitch = 0;
    }
    this.targetHeight = f(step(this.targetHeight, this.config.target, 4));
    this.originHeight = f(step(this.originHeight, this.config.origin, 4));
    this.distance = f(step(this.distance, this.config.distance, 4));
    this.currentAngle = directedAngle(this.currentAngle, this.configAngle, 1);
    const policy=nativePlayerCameraTarget(player,this.zones,this.targetHeight,this.originHeight,{enabled:this.playerEnabled&&player.enabled!==false&&player.enabled!==0});
    this.target=this.toNative(policy.target);this.originBase={...this.target,y:policy.originHeight};
    const p=this.target,freezeEndpoint=!policy.allowEndpointSearch;
    this.desiredYaw = (this.currentAngle - (this.follow ? player.yawUnits : 0) - 32768) & 65535;
    const candidateYaw = allowFollow || this.forcedFollowTicks ? this.desiredYaw : this.smoothYaw;
    if (this.forcedFollowTicks) this.forcedFollowTicks--;
    const desiredHeight = policy.originHeight, desiredDistance = f(this.distance + 28);
    let accepted = false, lastDistance = this.currentDistance;
    if(freezeEndpoint)this.scripted.detach();
    const tracking=this.scripted.active!==null;
    if(tracking){const state=this.scripted.update(hero,this.target,this.endpointYaw);if(state)Object.assign(this,state);}
    //46d050 can freeze endpoint search without freezing target or smoothing.
    for (const [yawDirection, distanceDirection, heightDirection] of freezeEndpoint||tracking?[]:CANDIDATES.slice(0, this.failTicks < 4 ? 21 : 4)) {
      const yaw = directedAngle(this.currentYaw, candidateYaw, yawDirection);
      const height = directedStep(this.currentHeight, desiredHeight, 10, heightDirection);
      const distance = f(directedStep(this.currentDistance, desiredDistance, 5, distanceDirection));
      lastDistance = distance;
      const candidate = this.candidatePosition(p, yaw, height, distance);
      if (!this.safePosition(candidate, desiredHeight)) continue;
      this.currentYaw = yaw; this.currentHeight = candidate.y; this.currentDistance = distance;
      this.endpoint = candidate; accepted = true; this.failTicks = 0; this.collisionFallbackPending = false; break;
    }
    if (!accepted&&!freezeEndpoint&&!tracking) this.recoverBlockedCamera(p, candidateYaw, desiredHeight, desiredDistance, lastDistance);
    if(!freezeEndpoint&&!tracking)this.endpoint.y=nativeCameraHoleHeight(player.position,this.endpoint.y,this.zones);
    const dx = f(this.endpoint.x - this.target.x), dz = f(this.endpoint.z - this.target.z);
    if(!tracking)this.endpointYaw = (32768 - Math.trunc(Math.atan2(dx, dz) * ANGLE_SCALE)) & 65535;
    if (this.smoothing) {
      const delta = Math.max(-5461, Math.min(5461, signed16(this.endpointYaw - this.smoothYaw)));
      this.smoothYaw = Math.trunc((this.smoothYaw & 65535) + delta * .05) & 65535;
      for (const axis of ['x', 'y', 'z']) this.smooth[axis] = f(this.smooth[axis] + f(this.endpoint[axis] - this.smooth[axis]) * f(.04));
    } else { this.smooth = copy(this.endpoint); this.smoothYaw = this.endpointYaw; }
    this.compose(player);
    return this;
  }
  compose(player) {
    const pose = composeNativeCameraPose({ playerPosition: this.toNative(player.position), target: this.target,
      smoothPosition: this.smooth, smoothYaw: this.smoothYaw, desiredYaw: this.desiredYaw,
      lookTicks: this.lookTicks, lookPitch: this.lookPitch, lookOrigin: this.config.lookOrigin });
    this.position = this.fromNative(pose.position); this.angles = pose.angles;
    const pitch = signed16(pose.angles[0]) * TAU / 65536, yaw = pose.angles[1] * TAU / 65536;
    this.rotation = { x: pitch, y: this.coordinateZ === -1 ? yaw : Math.PI - yaw, z: 0, order: 'YXZ' };
  }
  snapshot() {
    const names = ['config','follow','targetHeight','originHeight','distance','configAngle','currentAngle','desiredYaw',
      'forcedFollowTicks','forceHome','failTicks','currentYaw','currentHeight','currentDistance','endpoint','smooth','smoothYaw','target','endpointYaw','originBase'];
    return{...structuredClone(Object.fromEntries(names.map(key => [key, this[key]]))),scripted:this.scripted.snapshot()};
  }
  restore(state) {
    const{scripted,...ordinary}=state;Object.assign(this, structuredClone(ordinary));if(scripted)this.scripted.restore(scripted); this.sampledInput = new Set();
    this.lookTicks = 0; this.lookPitch = 0; // 00429bf0 omits these; world reset clears them.
  }
}
