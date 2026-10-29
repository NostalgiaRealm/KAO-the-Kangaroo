import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerEffects} from '../src/game/player-effects.js';
import {NativePlayerSliding} from '../src/game/sliding.js';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {Scene,Color,Object3D} from 'three';
import {SceneEvents} from '../src/scene-events.js';
import {EnemyRandom} from '../src/game/enemies.js';
const json=p=>JSON.parse(fs.readFileSync(p,'utf8'));
const model=json('public/assets/models/charact/denis.win/output.bin.json'),definition=fs.readFileSync('public/assets/text/charact/denis.win/anim3.def','utf8');
const fixture=json('evidence/native/player-surface-flags-emulated.json');
const create=options=>new NativePlayer(model,definition,{initialAnimation:'stop',...options});

test('original named flag table distinguishes ICE from all seven material animation flags',()=>{
 const entries=new Map(fixture.flagTable.map(e=>[e.name,e]));
 assert.equal(entries.get('ice').mask,0x10000);
 for(let i=0;i<7;i++)assert.equal(entries.get(`anim${i}`).mask,0x20000<<i);
 assert.equal(entries.get('anim5').address,'004dabc0');
});

test('48 original floor/history/input cases match material flags, ground gate, misses and reset retention',()=>{
 let count=0;
 for(const sequence of fixture.sequences){
  const p=create(),effects=new NativePlayerEffects(p);
  for(const row of sequence.steps){
   if(row.reset)p.reset({x:0,y:0,z:0},0,'stop');
   else{
    p.animation=row.snowboard?'snowbord':'stop';p.noGravity.clear();if(row.noGravity)p.noGravity.add(p.animation);
    const found=row.found!==false,position={x:0,y:Math.fround(row.height??0),z:0},floorHeight=found?Math.fround(row.floorHeight??0):-Infinity;
    effects.applySurface({position,floorHeight,surfaceFlags:(row.material??0)<<2,grounded:found&&position.y<=floorHeight+10});
   }
   p.sampleInputs({held:new Set()});
   const actual={surfaceMaterial:p.surfaceMaterial,iceInertiaActive:p.iceInertiaActive,grounded:p.surfaceGrounded,materialBooleans:Array.from({length:8},(_,i)=>p.surfaceAnimationMaterial===i),ice:p.sampledFlags.has('ICE'),animationFlags:Array.from({length:7},(_,i)=>i).filter(i=>p.sampledFlags.has(`ANIM${i}`))};
   const {mask,...expected}=row.native;assert.deepEqual(actual,expected,`${sequence.name}/${row.name}`);count++;
  }
 }
 assert.equal(count,48);
});

test('real Level5 walk off plateau falls onto material5 and enters snowboard instead of hovering in ice',()=>{
 const data=json('public/assets/scenes/level.05.json'),objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
 const p=create({position:{x:-2300,y:-32,z:-2993},yawUnits:16384,coordinateZ:-1});p.tick=125;
 const effects=new NativePlayerEffects(p),sliding=new NativePlayerSliding(p),observations=[];
 for(let i=0;i<600;i++){
  const tick=p.tick;
  p.update({held:new Set(['forward'])},{move:(from,to,player,context)=>world.move(from,to,player,{...context,afterFloor:(position,surface)=>{effects.applySurface({...surface,position});context.afterFloor?.(position,surface);}})});
  assert.equal(p.sampledFlags.has('ICE'),false,`tick${tick}`);
  if(p.position.y< -1800)observations.push({animation:p.animation,material:p.surfaceMaterial,mode:sliding.mode,grounded:p.grounded});
 }
 assert.ok(p.position.y< -1900);
 assert.ok(observations.some(s=>s.mode===1&&s.grounded&&s.animation==='snowbord'&&s.material===5));
 assert.equal(p.health,100);
});

test('real SceneEvents replays surface condition history while native-world restore omits it and reset retains only material booleans',()=>{
 const p=create(),effects=new NativePlayerEffects(p),scene={difficulty:2,data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},scene:new Scene(),proxyActors:new Map(),enemies:{random:new EnemyRandom()},sky:{object:new Object3D()}};
 scene.scene.background=new Color(0);const events=new SceneEvents(scene);events.player=p;
 const surface=material=>effects.applySurface({position:{x:0,y:0,z:0},floorHeight:0,surfaceFlags:material<<2,grounded:true});
 surface(1);surface(1);const replay=structuredClone(events.capture()),native=structuredClone(events.capture({mode:'native-world'}));
 assert.deepEqual(replay.playerSurface,{surfaceAnimationMaterial:1,iceInertiaActive:true,surfaceGrounded:true});
 assert.equal(Object.hasOwn(native,'playerSurface'),false);
 surface(5);surface(5);events.restore(replay);p.sampleInputs({held:new Set()});
 assert.equal(p.sampledFlags.has('ICE'),true);assert.equal(p.sampledFlags.has('ANIM1'),true);
 surface(5);surface(5);native.playerSurface=replay.playerSurface;events.restore(native);p.sampleInputs({held:new Set()});
 assert.equal(p.sampledFlags.has('ICE'),false);assert.equal(p.sampledFlags.has('ANIM5'),true);
 p.reset(p.position);assert.equal(p.surfaceAnimationMaterial,5);assert.equal(p.iceInertiaActive,false);assert.equal(p.surfaceGrounded,false);
});
