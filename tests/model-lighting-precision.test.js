import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {Matrix4} from 'three';
import {nativeModelColors,nativeNormalIntensity} from '../src/model-lighting.js';
const load=name=>JSON.parse(fs.readFileSync(new URL(`../evidence/native/${name}`,import.meta.url)));
const original=load('model-lighting-arithmetic-original-20261026.json'),transformed=load('model-lighting-transformed-original-20261026.json'),bytes=load('model-lighting-byte-boundaries-original-20261026.json'),probes=load('model-lighting-table-probes-original-20261026.json');
const table=fs.readFileSync(new URL('../evidence/reference/keyed-renderer32-lighttable-20261026-a/model-light-table.bin',import.meta.url));
assert.equal(createHash('sha256').update(table).digest('hex'),'a14cbb1a7d77752333687034efa417c2029f7d23f4c72d69609b910438268884');

test('all505 native table bins reproduce the captured original32 lookup',()=>{
  assert.deepEqual(probes.native.nondegenerateTableIndices,Array.from({length:505},(_,i)=>i-252));
  for(let i=0;i<505;i++)assert.equal(nativeNormalIntensity(...probes.inputs[i]),table.readFloatLE((i+4)*4),`signed index${i-252}`);
});
test('normal boundaries and degenerate output match original415580 index selection',()=>{
  let at=0;
  for(const input of original.normalArithmetic.inputs){
    const expected=input.some(Boolean)?table.readFloatLE((original.normalArithmetic.native.nondegenerateTableIndices[at++]+256)*4):0;
    assert.equal(nativeNormalIntensity(...input),expected,`normal ${input}`);
  }
});
for(const fixture of[...original.models,...transformed.models,...bytes.models])test(`original415580 model colors: ${fixture.name}`,()=>{
  const count=fixture.positions.length/3,indices=Array.from({length:count},(_,i)=>i);
  const positions=new Float32Array(fixture.positions),before=positions.slice();
  const result=nativeModelColors(positions,fixture.faces,new Matrix4(),indices,fixture.base);
  const expected=new Float32Array(fixture.native.rgba.flatMap(rgba=>rgba.slice(0,3).map(v=>v/255)));
  assert.deepEqual(result,expected);
  assert.deepEqual(positions,before);
  // Verify display duplication retains the same already-quantized source RGB.
  const duplicated=[0,Math.floor(count/2),0,count-1];
  const selected=nativeModelColors(positions,fixture.faces,new Matrix4(),duplicated,fixture.base);
  assert.deepEqual(selected,new Float32Array(duplicated.flatMap(i=>Array.from(expected.subarray(i*3,i*3+3)))));
});
