import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {Matrix4,Vector3} from 'three';
import {TriangleWorld} from '../src/game/collision.js';

const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/level12-platform-carry-bounded.json',import.meta.url)));
test('original99/100/101 carry cutoff rejects displacement without forcing support detach',()=>{
  const controls=fixture.cases.filter(c=>c.kind==='synthetic-cutoff-control');
  assert.deepEqual(controls.map(c=>c.syntheticDisplacement),[99,100,101]);
  for(const c of controls){
    const id=7,delta=c.syntheticDisplacement;
    //Wide support remains under the old pose even when carry is rejected.
    const world=new TriangleWorld([{kind:'moving',motionId:id,sourceOffset:id,positions:[-300,0,-300,300,0,-300,300,0,300,-300,0,300],indices:[0,2,1,0,3,2]}]);
    world.setMotionTransforms(new Map([[id,{flags:2,matrix:new Matrix4().makeTranslation(delta,0,0),previousMatrix:new Matrix4()}]]));
    const player={grounded:true,groundMotion:id,config:{MovingObjMaxDelta:100}},start={x:0,y:0,z:0};
    const result=world.move(start,start,player,{noCollision:true});
    assert.equal(result.position.x,c.nativePosition[0]-c.start[0]);
    assert.equal(result.floorProbePosition.x,result.position.x);
    assert.equal(player.groundMotion,id);assert.equal(result.grounded,true);
  }
});
test('carry uses the configured native MovingObjMaxDelta value',()=>{
  const world=new TriangleWorld([]);world.setMotionTransforms(new Map([[7,{flags:2,matrix:new Matrix4().makeTranslation(51,0,0),previousMatrix:new Matrix4()}]]));
  const start={x:0,y:0,z:0};
  const result=world.move(start,start,{grounded:true,groundMotion:7,config:{MovingObjMaxDelta:50}},{noGravity:true,noCollision:true});
  assert.equal(result.position.x,0);
});
test('actual Level12 boat quarter-frame carry retains the original rounded position',()=>{
  const bytes=fs.readFileSync(new URL('../public/assets/scenes/level.12.json',import.meta.url));
  const source=Object.keys(fixture.sources).find(p=>p.endsWith('/scenes/level.12.json'));
  assert.equal(createHash('sha256').update(bytes).digest('hex'),fixture.sources[source]);
  const data=JSON.parse(bytes),c=fixture.cases.find(c=>c.kind==='authored-quarter'&&c.object==='szalupa_end2'&&c.frame===44);assert.ok(c);
  const object=data.motionObjects.find(o=>o.name===c.object),part=data.collisions.find(p=>p.motionId===object.id),world=new TriangleWorld([part]);
  world.setMotionTransforms(new Map([[object.id,{flags:object.flags,matrix:new Matrix4().makeTranslation(...c.translation),previousMatrix:new Matrix4().makeTranslation(...c.previousTranslation)}]]));
  const start=new Vector3(...c.start),result=world.move(start,start,{grounded:true,groundMotion:object.id,config:{MovingObjMaxDelta:100}},{noGravity:true,noCollision:true});
  assert.deepEqual([result.position.x,result.position.y,result.position.z].map(Math.fround),c.nativePosition);
});
