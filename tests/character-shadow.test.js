import test from'node:test';import assert from'node:assert/strict';import{readFileSync}from'node:fs';
import{nativeCharacterShadowPositions,nativeCharacterShadowState,nativeCharacterShadowAlpha}from'../src/game/character-shadow.js';
const fixture=JSON.parse(readFileSync(new URL('../evidence/native/character-shadows-emulated.json',import.meta.url)));
test('Original four character shadow projections retainPC24 output and slope rejection',()=>{
 for(const c of fixture.geometry){assert.deepEqual(nativeCharacterShadowPositions(c),c.native.positions,`type${c.type} plane${c.plane}`);
  for(const draw of c.native.draw){const alpha=nativeCharacterShadowAlpha(c.type,c.alpha);assert.equal(draw.kind==='model'?draw.alpha:draw.colors[0]>>>24,alpha);}
 }
});
test('Original render-time floor query gates preserve alpha quantization and rendered-model result',()=>{
 for(const c of fixture.gates){const queries=[],r=nativeCharacterShadowState({...c,position:[12,80,35]},(position,options)=>{queries.push({position,...options});return c.floor?{plane:[0,1,0,0]}:null;});
  assert.deepEqual(queries,c.native.queries);assert.equal(r.effectiveAlpha,c.native.effectiveAlpha);assert.equal(r.renderPass,c.native.renderPass);assert.equal(r.visible,c.native.draw.length>0);
 }
});
