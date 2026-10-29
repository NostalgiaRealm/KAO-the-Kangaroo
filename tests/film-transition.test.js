import test from 'node:test';
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {nativeFilmTransition,nativeFilmOpening} from '../src/game/film-transition.js';
import {NativeTransitionPresentation} from '../src/game/transition-presentation.js';
import {SimulationClock} from '../src/platform/clock.js';

const fixture=JSON.parse(readFileSync(new URL('../evidence/native/film-transition-emulated.json',import.meta.url)));

test('all228 original film dispatcher boundary cases match, including quarter tick and inactive camera gates',()=>{
  assert.equal(fixture.film.length,228);
  for(const {native,tick,continuedToOrdinaryDispatch,...input} of fixture.film){
    assert.deepEqual(nativeFilmTransition(tick,input),native,JSON.stringify({tick,...input}));
    assert.equal(continuedToOrdinaryDispatch,!native.nextScene,'source remaining0 bypasses the ordinary old-shot dispatch');
  }
});

test('only the final authored intro/outro shots close; every camera ends at its original key boundary',()=>{
  const closes=[];
  for(const shot of fixture.corpus){
    const calls=[];
    for(let tick=0;tick<=shot.endTick;tick++){
      const state=nativeFilmTransition(tick,shot);
      if(state.closeMask)closes.push({scene:shot.scene,tick,...state.closeMask});
      if(state.nextScene)calls.push(tick);
    }
    assert.deepEqual(calls,[shot.endTick]);
  }
  assert.deepEqual(closes,[
    {scene:'movies/intro/intro-8a',tick:556,duration:124,model:0},
    {scene:'movies/outro/outro-4a',tick:3716,duration:124,model:0},
  ]);
});

test('the source state16 opening occurs after loading and only at the first outro shot',()=>{
  for(const c of fixture.outroEntry){
    const opens=c.native.calls.filter(e=>e.call==='open');
    const admitted=c.state===16&&c.countdown===0;
    assert.equal(opens.length,admitted&&c.enabled?1:0);
    if(opens.length){
      assert.deepEqual(opens[0],{call:'open',tick:c.loadedTick,...nativeFilmOpening('outro',0)});
      assert.equal(c.native.calls[0].call,'load');
      assert.equal(c.native.calls.at(-1).call,'open');
      assert.equal(c.native.fadeMode,0);assert.equal(c.native.fadeAlpha,0);
    }
  }
  for(const kind of ['intro','outro'])for(let index=0;index<8;index++){
    assert.deepEqual(nativeFilmOpening(kind,index),kind==='outro'&&index===0?{duration:125,model:0}:null);
    assert.equal(nativeFilmOpening(kind,index,{enabled:false}),null);
  }
});

test('film mask producers and sampled completion are identical across display schedules',()=>{
  const schedules=[()=>1/30,()=>1/60,()=>1/144,()=>1/240,i=>[.004,.027,.011,.066][i%4],i=>i%45===0?.2:1/90];
  for(const shot of fixture.corpus.filter(s=>s.index===s.count-1)){
    let expected;
    for(const schedule of schedules){
      const clock=new SimulationClock(1/125),presentation=new NativeTransitionPresentation(),events=[],frames=[];
      let time=0,tick=0,done=false;clock.frame(0,()=>{});
      for(let render=0;!done;render++){
        time+=schedule(render);clock.frame(time,()=>{
          if(done)return;
          const state=nativeFilmTransition(tick,shot);
          //44b402 requests state15 and skips44b3c1 entirely at remaining0.
          if(state.nextScene){events.push(['next',tick]);done=true;return;}
          if(state.closeMask){events.push(['close',tick]);presentation.close(tick,state.closeMask);}
          //This is the normal end-of-dispatch sample; rendering only reads it.
          presentation.advance(tick);
          if(presentation.frame.mask)frames.push([tick,presentation.frame.mask.scale]);
          tick++;
        });
      }
      const result={events,frames};if(!expected)expected=result;else assert.deepEqual(result,expected);
      assert.deepEqual(events,[['close',shot.endTick-124],['next',shot.endTick]]);
      assert.equal(presentation.frame.mask.progress,1);
      assert.equal(frames.at(-1)[0],shot.endTick-1);
    }
  }
});

test('a late film producer can be sampled once more at the same tick without advancing time',()=>{
  const p=new NativeTransitionPresentation();p.advance(556);assert.equal(p.frame.mask,null);
  p.close(556,nativeFilmTransition(556,{frameCount:86,index:7,count:8}).closeMask);p.advance(556);
  assert.equal(p.frame.mask.progress,124);
  const first=p.capture();p.advance(556);assert.deepEqual(p.capture(),first);
  p.advance(557);assert.equal(p.frame.mask.progress,123);
});

test('DW2 tail fixture is separate from the cinematic branch and does not require quarter ticks',()=>{
  assert.equal(fixture.demoTail.length,84);
  for(const c of fixture.demoTail){
    const calls=[];
    if(c.remaining===125&&c.enabled)calls.push({call:'close',duration:125,model:0,tick:c.tick});
    if(c.remaining===2){calls.push({call:'replay-dispose'});if(c.exitAfter)calls.push({call:'exit'});}
    assert.deepEqual(c.native,{calls,replayActive:c.remaining===2?0:1,state:c.remaining===2?6:0});
  }
  assert.equal(fixture.demoFiles.length,9);
  assert.deepEqual(fixture.demoFiles.filter(d=>d.listed).map(d=>[d.file,d.frames]),[['level.15-1.dw2',1409]]);
});
