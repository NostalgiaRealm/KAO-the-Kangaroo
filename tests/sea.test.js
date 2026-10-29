import test from'node:test';
import assert from'node:assert/strict';
import{readFileSync}from'node:fs';
import{nativeSeaDescriptor,nativeSeaGrid,nativeSeaQuads,nativeSeaWave}from'../src/game/sea.js';
import{nativeSeaHeight}from'../src/game/fall-recovery.js';
const fixture=JSON.parse(readFileSync(new URL('../evidence/native/sea-emulated.json',import.meta.url)));
test('Original sea grids retain every PC24 position and packed edge alpha',()=>{
 for(const c of fixture.cases){const grid=nativeSeaGrid(c);assert.deepEqual(grid,{columns:c.native.columns,rows:c.native.rows,vertices:c.native.vertices},c.name);}
});
test('Original sea draw order, wrapped per-quad UVs, alpha rejection and wave match',()=>{
 for(const c of fixture.cases){const grid=nativeSeaGrid(c);assert.deepEqual(nativeSeaQuads(grid,c),c.native.quads,c.name);
  if(c.native.matrices.length){assert.equal(nativeSeaWave(c.tick??0),c.native.matrices[0][13],c.name);assert.deepEqual(c.native.states,[[5,2],[3,42],[1,0],[2,5]]);}
 }
});
test('All600 original sea queries use strict static point1Y and ignoreXZ, even for sloping grids',()=>{
 for(const c of fixture.cases)for(const q of c.native.queries){const value=nativeSeaHeight(q.position,{enabled:q.enabled,active:q.active,height:c.point1[1],tick:q.tick});assert.equal(value,q.found?q.height:null,`${c.name} ${q.tick}`);}
});
test('Sea defaults and authored sloped endpoints remain distinct from gameplay surface height',()=>{
 const d=nativeSeaDescriptor({'sea.enable':'1','sea.point1':'1, 2, 3','sea.point2':'4, 5, 6'});assert.equal(d.color,0xff3587f4);assert.equal(d.texture,'722');assert.equal(d.alpha,200);assert.equal(d.vTile,Math.fround(.3));assert.deepEqual(d.point2,[4,5,6]);
});
