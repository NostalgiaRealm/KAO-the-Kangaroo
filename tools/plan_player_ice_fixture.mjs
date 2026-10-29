/** Bounded CPU geometry/controller candidate, not earned or browser evidence. */
import fs from 'node:fs';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerEffects} from '../src/game/player-effects.js';
import {NativePlayerSliding} from '../src/game/sliding.js';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {PLAYER_ICE_FIXTURE as fixture,playerIceFixtureScene,iceRootOnlyEndpoint} from './fixtures/player-ice.js';
const read=p=>fs.readFileSync(p,'utf8'),json=p=>JSON.parse(read(p)),source=json(`public/assets/scenes/${fixture.scene}.json`),data=playerIceFixtureScene(source);
assert.deepEqual({...data,spawn:source.spawn},source);
const model=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('public/assets/text/charact/denis.win/anim3.def'),world=new TriangleWorld(data.collisions,256,{objectStates:new NativeObjectStates(data)});
const p=new NativePlayer(model,definition,{position:{x:fixture.position[0],y:fixture.position[1],z:fixture.position[2]},yawUnits:fixture.yaw,coordinateZ:-1}),effects=new NativePlayerEffects(p);new NativePlayerSliding(p);
const rows=[],marks={},capture=()=>({tick:p.tick,state:{...p.position,yawUnits:p.yawUnits,animation:p.animation,frame:p.frame,health:p.health},phase:p.capturePhase()});
function step(held=[]){p.update({held:new Set(held)},{move:(from,to,player,context)=>world.move(from,to,player,{...context,afterFloor:(position,surface)=>{effects.applySurface({...surface,position});context.afterFloor?.(position,surface);}})});rows.push({...capture(),inertia:[...p.iceInertia],material:p.surfaceMaterial});}
while(p.animation!=='stop'&&p.tick<800)step();assert.equal(p.animation,'stop');marks.start=capture();
while(p.animation!=='ice'&&p.tick<marks.start.tick+500)step(['forward']);assert.equal(p.animation,'ice');marks.entry=capture();
for(let i=0;i<60;i++)step();marks.driftStart=capture();for(let i=0;i<80;i++)step();marks.driftEnd=capture();
const rootOnly=iceRootOnlyEndpoint(marks.driftStart,marks.driftEnd.tick,model.motions.find(m=>m.name==='ice')),residual=marks.driftEnd.state.x-rootOnly.x;
assert.ok(residual/80>.098&&residual/80<.102);
const phaseWindows=[];for(let offset=0;offset<4;offset++){const start=rows.find(r=>r.tick===marks.driftStart.tick+offset),baseline=iceRootOnlyEndpoint(start,marks.driftEnd.tick,model.motions.find(m=>m.name==='ice')),perTick=(marks.driftEnd.state.x-baseline.x)/(marks.driftEnd.tick-start.tick);assert.ok(perTick>.098&&perTick<.102);phaseWindows.push({startTick:start.tick,phase:start.phase.phase,perTick});}
marks.turnStart=capture();while((p.yawUnits>18000||p.yawUnits<15000)&&p.tick<marks.turnStart.tick+230)step(['turnLeft']);marks.turnRelease=capture();
while(p.animation!=='stop'&&p.tick<marks.turnRelease.tick+600)step();marks.end=capture();assert.equal(p.animation,'stop');assert.equal(p.health,100);
const floors=Object.fromEntries(Object.entries(marks).map(([name,{state:p}])=>{const h=world.floorAt(p,{above:50});return[name,h?{y:h.y,material:(h.surfaceFlags&60)>>>2,owner:h.object}:null];}));
assert.equal(floors.start.material,0);for(const key of['driftStart','driftEnd']){assert.equal(floors[key].material,1);assert.equal(floors[key].owner,fixture.iceOwner);}assert.equal(floors.end.material,0);
const files=[`public/assets/scenes/${fixture.scene}.json`,'public/assets/models/charact/denis.win/output.bin.json','src/game/player.js','src/game/player-ice.js','src/game/player-effects.js','src/game/collision.js','tools/fixtures/player-ice.js'];
const report={scope:'CPU-only spawn-modified Level11 geometry/controller candidate. Original static map floor and body collision, source animation graph, local phase, material consumer and sliding are exercised. Enemy AI, posed proxy collision, script/particle/audio systems, camera, loading/bootstrap/input latency and browser rendering are not simulated. This is neither earned traversal nor native gameplay comparison. The corresponding production test retains every authored system and uses trusted keys only.',fixture,sourceHashes:Object.fromEntries(files.map(p=>[p,createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),marks,floors,rootOnly,residual,residualPerTick:residual/80,phaseWindows,rows};
fs.writeFileSync('evidence/browser/player-ice-fixture-candidate.json',JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({marks,floors,residual,residualPerTick:residual/80},null,2));
