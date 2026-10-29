import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {TriangleWorld,nativeFloorHit} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const nativePath='evidence/native/static-floor-tie-dispatch-original-20261026.json',scenePath='public/assets/scenes/menu.json';
const native=JSON.parse(fs.readFileSync(nativePath)),scene=JSON.parse(fs.readFileSync(scenePath));
for(const p of[scenePath,'extracted/world/menu/map-win.bin','recovered-source/inputs/installed-kao.exe/kao.exe'])assert.equal(sha(p),native.inputs[p]);
const states=new NativeObjectStates(scene,{difficulty:2}),parts=scene.collisions.filter(p=>p.kind==='static'),world=new TriangleWorld(parts,256,{objectStates:states});
for(const owner of native.owners){assert.equal(states.get(owner.sourceOffset).runtimeFlags,owner.runtimeFlags);assert.equal(owner.preparedBoundsEqual,true);}
const q=native.cases[0],position={x:q.nativePosition[0],y:q.nativePosition[1],z:-q.nativePosition[2]},options={above:q.above,objectMask:q.objectMask};
const current=world.floorAt(position,options),order=new Map(world.triangles.map((item,i)=>[item,i]));
const rows=world.nearby(position,0,options).map(item=>({item,hit:nativeFloorHit(item,position,q.nativeMaximum)})).filter(r=>r.hit);
const choose=rs=>rs.reduce((best,r)=>!best||r.hit.y>best.hit.y?r:best,null);
const browser=choose(rows),source=choose([...rows].sort((a,b)=>order.get(a.item)-order.get(b.item)));
assert.equal(current.object,browser.item.sourceOffset);assert.deepEqual(current.plane,browser.hit.plane);
assert.equal(source.item.sourceOffset,q.selected.owner);assert.equal(source.item.faceIndex,q.selected.face);assert.equal(source.hit.y,q.height);
const expectedPlane=[q.plane[0],q.plane[1],-q.plane[2],q.plane[3]];
assert.deepEqual(source.hit.plane,expectedPlane);assert.equal(source.item.type,q.selectedFaceType);
const original={y:q.height,object:q.selected.owner,category:q.category,normalY:q.plane[1],plane:expectedPlane,normal:{x:expectedPlane[0],y:expectedPlane[1],z:expectedPlane[2]},surfaceFlags:q.selectedFaceType};
const actual=Object.fromEntries(Object.keys(original).map(k=>[k,current[k]]));
const differentFields=Object.keys(original).filter(k=>JSON.stringify(original[k])!==JSON.stringify(actual[k]));
const describe=r=>({owner:r.item.sourceOffset,face:r.item.faceIndex,triangleOrder:order.get(r.item),large:world.large.includes(order.get(r.item)),height:r.hit.y,plane:r.hit.plane,type:r.item.type});
const paths=[nativePath,scenePath,'extracted/world/menu/map-win.bin','tools/compare_static_floor_tie_dispatch.mjs','src/game/collision.js','src/map-floor-query.js','src/object-state.js'];
const report={schema:1,scope:'One native-confirmed full-static menu query; actual production floorAt public fields compared with original result. No new native execution.',
 position,options,staticOwners:parts.length,sourceFaces:parts.reduce((n,p)=>n+p.polygons.length,0),ownerRuntimeFlagsMatch:true,allInitializedNativeOwnerBoundsMatchPrepared:true,
 actualProduction:actual,originalPrepared:original,differentFields,browserWinner:describe(browser),sourceOrderWinner:describe(source),
 winningHeightTies:rows.filter(r=>r.hit.y===browser.hit.y).map(describe),
 limitations:['Normal/plane and surfaceFlags differ; selected owner,category,height and normalY agree. No live shadow/particle/camera/player impact inferred.',
  'Only this original single query is native-confirmed. Other bounded audit points remain source-order diagnostics.',
  'Moving/pushable/proxy lists and scripted zone state remain absent; all47static owners, original callbacks and masks were included in the retained native query.'],
 inputs:Object.fromEntries(paths.map(p=>[p,sha(p)]))};
const output=process.argv[2];if(!output)throw new Error('New output path required');fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,sha256:sha(output),differentFields,actualProduction:actual,originalPrepared:original},null,2));
