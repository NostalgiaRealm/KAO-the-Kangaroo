import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {nativeParticlePlanes,nativeParticleViewMatrix,nativeParticleViewCorners,nativeParticleBoundsVisible,nativeParticleConstructorBounds,nativeParticleGroupBounds,NativeParticleVisibility} from '../src/particle-visibility.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/particle-visibility-emulated.json',import.meta.url)));
const equalNumbers=(actual,expected,label)=>{assert.equal(actual.length,expected.length,label);for(let i=0;i<actual.length;i++)assert.ok(actual[i]===expected[i],`${label}[${i}] ${actual[i]} != ${expected[i]}`);};
test('native view matrices, planes, all8 transformed corners and visibility match1136 original PC24 cases exactly',()=>{
 for(const [i,c]of fixture.cases.entries()){
  const view=nativeParticleViewMatrix(c.pose.position,c.pose.angles),planes=nativeParticlePlanes(c.fovUnits);
  equalNumbers(view,c.nativeView,`view${i}`);equalNumbers(planes.flat(),c.nativePlanes.flat(),`planes${i}`);equalNumbers(nativeParticleViewCorners(c.bounds,view).flat(),c.nativeCorners.flat(),`corners${i}`);
  assert.equal(nativeParticleBoundsVisible(c.bounds,view,{farClip:c.farClip,planes}),c.visible,`visible${i}`);
 }
});
test('94 original constructor bounds preserve class-specific origin, asymmetry and unsigned radius',()=>{for(const c of fixture.bounds)assert.equal(JSON.stringify(nativeParticleConstructorBounds(c.classId,c.record)),JSON.stringify(c.bounds),`class${c.classId}`);});
test('native zero-particle allocated groups start visible and receive a render cache update; freed group is skipped',()=>{
 const c=fixture.renderCache,items=c.handles.map(id=>({name:'test',id}));assert.deepEqual(c.before,[1,1,1]);assert.deepEqual(c.particleCounts,[0,0,0]);assert.deepEqual(c.after,[1,0,1]);
 const cache=new NativeParticleVisibility({getBounds:i=>c.boxes[i.id]});assert.deepEqual(items.map(i=>+cache.visible(i)),c.before);
 cache.refresh(items.filter(i=>i.id!==c.freeHandle),nativeParticleViewMatrix([0,0,0]),{farClip:1000});assert.deepEqual(items.map(i=>+cache.visible(i)),c.after);
 const saved=cache.capture();cache.clear();assert.equal(cache.visible(items[1]),true);cache.restore(saved);assert.equal(cache.visible(items[1]),false);
});
test('prepared camera Z is converted once; native particle bounds remain native',()=>{const position=[12.25,-30,47.5],angles=[59782,65229,123];assert.deepEqual(nativeParticleViewMatrix(position,angles,-1),nativeParticleViewMatrix([12.25,-30,-47.5],angles,1));});
test('manager lookup supports all pool collections and preserves frozen trail bounds',()=>{
 const bounds={min:[1,2,3],max:[4,5,6]},g={id:42,bounds,record:{position:[100,200,300]}};
 for(const manager of[{groups:new Map([[42,g]])},{groups:[g]},{beams:new Map([[42,g]])},{items:new Map([[42,g]])}])assert.equal(nativeParticleGroupBounds(manager,{id:42,classId:17}),bounds);
 assert.equal(nativeParticleGroupBounds({groups:new Map([[42,{...g,bounds:null}]])},{id:42,classId:17}),null);
 assert.deepEqual(nativeParticleGroupBounds({items:new Map()},{id:42,classId:50}),{min:[-65553,-65553,-65553],max:[65553,65553,65553]});
});
test('missing bound evidence is reported and does not silently cull a group',()=>{const cache=new NativeParticleVisibility({getBounds:()=>null}),item={name:'unknown',id:1,classId:2};cache.refresh([item],nativeParticleViewMatrix([0,0,0]));assert.equal(cache.visible(item),true);assert.deepEqual([...cache.pending],['unknown:2']);});

test('prepared cutscene camera matrix reflection converts world and camera point bases',async()=>{
 const {nativeParticleViewFromPreparedMatrix}=await import('../src/particle-visibility.js');
 const native=nativeParticleViewMatrix([33,-18,27],[8001,27003,4312]),prepared=native.map((n,i)=>n*((i%4===2)!==(Math.floor(i/4)===2)?-1:1));
 assert.deepEqual(nativeParticleViewFromPreparedMatrix({elements:prepared}),native);
 const apply=(m,p)=>[0,1,2].map(j=>Math.fround(Math.fround(Math.fround(Math.fround(p[0]*m[j])+Math.fround(p[1]*m[4+j]))+Math.fround(p[2]*m[8+j]))+m[12+j]));
 for(const point of[[0,0,0],[1,0,0],[0,1,0],[0,0,1],[91.25,-32.75,111.5]]){
  const nativePoint=apply(native,point),preparedPoint=apply(prepared,[point[0],point[1],-point[2]]);
  equalNumbers(nativePoint,[preparedPoint[0],preparedPoint[1],-preparedPoint[2]],'basis');
 }
});
test('viewport plane expansion is identity at4:3 and only widens the appropriate axis',async()=>{
 const {adaptedParticlePlanes}=await import('../src/particle-visibility.js'),planes=nativeParticlePlanes();assert.deepEqual(adaptedParticlePlanes(planes,4/3),planes);
 const wide=adaptedParticlePlanes(planes,16/9),tall=adaptedParticlePlanes(planes,3/4);
 assert.equal(wide[0][1],planes[0][1]);assert.equal(wide[2][0],Math.fround(planes[2][0]*.75));assert.equal(tall[2][0],planes[2][0]);assert.equal(tall[0][1],Math.fround(planes[0][1]*.5625));
 assert.throws(()=>adaptedParticlePlanes(planes,0),/aspect/);
});
