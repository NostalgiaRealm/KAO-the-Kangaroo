import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';
import {nativePlayerBodyFade,nativePlayerOpacity} from '../src/game/death-angel.js';

const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8');
const json=p=>JSON.parse(read(p));
const hero=json('public/assets/models/charact/denis.win/output.bin.json');
const definition=read('public/assets/text/charact/denis.win/anim3.def');
const earned=json('evidence/native/player-body-publication-player-before-20261026.json');
const reference=json('evidence/native/player-body-publication-original-before-20261026.json');
const opacityReference=json('evidence/native/death-angel-emulated.json');
const deathFrames=hero.motions.find(m=>m.name==='falldie').frameCount;
const body=p=>({position:p.position,sourceAnimation:p.sourceAnimation,animation:p.animation,
 sourceFrame:p.sourceFrame,targetFrame:p.targetFrame,blendFrames:p.blendFrames,blendProgress:p.blendProgress});

test('raw body fade and final opacity retain every captured original byte',()=>{
 let count=0;
 for(const c of reference.cases){
  const inputs=earned.cases.find(i=>i.name===c.name);
  for(let i=0;i<c.rows.length;i++){
   const n=c.rows[i],r=inputs.rows[i],values={tick:r.tick,lastDamageTick:r.lastDamageTick,noHurtTime:r.noHurtTime,
    deathTicks:r.deathTicks,deathFrames,deathMode:r.deathMode,active:r.angel.active};
   assert.equal(nativePlayerBodyFade(values),n.rawBodyFade,`${c.name}:${r.tick} raw fade`);
   assert.equal(nativePlayerOpacity(values).heroAlpha,n.originalAlpha,`${c.name}:${r.tick} final alpha`);count++;
  }
 }
 assert.equal(count,972);
 // Existing original opacity controls cover all three death modes; only this
 // refactored arithmetic is checked, without rerunning its wider runtime suite.
 for(const c of opacityReference.presentationCases){
  const actual=nativePlayerOpacity({...c,deathMode:c.mode,deathFrames});
  assert.equal(actual.heroAlpha,c.native.heroAlpha);assert.equal(actual.angelAlpha,c.native.angelAlpha);
 }
});

test('body snapshot publication follows all972 original write decisions',()=>{
 let count=0,corrected=0;
 for(const c of reference.cases){
  const p=new NativePlayer(hero,definition),inputs=earned.cases.find(i=>i.name===c.name);
  for(let i=0;i<c.rows.length;i++){
   const n=c.rows[i],r=inputs.rows[i],previousPosition=p.completedDraw?.position;
   // Matched-input publication replay: these states are retained from the
   // actual unchanged-player trace, not a new full controller simulation.
   Object.assign(p,r.live,{position:{...r.position},yawUnits:r.yaw,pitchUnits:r.pitch,rollUnits:r.roll,
    deathTicks:r.deathTicks,deathMode:r.deathMode,drawPhase:r.phase});
   p.deathAngel={deathFrames,visualState:structuredClone(r.angel)};
   const draw=p.snapshotDraw();
   assert.equal(draw.position!==previousPosition,n.originalPublished,`${c.name}:${r.tick} publication`);
   assert.deepEqual(body(draw),n.nativeBody,`${c.name}:${r.tick} retained values`);
   assert.equal(draw.drawPhase,r.phase);assert.deepEqual(draw.deathAngel,r.angel);
   if(n.publicationDiffers){assert.equal(n.originalAlpha,0);assert.equal(n.rawBodyFade,1);corrected++;}
   count++;
  }
 }
 assert.equal(count,972);assert.equal(corrected,2);
});

test('hidden and fully faded body retain pose while initial and retry snapshots remain independent',()=>{
 const p=new NativePlayer(hero,definition,{position:{x:1,y:2,z:3}});
 p.snapshotDraw();const visible=structuredClone(p.completedDraw);
 for(const mode of [1,2]){
  Object.assign(p,{deathMode:mode,position:{x:100+mode,y:200,z:300},sourceFrame:20+mode,drawPhase:mode});
  p.deathAngel={deathFrames,visualState:{heroAlpha:0,angelAlpha:128}};
  const draw=p.snapshotDraw();assert.deepEqual(body(draw),body(visible));assert.equal(draw.drawPhase,mode);
 }
 p.deathMode=0;p.deathTicks=480;p.snapshotDraw();assert.deepEqual(body(p.completedDraw),body(visible));
 const completed=structuredClone(p.completedDraw);p.retainRetryPresentation();
 p.completedDraw.position.x=999;assert.deepEqual(p.retryPresentation,completed);
 const captured=p.captureDraw();p.restoreDraw(captured);captured.retry.position.x=888;assert.deepEqual(p.retryPresentation,completed);
 const first=new NativePlayer(hero,definition,{position:{x:4,y:5,z:6}});first.deathMode=2;
 assert.deepEqual(first.snapshotDraw().position,{x:4,y:5,z:6},'Existing first-snapshot fallback remains explicit');
});
