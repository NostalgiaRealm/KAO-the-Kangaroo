import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';import {NativePlayerLedge} from '../src/game/ledge.js';
const read=path=>fs.readFileSync(new URL(path,import.meta.url),'utf8');
const fixture=JSON.parse(read('../evidence/native/ledge-acquire-emulated.json'));
const model=JSON.parse(read('../public/assets/models/charact/denis.win/output.bin.json')),text=read('../decoded/charact/denis.win/anim3.def');
test('original catch gating, query parameters, transition and shipped root alignment match at007f',()=>{
 for(const c of fixture.cases)for(const coordinateZ of [1,-1]){
  const p=new NativePlayer(model,text,{coordinateZ,initialAnimation:c.source}),calls=[];
  p.position={x:c.position[0],y:c.position[1],z:c.position[2]*coordinateZ};p.yawUnits=c.yaw;p.sourceFrame=c.sourceFrame;p.targetFrame=0;p.blendProgress=7;p.edgeCatchAllowed=c.eligible;p.descending=c.descending;
  const xyz=point=>[point.x,point.y,point.z*coordinateZ];
  const world={floorAt(position,options){calls.push({kind:'floor',position:xyz(position),mask:options.objectMask,above:options.above});return c.floor==null?null:{y:c.floor};},
   sphereBlocked(position,radius,options){const index=calls.filter(c=>c.kind==='sphere').length;calls.push({kind:'sphere',position:xyz(position),radius,mask:options.objectMask});return c.blockedSphere===index;}};
  const ledge=new NativePlayerLedge(p,{world,query(world,position,yaw,radius){const q=xyz(position);calls.push({kind:'edge',position:q,yaw,radius,maxYaw:16384,mask:1});if(c.edge===false)return null;const v=q.map((n,i)=>Math.fround(n+c.edgeDelta[i]));return {position:{x:v[0],y:v[1],z:v[2]*coordinateZ},yawUnits:c.edgeYaw,sourceOffset:1,edge:0};}});
  assert.equal(ledge.tryCatch(),c.expected.hit,c.id);assert.deepEqual(calls,c.expected.calls,c.id);assert.equal(p.yawUnits,c.expected.yaw,c.id);
  assert.deepEqual(xyz(ledge.correction).map(v=>v||0),c.expected.correction.map(v=>v||0),c.id);assert.equal(p.edgeCatchAllowed,c.expected.eligible,c.id);
  assert.equal(p.sourceFrame,c.expected.sourceFrame,c.id);assert.equal(p.targetFrame,c.expected.targetFrame,c.id);assert.equal(p.blendFrames,c.expected.blendFrames,c.id);assert.equal(p.blendProgress,c.expected.blendProgress,c.id);
  assert.equal(p.animation,c.expected.hit?'catch':c.source,c.id);
 }
});
