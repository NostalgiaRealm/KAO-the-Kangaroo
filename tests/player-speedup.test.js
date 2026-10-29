import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {Scene,Color,Object3D} from 'three';
import {NativePlayer} from '../src/game/player.js';
import {NativePickups,NativeRandom} from '../src/game/pickups.js';
import {EnemyRandom} from '../src/game/enemies.js';
import {SceneEvents} from '../src/scene-events.js';
import {compareSpeedup} from '../tools/compare_player_speedup.mjs';
const model=JSON.parse(fs.readFileSync('public/assets/models/charact/denis.win/output.bin.json'));
const definition=fs.readFileSync('public/assets/text/charact/denis.win/anim3.def','utf8');
const make=()=>new NativePlayer(model,definition,{initialAnimation:'stop',random:new NativeRandom(1)});
const forward={held:new Set(['forward'])};
const flat={move:(_from,to)=>({position:{...to,y:0},floorHeight:0,grounded:true})};

test('original speed-power selection, expiry and timer boundaries match the actual player',()=>{
  const result=compareSpeedup();assert.equal(result.compared,217);assert.deepEqual(result.errors,[]);
});

test('real speed pickups replenish an expiring counter before same-wrap run selection',()=>{
  for(const [type,duration] of [[9,218],[10,375]]){
    const p=make(),pickups=new NativePickups(p,[{type,position:[0,50,0],difficulty:2}]);
    p.phase=4;p.speedupFrames=1;
    p.update(forward,{...flat,beforeInput:()=>pickups.collectQuarter({tick:p.tick})});
    assert.equal(p.speedupFrames,duration);assert.equal(p.animation,'speedup');
    assert.equal(pickups.items[0].active,false);
    for(let i=0;i<3;i++)p.update(forward,flat);
    assert.equal(p.speedupFrames,duration,'non-wrap ticks retain the power');
    p.update(forward,flat);assert.equal(p.speedupFrames,duration-1);
  }
});

test('source speed animation produces faster ordinary movement and returns to run after expiry',()=>{
  const ordinary=make(),powered=make();powered.speedupFrames=218;
  for(let i=0;i<160;i++){ordinary.update(forward,flat);powered.update(forward,flat);}
  assert.equal(ordinary.animation,'run');assert.equal(powered.animation,'speedup');
  assert.ok(Math.abs(powered.position.z)-Math.abs(ordinary.position.z)>100);
  // Expiry does not cut an authored cycle short; its subsequent wrap returns
  // through the original seven-frame blend rather than changing root scale.
  powered.speedupFrames=0;
  for(let i=0;i<120;i++)powered.update(forward,flat);
  assert.equal(powered.animation,'run');assert.equal(powered.sourceAnimation,'run');
  assert.equal(powered.blendFrames,0);assert.equal(powered.rootScale,1);
});

test('speed state belongs to component replay and is reset rather than restored by native world load',()=>{
  const p=make(),scene={difficulty:2,data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},scene:new Scene(),proxyActors:new Map(),enemies:{random:new EnemyRandom()},sky:{object:new Object3D()}};
  scene.scene.background=new Color(0);const events=new SceneEvents(scene);events.player=p;
  p.speedupFrames=218;const replay=structuredClone(events.capture()),native=structuredClone(events.capture({mode:'native-world'}));
  assert.deepEqual(replay.playerPowerups,{speedupFrames:218});assert.equal(Object.hasOwn(native,'playerPowerups'),false);
  p.speedupFrames=37;events.restore(replay);assert.equal(p.speedupFrames,218);
  p.speedupFrames=37;native.playerPowerups=replay.playerPowerups;events.restore(native);assert.equal(p.speedupFrames,37);
  p.reset(p.position);assert.equal(p.speedupFrames,0);
});
