import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeCombat} from '../src/game/combat.js';
import {compareGloveLaunch,correctedGloveCases} from '../tools/compare_glove_launch.mjs';

test('original glove launch durations separate exact regular cases from proved singular corrections',()=>{
 const report=compareGloveLaunch();assert.equal(report.compared,69);assert.equal(report.exact.length,63);assert.equal(report.corrections.length,6);assert.deepEqual(report.errors,[]);
});

test('corrected straight and near-straight glove launches finish finite ordinary trajectories',()=>{
 const fixture=JSON.parse(fs.readFileSync('evidence/native/glove-launch-emulated.json'));
 for(const row of fixture.cases.filter(c=>correctedGloveCases.has(c.name)))for(const coordinateZ of[1,-1]){
  const p={position:{x:0,y:0,z:0},yawUnits:row.yaw,coordinateZ,config:{},gloveInFlight:true};
  const a={position:{x:row.target[0],y:row.target[1]-50,z:row.target[2]*coordinateZ},bounds:[0,0,0,0,0,0],flags:3,state:1,destroyable:1};
  const combat=new NativeCombat(p,[a],{coordinateZ,projectileBlocked:()=>false});
  assert.equal(combat.findGloveTarget(),a);combat.launch(a);const duration=combat.projectile.duration;
  assert.equal(duration,correctedGloveCases.get(row.name));assert.ok(duration>row.native.duration);
  for(let tick=0;tick<=duration;tick++){
   combat.updateProjectile();assert.ok(combat.projectile);assert.equal(a.state,1);
   assert.ok(Object.values(combat.projectile.renderPosition).every(Number.isFinite));
  }
  combat.updateProjectile();assert.equal(combat.projectile,null);assert.equal(a.state,6);assert.equal(p.gloveInFlight,false);
 }
});
