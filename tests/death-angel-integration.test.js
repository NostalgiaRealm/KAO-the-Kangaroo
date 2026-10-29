import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import { NativePlayer } from '../src/game/player.js';
import { NativeCamera } from '../src/game/camera.js';
import { NativeDeathAngel } from '../src/game/death-angel.js';
import { NativeVehicles, parseVehicleDefinition } from '../src/game/vehicles.js';

const text = p => fs.readFileSync(new URL(`../${p}`, import.meta.url), 'utf8');
const json = p => JSON.parse(text(p));
const hero = json('public/assets/models/charact/denis.win/output.bin.json');
const angel = json('public/assets/models/charact/angel/output.bin.json');
const evidence = json('evidence/native/death-angel-emulated.json');
const definition = text('public/assets/text/charact/denis.win/anim3.def');
const object = p => ({ x:p[0], y:p[1], z:p[2] });
const vector = p => [p.x,p.y,p.z];
function player(options = {}) {
  const p = new NativePlayer(hero, definition, { initialAnimation:'stop', ...options });
  p.restorePhase({phase:4,drawPhase:3,quarterStep:false}); //Established controller just before a native wrap.
  p.deathAngel = new NativeDeathAngel(p, angel);
  return p;
}

test('integrated death hook preserves previous position and original body root before graph advancement', () => {
  for (const c of evidence.bodyRootCases) {
    const p = player({ position:object(c.position), yawUnits:c.yaw, floorHeight:-Infinity });
    Object.assign(p,{health:0,tick:c.quarter,phase:c.quarter||4,sourceAnimation:c.source,animation:c.target,
      sourceFrame:c.sourceFrame,targetFrame:c.targetFrame,blendFrames:c.blend,blendProgress:c.progress,rootScale:c.rootScale});
    // Isolate the native root block from the independently tested floor pass.
    p.noGravity.add(c.target);
    p.update();
    assert.deepEqual(vector(p.position),c.native);
    assert.deepEqual(vector(p.previousPosition),c.position);
    assert.equal(p.deathTicks,1);
    assert.equal(p.tick,c.quarter+1);
  }
});

test('active angel root inherits hero transition weight in80 original4644c0 cases', () => {
  for (const c of evidence.angelRootCases) {
    const p=player({yawUnits:c.yaw});
    Object.assign(p,{phase:c.quarter,blendFrames:c.blend,blendProgress:c.progress});
    Object.assign(p.deathAngel,{active:true,frame:c.frame,position:object(c.position)});
    p.deathAngel.beforePlayerTick(c.quarter);
    assert.deepEqual(vector(p.deathAngel.position),c.native);
    // Rendering retains quarter interpolation, independently of root weight.
    p.deathAngel.quarter=c.quarter;
    assert.equal(p.deathAngel.visualState.weight,c.quarter/4);
  }
});

test('ordinary death retains floor pass, transitions through zero root scale and activates on native fourth tick', () => {
  const p=player({position:{x:0,y:30,z:0}}),probes=[];
  p.health=0;
  const world={move(from,to,actor,context){probes.push({tick:actor.tick,context});return{position:{...to,y:Math.max(0,to.y)},floorHeight:0,grounded:to.y<=1};}};
  let activation;
  for(let tick=0;tick<=200;tick++){
    const previous={...p.position};p.update({},world);
    assert.deepEqual(p.previousPosition,previous);
    assert.equal(p.deathTicks,tick+1);
    if(!tick){assert.equal(p.animation,'falldie');assert.equal(p.blendFrames,5);assert.equal(p.rootScale,0);}
    if(tick===20){assert.equal(p.blendFrames,0);assert.equal(p.rootScale,1);}
    if(p.deathAngel.active&&activation===undefined){activation=tick;assert.deepEqual(p.deathAngel.position,p.position);}
  }
  assert.equal(activation,164);
  assert.equal(p.position.y,0);
  assert.ok(probes.every(p=>p.context.noCollision===true));
  assert.equal(probes.length,201);
});

test('fatal damage during movement increments death clock and selects DeathAni in that same fourth tick', () => {
  const p=player();
  p.update({}, {move(from,to,actor){actor.health=0;return{position:to,floorHeight:0};}});
  assert.equal(p.deathTicks,1);
  assert.equal(p.animation,'falldie');
  assert.equal(p.rootScale,0);
  assert.equal(p.deathAngel.visualState.heroAlpha,254);
});

test('vehicle fatal early return activates mode2 at the next fourth tick and preserves player clock', () => {
  const p=player({position:{x:0,y:100,z:0}}),scene=json('public/assets/scenes/level.10.json');
  const vehicles=new NativeVehicles(p,scene.proxies,{models:{decha:json('public/assets/models/objects/decha/output.bin.json')},
    definitions:{decha:parseVehicleDefinition(text('decoded/objects/decha/control.def'))}});
  vehicles.attach(vehicles.records[0].sourceOffset);p.health=0;p.tick=1;p.phase=1;p.pitchUnits=512;p.rollUnits=256;
  const originalPosition={...p.position};let floorCalls=0;
  for(let i=1;i<=4;i++){
    p.update({}, {move(){floorCalls++;}});
    assert.equal(p.tick,i+1);assert.equal(p.deathTicks,i);assert.equal(p.deathMode,2);
    assert.equal(p.deathAngel.active,i===4);
  }
  assert.equal(vehicles.active,null);
  assert.equal(floorCalls,0);
  assert.equal(p.pitchUnits,0);assert.equal(p.rollUnits,0);
  assert.deepEqual(p.previousPosition,originalPosition);
  assert.equal(p.animation,'falldie');assert.equal(p.rootScale,0);
  assert.equal(p.deathAngel.frame,30);
  assert.equal(p.deathAngel.visualState.heroAlpha,0);
  assert.equal(p.deathAngel.visualState.angelAlpha,128);
  assert.equal(p.deathAngel.visualState.heroShadowVisible,false);
});

test('native camera origin uses angel saved coordinates and bypasses abyss rejection', () => {
  for(const c of evidence.cameraOrigins)for(const coordinateZ of [1,-1]){
    const p=player({position:{x:c.hero[0],y:c.hero[1],z:c.hero[2]*coordinateZ},coordinateZ});
    p.fallTicks=c.fallTicks;
    Object.assign(p.deathAngel,{active:!!c.active,position:{x:c.angel[0],y:c.angel[1],z:c.angel[2]*coordinateZ}});
    const camera=new NativeCamera(p,{'cma.target':c.targetHeight,'cma.origin':c.originHeight});
    const previous={...camera.endpoint};p.tick++;camera.update({},p);
    assert.deepEqual(vector(camera.target),c.native.target);
    if(!c.native.allowFollow)assert.deepEqual(camera.endpoint,previous);
    else if(c.active)assert.notDeepEqual(camera.endpoint,previous);
    assert.equal(camera.target.y-c.targetHeight+c.originHeight,c.native.height);
  }
});

test('death orbit uses current hero yaw, retains saved angel yaw and reset clears active state', () => {
  const p=player({coordinateZ:-1}),camera=new NativeCamera(p,{});
  p.health=0;p.deathTicks=720;p.yawUnits=1234;
  Object.assign(p.deathAngel,{active:true,position:{x:100,y:200,z:300},angles:[0,50000,0]});
  camera.update({},p,{tick:0});
  assert.equal(camera.configAngle,32768);assert.equal(camera.currentAngle,65280);
  assert.equal(camera.desiredYaw,(65280-1234-32768)&65535);
  assert.equal(p.deathAngel.visualState.yawUnits,50000);
  const saved={...p.deathAngel.position};p.reset({x:10,y:20,z:30},0,'stop');
  assert.equal(p.deathAngel.active,false);assert.equal(p.deathMode,0);assert.equal(p.deathTicks,0);
  assert.deepEqual(p.deathAngel.position,saved);
  camera.reset(p);camera.update({},p,{tick:1});assert.equal(camera.configAngle,0);
});

test('deferred angel observer follows body observer without changing native cue frame', () => {
  const p=player(),calls=[];
  p.deathAngel=new NativeDeathAngel(p,angel,{deferSound:true,sounds:{animation:(...args)=>calls.push(args)}});
  Object.assign(p.deathAngel,{active:true,frame:5});p.deathTicks=200;
  p.deathAngel.afterPlayerTick(201);
  assert.equal(calls.length,0);
  calls.push(['hero']);p.deathAngel.scheduleSound();
  assert.deepEqual(calls.map(c=>c[0]),['hero','angel']);
  assert.equal(calls[1][2].targetFrame,6);assert.equal(calls[1][3],201);
});
