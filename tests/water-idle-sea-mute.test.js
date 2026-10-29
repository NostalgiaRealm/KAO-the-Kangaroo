import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayerBonePresentation} from '../src/game/player-bone-presentation.js';
import {nativeSeaHeight} from '../src/game/fall-recovery.js';
const data={motions:[{name:'closeeyes',frameCount:4}]};
const player=o=>({config:{CloseEyes:'closeeyes',EyesTimeMin:1,EyesTimeMax:2,HeadY:68.5},random:{next:()=>0},position:{x:0,y:0,z:0},waterHeight:100,underwater:true,...o});
//469856-4698a2: underwater and waterHeight-HeadY-y>0 -> 565a98=1, otherwise 0; 464cd5 freezes idle.
test('the underwater head lift sets the idle freeze flag; leaving clears it',()=>{
  const p=player(),b=new NativePlayerBonePresentation(p,data);
  b.snapshot({heroAlpha:255});assert.equal(p.idleVerticalBlocked,true);
  p.position.y=40;b.snapshot({heroAlpha:255});assert.equal(p.idleVerticalBlocked,false);
  p.position.y=0;p.underwater=false;b.snapshot({heroAlpha:255});assert.equal(p.idleVerticalBlocked,false);
});
//4a09f0 returns1 only when enabled, active and y<height; 46978d then disables cues.
test('hero animation cues are disabled below an enabled, active sea',()=>{
  assert.notEqual(nativeSeaHeight({x:0,y:10,z:0},{enabled:true,active:true,height:20}),null);
  assert.equal(nativeSeaHeight({x:0,y:20,z:0},{enabled:true,active:true,height:20}),null);
  assert.equal(nativeSeaHeight({x:0,y:10,z:0},{enabled:true,active:false,height:20}),null);
  assert.match(fs.readFileSync(new URL('../src/main.js',import.meta.url),'utf8'),/disabled:player\.deathAngel\?\.visualState\.heroAlpha===0\|\|nativeSeaHeight\(player\.position,scene\.sea\)!==null/);
});
