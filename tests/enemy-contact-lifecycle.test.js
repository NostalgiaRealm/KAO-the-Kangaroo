import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeEnemies} from '../src/game/enemies.js';
import {NativeCombat, playerIntersectsActor} from '../src/game/combat.js';

const scene=JSON.parse(fs.readFileSync(new URL('../public/assets/scenes/level.09.json',import.meta.url)));
const placement=scene.enemies.find(a=>a.enemyname==='ESKIMOS0');
const model=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/eskimos/output.bin.json',import.meta.url)));
const definition=fs.readFileSync(new URL('../decoded/charact/eskimos/enemy.def',import.meta.url),'utf8');

test('completed glove flight retains original contact through shrinking defeat, including during freeze',()=>{
 for(const coordinateZ of[-1,1]){
  const p=structuredClone(placement);
  if(coordinateZ===1){p.position[2]*=-1;for(const point of p.path)point[2]*=-1;}
  const floorY=Math.fround(p.path[0][1]);
  const enemies=new NativeEnemies([p],{models:{eskimos:model},definitions:{eskimos:definition},coordinateZ,floorAt:()=>floorY});
  const a=enemies.actors[0],player={position:{...a.position},coordinateZ,yawUnits:0,health:100,tick:1000,config:{NoHurtTime:62},gloveInFlight:true};
  assert.equal(a.attackPower,20);
  assert.equal(playerIntersectsActor(player,a,-16,coordinateZ),true);
  //Exercise the actual flight-completion producer. This isolated integration
  //keeps the actor stationary during flight; it is not a complete scene replay.
  const combat=new NativeCombat(player,enemies,{coordinateZ,projectileBlocked:()=>false});
  combat.update([{type:'attack-window',attack:'glove',target:a}]);
  for(let i=0;combat.projectile&&i<1000;i++)combat.update([]);
  assert.equal(combat.projectile,null);assert.equal(player.gloveInFlight,false);
  assert.equal(a.state,6);assert.equal(a.noRespawn,true);
  const events=enemies.update(player,{tick:1000,freezeTicks:99});
  assert.equal(player.health,80);assert.equal(player.enemyContactUntil,1260);
  assert.equal(a.contactCooldown,48);assert.equal(a.cooldown,98);
  assert.equal(a.scale,Math.fround(.95));assert.equal(a.state,6);
  assert.equal(events.filter(e=>e.type==='enemy-contact'&&e.applied).length,1);
  for(let tick=1001;tick<1020;tick++)enemies.update(player,{tick,freezeTicks:99});
  assert.equal(a.state,255);assert.equal(a.scale,0);assert.equal(a.flags&1,0);
  assert.equal(a.position.y,floorY);
  assert.equal(player.health,80);
  //Absent state255 never gains contact again after the shared gate expires.
  player.enemyContactUntil=0;a.contactCooldown=0;
  assert.equal(enemies.update(player,{tick:1300}).some(e=>e.type==='enemy-contact'),false);
  assert.equal(player.health,80);
 }
});
