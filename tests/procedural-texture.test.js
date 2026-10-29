import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import { distortWaterRGBA } from '../src/procedural-texture.js';
const descriptor={mode:1,width:16,height:16,amplitude:[0,0],frequency:[1,1],speed:100,scroll:[0,0]};
const source=new Uint8Array(16*16*4);
for(let i=0;i<256;i++) source.set([i,i^255,73,255],i*4);
test('zero-amplitude stationary water retains every pixel and channel',()=>{
  assert.deepEqual(distortWaterRGBA(source,new Uint8Array(source.length),descriptor,12345),source);
});
test('native negative scrolling wraps pixels and holds for eight ticks',()=>{
  const p={...descriptor,scroll:[-1,0]};
  const a=distortWaterRGBA(source,new Uint8Array(source.length),p,8);
  const b=distortWaterRGBA(source,new Uint8Array(source.length),p,15);
  assert.deepEqual(a,b);assert.equal(a[0],15);assert.equal(a[4],0);
  assert.deepEqual(distortWaterRGBA(source,new Uint8Array(source.length),p,65536),source);
});
test('both native sine axes distort independently while preserving source',()=>{
  const p={...descriptor,speed:0,amplitude:[3,2]};
  const out=distortWaterRGBA(source,new Uint8Array(source.length),p,0);
  // Original PC24 multiplies the near-unit sine before integer truncation:
  // the amplitude products round to 2 and 3 (the former double-only test erred).
  assert.equal(out[(4*16+4)*4],6*16+7);
  assert.equal(source[(4*16+4)*4],4*16+4);
  assert.throws(()=>distortWaterRGBA(source,source,p,0));
});
const original=JSON.parse(fs.readFileSync(new URL('../evidence/native/procedural-water-kernel-20261026.json',import.meta.url)));
for(const fixture of original.cases)test(`original water sample selection: ${fixture.name} tick ${fixture.tick}`,()=>{
  const indexed=Buffer.from(fixture.sourceBase64,'base64'),expected=Buffer.from(fixture.nativeBase64,'base64');
  const rgba=new Uint8Array(indexed.length*4);
  for(let i=0;i<indexed.length;i++)rgba.set([indexed[i],indexed[i]^255,73,255],i*4);
  const output=distortWaterRGBA(rgba,new Uint8Array(rgba.length),fixture.descriptor,fixture.tick);
  for(let i=0;i<expected.length;i++)assert.deepEqual(Array.from(output.subarray(i*4,i*4+4)),[expected[i],expected[i]^255,73,255],`pixel ${i}`);
});
