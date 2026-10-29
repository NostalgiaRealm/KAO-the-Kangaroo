import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {Vector3} from 'three';
import {TriangleWorld} from '../src/game/collision.js';
import {nativePlayerCollision,nativePlayerSeparationDirection} from '../src/game/native-player-collision.js';
import {nativeSphereQuery} from '../src/game/native-camera-collision.js';
const f=Math.fround,hash=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const read=p=>JSON.parse(fs.readFileSync(p)),clean=n=>n===0?0:n,arr=p=>[p.x,p.y,p.z].map(clean);
const reflect=p=>[p[0],p[1],-p[2]].map(clean),point=p=>({x:p[0],y:p[1],z:p[2]});
const np='evidence/native/player-perimeter-original-20261026.json',ip='evidence/native/player-perimeter-probe-inputs-20261026.json';
const original=read(np),intake=read(ip),scenePath='public/assets/scenes/level.01.json';
for(const p of[scenePath,'extracted/world/level.01/map-win.bin','recovered-source/inputs/installed-kao.exe/kao.exe',ip])assert.equal(hash(p),original.inputs[p]);
const world=new TriangleWorld(read(scenePath).collisions.filter(p=>p.kind==='static'));
const cases=original.cases.map(c=>{
 const input=intake.cases.find(q=>q.name===c.name),item=world.triangles.find(t=>t.sourceOffset===c.sourceOffset&&t.faceIndex===c.faceIndex),isolated={nearby:()=>[item]};
 const current=point(input.preparedCurrent),prior=point(input.preparedPrevious),center=new Vector3(current.x,f(current.y+60),current.z);
 assert.equal(nativeSphereQuery(isolated,center,65,{objectMask:9}).length,1);
 const result=nativePlayerCollision(isolated,current,prior);
 const actual={success:result.success,offset:arr(result.offset),contacts:result.contacts.map(q=>({direction:q.direction?arr(q.direction):null,mode:q.mode}))};
 const expected={success:c.native.success,offset:reflect(c.native.offset),contacts:c.native.contacts.map(q=>({direction:q.direction?reflect(q.direction):null,mode:q.mode}))};
 const calls=c.calls.filter(q=>q.function==='00422fd0').map(q=>{
  // Compare the direct branch independently using its exact captured input,
  // in native coordinates and native order, before any prepared conversion.
  const normal=new Vector3(...q.plane.slice(0,3)),nativeItem={normal,planeDistance:q.plane[3],type:q.twoSided?0x80:0};
  const currentBranch=nativePlayerSeparationDirection(nativeItem,{all:q.polygon.map(point)},point(q.origin));
  return {sourcePolygon:q.polygon,originalDirection:q.output,currentDirectionOnExactNativeInputs:arr(currentBranch),
    exact:arr(currentBranch).every((n,i)=>n===q.output[i]),perimeterBranch:q.perimeterBranch};
 });
 return {name:c.name,sourceOffset:c.sourceOffset,faceIndex:c.faceIndex,actual,original:expected,
  exact:JSON.stringify(actual)===JSON.stringify(expected),maximumOffsetDifference:Math.max(...actual.offset.map((n,i)=>Math.abs(n-expected.offset[i]))),directionCalls:calls};
});
const paths=[np,ip,scenePath,'extracted/world/level.01/map-win.bin','tools/compare_player_perimeter.mjs','src/game/collision.js','src/game/native-player-collision.js','src/game/native-camera-collision.js'];
const report={schema:1,scope:'Eight retained original423820 supplied-face results versus unchanged production solver, plus exact native-input direct422fd0 replay. No product changes or native reruns.',
 cases,caseCount:cases.length,exactCases:cases.filter(c=>c.exact).length,differentCases:cases.filter(c=>!c.exact).length,
 directDirectionDifferences:cases.flatMap(c=>c.directionCalls).filter(c=>!c.exact).length,
 maxOffsetDifference:Math.max(...cases.map(c=>c.maximumOffsetDifference)),
 limits:['Single isolated already-admitted source face per query; not full-world broadphase, competing contacts or a live player trace.','Original callbacks only captured direction/mode; side effects are outside scope.'],
 inputs:Object.fromEntries(paths.map(p=>[p,hash(p)]))};
const out=process.argv[2];assert(out);fs.writeFileSync(out,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({out,sha256:hash(out),exactCases:report.exactCases,differentCases:report.differentCases,directDirectionDifferences:report.directDirectionDifferences,maxOffsetDifference:report.maxOffsetDifference,cases:cases.map(c=>({name:c.name,exact:c.exact,delta:c.maximumOffsetDifference}))},null,2));
