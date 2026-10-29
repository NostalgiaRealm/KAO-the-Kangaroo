import test from 'node:test';
import assert from 'node:assert/strict';
import {OriginalScene} from '../src/scene.js';

test('ordinary model loading reports an unmapped original texture instead of rendering a white mesh',async()=>{
  let loads=0;
  const source='bonus/unmapped/output.bin',url='models/unmapped.json';
  const owner={manifest:{models:{[source]:{url,texture:null}}},models:new Map([[url,Promise.resolve({texture:null})]]),texture:async()=>{loads++;}};
  await assert.rejects(OriginalScene.prototype.model.call(owner,source),/Missing original texture mapping for model: bonus\/unmapped\/output.bin/);
  assert.equal(loads,0);
});

test('explicit native texture substitutions resolve before missing-texture validation',async()=>{
  const source='world/movies/shot/obj-0.bin',url='models/object.json',stop=new Error('mapping resolved');let selected;
  const owner={manifest:{models:{[source]:{url,texture:null}}},models:new Map([[url,Promise.resolve({texture:null})]]),texture:async path=>{selected=path;throw stop;}};
  await assert.rejects(OriginalScene.prototype.model.call(owner,source,null,'images/native.bmp.png'),error=>error===stop);
  assert.equal(selected,'images/native.bmp.png');
});
