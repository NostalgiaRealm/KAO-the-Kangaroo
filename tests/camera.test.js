import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import { NativeCamera, composeNativeCameraPose } from '../src/game/camera.js';
const config = { 'cma.dist': 180, 'cma.target': 10, 'cma.origin': 250 };
const actor = () => ({ position: { x: 0, y: 20, z: 0 }, yawUnits: 0, tick: 0, lookEligible: true });
const input = actions => ({ held: new Set(actions) });
const angularDistance = (a, b) => Math.abs(((a-b+32768)&65535)-32768);

test('native Look ramps32 ticks, queues next-tick yaw, and clamps vertical arrows', () => {
  const p = actor(), c = new NativeCamera(p, config);
  for (let i = 0; i < 31; i++) { p.tick++; c.update(input(['look','turnRight']), p); assert.equal(p.cameraYawOverride, undefined); }
  p.tick++; c.update(input(['look','turnRight']), p);
  assert.equal(c.lookTicks, 32); assert.deepEqual(c.position, { x: 0, y: 100, z: 0 });
  assert.equal(p.yawUnits, 0); assert.equal(p.cameraYawOverride, 128);
  for (let i = 0; i < 80; i++) { p.tick++; c.update(input(['look','forward']), p); }
  assert.equal(c.lookPitch, -8192); assert.equal(c.angles[0], 57344);
  for (let i = 0; i < 140; i++) { p.tick++; c.update(input(['look','backward']), p); }
  assert.equal(c.lookPitch, 8192);
  for (let i = 0; i < 36; i++) { p.tick++; c.update(input([]), p); }
  assert.equal(c.lookTicks, 0); assert.equal(c.lookPitch, 0);
});
test('native Home repeats at four-tick input samples and only changes camera state', () => {
  const p = actor(), c = new NativeCamera(p, config), origin = { ...p.position };
  p.tick = 1; c.update(input(['cameraHome']), p);
  assert.equal(c.currentDistance, 105); assert.equal(c.currentHeight, 130); assert.equal(c.forcedFollowTicks, 124);
  for (let i = 1; i < 5; i++) { p.tick++; c.update(input(['cameraHome']), p); }
  assert.equal(c.currentDistance, 105); assert.equal(c.currentHeight, 130); assert.deepEqual(p.position, origin);
});
test('abyss timer keeps camera endpoint while its target and smoothing continue',()=>{
  const p=actor(),c=new NativeCamera(p,config);p.position.x+=20;p.tick=1;c.update(input([]),p);
  const endpoint={...c.endpoint},smooth={...c.smooth},height=c.currentHeight;
  p.fallTicks=4;p.position.y=-900;p.tick++;c.update(input([]),p);
  assert.deepEqual(c.endpoint,endpoint);assert.equal(c.currentHeight,height);
  assert.equal(c.target.y,Math.fround(p.position.y+c.targetHeight));assert.notDeepEqual(c.smooth,smooth);
});
test('prepared Z reflection transforms camera position and orientation without changing native angles', () => {
  const a = actor(), b = actor(); a.position.z = -400; b.position.z = 400;
  const native = new NativeCamera(a, config), reflected = new NativeCamera(b, config, { coordinateZ: -1 });
  assert.equal(reflected.position.z, -native.position.z); assert.equal(reflected.position.x, native.position.x);
  assert.deepEqual(reflected.angles, native.angles); assert.equal(reflected.rotation.y, Math.PI-native.rotation.y);
});
test('native pitch compositor reproduces every recorded spawn and forward camera pitch', () => {
  for (const name of ['spawn-camera-initial', 'forward-camera-100']) {
    const trace = JSON.parse(fs.readFileSync(new URL(`../evidence/reference/${name}.json`, import.meta.url)));
    for (const s of trace.samples) {
      const vector = a => ({ x:a[0], y:a[1], z:a[2] });
      const pose = composeNativeCameraPose({ playerPosition: vector(s.position), smoothPosition: vector(s.camera_smooth),
        target: vector(s.camera_target), smoothYaw: s.camera_angles[1], desiredYaw: (-s.yaw-32768)&65535 });
      assert.equal(pose.angles[0], s.camera_angles[0], `${name} pitch at ${s.tick}`);
      assert.deepEqual(pose.position, vector(s.camera_position));
    }
  }
});
for (const [name, actions] of [['close-camera-home',['cameraHome']],['look-kp0',['look']],['look-kp0-right',['look','turnRight']]]) {
  test(`native camera replay ${name} agrees within one float32 position step and one angle unit`, () => {
    const trace = JSON.parse(fs.readFileSync(new URL(`../evidence/reference/${name}.json`, import.meta.url)));
    const first = trace.samples[0], vector = a => ({ x:a[0], y:a[1], z:a[2] });
    const p = { position: vector(first.position), yawUnits: first.yaw, tick: first.tick+1, lookEligible: true };
    const c = new NativeCamera(p, config); c.smooth = vector(first.camera_smooth); c.smoothYaw = first.camera_angles[1];
    // Initial trace is settled in free space. The original distance target is
    // configured180 plus camera radius28. Player poses come from the trace;
    // key release delivery can expose right alone for one four-tick sample.
    c.currentHeight = first.position[1]+250; c.currentDistance = 208;
    for (const s of trace.samples.slice(1)) {
      while (p.tick <= s.tick) {
        p.position = vector(s.position); p.yawUnits = s.yaw;
        const tick = p.tick++; c.update(input(tick>trace.events[0].tick && tick<=trace.events[1].tick ? actions : []), p, { tick });
      }
      assert.ok(Math.hypot(c.position.x-s.camera_position[0],c.position.y-s.camera_position[1],c.position.z-s.camera_position[2]) <= .0005, `${name} position at ${s.tick}`);
      assert.ok(c.angles.every((a,i) => angularDistance(a,s.camera_angles[i]) <= 1), `${name} angle at ${s.tick}`);
    }
  });
}
test('native look-disable early return also prevents Home/input sampling',()=>{
 const p=actor(),c=new NativeCamera(p,{...config,'cma.look.disable':1});
 p.tick=1;c.update(input(['cameraHome','look']),p);
 assert.equal(c.currentDistance,208);assert.equal(c.forcedFollowTicks,0);assert.equal(c.lookTicks,0);
});

test('script camera targets preserve native smoothing while follow switches immediately',()=>{
  const p=actor(),c=new NativeCamera(p,config);const call=(method,n)=>c.resolve({object:'s_game',method,args:[n]})();
  call('vcameradist',300);call('vcameraorigin',100);call('vcameratarget',30);call('vcameraangle',90);call('vcamerafollow',0);
  assert.equal(c.distance,180);assert.equal(c.currentAngle,0);assert.equal(c.configAngle,16384);assert.equal(c.follow,false);
  c.update(input([]),p,{tick:0});assert.equal(c.distance,184);assert.equal(c.originHeight,246);assert.equal(c.targetHeight,14);assert.equal(c.currentAngle,256);
});
