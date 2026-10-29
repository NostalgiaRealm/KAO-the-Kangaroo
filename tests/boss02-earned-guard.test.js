import test from 'node:test';
import assert from 'node:assert/strict';
import {boss02EarnedGuard,createBoss02EarnedController,validateBoss02AttemptEntry,captureBoss02Handles} from '../tools/boss02_earned_guard.mjs';
const entry=()=>({scene:'boss.02',sampledScene:'boss.02',mode:'paused',coordinateZ:-1,tick:300,pending:[],unsupportedEvents:[],lifecycle:{lastLoadTick:0,suspended:false},
 player:{position:{x:7500,y:228,z:750},health:100,lives:2,grounded:true,fallTicks:0,deathTicks:0,yawUnits:32768,animation:'stop'},
 boss:{position:{x:7562,y:305,z:552},frame:0},support:{groundObject:33884,normalY:1},hits:0,requiredHits:3,phase:'patrol',meleeNow:{eligible:false}});
const next=o=>({...structuredClone(o),mode:'playing',tick:o.tick+4});
test('one-hit wrapper releases on exactly one newly accepted hit and never claims campaign completion',()=>{
 const a=entry(),controller=createBoss02EarnedController(a),o=next(a);o.hits=1;o.phase='hit-recovery';
 assert.deepEqual(controller.update(o),{done:true,success:true,reason:'first newly accepted hit',held:[]});
 assert.equal(controller.update(o).campaignCompletionVerified,undefined);
});
test('damage, fall, rewind, gaps, unsupported/lifecycle and floor changes fail closed',()=>{
 const changes=[o=>o.player.health=80,o=>o.player.fallTicks=1,o=>o.player.lives--,o=>o.tick=299,o=>o.tick=333,o=>o.pending=['x'],o=>o.unsupportedEvents=['x'],o=>o.lifecycle.lastLoadTick=1,o=>o.player.grounded=false,o=>o.support.groundObject=999,o=>o.player.position.x=7000,o=>o.hits=2,o=>delete o.boss.frame];
 for(const change of changes){const a=entry(),o=next(a);change(o);const result=createBoss02EarnedController(a).update(o);assert.equal(result.done,true);assert.equal(result.success,false);assert.deepEqual(result.held,[]);}
});
test('pause admission and candidate target retain conservative deck boundaries',()=>{
 const a=entry();validateBoss02AttemptEntry(a);
 assert.throws(()=>validateBoss02AttemptEntry({...a,mode:'playing'}));
 assert.throws(()=>validateBoss02AttemptEntry({...a,lifecycle:{lastLoadTick:200,suspended:false}}));
 const o=next(a);o.player.position.x=7990;o.boss.position.x=7900;o.boss.position.z=750;o.phase='attack1';
 assert.equal(createBoss02EarnedController(a).update(o).reason,'candidate target outside reviewed deck interior');
 assert.equal(boss02EarnedGuard({...next(a),hits:1,player:{...a.player,health:80}},a),'damage, death, fall or life change');
});
test('serializable scene observer copies current bounds without querying or changing collision state',()=>{
 const a=entry(),bounds=[-10,-20,-30,10,20,30],player={...a.player,tick:300,groundObject:33884,groundNormalY:1};
 const actor={specialType:1,motion:0,frame:0,position:{x:7562,y:305,z:552},model:{motions:[{name:'walk',frameCount:1,frameBoundsRaw:[bounds]}]}};
 const scene={id:'boss.02',events:{player,requests:[]},enemies:{coordinateZ:-1,actors:[actor]},bosses:{hits:0,requiredHits:3,winLock:false,celebrated:false,exited:false},collisionWorld:{floorAt(){throw Error('Observer must not query mutable collision scratch');}}};
 globalThis.__kao={tick:300,scene:'boss.02',mode:'paused',lifecycle:a.lifecycle,pendingSystems:[],unsupportedEvents:[],playerLeave:null};
 try{
  const observer=Function('return ('+captureBoss02Handles.toString()+')')(),result=observer.call(scene);
  result.enemies.actors[0].bounds[0]=999;result.player.position.x=999;
  assert.equal(bounds[0],-10);assert.equal(player.position.x,7500);assert.equal(result.support.groundObject,33884);
 }finally{delete globalThis.__kao;}
});
