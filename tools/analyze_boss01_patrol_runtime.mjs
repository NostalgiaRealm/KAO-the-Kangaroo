/** Compare retained production idle sample against the CPU diagnostic/native. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
const runtimePath='evidence/browser/boss01-patrol-CRP2wjzP-20261024-a/result.json';
const sourcePath='evidence/native/boss01-patrol-entry-comparison.json';
const nativePath='evidence/reference/boss01-radial32-20261024.json';
const read=p=>JSON.parse(fs.readFileSync(p)),runtime=read(runtimePath),source=read(sourcePath),native=read(nativePath).baseline;
const observed=runtime.idle.find(s=>s.tick===native.gravityTicks);
assert.ok(observed,'An actual tick146 observation is required; never interpolate browser state');
const modeled=source.results.find(s=>s.version==='after').samples.find(s=>s.nextTick===observed.tick);
const fields=['yawDegrees','yawIndex','state','frame','clock','pathIndex','pathFraction','pathDirection','pathBlockedTicks'];
const actors=observed.actors.map((a,index)=>{
  const model=modeled.actors[index],n=native.actors[index];
  assert.deepEqual(a.position,model.position,'Actual production/CPU XYZ');
  for(const field of fields)assert.equal(a[field],model[field],'Actual production/CPU '+field);
  const residual=[a.position.x-n.position[0],a.position.y-n.position[1],a.position.z+n.position[2]];
  return {index,sourceFieldsExact:true,coordinateResidual:residual,xyzResidual:Math.hypot(...residual),yawResidual:a.yawDegrees-n.yawDegrees,
    scalarEquality:Object.fromEntries(fields.filter(k=>k!=='yawDegrees'&&Object.hasOwn(n,k)).map(k=>[k,a[k]===n[k]]))};
});
const playerResidual=[observed.state.x-native.position[0],observed.state.y-native.position[1],observed.state.z+native.position[2]];
const cameraResidual=['x','y','z'].map((k,i)=>observed.camera.position[k]-native.cameraPosition[i]*(i===2?-1:1));
const firstHit=runtime.samples.find(s=>s.hits===1);
const result={scope:'Read-only analysis of retained actual production idle observation146 and native post-worldTick145 sample (gravityTicks146). Selected actor fields compare exactly to the separate CPU model. Native float residuals are reported without an invented acceptance tolerance. No input synchronization, new execution or full fight/audio/render equivalence is claimed.',
  sourceNextTick:observed.tick,nativeWorldTick:native.worldTick,nativeGravityTicks:native.gravityTicks,actors,player:{coordinateResidual:playerResidual,yawEqual:observed.state.yawUnits===native.yaw,phaseEqual:observed.phase.phase===native.livePhase,drawPhaseEqual:observed.phase.drawPhase===native.drawPhase},camera:{coordinateResidual:cameraResidual,xyzResidual:Math.hypot(...cameraResidual),anglesEqual:JSON.stringify(observed.camera.angles)===JSON.stringify(native.cameraAngles)},
  firstHit:{tick:firstHit.tick,health:firstHit.state.health,fallTicks:firstHit.state.fallTicks,deathTicks:firstHit.state.deathTicks,hud:firstHit.hud},
  maxObservedGap:Math.max(...runtime.samples.slice(1).map((s,i)=>s.tick-runtime.samples[i].tick)),
  inputs:Object.fromEntries([runtimePath,sourcePath,nativePath,'tools/analyze_boss01_patrol_runtime.mjs'].map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')]))};
const output='evidence/native/boss01-patrol-runtime-comparison.json';fs.writeFileSync(output,JSON.stringify(result,null,2)+'\n');console.log(JSON.stringify(result,null,2));
