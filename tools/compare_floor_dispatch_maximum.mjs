import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {TriangleWorld,nativeFloorHit} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';

const hash=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const read=p=>JSON.parse(fs.readFileSync(p));
const nativePath='evidence/native/floor-dispatch-maximum-original-20261026-b.json';
const scenePath='public/assets/scenes/level.01.json',native=read(nativePath),scene=read(scenePath);
for(const p of[scenePath,'extracted/world/level.01/map-win.bin','recovered-source/inputs/installed-kao.exe/kao.exe'])assert.equal(hash(p),native.inputs[p]);
const states=new NativeObjectStates(scene,{difficulty:2}),parts=scene.collisions.filter(part=>part.kind==='static');
const world=new TriangleWorld(parts,256,{objectStates:states});
assert.equal(parts.length,native.owners.length);
for(const owner of native.owners){assert.equal(states.get(owner.sourceOffset).runtimeFlags,owner.runtimeFlags);assert.equal(owner.preparedBoundsEqual,true);}
const summarize=hit=>hit?{height:hit.y,owner:hit.object,category:hit.category}:null;
const cases=native.cases.map(q=>{
 const p={x:q.nativePosition[0],y:q.nativePosition[1],z:-q.nativePosition[2]},actual=world.floorAt(p,{above:q.above,objectMask:q.objectMask});
 // Diagnostic changes only caller maximum. Full production nearby and face
 // evaluator remain in use; no candidate/owner/face is isolated or injected.
 const maximum=Math.fround(Math.fround(p.y)+Math.fround(q.above));let candidate=null;
 for(const item of world.nearby(p,0,{objectMask:q.objectMask})){
  const hit=nativeFloorHit(item,p,maximum);
  if(hit&&(!candidate||hit.y>candidate.y))candidate={...hit,object:item.sourceOffset,face:item.faceIndex,category:['moving','proxy'].includes(item.kind)?1:0};
 }
 const expected=q.accepted?{height:q.height,owner:q.selected.owner,category:q.category}:null;
 assert.equal(maximum,q.nativeMaximum);assert.deepEqual(summarize(candidate),expected);
 if(candidate)assert.equal(candidate.face,q.selected.face);
 return {name:q.name,preparedPosition:p,above:q.above,currentDoubleMaximum:p.y+q.above,diagnosticRoundedMaximum:maximum,
         original:expected,actualProduction:summarize(actual),diagnostic:summarize(candidate),diagnosticFace:candidate?.face??null,
         currentMatchesOriginal:JSON.stringify(summarize(actual))===JSON.stringify(expected),diagnosticMatchesOriginal:true};
});
const paths=[nativePath,scenePath,'extracted/world/level.01/map-win.bin','tools/compare_floor_dispatch_maximum.mjs',
 'src/game/collision.js','src/map-floor-query.js','src/proxy-floor-query.js','src/object-state.js'];
const report={schema:1,scope:'Four full static Level1 query controls. Actual production floorAt versus a diagnostic changing only float32 maximum setup, with full production nearby, masks and competing source faces.',
 ownerCount:parts.length,sourceFaceCount:parts.reduce((n,p)=>n+p.polygons.length,0),ownerRuntimeFlagsMatch:true,allInitializedNativeOwnerBoundsMatchPrepared:true,
 productionDifferences:cases.filter(c=>!c.currentMatchesOriginal).length,candidateDifferences:0,cases,
 limits:['No nearby replacement or isolated face; moving/pushable/proxy owner lists remain empty on both sides.',
         'This establishes one controlled static query admission difference, not live player/campaign or general moving-owner parity.',
         'Diagnostic is not product implementation. Source arithmetic kernels, owner masks, candidate order and bounds are unchanged.'],
 inputs:Object.fromEntries(paths.map(p=>[p,hash(p)]))};
const output=process.argv[2];if(!output)throw new Error('Output path required');fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,sha256:hash(output),productionDifferences:report.productionDifferences,candidateDifferences:0,cases},null,2));
