import fs from 'node:fs';
import assert from 'node:assert/strict';
import {NativePlayer} from '../src/game/player.js';
import {nativeLedgeFace,NativePlayerLedge} from '../src/game/ledge.js';
const read=path=>fs.readFileSync(new URL(path,import.meta.url),'utf8'),face=JSON.parse(read('../evidence/native/ledge-emulated.json')),acquire=JSON.parse(read('../evidence/native/ledge-acquire-emulated.json'));
const model=JSON.parse(read('../public/assets/models/charact/denis.win/output.bin.json')),text=read('../decoded/charact/denis.win/anim3.def'),point=a=>({x:a[0],y:a[1],z:a[2]}),errors=[];
for(const c of face.cases){try{const hit=nativeLedgeFace(c.vertices.map(point),c.type,point(c.query),c.yaw,c.radius,c.maxYawDelta);assert.equal(!!hit,c.native.hit);if(hit){assert.equal(hit.yawUnits,c.native.yawUnits);assert.deepEqual([hit.position.x,hit.position.y,hit.position.z],c.native.position);}}catch(e){errors.push({id:c.id,message:e.message});}}
for(const c of acquire.cases)for(const coordinateZ of [1,-1]){try{
 const p=new NativePlayer(model,text,{coordinateZ,initialAnimation:c.source}),calls=[],xyz=p=>[p.x,p.y,p.z*coordinateZ];
 p.position={x:c.position[0],y:c.position[1],z:c.position[2]*coordinateZ};Object.assign(p,{yawUnits:c.yaw,sourceFrame:c.sourceFrame,targetFrame:0,blendProgress:7,edgeCatchAllowed:c.eligible,descending:c.descending});
 const world={floorAt(position,options){calls.push({kind:'floor',position:xyz(position),mask:options.objectMask,above:options.above});return c.floor==null?null:{y:c.floor};},sphereBlocked(position,radius,options){const index=calls.filter(c=>c.kind==='sphere').length;calls.push({kind:'sphere',position:xyz(position),radius,mask:options.objectMask});return c.blockedSphere===index;}};
 const ledge=new NativePlayerLedge(p,{world,query(world,position,yaw,radius){const q=xyz(position);calls.push({kind:'edge',position:q,yaw,radius,maxYaw:16384,mask:1});if(c.edge===false)return null;const v=q.map((n,i)=>Math.fround(n+c.edgeDelta[i]));return {position:{x:v[0],y:v[1],z:v[2]*coordinateZ},yawUnits:c.edgeYaw,sourceOffset:1,edge:0};}});
 assert.equal(ledge.tryCatch(),c.expected.hit);assert.deepEqual(calls,c.expected.calls);assert.equal(p.yawUnits,c.expected.yaw);assert.deepEqual(xyz(ledge.correction).map(v=>v||0),c.expected.correction.map(v=>v||0));
 assert.equal(p.edgeCatchAllowed,c.expected.eligible);for(const key of ['sourceFrame','targetFrame','blendFrames','blendProgress'])assert.equal(p[key],c.expected[key]);assert.equal(p.animation,c.expected.hit?'catch':c.source);
}catch(e){errors.push({id:c.id,coordinateZ,message:e.message});}}
const report={binarySha256:face.binarySha256,gameplayFpcw:'007f',faceCases:face.cases.length,acquisitionCases:acquire.cases.length,coordinateVariants:2,mismatches:errors,scope:acquire.scope};
fs.writeFileSync(new URL('../evidence/native/ledge-comparison.json',import.meta.url),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));if(errors.length)process.exitCode=1;
