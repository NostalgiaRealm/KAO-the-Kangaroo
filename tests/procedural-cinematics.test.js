import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {distortWaterRGBA} from '../src/procedural-texture.js';

// Separate coverage for the shipped intro/outro descriptors identified by the
// owner audit. Expected indices come from unmodified004946d0 at exact phases.
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/procedural-water-cinematics-exact-phase-20261026.json',import.meta.url)));
for(const fixture of evidence.cases)test(`original cinematic water: ${fixture.name}, exact phase ${fixture.tick}`,()=>{
  const raw=fs.readFileSync(new URL(`../extracted/world/textures/8bit/${fixture.name}.pt`,import.meta.url));
  assert.equal(createHash('sha256').update(raw).digest('hex'),fixture.sourceDescriptorSha256);
  const indexed=Buffer.from(fixture.sourceBase64,'base64'),expected=Buffer.from(fixture.nativeBase64,'base64');
  const source=new Uint8Array(indexed.length*4),wanted=new Uint8Array(expected.length*4);
  for(let i=0;i<indexed.length;i++){
    source.set([indexed[i],indexed[i]^255,73,255],i*4);
    wanted.set([expected[i],expected[i]^255,73,255],i*4);
  }
  const before=source.slice();
  assert.deepEqual(distortWaterRGBA(source,new Uint8Array(source.length),fixture.descriptor,fixture.tick,{exactPhase:true}),wanted);
  assert.deepEqual(source,before);
});
