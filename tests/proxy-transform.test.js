import test from 'node:test';import assert from 'node:assert/strict';import * as THREE from'three';
import{nativeProxyEuler,applyNativeProxyRotation}from'../src/proxy-transform.js';import{NativeProxyCollision}from'../src/proxy-collision.js';import{compareProxyTransforms}from'../tools/compare_proxy_transform.mjs';
test('every shipped proxy matrix agrees with original type6 transform within declared PC24/table tolerance',()=>{const report=compareProxyTransforms();assert.equal(report.cases,2028);assert.deepEqual(report.errors,[]);assert.ok(report.maxNormalized<2.1e-7);assert.equal(report.tolerance,5e-7);});
test('proxy type6 maps rawZ,Y,X to reflected XYZ Euler and quantizes unsigned angles',()=>{
 assert.deepEqual(nativeProxyEuler([7,16391,-1]),{x:-65528*Math.PI/32768,y:-16384*Math.PI/32768,z:0,order:'XYZ'});
 const mesh=new THREE.Object3D();applyNativeProxyRotation(mesh,[16384,0,0]);mesh.updateMatrixWorld();const x=new THREE.Vector3(1,0,0).applyMatrix4(mesh.matrixWorld);assert.ok(Math.abs(x.x)<1e-15);assert.ok(Math.abs(x.y-1)<1e-15);assert.equal(x.z,0);
 applyNativeProxyRotation(mesh,[0,0,16384]);mesh.updateMatrixWorld();const y=new THREE.Vector3(0,1,0).applyMatrix4(mesh.matrixWorld);assert.ok(Math.abs(y.y)<1e-15);assert.ok(Math.abs(y.z+1)<1e-15);
});
test('proxy render placement and collision receive the same corrected matrixWorld',()=>{
 const mesh=new THREE.Object3D(),position=[124.5,-2,320],scale=.3022,source=[2,3,5,-7,11,13,17,-19,23];mesh.position.fromArray(position);mesh.scale.setScalar(scale);applyNativeProxyRotation(mesh,[60001,12017,24007]);mesh.updateMatrixWorld(true);
 const collider=new NativeProxyCollision({mesh:{sourcePositions:source},facesRaw:[[0,0,1,0,2,0,0]]},{name:'fixture',sourceOffset:1,flags:7});collider.update(source,mesh.matrixWorld);
 for(let i=0;i<3;i++){const world=new THREE.Vector3(...source.slice(i*3,i*3+3)).applyMatrix4(mesh.matrixWorld).toArray().map(Math.fround);assert.deepEqual([...collider.part.positions.slice(i*3,i*3+3)],world);}
 assert.deepEqual(collider.part.indices,[0,1,2]);
});
