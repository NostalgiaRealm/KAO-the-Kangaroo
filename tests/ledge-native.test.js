import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';import {nativeLedgeFace} from '../src/game/ledge.js';
const file=new URL('../evidence/native/ledge-emulated.json',import.meta.url);
test('marked ledge face query matches original x86 boundary and sloped-edge fixtures',{skip:!fs.existsSync(file)},()=>{
 const fixture=JSON.parse(fs.readFileSync(file));assert.equal(fixture.cases.length,529);assert.equal(fixture.controlWord,'007f');
 for(const c of fixture.cases){const point=a=>({x:a[0],y:a[1],z:a[2]}),hit=nativeLedgeFace(c.vertices.map(point),c.type,point(c.query),c.yaw,c.radius,c.maxYawDelta);
  assert.equal(!!hit,c.native.hit,c.id);if(!hit)continue;assert.equal(hit.yawUnits,c.native.yawUnits,c.id);
  for(const[k,i]of [['x',0],['y',1],['z',2]])assert.equal(hit.position[k],c.native.position[i],`${c.id} ${k}`);
 }
});
