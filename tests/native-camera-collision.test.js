import test from 'node:test';
import assert from 'node:assert/strict';
import {Vector3,Triangle,Box3} from 'three';
import {nativeCameraSafe,nativeSegmentIntersection,nativeSphereIntersectsPolygon,nativeEdgeCircleIntersects} from '../src/game/native-camera-collision.js';
const v=(x,y,z)=>new Vector3(x,y,z);
function wall(type=0){const polygon=[v(0,-100,-100),v(0,100,-100),v(0,100,100),v(0,-100,100)];return {triangle:new Triangle(...polygon.slice(0,3)),polygon,normal:v(1,0,0),planeDistance:0,type};}
const world=items=>({nearby:(p,r,options)=>{assert.equal(options.objectMask,3);return items;}});
test('source camera ray uses strict outer polygon edges and retains quad interior diagonal',()=>{
  const item=wall(),w=world([item]);
  const hit=nativeSegmentIntersection(w,v(-100,0,0),v(100,0,0));
  assert.equal(hit.fraction,.5);assert.deepEqual(hit.point.toArray(),[0,0,0]);
  assert.equal(nativeSegmentIntersection(w,v(-100,100,0),v(100,100,0)),null);
  assert.equal(nativeSegmentIntersection(w,v(0,0,0),v(100,0,0)),null);
  item.type=0x4000;assert.equal(nativeSegmentIntersection(w,v(-100,0,0),v(100,0,0)),null);
});
test('camera sphere accepts either face side and tests finite polygon corners',()=>{
  const item=wall();
  assert.equal(nativeSphereIntersectsPolygon(item,v(20,0,0),28),true);
  assert.equal(nativeSphereIntersectsPolygon(item,v(-20,0,0),28),true);
  assert.equal(nativeSphereIntersectsPolygon(item,v(29,0,0),28),false);
  assert.equal(nativeSphereIntersectsPolygon(item,v(5,105,105),12),true);
  assert.equal(nativeSphereIntersectsPolygon(item,v(5,110,110),12),false);
  item.type=0x4000;assert.equal(nativeSphereIntersectsPolygon(item,v(0,0,0),28),false);
});
test('native owner broadphase and edge-circle roots use strict contact boundaries',()=>{
  const item=wall();item.ownerBox=new Box3(v(0,-100,-100),v(0,100,100));
  assert.equal(nativeSphereIntersectsPolygon(item,v(28,0,0),28),false);
  assert.equal(nativeSphereIntersectsPolygon(item,v(27.99,0,0),28),true);
  assert.equal(nativeEdgeCircleIntersects(v(-2,1,0),v(2,1,0),v(0,0,0),1),false);
  assert.equal(nativeEdgeCircleIntersects(v(-2,.99,0),v(2,.99,0),v(0,0,0),1),true);
});
test('camera combines hero exclusion, world radius28 and source ray with mask3',()=>{
  const w=world([]),heroOrigin={x:0,y:0,z:0};
  assert.equal(nativeCameraSafe(w,v(44,50,0),v(0,100,0),{heroOrigin}),false);
  assert.equal(nativeCameraSafe(w,v(44.01,50,0),v(0,100,0),{heroOrigin}),true);
  assert.equal(nativeCameraSafe(w,v(100,151,0),v(0,100,0),{maximumY:150}),false);
  assert.equal(nativeCameraSafe(world([wall()]),v(100,0,0),v(-100,0,0)),false);
  assert.equal(nativeCameraSafe(world([wall()]),v(20,0,0),v(100,0,0)),false);
});
