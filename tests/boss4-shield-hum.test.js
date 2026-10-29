import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeShieldBoss} from '../src/game/boss-shield.js';
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {nativeDivide} from '../src/game/native-float.js';

const manifest=JSON.parse(fs.readFileSync(new URL('../public/assets/manifest.json',import.meta.url),'utf8'));
const f=Math.fround;
function fixture(){
  const sounds=new NativeSoundEvents(manifest.audio),boss={index:3,specialType:4,config:{},position:{x:10,y:20,z:-30}};
  const owner={enemies:{actors:[boss]},difficulty:2,pending:new Set()};
  return {sounds,boss,shield:new NativeShieldBoss(owner,{sounds})};
}
//41d6f5-41d724: 49e620(b4_shild, actor+8, 1204 (0x44968000), 2048, 0, 0); the sample loops.
test('41d470 starts the looping shield voice at the boss with near 1204/far 2048',()=>{
  const {sounds,boss}=fixture(),[play]=sounds.drain();
  assert.equal(play.type,'play');assert.equal(play.sample,'charact/b4_shild');assert.equal(play.loop,true);
  assert.equal(play.near,1204);assert.equal(play.far,2048);assert.deepEqual(play.position,boss.position);
});
//41c587-41c645.
test('41c4e0 sets range, volume and pitch from the truncated charge',()=>{
  for(const [charge,volume,pitch]of [[0,0,1],[135,f(f(f(.05*.29)+.7)*.5),f(1+.005)],[1350,f(f(.5*.29)+.7),f(1.05)],[2700,f(f(.29)+.7),f(1.1)],[3000,f(f(.29)+.7),f(1.1)]]){
    const {sounds,boss,shield}=fixture();sounds.drain();shield.updateHum(boss,charge,7);
    const [move,vol,pit]=sounds.drain();
    assert.equal(move.near,1024);assert.equal(move.far,2048);
    assert.equal(vol.volume,volume,`volume ${charge}`);assert.equal(pit.pitch,pitch,`pitch ${charge}`);
  }
});
test('PC24 division rounds the quotient once',()=>{
  for(let n=0;n<=2700;n++){const q=nativeDivide(n,2700),e=n-q*2700;assert.equal(q,f(q));
    const step=q===0?2**-149:Math.abs(q)*2**-23;assert.ok(Math.abs(e)<=step*2700/2+1e-9,`${n}`);}
});
