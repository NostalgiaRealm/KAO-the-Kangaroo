import test from 'node:test';
import assert from 'node:assert/strict';
import {floorVehicleCandidate} from '../src/vehicle-visuals.js';

test('flat ride acquisition checks its underlying water or ice on a four-tick boundary',()=>{
  const p={tick:4,phase:0,vehicle:null},point={x:10,y:20,z:30},result={groundObject:42,groundCategory:1,floorHeight:10,floorProbePosition:point,grounded:true};
  const owner={nativeFlags:0x2000},objects=new Map([[42,owner]]),calls=[];
  let material=8;const world={floorAt:(position,options)=>{calls.push({position,options});return {surfaceFlags:material,y:9};}};
  assert.equal(floorVehicleCandidate(p,result,objects,world),42);
  assert.deepEqual(calls,[{position:{...point,y:10},options:{above:50,objectMask:16}}]);
  assert.equal(result.floorTailHeight,9);
  material=12;assert.equal(floorVehicleCandidate(p,result,objects,world),42);
  material=4;assert.equal(floorVehicleCandidate(p,result,objects,world),null);
  assert.equal(result.floorTailHeight,9,'a rejected material still changes the native query point');
  const count=calls.length;result.grounded=false;assert.equal(floorVehicleCandidate(p,result,objects,world),null);
  result.grounded=true;result.groundCategory=0;assert.equal(floorVehicleCandidate(p,result,objects,world),null);assert.equal(calls.length,count);
  result.groundCategory=1;
  p.tick=5;p.phase=1;material=8;assert.equal(floorVehicleCandidate(p,result,objects,world),null);
  p.tick=8;p.phase=0;owner.nativeFlags|=0x80000000;assert.equal(floorVehicleCandidate(p,result,objects,world),null);
  owner.nativeFlags=0x2000;p.vehicle={};assert.equal(floorVehicleCandidate(p,result,objects,world),null);
});
