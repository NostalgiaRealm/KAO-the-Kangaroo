import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{NativeImpactSmoke}from'../src/game/impact-smoke.js';import{NativeRandom}from'../src/game/pickups.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/impact-smoke-emulated.json',import.meta.url)));
for(const c of evidence.cases)test(`original x86 impact smoke: ${c.name}`,()=>{
 const random=new NativeRandom(c.seed??1),manager=new NativeImpactSmoke({random,coordinateZ:1});manager.spawnEmitter(c.record);let step=0;
 for(const sample of c.native){while(step<sample.step){manager.stepGroup(0);step++;}const group=manager.groups.get(0);assert.equal(!group,sample.dead);assert.equal(random.state,sample.randomState);if(!group)continue;
  for(const key of ['age','counter','capacity','progress'])assert.equal(group[key],sample[key]);
  for(let i=0;i<group.particles.length;i++)for(const[key,value]of Object.entries(sample.particles[i]))assert.deepEqual(group.particles[i][key],value,`${step}/${i}/${key}`);
 }
});
