import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {TriangleWorld,nativeFloorHit} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';

// Read-only supplied-content diagnostic. No native execution, scene runtime,
// candidate injection or product writes. Keep source admission and tie order
// distinct: sorted results are a source-order comparison, not native capture.
const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const f=Math.fround,objectMask=9,maxQueriesPerScene=4096;
const output=process.argv[2];if(!output)throw new Error('New output path required');
if(fs.existsSync(output))throw new Error(`Refusing to replace ${output}`);
const walk=dir=>fs.readdirSync(dir,{withFileTypes:true}).flatMap(e=>e.isDirectory()?walk(path.join(dir,e.name)):e.name.endsWith('.json')?[path.join(dir,e.name)]:[]);
const scenePaths=walk('public/assets/scenes').sort();
const sourcePaths=['src/game/collision.js','src/map-floor-query.js','src/proxy-floor-query.js','src/object-state.js','tools/review_static_floor_tie_order.mjs',
 'recovered-source/modules/installed-kao.exe/attempt-0003/export/assembly/00444d60.asm',
 'recovered-source/modules/installed-kao.exe/attempt-0003/export/assembly/00444e90.asm'];
const inputs=Object.fromEntries([...sourcePaths,...scenePaths].map(p=>[p,sha(p)]));
const inventory=[],observations=[],differences=[];
const cellCount=vs=>(Math.floor(Math.max(...vs.map(v=>v[0]))/256)-Math.floor(Math.min(...vs.map(v=>v[0]))/256)+1)*
 (Math.floor(Math.max(...vs.map(v=>v[2]))/256)-Math.floor(Math.min(...vs.map(v=>v[2]))/256)+1);
const overlaps=(a,b)=>a.min.x<=b.max.x&&a.max.x>=b.min.x&&a.min.z<=b.max.z&&a.max.z>=b.min.z;
const eligible=(item,states)=>!(states.get(item.sourceOffset).runtimeFlags&(objectMask|0x60))&&!(item.type&0x4000)&&
 (item.normal.y>1e-5||Boolean(item.type&0x80)&&item.normal.y< -1e-5);
for(const file of scenePaths){
 const scene=JSON.parse(fs.readFileSync(file)),parts=(scene.collisions??[]).filter(p=>p.kind==='static');
 for(let i=1;i<parts.length;i++)assert.ok(parts[i-1].sourceOffset<parts[i].sourceOffset,'prepared owner order must match raw source offsets');
 let triangleCount=0,rawLargeCount=0;
 for(const part of parts)for(let i=0;i<part.indices.length;i+=3){
  triangleCount++;const vs=part.indices.slice(i,i+3).map(j=>part.positions.slice(j*3,j*3+3));
  if(cellCount(vs)>500)rawLargeCount++;
 }
 const inv={scene:file,staticOwners:parts.length,preparedTriangles:triangleCount,rawLargeTriangles:rawLargeCount};inventory.push(inv);
 if(!rawLargeCount)continue;
 const states=new NativeObjectStates(scene,{difficulty:2}),world=new TriangleWorld(parts,256,{objectStates:states});
 const index=new Map(world.triangles.map((t,i)=>[t,i])),largeSet=new Set(world.large);
 const large=world.large.map(i=>world.triangles[i]).filter(t=>eligible(t,states));
 inv.actualLargeTriangles=world.large.length;inv.floorEligibleLargeTriangles=large.length;
 inv.floorEligibleLargeFaces=[...new Set(large.map(t=>`${t.sourceOffset}:${t.faceIndex}`))];
 if(!large.length)continue;
 // Only earlier non-large faces can change an equal-height winner. Include
 // the large source faces themselves plus every earlier eligible face with
 // overlapping XZ bounds, in source order; deduplicate source quad copies.
 const selected=new Map();
 for(const item of world.triangles){
  const i=index.get(item);if(!eligible(item,states))continue;
  if(largeSet.has(i)||large.some(l=>index.get(l)>i&&overlaps(item.box,l.box)))selected.set(`${item.sourceOffset}:${item.faceIndex}`,item);
 }
 const points=new Map();
 for(const item of selected.values()){
  const polygon=item.polygon;
  const add=(label,p)=>{const position={x:f(p.x),y:f(p.y),z:f(p.z)},key=JSON.stringify(position);
   if(!points.has(key))points.set(key,{kind:label,from:{owner:item.sourceOffset,face:item.faceIndex},position});};
  add('centroid',{x:polygon.reduce((s,v)=>s+v.x,0)/polygon.length,y:polygon.reduce((s,v)=>s+v.y,0)/polygon.length,z:polygon.reduce((s,v)=>s+v.z,0)/polygon.length});
  polygon.forEach((a,i)=>{const b=polygon[(i+1)%polygon.length];add('edge-midpoint',{x:(a.x+b.x)/2,y:(a.y+b.y)/2,z:(a.z+b.z)/2});add('vertex',a);});
 }
 const record={scene:file,selectedSourceFaces:selected.size,uniqueControlledPoints:points.size,cap:maxQueriesPerScene,queries:0,
  tieQueries:0,distinctFaceTieQueries:0,crossOwnerTieQueries:0,duplicateQuadTieQueries:0,largeNonLargeTieQueries:0,
  sourceOrderWinnerDifferences:0,productionSummaryMismatches:0,sampleTies:[],differences:[]};
 for(const point of points.values()){
  if(record.queries>=maxQueriesPerScene)break;record.queries++;
  const p=point.position,above=100,maximum=f(f(p.y)+f(above));
  const candidates=world.nearby(p,0,{objectMask});
  const hits=candidates.map(item=>({item,hit:nativeFloorHit(item,p,maximum)})).filter(x=>x.hit);
  const choose=rows=>rows.reduce((best,row)=>!best||row.hit.y>best.hit.y?row:best,null);
  const browser=choose(hits),ordered=choose([...hits].sort((a,b)=>index.get(a.item)-index.get(b.item)));
  const describe=row=>row?{owner:row.item.sourceOffset,face:row.item.faceIndex,triangle:index.get(row.item),height:row.hit.y,large:largeSet.has(index.get(row.item))}:null;
  const actual=world.floorAt(p,{above,objectMask});
  const sameSummary=(!actual&&!browser)||actual&&browser&&actual.object===browser.item.sourceOffset&&actual.y===browser.hit.y;
  if(!sameSummary)record.productionSummaryMismatches++;
  if(!browser)continue;
  const tied=hits.filter(row=>row.hit.y===browser.hit.y),faces=new Set(tied.map(row=>`${row.item.sourceOffset}:${row.item.faceIndex}`)),owners=new Set(tied.map(row=>row.item.sourceOffset));
  if(tied.length>1){
   record.tieQueries++;
   if(faces.size>1)record.distinctFaceTieQueries++;else record.duplicateQuadTieQueries++;
   if(owners.size>1)record.crossOwnerTieQueries++;
   if(tied.some(r=>largeSet.has(index.get(r.item)))&&tied.some(r=>!largeSet.has(index.get(r.item))))record.largeNonLargeTieQueries++;
   if(record.sampleTies.length<4)record.sampleTies.push({...point,browser:describe(browser),sourceOrder:describe(ordered),tied:tied.map(describe)});
  }
  if(browser.item.sourceOffset!==ordered.item.sourceOffset||browser.item.faceIndex!==ordered.item.faceIndex){
   record.sourceOrderWinnerDifferences++;const finding={...point,maximum,browser:describe(browser),sourceOrder:describe(ordered),tied:tied.map(describe)};
   if(record.differences.length<4)record.differences.push(finding);
   if(differences.length<4)differences.push({scene:file,...finding});
  }
 }
 record.truncated=points.size>record.queries;observations.push(record);
}
for(const [p,h]of Object.entries(inputs))assert.equal(sha(p),h,`input changed: ${p}`);
const report={schema:1,scope:'Static-only radius0 floor candidate tie-order audit; original strict-higher source owner/face ordering compared using current production face kernels.',
 method:'Inventory all65 prepared scenes. Query only scenes with floor-eligible >500-cell large entries, at float32 source centroids, edge midpoints and vertices of large faces or earlier overlapping source faces. Same production candidates evaluated in browser order and source insertion order. No native execution or runtime.',
 difficulty:2,objectMask,above:100,cellSize:256,maxQueriesPerScene,inventory,observations,differences,
 totals:{scenes:inventory.length,scenesWithLarge:inventory.filter(x=>x.rawLargeTriangles).length,queriedScenes:observations.length,
  queries:observations.reduce((n,x)=>n+x.queries,0),distinctFaceTieQueries:observations.reduce((n,x)=>n+x.distinctFaceTieQueries,0),
  crossOwnerTieQueries:observations.reduce((n,x)=>n+x.crossOwnerTieQueries,0),largeNonLargeTieQueries:observations.reduce((n,x)=>n+x.largeNonLargeTieQueries,0),
  winnerDifferences:observations.reduce((n,x)=>n+x.sourceOrderWinnerDifferences,0),productionSummaryMismatches:observations.reduce((n,x)=>n+x.productionSummaryMismatches,0)},
 limitations:['No native dispatcher is executed. Any observed source-order difference would need owner/mask/admission corroboration before a product proposal.',
  'No moving/pushable/proxy owners, scripts, zone-state changes or live player queries. Menu/movie geometry does not imply a live player floor-query call there.',
  'Negative result covers sampled points and normal difficulty/reset masks, not all geometric intersections or runtime states.',
  'Scenes without large static entries preserve insertion order at radius0 in one cell; this does not establish general broadphase eligibility parity.',
  'Quad triangle duplicates have the same source owner/face and are not reported as differing winning source faces.'],inputs};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,sha256:sha(output),totals:report.totals,scenes:observations.map(({scene,queries,distinctFaceTieQueries,crossOwnerTieQueries,largeNonLargeTieQueries,sourceOrderWinnerDifferences,truncated})=>({scene,queries,distinctFaceTieQueries,crossOwnerTieQueries,largeNonLargeTieQueries,sourceOrderWinnerDifferences,truncated})),differences},null,2));
