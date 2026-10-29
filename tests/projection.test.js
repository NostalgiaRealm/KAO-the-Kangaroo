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
test('filled portrait (menu) keeps the reference vertical framing and crops the sides',()=>{
  const ref=new PerspectiveCamera(),fill=new PerspectiveCamera(),plain=new PerspectiveCamera(),wide=new PerspectiveCamera(),wideFill=new PerspectiveCamera();
  applyNativeProjection(ref,45,4/3);applyNativeProjection(fill,45,9/19.5,{fill:true});applyNativeProjection(plain,45,9/19.5);applyNativeProjection(wide,45,16/9);applyNativeProjection(wideFill,45,16/9,{fill:true});
  for(const c of [ref,fill,plain,wide,wideFill])c.updateMatrixWorld();
  const n=nativeProjection(45),bottom=new Vector3(0,-100/n.scaleY,-100),top=new Vector3(0,100/n.scaleY,-100),side=new Vector3(100/n.scaleX,0,-100);
  for(const c of [ref,fill]){assert.ok(Math.abs(bottom.clone().project(c).y+1)<1e-9);assert.ok(Math.abs(top.clone().project(c).y-1)<1e-9);}
  assert.ok(bottom.clone().project(plain).y>-1,'the ordinary portrait projection shows below the reference frame');
  assert.ok(side.clone().project(fill).x>1,'the filled portrait crops the sides');
  assert.ok(Math.abs(side.clone().project(ref).x-1)<1e-9);
  // Widescreen already keeps the vertical framing, so fill changes nothing there.
  assert.deepEqual([...wideFill.projectionMatrix.elements],[...wide.projectionMatrix.elements]);
  assert.ok(Math.abs(fill.projectionMatrix.elements[0]*(9/19.5)-fill.projectionMatrix.elements[5])<1e-9,'square pixels');
});
