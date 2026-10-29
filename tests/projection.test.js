import test from 'node:test';
import assert from 'node:assert/strict';
import {PerspectiveCamera,Vector3} from 'three';
import {nativeProjection,adaptedProjection,applyNativeProjection} from '../src/projection.js';

test('original zero-FOV projection uses320/300 independent focal lengths at640x480',()=>{
  assert.deepEqual(nativeProjection(0),{angle:0,focalX:320,focalY:300,scaleX:1,scaleY:1.25});
  const c=new PerspectiveCamera();applyNativeProjection(c,0,4/3);c.updateMatrixWorld();
  const p=new Vector3(100,100,-400).project(c);
  assert.equal((p.x+1)*320,400);assert.equal((1-p.y)*240,165);
});
test('explicit FOV is horizontal and uses the original quantized angle before tangent',()=>{
  const p=nativeProjection(90);assert.equal(p.angle,16384);
  assert.ok(Math.abs(p.focalX-320)<.00004);assert.equal(p.focalY,p.focalX);
  assert.equal(nativeProjection(65).angle,11832);
});
test('wide and portrait preserve reference axis coverage without stretching the native projection',()=>{
  const a=adaptedProjection(0,16/9);assert.equal(a.scaleY,1.25);assert.equal(a.scaleX,.75);
  const b=adaptedProjection(0,3/4);assert.equal(b.scaleX,1);assert.equal(b.scaleY,.703125);
  const c=new PerspectiveCamera();applyNativeProjection(c,65,16/9);
  assert.ok(c.projectionMatrix.clone().multiply(c.projectionMatrixInverse).elements.every((v,i)=>Math.abs(v-(i%5===0?1:0))<1e-12));
});

test('projection agrees exactly with the measured menu and default native focal lengths',async()=>{
  const {readFile}=await import('node:fs/promises');
  for(const name of ['menu','map']) {
    const measured=JSON.parse(await readFile(new URL(`../evidence/reference/projection-${name}.json`,import.meta.url)));
    const actual=nativeProjection(measured.configFov);
    assert.equal(actual.angle,measured.projectionAngle);assert.equal(actual.focalX,measured.focalX);assert.equal(actual.focalY,measured.focalY);
  }
});
