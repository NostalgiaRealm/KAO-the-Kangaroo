import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {nativeExplosionTextureKey,EXPLOSION_TEXTURES} from '../src/explosion-particle-visuals.js';
import {nativeParticleGroupBounds} from '../src/particle-visibility.js';
const read=p=>fs.readFileSync(new URL(p,import.meta.url),'utf8');
//485a0f-485a47: Flags select explode2.
test('class 30 flashes with nonzero Flags use explode2',()=>{
  assert.equal(EXPLOSION_TEXTURES[nativeExplosionTextureKey(30,1)],'/assets/images/particle/explode2.bmp.png');
  assert.equal(EXPLOSION_TEXTURES[nativeExplosionTextureKey(30,0)],'/assets/images/particle/explode1.bmp.png');
  assert.equal(EXPLOSION_TEXTURES[nativeExplosionTextureKey(19,1)],'/assets/images/particle/smoke.bmp.png');
});
test('published renderer boxes take precedence over accumulated boxes',()=>{
  const groups=new Map([[1,{id:1,bounds:{min:[-9,-9,-9],max:[9,9,9]},renderBounds:{min:[0,0,0],max:[1,1,1]}}]]);
  assert.deepEqual(nativeParticleGroupBounds({groups},{id:1,classId:1}),{min:[0,0,0],max:[1,1,1]});
});
test('trail boxes follow position, snow publishes extended boxes, fuse/lavaspark/star constants',()=>{
  const b=read('../src/game/ballistic-hazards.js'),w=read('../src/game/weather.js'),fl=read('../src/game/flame-hazards.js');
  assert.match(b,/group\.bounds=\{min:r\.position\.map\(v=>f\(v-256\)\),max:r\.position\.map\(v=>f\(v\+256\)\)\};\n  if\(group\.dying/);
  assert.match(b,/'engine\/lavaspark',r\.min,512,1204\)/);assert.match(b,/index>3\?2:2\+index/);
  assert.match(w,/group\.renderBounds=\{min:group\.bounds\.min/);assert.match(w,/if\(r\.classId===1\)group\.renderBounds=\{min:r\.min/);
  assert.match(fl,/startSound\(group,'engine\/lont',r\.min,0,512\)/);
});
