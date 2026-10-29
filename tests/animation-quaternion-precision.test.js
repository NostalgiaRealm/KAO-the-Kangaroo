import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import crypto from 'node:crypto';
import {keyQuaternion, nativeSlerp} from '../src/animation.js';

const path='evidence/native/animation-quaternion-original-20261026.json';
const fixture=JSON.parse(fs.readFileSync(path));
const sha=file=>crypto.createHash('sha256').update(fs.readFileSync(file)).digest('hex');
// Fixtures execute original instructions and use the captured native sine table;
// expected values are independent of the product and diagnostic JS formulas.
test('72 shipped combined-axis packed keys match original 410590 exactly',()=>{
  assert.equal(fixture.fpcw,'007f');assert.equal(fixture.keyCases.length,72);
  for(const file of fixture.inputs.filter(f=>f.path.startsWith('public/assets/')||f.path==='evidence/reference/native-sine-table.bin'))assert.equal(sha(file.path),file.sha256);
  for(const [i,row]of fixture.keyCases.entries()){
    const before=structuredClone(row.key),result=keyQuaternion(row.key);
    result.forEach((v,k)=>assert.ok(v===row.native[k],`key ${i} component ${k}: ${v} != ${row.native[k]}`));
    assert.deepEqual(row.key,before);
  }
});

test('195 equal-input shortest-path and normalization cases match original 498400 exactly',()=>{
  assert.equal(fixture.slerpCases.length,195);
  for(const [i,row]of fixture.slerpCases.entries()){
    const before=structuredClone([row.a,row.b]),result=nativeSlerp(row.a,row.b,row.t);
    result.forEach((v,k)=>assert.ok(v===row.native[k],`SLERP ${i} component ${k}: ${v} != ${row.native[k]}`));
    assert.deepEqual([row.a,row.b],before);
  }
});
