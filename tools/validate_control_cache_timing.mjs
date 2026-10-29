/** Focused cache/order follow-up: two schedules, no AI/rendering/full suite. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {renderSchedule,replaySchedule,replayMovementSchedule} from './validate_timing.mjs';
const output=process.argv[2];
if(!/^evidence\/native\/[\w-]+\.json$/.test(output??''))throw Error('Expected a named evidence/native/*.json output');
if(fs.existsSync(output))throw Error(`Refusing to overwrite ${output}`);
const paths=['src/game/player.js','src/game/native-trig.js','src/game/player-control-cache.js','src/game/player-floor-boarding.js','src/game/player-input-state.js','src/game/player-direction-delay.js','src/game/vehicles.js','src/game/lifecycle.js','src/game/player-archive.js','src/scene-events.js','tools/validate_timing.mjs','tools/validate_control_cache_timing.mjs'];
const hashes=()=>Object.fromEntries(paths.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')]));
const before=hashes();
const results=[60,'irregular'].map(rate=>({rate,player:replaySchedule(renderSchedule(rate)),movement:replayMovementSchedule(renderSchedule(rate,20))}));
assert.deepEqual(hashes(),before,'Relevant source changed during the controlled replay');
for(const r of results){assert.equal(r.player.samples,2000);assert.equal(r.movement.samples,2000);}
for(const key of ['trajectorySHA256','eventsSHA256','audioSHA256'])assert.equal(results[0].player[key],results[1].player[key],`player ${key}`);
for(const key of ['stateSHA256','eventsSHA256'])assert.equal(results[0].movement[key],results[1].movement[key],`power/ice ${key}`);
const report={scope:'Focused cached-control/order follow-up with2000 ticks each at simulated60Hz and irregular render scheduling. Player/control/cache, input/delay, camera, pickup/checkpoint/death reset, body/angel sound events plus authored speed and ice entry/exit and explicit/stall pauses are compared through the existing controlled adapters. Cache values are included in state hashes. No AI/boss/hazard fixture, full seven-schedule suite, browser, native timing comparison or physical display test was repeated.',sources:before,criterion:'Identical state/event/audio hashes between these two schedules',results};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({output,schedules:results.map(r=>r.rate),samplesPerFixture:2000,stateEventAudioHashesMatch:true}));
