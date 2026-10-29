import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {compareSliding} from '../tools/compare_sliding.mjs';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/sliding-emulated.json',import.meta.url)));
test('ice/steep modes match155 original x86 control/motion fixtures and216 mode-selection boundaries',()=>{
 assert.equal(fixture.binarySha256,'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754');
 const r=compareSliding(fixture);assert.equal(r.comparedControlCases,155);assert.equal(r.controlExact,155);
 assert.equal(r.maxFloatError,0);assert.equal(r.maxAngleError,0);assert.equal(r.selectionCases,216);assert.deepEqual(r.selectionMismatches,[]);
});
