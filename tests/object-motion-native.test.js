import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {sampleTrackPosition} from '../src/object-motion.js';

for(const {level,cases,objects,label} of [
  {level:11,cases:255,objects:17,label:'moving stones'},
  {level:12,cases:231,objects:11,label:'lifts/boats'},
]){
const bytes=fs.readFileSync(new URL(`../public/assets/scenes/level.${level}.json`,import.meta.url));
const data=JSON.parse(bytes);
const fixture=JSON.parse(fs.readFileSync(new URL(`../evidence/native/level${level}-motion-sampler.json`,import.meta.url)));
test(`${cases} native Level${level} ${label} samples retain PC24 arithmetic and Hermite accumulation order`,()=>{
  assert.equal(createHash('sha256').update(bytes).digest('hex'),fixture.sceneSha256);
  assert.equal(fixture.fpcw,'007f');assert.equal(fixture.cases.length,cases);
  const seen=new Set();
  for(const c of fixture.cases){
    const object=data.motionObjects.find(o=>o.name===c.object);assert.ok(object);
    const track=object.tracks[c.track];seen.add(c.object);
    assert.deepEqual(sampleTrackPosition(track,c.frame,c.quarter),c.native,`${c.object}:${c.frame}:${c.quarter}`);
  }
  assert.equal(seen.size,objects);
});
}
