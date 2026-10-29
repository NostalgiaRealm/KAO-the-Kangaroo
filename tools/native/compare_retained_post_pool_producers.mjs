/** PD030 matched-input producer callbacks only; child calls are captured. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {NativeStunParticles} from '../../src/game/stun-particles.js';
import {NativeGloveSmokeParticles} from '../../src/game/glove-smoke-particles.js';
const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex'),read=p=>JSON.parse(fs.readFileSync(p,'utf8'));
const helper='tools/native/compare_retained_post_pool_producers.mjs',source='evidence/native/PD030-post-pool-original-before-20261026.json',designPath='evidence/native/PD030-retained-post-pool-probe-design-20261026.json';
const output='evidence/native/PD030-post-pool-comparison-before-20261026.json',snapshot='evidence/native/PD030-post-pool-port-helper-before-20261026.mjs';
for(const p of[output,snapshot])assert.ok(!fs.existsSync(p),`Immutable output exists:${p}`);
const design=read(designPath),native=read(source);assert.equal(native.status,'complete');assert.equal(native.cases.length,4);
for(const[p,h]of Object.entries(design.inputs))assert.equal(sha(p),h,`Changed design input:${p}`);
const inputs={...design.inputs,[designPath]:sha(designPath),[source]:sha(source),[helper]:sha(helper)};
fs.writeFileSync(snapshot,fs.readFileSync(helper),{flag:'wx'});
const hero=read('public/assets/models/charact/denis.win/output.bin.json'),text=fs.readFileSync('public/assets/text/charact/denis.win/anim3.def','utf8');
const names=hero.motions.map(m=>m.name.toLowerCase()),config=Object.fromEntries([...text.matchAll(/^(\w+)\s*=\s*([^;\r\n]+)/gm)].map(m=>[m[1],m[2].trim()]));
const out={schema:1,scope:'Existing unchanged stun/glove-smoke post-pool producer callbacks, matched original-b inputs. Captured child requests only; no child/pool/player or render execution.',inputs,cases:[],failures:[],differences:[]};
const diff=(a,b,path='')=>{if(a===b)return[];if(a&&b&&typeof a==='object'&&typeof b==='object'){let d=[];for(const k of new Set([...Object.keys(a),...Object.keys(b)]))d.push(...diff(a[k],b[k],path?`${path}.${k}`:k));return d;}return[{field:path,native:a??null,port:b??null}];};
for(const c of native.cases){
 const result={scene:c.scene,branch:c.branch,rows:[],status:'running'};out.cases.push(result);
 try{
  let player,captures=[],total=0;
  const stun=new NativeStunParticles({coordinateZ:-1,getPlayer:()=>player}),smoke=new NativeGloveSmokeParticles({coordinateZ:-1,getPlayer:()=>player,sharedState:{runSmokeCount:0,glovePosition:[0,0,0]}});
  const state=()=>({runSmokeCount:smoke.runSmokeCount,stunLatch:stun.latch});
  function capture(r){assert.ok([45,46,51].includes(r.classId));assert.ok(total<64,'Capture bound exceeded');const defined={classId:r.classId};
   if(r.classId===45){Object.assign(defined,{flags:r.flags,param2:r.param2});stun.latch=1;}
   else{defined.position=r.position.slice();for(let i=1;i<=4;i++)defined[`param${i}`]=r[`param${i}`]??0;if(r.classId===51)defined.flags=r.flags??0;}
   captures.push({defined,rawRequest:structuredClone(r),liveConstructorInputs:{position:[player.position.x,player.position.y,-player.position.z],yaw:player.yawUnits}});return total++;
  }
  // Intercept only the child constructor boundary; producers own their counters.
  stun.spawnEmitter=capture;smoke.spawnEmitter=capture;
  for(const row of c.rows){
   const s=row.input;player={enabled:true,sourceAnimation:s.sourceAnimation,sourceFrame:s.sourceFrame,completedDraw:structuredClone(s.completedDraw),config,motions:new Map(hero.motions.map(m=>[m.name.toLowerCase(),m])),position:{x:s.positionNative[0],y:s.positionNative[1],z:-s.positionNative[2]},yawUnits:s.yawUnits,coordinateZ:-1};
   captures=[];const r={tick:row.tick,phase:row.phase,input:s,before:state(),status:'running'};result.rows.push(r);
   try{stun.afterSimulationBatch(row.tick,player,{gameplay:true,spawnParticle:capture});smoke.afterSimulationBatch(row.tick,player);r.status='complete';}
   catch(error){r.status='failed';r.failure={name:error.name,message:error.message};throw error;}
   finally{r.portCaptures=structuredClone(captures);r.after=state();}
   r.nativeCaptures=row.captures;r.captureDifferences=diff(row.captures.map(x=>({defined:x.defined,liveConstructorInputs:x.liveConstructorInputs})),captures.map(x=>({defined:x.defined,liveConstructorInputs:x.liveConstructorInputs})));r.counterDifferences=diff(row.after,r.after);
   r.selectorDifferences=diff({source:names.indexOf(s.completedDraw.sourceAnimation),frame:s.completedDraw.sourceFrame},{source:names.indexOf(s.sourceAnimation),frame:s.sourceFrame});
   if(r.captureDifferences.length||r.counterDifferences.length)out.differences.push({scene:c.scene,branch:c.branch,tick:row.tick,captures:r.captureDifferences,counters:r.counterDifferences});
  }
  assert.equal(result.rows.length,48);result.status='complete';
 }catch(error){result.status='failed';result.failure={name:error.name,message:error.message,stack:error.stack};out.failures.push({scene:c.scene,branch:c.branch,...result.failure});}
}
out.inputsUnchanged=Object.entries(inputs).every(([p,h])=>sha(p)===h);out.status=!out.failures.length&&out.inputsUnchanged?'complete':'failed';
fs.writeFileSync(output,JSON.stringify(out,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,sha256:sha(output),status:out.status,differenceRows:out.differences.length,failures:out.failures}));
if(out.status!=='complete')process.exitCode=1;
