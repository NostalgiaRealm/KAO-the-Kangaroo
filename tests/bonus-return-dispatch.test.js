import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {queueNativeSceneTransition} from '../src/game/scene-transition.js';
import {NativeCheckpointSuspension} from '../src/game/checkpoint-suspension.js';

const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/bonus-return-dispatch-emulated.json',import.meta.url)));
const ordinary=fixture.cases.filter(c=>!c.remaining);
const names=c=>c.native.calls.map(row=>row.call);

test('original bonus return restores ownership and runs one full pending-state dispatch before input refresh/render',()=>{
  assert.equal(fixture.cases.length,23);
  for(const c of ordinary){
    const n=c.native,rows=n.calls,names_=names(c),tick=c.restoredTick;
    assert.equal(n.parentArchive,0,c.name);assert.equal(n.currentArchive,0x30002200,c.name);
    assert.equal(n.checkpointAvailable,1,c.name);assert.equal(n.lastLoadTick,tick,c.name);assert.equal(n.timerTick,tick,c.name);
    const dispatch=names_.indexOf('dispatch'),carry=names_.indexOf('carry-inventory'),refresh=names_.indexOf('refresh-input'),render=names_.indexOf('render');
    assert.ok(carry<dispatch&&dispatch<refresh&&refresh<render,c.name);
    assert.equal(rows[dispatch].tick,tick,c.name);assert.equal(rows[dispatch].pending,13,c.name);
    assert.equal(rows[render].tick,tick,c.name);assert.equal(rows[render].pending,0,c.name);
    const ends=names_.indexOf('fade-color');
    const actual=rows.slice(dispatch+1,ends).filter(row=>/^004/.test(row.call));
    const quarter=(tick&3)===0;
    const expected=['0045a440','00494c00',quarter?'00477610':'00478f30','004aac30','004ab200',...(quarter?['00443080']:[]),'004aab00','004ab130',...(c.playerEnabled===0?[]:['0046a7b0']),...(c.cameraEnabled===0?[]:['00426eb0']),'004a46a0','00429330','0040c800','0043cb50',...(quarter?['00419840']:[])];
    assert.deepEqual(actual.map(row=>row.call),expected,c.name);
    assert.ok(actual.every(row=>row.tick===tick&&row.pending===13&&row.suspended===0),c.name);
    assert.equal(n.tick,c.paused?tick:tick+1,c.name);
  }
});

test('existing suspension and transition guards agree at the pending restore boundary',()=>{
  for(const c of ordinary){
    const suspension=new NativeCheckpointSuspension({releaseVersion:c.releaseVersion??true,menuEnabled:!!c.menuEnabled});
    suspension.loaded(c.restoredTick);
    assert.equal(suspension.active(c.restoredTick,{movieActive:!!c.movieLoaded}),false,c.name);
    const rows=c.native.calls.filter(row=>row.call.startsWith('script-'));
    assert.equal(rows.length,(c.restoredTick&3)===0?2:0,c.name);
    for(const row of rows){
      assert.equal(row.pending,13,c.name);
      assert.equal(queueNativeSceneTransition({kind:row.call==='script-vBonus'?'bonus':'next',target:'level.01'},c.restoredTick,{pending:{kind:'next'},bonusArchive:null}),null,c.name);
    }
  }
});

test('return dispatch queries cached input and the zero-clock bootstrap is a distinct later dispatch',()=>{
  for(const c of ordinary){
    const playerCalls=c.native.calls.filter(row=>row.call==='0046a7b0');
    assert.equal(playerCalls.length,c.playerEnabled===0?0:c.restoredTick===0?2:1,c.name);
    if(c.restoredTick!==0&&c.playerEnabled!==0)assert.equal(c.native.queriedForward,c.cachedForward??0,c.name);
    assert.equal(c.native.currentForward,c.refreshedForward??0,c.name);
  }
  const zero=fixture.cases.find(c=>c.restoredTick===0);
  assert.deepEqual(zero.native.calls.filter(row=>row.call==='dispatch').map(row=>[row.tick,row.pending]),[[0,13],[0,0]]);
  for(const c of fixture.cases.filter(c=>c.remaining)){
    assert.deepEqual(names(c),['waiting-return'],c.name);
    assert.equal(c.native.tick,999);assert.equal(c.native.pending,13);assert.equal(c.native.remaining,c.remaining);
  }
});

// The original local saves BONUS health before either loader or parent physics.
test('return carries pre-load bonus health after the temporary parent reset and warmup damage',()=>{
 const c=fixture.cases.find(c=>c.name==='health-restored-after-warmup'),rows=c.native.calls;
 assert.equal(rows.find(r=>r.call==='load-parent').health,37);
 assert.equal(rows.find(r=>r.call==='0046a7b0').health,100);
 assert.equal(rows.find(r=>r.call==='fade-color').health,3);
 assert.equal(rows.find(r=>r.call==='mask-open').health,37);
 assert.equal(rows.find(r=>r.call==='render').health,37);assert.equal(c.native.health,37);
});
