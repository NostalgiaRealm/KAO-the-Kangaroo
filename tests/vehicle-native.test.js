import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeVehicleMotion} from '../src/game/vehicles.js';

const fixtures=JSON.parse(fs.readFileSync(new URL('../evidence/native/vehicle-motion-emulated.json',import.meta.url)));
const axes=['x','y','z'];
function model(c){const m=new NativeVehicleMotion(c.profile,c.definition,c.initial.yaw);m.restore({...c.initial,velocity:Object.fromEntries(axes.map((k,i)=>[k,c.initial.velocity[i]])),control:{}});return m;}
function near(actual,expected,tolerance,message){assert.ok(Math.abs(actual-expected)<=tolerance,`${message}: ${actual} vs ${expected}`);}
function angles(a,b,id){for(const key of ['yaw','roll','pitch'])assert.equal((a[key]-b[key])&65535,0,`${id} ${key}`);}

test('native vehicle fixtures execute original kernels for all shipped vehicle difficulty profiles',()=>{
 assert.equal(fixtures.binarySha256,'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754');
 assert.equal(fixtures.cases.length,126);assert.equal(fixtures.sequences.length,18);
 assert.equal(new Set(fixtures.sequences.map(x=>x.name)).size,6);
 assert.equal(fixtures.fpuControlWord,'0x007f');
 assert.match(fixtures.trigInitializationControlWord,/0x027f/);
});

test('vehicle single-step control and displacement match independent native x86 fixtures',()=>{
 for(const c of fixtures.cases){
  const m=model(c);m.advanceControls(c.control);
  for(const key of ['strafe','bank'])near(m[key],c.nativeAfterControl[key],0,`${c.id} ${key}`);
  for(const[i,key]of axes.entries())near(m.velocity[key],c.nativeAfterControl.velocity[i],0,`${c.id} control ${key}`);
  angles(m,c.nativeAfterControl,c.id);
  const delta=m.displacement(c.movement);angles(m,c.nativeAfterMovement,c.id);
  for(const[i,key]of axes.entries()){
   near(m.velocity[key],c.nativeAfterMovement.velocity[i],0,`${c.id} velocity ${key}`);
   near(delta[key],c.nativeAfterMovement.position[i],0,`${c.id} delta ${key}`);
  }
 }
});

test('vehicle four-tick controls remain exact across original-instruction fixtures for9216 native movement samples',()=>{
 for(const c of fixtures.sequences){
  const m=model(c),position=[...c.initial.position];assert.equal(c.samples.length,512);
  for(const r of c.samples){
   m.yaw=(m.yaw+r.externalYawDelta)&65535;const delta=m.displacement(r.movement);
   for(const[i,k]of axes.entries())position[i]=Math.fround(position[i]+delta[k]);
   if(!(r.tick&3))m.advanceControls(r.control);
   angles(m,r.native,`${c.id}:${r.tick}`);
   assert.equal(m.strafe,r.native.strafe);assert.equal(m.bank,r.native.bank);
   for(const[i,k]of axes.entries()){
    near(position[i],r.native.position[i],0,`${c.id}:${r.tick} position ${k}`);
    near(m.velocity[k],r.native.velocity[i],0,`${c.id}:${r.tick} velocity ${k}`);
   }
  }
 }
});
