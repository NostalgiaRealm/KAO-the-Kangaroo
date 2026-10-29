import test from 'node:test';import assert from 'node:assert/strict';
import {NativeElectricity} from '../src/game/electricity.js';
import {NativeLasers} from '../src/game/lasers.js';
import {NativeElectricHurt} from '../src/game/electric-hurt.js';
import {NativeParticleScheduler} from '../src/game/particle-scheduler.js';
import {NativeRandom} from '../src/game/pickups.js';
for(const laser of [false,true])test(`${laser?'laser':'electricity'} contact spawns original color and sixteen crosses even when damage is declined`,()=>{
 const scheduler=new NativeParticleScheduler(),random=new NativeRandom(123),sounds=[];
 const player={position:{x:0,y:0,z:0},yawUnits:0,health:100,lastDamageTick:0,config:{NoHurtTime:62}};
 const hurt=scheduler.register('hurt',new NativeElectricHurt({random,getPlayer:()=>player,sounds:{play:sample=>sounds.push(sample)}}));
 const create=e=>hurt.spawnEmitter(e),manager=scheduler.register('beam',laser?new NativeLasers({random,spawnEffect:create}):new NativeElectricity({random,spawnEffect:create}));
 if(laser)manager.spawnEmitter({classId:37,min:[-100,64,0],max:[100,64,0],flags:0,param2:0});
 else manager.spawn({origin:{x:-100,y:64,z:0},target:{x:100,y:64,z:0}});
 if(laser)scheduler.updateSimulation(0,player);else scheduler.updateRender(3,player);
 const group=[...hurt.groups.values()][0];assert.equal(group.particles.length,16);assert.equal(group.record.flags,laser?0:1);assert.equal(group.age,laser?1:0);
 assert.equal(player.health,100);assert.deepEqual(sounds,['engine/porazeni']);
 scheduler.updateSimulation(4,player);assert.equal(hurt.groups.size,1,'shared contact gate prevents duplicate effect');
});
