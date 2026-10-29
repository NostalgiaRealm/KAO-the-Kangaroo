/** Geometry-only Bonus09 preparation. Reuses the saved survey, never steps a
 * player, clock, script queue or platform, and never reads a live profile. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {Matrix4, Object3D} from 'three';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {poseModel} from '../src/animation.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {sampleTrackPosition} from '../src/object-motion.js';

const surveyPath='evidence/browser/bonus09-source-survey.json';
const scenePath='public/assets/scenes/bonus.09.json';
const modelPath='public/assets/models/objects/drzewo4/output.bin.json';
const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const survey=JSON.parse(fs.readFileSync(surveyPath));
assert.equal(sha(scenePath),survey.sources[scenePath], 'Scene changed since the existing survey');
const data=JSON.parse(fs.readFileSync(scenePath)), model=JSON.parse(fs.readFileSync(modelPath));
const world=new TriangleWorld(data.collisions,256,{objectStates:new NativeObjectStates(data)});
world.setMotionTransforms(new Map(data.motionObjects.map(m=>{
  const track=m.tracks[0];assert.equal(track.rotationKeys.length,0);
  return [m.id,{flags:m.flags,matrix:new Matrix4().makeTranslation(...sampleTrackPosition(track,0))}];
})));
// Evaluate only the explicit prog_ini integer pose; no elapsed animation or AI.
const initialPoses=new Map(survey.initialRules.flatMap(r=>r.actions).map(a=>{
  assert.equal(a.method,'vplay');assert.equal(a.args[0],0);
  return [a.object.slice(2),a.args[1]];
}));
const posedProxies=[];
for(const p of data.proxies){
  assert.equal(p.model,'DRZEWO4');assert(initialPoses.has(p.name.toLowerCase()));
  const vertices=new Float32Array(model.mesh.sourcePositions.length);
  poseModel(model,model.motions[0],initialPoses.get(p.name.toLowerCase()),vertices);
  const placement=new Object3D();placement.position.fromArray(p.position);placement.scale.setScalar(p.scale);
  applyNativeProxyRotation(placement,p.rotationRaw);placement.updateMatrix();
  const collider=new NativeProxyCollision(model,p);world.updateDynamicPart(collider.update(vertices,placement.matrix));
  posedProxies.push({id:p.sourceOffset,name:p.name,frame:initialPoses.get(p.name.toLowerCase()),bounds:collider.part.bounds});
}
const all=[...world.triangles,...world.dynamic,...[...world.dynamicParts.values()].flatMap(b=>b.items)];
const up=all.filter(t=>!(t.type&0x4000)&&t.normal.y>.99);
const lowTop=up.filter(t=>[t.triangle.a,t.triangle.b,t.triangle.c].every(p=>p.y>=-2&&p.y<=50));
const staticTop=lowTop.filter(t=>t.kind==='static');
const points=t=>[t.triangle.a,t.triangle.b,t.triangle.c].map(p=>[p.x,p.z]);
const cross=(a,b)=>a[0]*b[1]-a[1]*b[0],sub=(a,b)=>a.map((v,i)=>v-b[i]);
const dist=(a,b)=>Math.hypot(...sub(a,b));
const lerp=(a,b,t)=>a.map((v,i)=>v+(b[i]-v)*t);
function inside(p,tri){const ss=tri.map((a,i)=>cross(sub(tri[(i+1)%3],a),sub(p,a)));return ss.every(s=>s>=-1e-8)||ss.every(s=>s<=1e-8);}
function closestEdge(p,a,b){const d=sub(b,a),length=d[0]**2+d[1]**2;return lerp(a,b,length?Math.max(0,Math.min(1,sub(p,a).reduce((s,v,i)=>s+v*d[i],0)/length)):0);}
function closestStatic(p){
  let result={distance:Infinity};
  for(const t of staticTop){const tri=points(t);const candidates=inside(p,tri)?[p]:tri.map((a,i)=>closestEdge(p,a,tri[(i+1)%3]));
    for(const q of candidates){const distance=dist(p,q);if(distance<result.distance)result={distance,pointXZ:q,owner:t.sourceOffset,face:t.faceIndex};}}
  return result;
}
function floor(position){
  const [x,,z]=position,f=world.floorAt({x,y:50,z},{above:0,objectMask:9});
  if(!f)return null;
  const owner=world.objectStates.get(f.object);
  return {owner:f.object,name:owner.name,kind:owner.kind,y:f.y,normalY:f.normalY,material:(f.surfaceFlags&60)>>2,damage:f.objectDamage,lowSurface:f.y>=-2};
}
// Partition each XZ chord at exact projected triangle edges. These are geometric
// support intervals, not a body solver, movement plan or promise of clearance.
function chord(a,b){
  const p=[a[0],a[2]],q=[b[0],b[2]],d=sub(q,p),cuts=[0,1];
  for(const t of up){const tri=points(t);for(let i=0;i<3;i++){
    const v=tri[i],e=sub(tri[(i+1)%3],v),den=cross(d,e);if(Math.abs(den)<1e-12)continue;
    const delta=sub(v,p),u=cross(delta,e)/den,k=cross(delta,d)/den;
    if(u>0&&u<1&&k>=0&&k<=1)cuts.push(u);
  }}
  const sorted=[...new Set(cuts.map(t=>Math.round(t*1e10)/1e10))].sort((a,b)=>a-b),intervals=[];
  for(let i=1;i<sorted.length;i++){
    const lo=sorted[i-1],hi=sorted[i];if(hi-lo<1e-9)continue;
    const mid=lerp(p,q,(lo+hi)/2),f=floor([mid[0],50,mid[1]]),key=f?.lowSurface?`${f.kind}:${f.owner}`:'below-route-or-none';
    const previous=intervals.at(-1);
    if(previous?.key===key)previous.to=hi;else intervals.push({key,from:lo,to:hi,floor:f});
  }
  return {distanceXZ:dist(p,q),intervals:intervals.map(v=>({...v,lengthXZ:(v.to-v.from)*dist(p,q),entryXZ:lerp(p,q,v.from),exitXZ:lerp(p,q,v.to)}))};
}
const coins=data.bonuses.map((coin,index)=>({index,position:coin.position,floor:floor(coin.position),nearestStatic:closestStatic([coin.position[0],coin.position[2]])}));
assert.equal(coins.length,60);assert(data.bonuses.every(p=>p.type===0&&(p.difficulty&2)));
assert(coins.every(c=>c.floor?.lowSurface));
const trapGroups=data.motionObjects.map(m=>{
  const t=m.tracks[0],top=lowTop.filter(p=>p.sourceOffset===m.id),vertices=top.flatMap(p=>points(p));
  const center=sampleTrackPosition(t,0),centerFloor=floor(center);
  return {id:m.id,name:m.name,initialOrigin:center,centerFloor,
    topBoundsXZ:{min:[0,1].map(i=>Math.min(...vertices.map(p=>p[i]))),max:[0,1].map(i=>Math.max(...vertices.map(p=>p[i])))},
    coinIndices:coins.filter(c=>c.floor.owner===m.id).map(c=>c.index),
    nearestStaticFromCenter:closestStatic([center[0],center[2]]),
    trackGeometry:[0,10,20,36].map(frame=>({frame,position:sampleTrackPosition(t,frame),deltaY:sampleTrackPosition(t,frame)[1]-center[1]}))};
}).sort((a,b)=>Number(a.name.slice(4))-Number(b.name.slice(4)));
const groups=[['outer-authored-row',Array.from({length:27},(_,i)=>i)],['middle-authored-row',Array.from({length:17},(_,i)=>27+i)],['inner-authored-row',Array.from({length:10},(_,i)=>44+i)],['central-authored-row',Array.from({length:5},(_,i)=>54+i)]];
const rows=groups.map(([name,indices])=>({name,indices,closedForGeometryInspection:true,
  segments:indices.map((from,i)=>{const to=indices[(i+1)%indices.length];return {from,to,...chord(coins[from].position,coins[to].position)};})}));
const finish=data.zones.find(z=>z.name==='zone_finish'),finishCenter=finish.min.map((v,i)=>(v+finish.max[i])/2);
const connections=[['spawn-to-outer13',data.spawn.position,coins[13].position],['outer13-to-link59',coins[13].position,coins[59].position],['link59-to-outer14',coins[59].position,coins[14].position],['link59-to-middle35',coins[59].position,coins[35].position],['middle38-to-inner47',coins[38].position,coins[47].position],['inner52-to-central58',coins[52].position,coins[58].position],['outer21-to-finish',coins[21].position,finishCenter]].map(([name,from,to])=>({name,from,to,...chord(from,to)}));
const anchors=data.collisions.filter(p=>p.kind==='static'&&lowTop.some(t=>t.sourceOffset===p.sourceOffset&&t.triangle.a.y>2)).map(p=>{
  const top=lowTop.filter(t=>t.sourceOffset===p.sourceOffset),verts=top.flatMap(t=>[t.triangle.a,t.triangle.b,t.triangle.c]);
  const position=[(Math.min(...verts.map(p=>p.x))+Math.max(...verts.map(p=>p.x)))/2,Math.max(...verts.map(p=>p.y)),(Math.min(...verts.map(p=>p.z))+Math.max(...verts.map(p=>p.z)))/2];
  return {id:p.sourceOffset,name:p.name,position,floor:floor(position)};
});
const sources=[surveyPath,scenePath,modelPath,'src/game/collision.js','src/object-state.js','src/object-motion.js','src/animation.js','src/proxy-collision.js','src/proxy-transform.js','tools/prepare_bonus09_topology.mjs'];
const report={scope:'Source geometry only. Existing survey reused and scene SHA checked. No player/clock/script simulation, jump trials, runtime/profile access or earned progress. XZ chords are unexecuted geometric waypoints, not a safe traversal claim.',
  sources:Object.fromEntries(sources.map(p=>[p,sha(p)])),coordinates:'Prepared XYZ (native world Z reflected). All coin indices zero-based.',
  method:'Initial paused trap frame0, explicit integer tree poses from saved prog_ini actions. Source floor-plane query at Y50 and objectMask9. Chords partitioned at projected upward triangle edges, querying each interval midpoint. No swept body/ceiling/ledge test; tree poses will advance during play. Low-surface label is analytical Y>=-2, not a native rule.',
  counts:{coins:coins.length,staticCoinCenters:coins.filter(c=>c.floor.kind==='static').length,trapCoinCenters:coins.filter(c=>c.floor.kind==='moving').length,posedProxies:posedProxies.length},
  coins,trapGroups,staticAnchors:anchors,rows,connections,finish:{bounds:finish,center:finishCenter,floor:floor(finishCenter)},posedProxies,
  requiredRuntimeConditions:['Confirm actual entry state, grounding, camera and collected flags before steering.','Observe ground owner and trap boolean/queue before reusing any trap; standing triggers a one-shot sequence.','Script recognition occurs on a global-quarter dispatch; 40/120 ticks are delays from recognition, not a guaranteed dwell budget from first contact.','Exact body clearance, dynamic tree poses, floor carry, graph/input phase and jump timing remain unmeasured.','Nearest-static points are geometric boundary contacts without a body-radius margin; never use them directly as landing targets.','Closing the authored coin rows and connecting their endpoints is an analyst ordering, not a route prescribed by scripts.']};
const output='evidence/browser/bonus09-support-topology.json';fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,counts:report.counts,trapGroups:trapGroups.map(t=>({name:t.name,coins:t.coinIndices,nearestStatic:t.nearestStaticFromCenter.distance})),rows:rows.map(r=>({name:r.name,unsupportedSegments:r.segments.filter(s=>s.intervals.some(i=>!i.floor?.lowSurface)).map(s=>[s.from,s.to])})),connections:connections.map(c=>({name:c.name,distance:c.distanceXZ,unsupported:c.intervals.filter(i=>!i.floor?.lowSurface).map(i=>i.lengthXZ)}))},null,2));
