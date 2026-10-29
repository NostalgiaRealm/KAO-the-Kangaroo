import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeCamera} from '../src/game/camera.js';
const source=JSON.parse(fs.readFileSync(new URL('../evidence/reference/camera-level01-authored-state.json',import.meta.url)));
const level=JSON.parse(fs.readFileSync(new URL('../public/assets/scenes/level.01.json',import.meta.url)));
const player={position:Object.fromEntries(['x','y','z'].map((key,i)=>[key,level.spawn.position[i]])),yawUnits:level.spawn.rotationRaw[1],coordinateZ:-1};
test('authored level1 camera reproduces the measured32bpp native starting pose',()=>{
  const camera=new NativeCamera(player,level.config,{authoredState:source.camera});
  assert.deepEqual(camera.angles,source.camera.angles);
  assert.deepEqual(camera.position,{x:source.camera.position[0],y:source.camera.position[1],z:-source.camera.position[2]});
  assert.equal(camera.currentDistance,195);assert.equal(camera.currentYaw,65253);
  assert.equal(camera.smoothYaw,65229);
});
test('post-load level settings override saved follow/angle while keeping authored orbit',()=>{
  const saved={...source.camera,follow:1,configAngle:12345};
  const camera=new NativeCamera(player,{...level.config,'cma.follow':'0','cma.angle':'90'},{authoredState:saved});
  assert.equal(camera.follow,false);assert.equal(camera.configAngle,16384);assert.equal(camera.currentAngle,16384);
  assert.equal(camera.currentYaw,saved.currentYaw);assert.deepEqual(camera.endpoint,{x:saved.endpoint[0],y:saved.endpoint[1],z:saved.endpoint[2]});
  assert.equal(camera.lookTicks,0);assert.equal(camera.lookPitch,0);
});
