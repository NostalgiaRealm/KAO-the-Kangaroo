import test from 'node:test';
import assert from 'node:assert/strict';
import {NativeEnemies} from '../src/game/enemies.js';
const model={motions:[{name:'walk',frameCount:2,frameBoundsRaw:[[0,0,0,1,1,1]]}]};
const placement={id:'x',enabledWin:1,flags:0,difficultyMask:2,position:[0,10,0],path:[[0,10,0]],range:100,angle:0};
function fixture(destroyable,contacts){
  const e=new NativeEnemies([placement],{models:{x:model},definitions:{x:`Anim walk = walk\nDestroyable = ${destroyable}\n`}});
  const queries=[];e.hazardContacts=(center,radius)=>{queries.push({center,radius});return contacts;};e.spawnActorParticle=(a,c)=>e.events.push({particle:c});
  return {e,a:e.actors[0],queries};
}
//00408440-00408513.
test('damaging faces or owners kill destroyable enemies without respawn',()=>{
  for(const contacts of [[{ownerDamage:0,faceFlags:0x1000}],[{ownerDamage:20,faceFlags:0}]]){
    const {e,a,queries}=fixture(1,contacts);e.hazardDeath(a);
    assert.deepEqual(queries,[{center:{x:0,y:58,z:0},radius:32}]);
    assert.equal(a.state,5);assert.equal(a.noRespawn,true);assert.deepEqual(e.events.filter(x=>x.particle).map(x=>x.particle),[4,7]);
  }
});
test('harmless contacts, non-destroyable and dead enemies are unaffected',()=>{
  {const {e,a}=fixture(1,[{ownerDamage:0,faceFlags:0x2000}]);e.hazardDeath(a);assert.equal(a.state,1);}
  {const {e,a,queries}=fixture(0,[{ownerDamage:20,faceFlags:0}]);e.hazardDeath(a);assert.equal(a.state,1);assert.equal(queries.length,0);}
  {const {e,a,queries}=fixture(1,[{ownerDamage:20}]);a.state=255;e.hazardDeath(a);assert.equal(queries.length,0);}
});
