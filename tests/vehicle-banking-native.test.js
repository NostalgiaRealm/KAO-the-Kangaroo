import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeVehicleMotion} from '../src/game/vehicles.js';

const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/vehicle-banking-emulated.json',import.meta.url)));
const model=c=>{const m=new NativeVehicleMotion(c.profile,c.definition,c.initial.yaw);m.pitch=c.initial.pitch;return m;};
const normal=a=>({x:a[0],y:a[1],z:a[2]});

test('banking oracle executes original 00469c50 with measured gameplay and startup precision',()=>{
 assert.equal(fixture.binarySha256,'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754');
 assert.equal(fixture.kernel,'00469c50');assert.equal(fixture.fpuControlWord,'0x007f');
 assert.equal(fixture.trigInitializationControlWord,'0x027f');
 assert.equal(fixture.cases.length,2653);assert.equal(fixture.sequences.length,18);
 assert.equal(new Set(fixture.sequences.map(c=>c.name)).size,6);
});

test('all shipped negative banking settings match 2592 independent native cases exactly',()=>{
 const cases=fixture.cases.filter(c=>c.id.includes('-shipped-'));assert.equal(cases.length,2592);
 for(const c of cases){const m=model(c);m.banking(normal(c.normal));
  assert.equal(m.pitch,c.native.pitch,c.id);assert.equal(c.native.objectPitch,c.native.pitch,c.id+' attached pitch');
  assert.equal(m.yaw,c.native.yaw,c.id+' retained yaw');}
});

test('cumulative banking follows original pitch exactly for 4608 consecutive updates',()=>{
 let count=0;
 for(const c of fixture.sequences){const m=model(c);
  for(const r of c.samples){m.yaw=r.yaw;m.banking(normal(r.normal));
   assert.equal(m.pitch,r.native.pitch,c.id+':'+r.tick);count++;}}
 assert.equal(count,4608);
});

test('zero banking and missing object clear original player pitch without changing object pitch',()=>{
 const cases=fixture.cases.filter(c=>c.nullObject||c.definition.banking===0);assert.equal(cases.length,13);
 for(const c of cases){assert.equal(c.native.pitch,0,c.id);assert.equal(c.native.objectPitch,0x3456,c.id);
  if(!c.nullObject){const m=model(c);m.banking(normal(c.normal));assert.equal(m.pitch,0,c.id);}}
});

test('explicitly synthetic positive banking preserves original PC24 rounding',()=>{
 const cases=fixture.cases.filter(c=>c.definition.banking>0);assert.equal(cases.length,48);
 for(const c of cases){const m=model(c);m.banking(normal(c.normal));assert.equal(m.pitch,c.native.pitch,c.id);}
 const boundary=cases.find(c=>c.id==='aligator-1-synthetic-0.1-2');
 assert.equal(boundary.native.pitch,11110);
 assert.equal(fixture.fpuSensitivityDifferences.find(c=>c.id===boundary.id).native027f.pitch,11109);
});
