import test from 'node:test';
import assert from 'node:assert/strict';
import {ObservedBoss02Candidate} from '../tools/observed_boss02_candidate.mjs';
function sample(overrides={}){
  return {scene:'boss.02',mode:'playing',tick:300,pending:[],phase:'attack1-pending',
    player:{position:{x:0,z:150},yawUnits:32768,health:100,animation:'run',fallTicks:0,deathTicks:0},
    boss:{position:{x:0,z:0},frame:0},meleeNow:{eligible:false},...overrides};
}
test('candidate uses ordinary quick turn and releases its trigger during the turn animation',()=>{
  const controller=new ObservedBoss02Candidate(),a=sample();
  assert.deepEqual(controller.update(a).held,['turnAround','forward']);
  const b=sample({tick:304});b.player.animation='run180';
  assert.deepEqual(controller.update(b).held,['forward']);
});
test('candidate fails closed on lost observations, gaps and damage',()=>{
  const broken=sample();delete broken.player.position;
  assert.deepEqual(new ObservedBoss02Candidate().update(broken).held,[]);
  for(const change of ['damage','gap','pending']){
    const controller=new ObservedBoss02Candidate();controller.update(sample());
    const next=sample({tick:304});
    if(change==='damage')next.player.health=80;
    if(change==='gap')next.tick=333;
    if(change==='pending')next.pending=['unsupported'];
    const decision=controller.update(next);assert.equal(decision.done,true);assert.deepEqual(decision.held,[]);
  }
});
test('candidate never attacks late vulnerability frames or during death',()=>{
  const late=sample({phase:'missed-attack-vulnerable'});late.boss.frame=55;late.meleeNow.eligible=true;
  assert.equal(new ObservedBoss02Candidate().update(late).held.includes('punch'),false);
  const death=sample({phase:'dying'});assert.deepEqual(new ObservedBoss02Candidate().update(death).held,[]);
});
