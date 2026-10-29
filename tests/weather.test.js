import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativeWeatherParticles}from'../src/game/weather.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/weather-emulated.json',import.meta.url)));
class Random {constructor(seed){this.state=seed;}next(){return this.state=(Math.imul(this.state,214013)+2531011)>>>0;}}
for(const c of evidence.cases.filter(c=>[1,9].includes(c.record.classId)))test(`original x86 weather: ${c.name}`,()=>{
 const random=new Random(c.seed??1),floorCalls=[],manager=new NativeWeatherParticles({random,coordinateZ:1,floorAt:p=>{floorCalls.push(p);return c.floor!=null&&c.floor<=p.y?{y:c.floor}:null;}});manager.spawnEmitter(c.record);
 let step=0;for(const sample of c.native){while(step<sample.step){manager.stepGroup(0,step*4);step++;}const group=manager.groups.get(0);
  assert.equal(random.state,sample.randomState,`RNG at${step}`);assert.equal(group.age,sample.age);assert.equal(group.counter,sample.counter);assert.equal(group.particles.length,sample.particles.length);
  for(let i=0;i<group.particles.length;i++){const p=group.particles[i],original=sample.particles[i];for(const key of ['age','lifetime','rgba','rotation','drawFlags'])assert.deepEqual(p[key],original[key],`${step}/${i}/${key}`);
   for(const key of ['position','velocity','acceleration','floor','growth','fade','drawPosition','size']){const actual=[p[key]].flat(),expected=[original[key]].flat();actual.forEach((v,k)=>assert.ok(Math.abs(v-expected[k])<=Math.max(2e-5,Math.abs(expected[k])*2e-7),`${step}/${i}/${key}/${k}: ${v} vs ${expected[k]}`));}}
 }
});

test('weather scheduler registration, native floor mask and checkpoint RNG replay',()=>{
 const random=new Random(1),queries=[],calls=[],m=new NativeWeatherParticles({random,floorAt:(p,options)=>{queries.push({p,options});return {y:0};}});
 m.schedulerName='weather';m.scheduler={allocate:(...args)=>calls.push(args),release:(...args)=>calls.push(args)};
 m.spawnEmitter(evidence.cases[3].record);assert.deepEqual(calls[0],['weather',0,1,{phase:'simulation',fast:false}]);assert.deepEqual(queries[0].options,{above:0,objectMask:1});assert.ok(queries[0].p.z>0);
 for(let tick=0;tick<100;tick++)m.update(tick);const snapshot=m.capture(),seed=random.state;
 for(let tick=100;tick<600;tick++)m.update(tick);const expected=m.capture(),end=random.state;
 m.restore(snapshot);random.state=seed;for(let tick=100;tick<600;tick++){m.update(tick);m.update(tick);}assert.deepEqual(m.capture(),expected);assert.equal(random.state,end);m.remove(0);assert.deepEqual(calls.at(-1),['weather',0]);
});

test('weather batches geometry using source RGBA, texture, orientations and cleanup',async()=>{
 const THREE=await import('three'),{createWeatherVisuals}=await import('../src/weather-visuals.js');const urls=[];
 const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async url=>{urls.push(url);return new THREE.Texture();}},visuals=await createWeatherVisuals(scene),manager=new NativeWeatherParticles({random:new Random(1)});
 manager.spawnEmitter(evidence.cases[0].record);for(let i=0;i<20;i++)manager.stepGroup(0,i*4);visuals.update(manager);const entry=visuals.entries.get(0),p=manager.groups.get(0).particles[0];
 assert.equal(entry.geometry.drawRange.count,manager.groups.get(0).particles.length*6);assert.deepEqual(Array.from(entry.geometry.getAttribute('color').array.slice(0,4)),[(p.rgba>>>16&255)/255,(p.rgba>>>8&255)/255,(p.rgba&255)/255,(p.rgba>>>24)/255].map(Math.fround));
 assert.equal(entry.material.blendSrc,THREE.OneFactor);assert.equal(entry.material.blendDst,THREE.OneFactor);assert.equal(entry.material.depthWrite,false);assert.ok(urls.includes('/assets/images/particle/smoke.bmp.png'));
 const a=entry.geometry.getAttribute('position'),center=[0,1,2].map(k=>(a.array[k]+a.array[6+k])/2);center.forEach((v,k)=>assert.ok(Math.abs(v-p.drawPosition[k]*(k===2?-1:1))<1e-5));
 manager.remove(0);visuals.update(manager);assert.equal(visuals.entries.size,0);visuals.dispose();
});

for(const c of evidence.cases.filter(c=>[0,100].includes(c.record.classId)))test(`original x86 rain: ${c.name}`,()=>{
 const random=new Random(c.seed??1),manager=new NativeWeatherParticles({random,coordinateZ:1,floorAt:p=>c.floor!=null&&c.floor<=p.y?{y:c.floor}:null});
 if(c.record.classId===100)manager.spawnRainSplash(c.record.min);else manager.spawnEmitter(c.record);const player=c.player&&{position:Object.fromEntries(['x','y','z'].map((a,i)=>[a,c.player[i]]))};
 let step=0;for(const sample of c.native){while(step<sample.step){manager.stepGroup(0,step*4,player);step++;}const group=manager.groups.get(0);
  assert.equal(random.state,sample.randomState,`RNG at${step}`);assert.equal(!group,sample.dead);if(!group)continue;assert.equal(group.age,sample.age);assert.equal(group.particles.length,sample.particles.length);
  if(c.record.classId===0)assert.deepEqual(group.bounds,sample.bounds,`persistent native bounds at${step}`);
  for(let i=0;i<group.particles.length;i++){const p=group.particles[i],n=sample.particles[i];for(const key of ['age','lifetime'])assert.equal(p[key],n[key],`${step}/${i}/${key}`);
   const fields=n.kind===0?['position','velocity','acceleration','growth','fade','line']:['position','velocity','acceleration','growth','fade','drawPosition','size'];
   for(const key of fields)[p[key]].flat().forEach((v,k)=>assert.ok(Math.abs(v-[n[key]].flat()[k])<=Math.max(2e-5,Math.abs([n[key]].flat()[k])*2e-7),`${step}/${i}/${key}/${k}: ${v} vs ${[n[key]].flat()[k]}`));
   if(n.kind===0)assert.deepEqual(p.lineColors,n.lineColors);else for(const key of ['rgba','rotation','drawFlags'])assert.deepEqual(p[key],n[key]);
  }
 }
});

test('rain retains native sound box, phases, splashes, shared RNG and snapshot removal',()=>{
 const random=new Random(1),calls=[],sounds=[],manager=new NativeWeatherParticles({random,sounds:{play:(...a)=>sounds.push(a),stop:(...a)=>sounds.push(a)},getTick:()=>10,floorAt:()=>({y:0})});
 manager.schedulerName='weather';manager.scheduler={allocate:(...a)=>calls.push(a),release:(...a)=>calls.push(a)};const fixture=evidence.cases.find(c=>c.name==='rain-floor-splash');manager.spawnEmitter(fixture.record);
 assert.deepEqual(calls[0],['weather',0,0,{phase:'render',fast:false,always:true}]);assert.equal(sounds[0][0],'engine/deszcz');assert.deepEqual(sounds[0][2].bounds,{min:[-376,-276,-396],max:[436,506,386]});
 manager.update(0);assert.equal(manager.groups.get(0).particles[0].age,0);manager.update(3);assert.equal(manager.groups.get(0).particles[0].age,1);
 const player={position:{x:0,y:0,z:0}};for(let t=4;t<300;t++)manager.update(t,player);assert.ok(calls.some(c=>c[2]===0&&c[3]?.phase==='simulation'));
 const snapshot=manager.capture(),seed=random.state;for(let t=300;t<600;t++)manager.update(t,player);const expected=manager.capture(),end=random.state;manager.restore(snapshot);random.state=seed;
 for(let t=300;t<600;t++)manager.update(t,player);assert.deepEqual(manager.capture(),expected);assert.equal(random.state,end);manager.remove(0);assert.deepEqual(sounds.at(-1),['weather:0',10]);
});

test('rain lines use source endpoints and alpha blend while splash ring uses original atlas and world orientation',async()=>{
 const THREE=await import('three'),{createWeatherVisuals}=await import('../src/weather-visuals.js'),urls=[];const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async url=>{urls.push(url);return new THREE.Texture();}};
 const visuals=await createWeatherVisuals(scene),manager=new NativeWeatherParticles({random:new Random(1)});manager.spawnEmitter(evidence.cases.find(c=>c.record.classId===0).record);manager.stepGroup(0,3);const id=manager.spawnRainSplash([0,0,0]);manager.stepGroup(id,4);visuals.update(manager);
 const rain=visuals.entries.get(0),splash=visuals.entries.get(id);assert.equal(rain.geometry.drawRange.count,0);assert.equal(rain.lineGeometry.drawRange.count,8);assert.equal(rain.lineMaterial.blendSrc,THREE.SrcAlphaFactor);assert.equal(rain.lineMaterial.blendDst,THREE.OneMinusSrcAlphaFactor);assert.equal(splash.geometry.drawRange.count,6);assert.ok(splash.lineGeometry.drawRange.count>=2);assert.ok(urls.includes('/assets/images/particle/okr2.bmp.png'));
 const group=manager.groups.get(0),native=group.particles[0].line,positions=rain.lineGeometry.getAttribute('position').array;assert.deepEqual(Array.from(positions.slice(0,6)),native.map((n,i)=>(i%3===2?-n:n)).map(Math.fround));
 group.renderVisible=false;visuals.update(manager);assert.equal(rain.mesh.visible,false);assert.equal(rain.lines.visible,false);assert.equal(splash.mesh.visible,true);assert.equal(group.particles[0].drawn,true);
 native[0]+=12;group.renderVisible=true;visuals.update(manager);assert.equal(rain.lines.visible,true);assert.equal(positions[0],native[0]);
 for(const p of group.particles)p.drawn=false;visuals.update(manager);assert.equal(rain.lineGeometry.drawRange.count,0);
 visuals.dispose();assert.equal(scene.scene.children.length,0);
});
