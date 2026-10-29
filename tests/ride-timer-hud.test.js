import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {nativeRideText} from '../src/hud.js';
//46c200-46c270: riding and not bonus.26 -> draw; else draw while 578de4>0. "%4i:%02i".
test('ride timer text and visibility follow 46c1d3-46c2ae',()=>{
  assert.equal(nativeRideText({active:{},timer:0},'level.03'),'   0:00');
  assert.equal(nativeRideText({active:{},timer:6312},'level.10'),'  50:49');
  assert.equal(nativeRideText({active:null,timer:6312},'level.10'),'  50:49');
  assert.equal(nativeRideText({active:null,timer:0},'level.10'),null);
  assert.equal(nativeRideText({active:{},timer:0},'bonus.26'),null);
  assert.equal(nativeRideText({active:{},timer:1250040},'level.22'),'10000:32');
});
test('ride timer hides under the menu and in Look (00426280: lookTicks<29)',()=>{
  assert.match(fs.readFileSync(new URL('../src/main.js',import.meta.url),'utf8'),/rideVisible:mode==='playing'&&!!followCamera&&followCamera\.lookTicks<29/);
});
