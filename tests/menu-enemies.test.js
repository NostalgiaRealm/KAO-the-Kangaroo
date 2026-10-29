import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {execFileSync} from 'node:child_process';
import {NativeEnemies,nativeEnemyWithinUpdateRange} from '../src/game/enemies.js';
import {createNativeDisabledPlayerContext} from '../src/game/disabled-player.js';
import {NativeCharacterParticleAttachments} from '../src/game/character-particle-attachments.js';
const read=name=>JSON.parse(fs.readFileSync(new URL(`../${name}`,import.meta.url)));
const evidence=read('evidence/native/menu-enemies-emulated.json');
test('disabled character query context matches original461220 sentinel and443340 health reset',()=>{
 const p=createNativeDisabledPlayerContext({coordinateZ:1});assert.deepEqual(Object.values(p.position),evidence.disabledPosition);assert.equal(p.enabled,false);assert.equal(p.health,100);
 assert.deepEqual(createNativeDisabledPlayerContext().position,{x:999999,y:999999,z:-999999});
});
test('57 original40c800 dispatch cases retain menu distance override and freeze/zone/alpha gates',()=>{
 for(const c of evidence.cases){
  const pos={x:c.position[0],y:c.position[1],z:c.position[2]},p={position:{x:c.player[0],y:c.player[1],z:c.player[2]},health:100};
  const frozen=c.freezeTicks&&![5,6,255].includes(c.state),flags=c.flags??3;
  const expected=!!(!frozen&&!(flags&32)&&(flags&2)&&nativeEnemyWithinUpdateRange(pos,p.position,c));
  assert.equal(expected,c.native.events.includes('simulate'),JSON.stringify(c));
  const model={motions:[{name:'walk',frameCount:60}]};
  const placement={id:'t',name:'t',enabledWin:true,flags:0,difficultyMask:2,path:[c.position],position:c.position,angle:0,range:0};
  const enemies=new NativeEnemies([placement],{models:{t:model},definitions:{t:{'anim walk':0,'anim walk speed':0,destroyable:1}}});
  const a=enemies.actors[0];Object.assign(a,{position:pos,clock:0,flags,alpha:c.alpha??64,state:c.state??1,cooldown:100});let attachments=0;
  enemies.characterParticles={afterActor:()=>attachments++};enemies.update(p,{...c,tick:c.subtick||0});
  assert.equal(a.clock,c.native.clock);assert.equal(a.alpha,c.native.alpha);
  assert.equal(!!attachments,c.native.events.includes('sound'),'attachment/sound path is outside distance culling');
 }
});
test('shipped menu birds move, sharks animate, and their configured17 emitters follow current poses',()=>{
 const data=read('public/assets/scenes/menu.json'),models={},definitions={},updates=[];
 for(const {id}of data.enemies){models[id]??=read(`public/assets/models/charact/${id}/output.bin.json`);definitions[id]??=fs.readFileSync(new URL(`../public/assets/text/charact/${id}/enemy.def`,import.meta.url),'utf8');}
 const enemies=new NativeEnemies(data.enemies,{models,definitions,coordinateZ:-1}),positions=enemies.actors.map(a=>({...a.position}));
 const attachments=new NativeCharacterParticleAttachments(enemies,{spawn:r=>{updates.push(r);return updates.length;},update:(id,r)=>updates.push(r)});enemies.characterParticles=attachments;
 const p=createNativeDisabledPlayerContext();
 for(let tick=0;tick<120;tick++){enemies.update(p,{tick,culling:true,farClip:30000,playerEnabled:false});attachments.update(tick);}
 assert.equal(enemies.actors.length,4);for(const a of enemies.actors){assert.equal(a.frame,30);assert.equal(a.state,1);assert.equal(a.alpha,255);}
 assert.notDeepEqual(enemies.actors[0].position,positions[0]);assert.notDeepEqual(enemies.actors[1].position,positions[1]);
 assert.equal(attachments.records.size,2);assert.equal(updates.length,60);assert.ok(updates.every(r=>r.classId===17&&r.position.every(Number.isFinite)));
 assert.notDeepEqual(updates[0].position,updates[2].position,'animated emitter triangle changes position even on a stationary shark');
 assert.equal(enemies.pending.size,0);assert.equal(p.health,100);
});

test('bounded32bpp original menu replay matches four actors and192 emitter poses within recorded read windows',()=>{
 const report=JSON.parse(execFileSync(process.execPath,['tools/compare_menu_reference.mjs'],{cwd:new URL('..',import.meta.url),encoding:'utf8'}));
 assert.equal(report.samples,96);assert.equal(report.rngMismatches,0);
 for(const actor of report.actors){assert.equal(actor.maxAlignedXYZ,0,actor.id);assert.equal(actor.maxAlignedYaw,0,actor.id);assert.deepEqual(actor.unexplainedFieldMismatches,{});}
 assert.equal(report.attachments.samples,192);assert.equal(report.attachments.readWindowAdjustments,1);
 assert.ok(report.attachments.maximumDistanceWithinOneKeyReadWindow<.001);assert.ok(report.attachments.maximumGroupDistanceWithinOneKeyReadWindow<.001);
 // Keep the actual capture race visible; this is not an atomic whole-world
 // equality claim and does not silently discard the raw unmatched sample.
 assert.ok(report.attachments.rawMaximumDistance>70);
});
