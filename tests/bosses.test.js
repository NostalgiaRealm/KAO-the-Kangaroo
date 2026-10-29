import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativeEnemies} from '../src/game/enemies.js';import {NativeBosses,pointInBossBounds} from '../src/game/bosses.js';
import {closestBossPath} from '../src/game/boss-final.js';
const names=['walk','attack','failed','vulnerable','hit','idle','attack2','death'];
const model={motions:names.map(name=>({name,frameCount:100,frameBoundsRaw:Array.from({length:100},()=>[-50,0,-50,50,100,50])}))};
const cfg={boss:6,enemytype:0,'anim walk':0,'anim attack':1,'anim attack failed':2,'anim rand1':3,'anim rand2':4,'anim rand3':5,'anim attack1':6,'anim death':7,'anim walk interpolation':10,'time beetwen reborn':500};
const placement=(id,x=0)=>({id,enemyname:id,enabledWin:true,flags:0,difficultyMask:15,position:[x,0,0],path:[[x,0,0]],range:0,angle:0});
function create(difficulty=2){const player={position:{x:0,y:0,z:0},yawUnits:0,health:100,tick:0,config:{}},enemies=new NativeEnemies([placement('anvil'),placement('boss',1000)],{models:{anvil:model,boss:model},definitions:{anvil:{...cfg,boss:5},boss:cfg},difficulty});
 const exits=[],bosses=new NativeBosses(enemies,player,{difficulty,floorAt:()=>0,cameraPosition:()=>({x:0,y:100,z:200}),onExit:target=>exits.push(target)});return {player,enemies,bosses,anvil:enemies.actors[0],boss:enemies.actors[1],exits};}
test('first boss requires anvil vulnerability and one hit per vulnerable animation',()=>{
 const {player,boss,bosses}=create();boss.position={x:0,y:0,z:0};
 assert.equal(bosses.attack(boss),false);boss.state=0x41;boss.animationSlot=3;
 assert.equal(bosses.attack(boss),true);assert.equal(bosses.hits,1);assert.equal(boss.animationSlot,4);assert.equal(bosses.attack(boss),false);
 boss.frame=89;bosses.state(boss);assert.equal(boss.state,1);assert.equal(boss.cooldown,512);assert.equal(boss.attackPower,20);
 for(let i=0;i<2;i++){boss.state=0x41;boss.animationSlot=3;assert.equal(bosses.attack(boss),true);}
 assert.equal(boss.state,0x48);assert.deepEqual(boss.pendingMotion,{slot:7,frame:0});assert.equal(player.health,100);
});
test('anvil trigger waits150ticks and then uses2 initial downward speed with.25 acceleration',()=>{
 const {anvil,bosses}=create();anvil.position.y=200;bosses.anvil(anvil,0);assert.equal(anvil.state,0x40);assert.equal(anvil.anvilWait,150);
 for(let tick=1;tick<150;tick++)bosses.anvil(anvil,tick);assert.equal(anvil.position.y,200);
 bosses.anvil(anvil,150);assert.equal(anvil.position.y,198);assert.equal(anvil.anvilVelocity,2.25);
 bosses.anvil(anvil,151);assert.equal(anvil.position.y,195.75);
});
test('anvil boss intersection uses bounds scaled1.5 and boss frame maximumY',()=>{
 const {anvil,boss,bosses}=create();boss.position={x:0,y:0,z:0};anvil.position={x:0,y:80,z:0};
 assert.equal(bosses.hitByAnvil(anvil),true);assert.equal(boss.state,0x41);assert.equal(boss.animationSlot,3);assert.equal(boss.attackPower,0);
 boss.frame=20;bosses.hitByAnvil(anvil);assert.equal(boss.frame,20);
 assert.equal(pointInBossBounds(anvil,{x:100,y:100,z:0}),false);
});
test('boss chase timeout uses500ticks, death celebrates49 and exits at count-2',()=>{
 const {boss,bosses,player,exits}=create();boss.state=2;boss.bossChaseTicks=500;bosses.post(boss,0);assert.equal(boss.state,0x42);assert.equal(boss.animationSlot,5);
 boss.motion=7;boss.state=0x48;boss.frame=48;bosses.state(boss);assert.equal(player.bossVictoryPending,undefined);
 boss.frame=49;bosses.state(boss);assert.equal(player.bossVictoryPending,true);
 boss.frame=98;bosses.state(boss);assert.equal(boss.state,8);assert.deepEqual(exits,[' ']);bosses.state(boss);assert.deepEqual(exits,[' ']);
});
test('difficulty and archive preserve shared hit/vulnerability state',()=>{
 for(const [difficulty,hits,power]of [[1,2,20],[2,3,20],[4,4,25],[8,1,100]]){const {boss,bosses}=create(difficulty);assert.equal(bosses.requiredHits,hits);assert.equal(boss.attackPower,power);}
 const {bosses}=create();bosses.hits=2;bosses.anvilHitLock=true;const saved=bosses.snapshot();bosses.reset();bosses.restore(saved);assert.deepEqual(bosses.snapshot(),saved);
});
test('source boss01 assets provide the linked anvil and seven named boss motions',()=>{
 const scene=JSON.parse(fs.readFileSync(new URL('../public/assets/scenes/boss.01.json',import.meta.url))),models={},definitions={};
 for(const a of scene.enemies){models[a.id]=JSON.parse(fs.readFileSync(new URL(`../public/assets/models/charact/${a.id}/output.bin.json`,import.meta.url)));definitions[a.id]=fs.readFileSync(new URL(`../decoded/charact/${a.id}/enemy.def`,import.meta.url),'utf8');}
 const enemies=new NativeEnemies(scene.enemies,{models,definitions,coordinateZ:-1}),bosses=new NativeBosses(enemies,{position:{x:0,y:0,z:0}},{floorAt:()=>0});
 assert.equal(enemies.actors.length,2);assert.equal(bosses.firstBoss.id,'boss1');assert.equal(bosses.pending.size,0);assert.ok(bosses.firstBoss.motions.every(x=>x>=0));
});
test('second boss exposes only a missed attack recovery before frame62',()=>{
 const {boss,bosses,player}=create();boss.specialType=1;boss.state=4;boss.animationSlot=6;
 bosses.secondaryFinished(boss,100);assert.equal(boss.state,0x20);assert.equal(boss.animationSlot,2);assert.equal(boss.attackPower,0);assert.equal(boss.collisionRadius,130);
 boss.position={x:0,y:0,z:0};boss.frame=62;assert.equal(bosses.attack(boss),false);boss.frame=61;assert.equal(bosses.attack(boss),true);assert.equal(boss.animationSlot,4);assert.equal(bosses.winLock,true);
 boss.frame=99;bosses.state(boss);assert.equal(boss.state,1);assert.equal(boss.cooldown,300);assert.equal(bosses.winLock,false);
 player.enemyContactUntil=260;bosses.secondaryFinished(boss,100);assert.equal(boss.animationSlot,3);assert.equal(boss.attackPower,20);assert.equal(bosses.attack(boss),false);
});
function shieldFixture(){const source=create(),a=source.boss;a.specialType=4;a.position={x:1000,y:0,z:0};
 const active=new Map(['boss_elect1','boss_elect2','boss_elect3','boss_elect4'].map(x=>[x,true])),actions=[];
 const bosses=new NativeBosses(source.enemies,source.player,{particleActive:n=>active.get(n),enableParticle:n=>active.set(n,true),
   playObject:(...args)=>actions.push(['object',...args]),enableZone:n=>actions.push(['zone',n]),sharedRandom:{next:()=>0xffffffff}});
 return {...source,bosses,active,actions,shield:bosses.shield};}
test('boss4 button disconnect drains shield before a239tick vulnerability window',()=>{
 const {boss,bosses,shield,active}=shieldFixture();shield.charge=1000;active.set('boss_elect1',false);bosses.post(boss,1);
 assert.equal(boss.state,0x22);assert.equal(shield.charge,1001);assert.equal(shield.drainStep,Math.fround(842*Math.fround(.0021739129442721605)));
 assert.equal(boss.shieldVulnerableTicks,-1);shield.charge=160;bosses.post(boss,2);assert.equal(shield.charge,0);
 boss.frame=10;boss.sourceFrame=8;bosses.state(boss,4);assert.equal(boss.shieldVulnerableTicks,239);assert.equal(boss.frame,9);assert.equal(boss.sourceFrame,7);assert.equal(boss.attackPower,0);
 boss.shieldVulnerableTicks=2;bosses.state(boss,5);assert.equal(boss.shieldVulnerableTicks,1);assert.equal(boss.attackPower,20);assert.ok([...active.values()].every(Boolean));
 bosses.post(boss,5);assert.equal(boss.state,1);assert.equal(boss.shieldVulnerableTicks,-1);assert.equal(shield.charge,160);
});
test('boss4 charge restores button at760 and zone at800; full charge fires at2701',()=>{
 const {boss,bosses,shield,actions,player}=shieldFixture();shield.buttonLatch=false;shield.zoneLatch=false;shield.charge=759;
 bosses.post(boss,0);assert.deepEqual(actions,[['object','button',0,40]]);shield.charge=799;bosses.post(boss,1);assert.deepEqual(actions[1],['zone','zone_term']);
 shield.charge=2700;bosses.post(boss,2);assert.equal(shield.charge,2700);assert.equal(shield.draining,true);assert.equal(boss.animationSlot,6);assert.equal(boss.shieldRayActive,true);
 for(let i=0;i<74;i++)bosses.post(boss,3+i);assert.equal(shield.charge,924);assert.equal(player.health,100);
 bosses.post(boss,77);assert.equal(shield.charge,900);assert.equal(boss.shieldRayActive,false);assert.equal(player.health,80);assert.equal(player.enemyContactUntil,337);
});
test('boss4 shield contact uses original mesh diagonal, charge320 and timer<2',()=>{
 const {boss,bosses,shield,player}=shieldFixture();boss.position={x:157.59,y:0,z:0};shield.charge=320;
 bosses.beforeState(boss,0);assert.equal(player.health,100);boss.position.x=157.57;bosses.beforeState(boss,0);assert.equal(player.health,80);assert.equal(boss.cooldown,64);
 player.health=100;player.enemyContactUntil=0;player.lastDamageTick=-1000;boss.shieldVulnerableTicks=2;bosses.beforeState(boss,1);assert.equal(player.health,100);
});
test('boss4 melee requires timer>1; hit recovery reenables all four beams',()=>{
 const {boss,bosses,shield,active}=shieldFixture();boss.position={x:0,y:0,z:0};boss.shieldVulnerableTicks=1;assert.equal(bosses.attack(boss),false);
 boss.shieldVulnerableTicks=200;assert.equal(bosses.attack(boss),true);assert.equal(boss.state,0x23);assert.equal(bosses.attack(boss),false);
 for(const n of active.keys())active.set(n,false);boss.frame=99;bosses.state(boss,1);assert.equal(boss.state,0x22);assert.equal(boss.shieldRecoveries,3);assert.ok([...active.values()].every(Boolean));
 const saved=bosses.snapshot();shield.charge=999;bosses.restore(saved);assert.equal(shield.charge,saved.shield.charge);
});
function flyingFixture(){const source=create(),a=source.boss;a.specialType=3;a.position={x:0,y:292,z:0};a.path=[[0,292,0]];a.speeds[1]=3.5;a.speeds[4]=4;
 const bosses=new NativeBosses(source.enemies,source.player,{fallFloorAt:()=>0,beamFloorAt:()=>0,sharedRandom:{next:()=>0xffffffff}});
 return {...source,bosses,flying:bosses.flying};}
test('boss3 knockdown requires four ordered crossing volumes within70ticks',()=>{
 const {boss,bosses,player,flying}=flyingFixture();boss.flyCrossTicks=0;
 player.position={x:0,y:0,z:96};assert.equal(flying.crossing(boss),false);assert.equal(flying.crossStage,1);assert.equal(boss.flyCrossTicks,70);
 player.position.z=0;assert.equal(flying.crossing(boss),false);assert.equal(flying.crossStage,2);
 player.position.z=-72;assert.equal(flying.crossing(boss),true);assert.equal(boss.state,0x27);assert.equal(boss.flyFloor,8);assert.equal(flying.crossStage,0);assert.equal(boss.attackPower,0);
 bosses.state(boss,0);assert.equal(boss.position.y,Math.fround(292-1/3));assert.equal(boss.flyTimer,1);
 boss.position.y=7;bosses.state(boss,1);assert.equal(boss.state,0x28);assert.equal(boss.animationSlot,3);assert.equal(boss.frame,0);
});
test('boss3 missed or struck ground animation takes off after32tick delay',()=>{
 const {boss,bosses}=flyingFixture();boss.state=0x28;boss.motion=3;boss.animationSlot=3;boss.frame=99;boss.position.y=8;
 bosses.state(boss,0);assert.equal(boss.state,0x29);assert.equal(boss.animationSlot,4);
 for(let i=0;i<32;i++)bosses.state(boss,i);assert.equal(boss.position.y,8);bosses.state(boss,33);assert.equal(boss.position.y,10);
 boss.position.y=291;bosses.state(boss,34);assert.equal(boss.state,1);assert.equal(boss.position.y,293);assert.equal(boss.flyTimer,0);
});
test('boss3 melee uses waiting state, hit slot5, and recovery displacement64',()=>{
 const {boss,bosses}=flyingFixture();boss.position={x:0,y:0,z:0};boss.state=0x27;assert.equal(bosses.attack(boss),false);
 boss.state=0x28;assert.equal(bosses.attack(boss),true);assert.equal(boss.state,0x30);assert.equal(boss.animationSlot,5);assert.equal(boss.attackPower,0);assert.equal(bosses.attack(boss),false);
 boss.frame=99;bosses.state(boss,0);assert.equal(boss.state,0x29);assert.equal(boss.position.z,64);
});
test('boss3 dive uses native300/500/800 phases and128 depth with original1.57 constant',()=>{
 const {boss,bosses,player,flying}=flyingFixture();boss.flyTimer=2000;player.position.x=1000;bosses.post(boss,0);assert.equal(boss.state,0x26);assert.equal(boss.flyDiveTick,0);
 boss.flyDiveTick=299;bosses.state(boss,1);assert.equal(boss.position.y,Math.fround(292-Math.sin(1.5700000000000003)*128));
 assert.equal(flying.beamActive,true);assert.equal(boss.pitchIndex,0);
 boss.flyDiveTick=500;bosses.state(boss,2);assert.equal(flying.returning,true);assert.equal(boss.animationSlot,0);
 boss.flyDiveTick=800;bosses.state(boss,3);assert.equal(boss.state,1);assert.equal(boss.flyTimer,0);assert.equal(flying.beamActive,false);
});
function finalFixture(difficulty=2){const placements=Array.from({length:6},(_,i)=>({...placement('boss',3000),enemyname:String(i),path:[[3000,0,1000*i],[3200,0,1000*i]]}));
 const enemies=new NativeEnemies(placements,{models:{boss:model},definitions:{boss:{...cfg,boss:7}},difficulty}),player={position:{x:0,y:0,z:0},yawUnits:0,health:100,tick:0,config:{}},actions=[];
 const bosses=new NativeBosses(enemies,player,{shootBlocked:()=>false,playAnimatedObject:(...a)=>actions.push(a),bossShotAnchors:a=>[{...a.position},{...a.position,z:a.position.z+1}]});
 return {enemies,bosses,boss:enemies.actors[0],finalBoss:bosses.finalBoss,player,actions};}
test('final boss uses only actor0 and selects difficulty path3/2/1',()=>{
 for(const [difficulty,path,shots,speed]of [[1,3,4,.7],[2,2,5,.8],[4,1,6,.9]]){const {enemies,boss,finalBoss}=finalFixture(difficulty);
   assert.equal(finalBoss.selectedPath,path);assert.equal(boss.position.z,path*1000);assert.equal(finalBoss.shotLimit,shots);assert.equal(finalBoss.projectileSpeed,Math.fround(speed));
   assert.deepEqual(enemies.actors.map(a=>a.flags),[3,0,0,0,0,0]);}
 const closest=closestBossPath([[0,0,0],[100,0,0]],{x:50,y:999,z:10});assert.ok(closest.distance<=10.001);assert.equal(closest.t,.5);
});
test('final boss fires native shot limit before exposing melee knockback without shared hit count',()=>{
 const {boss,bosses,finalBoss,player,enemies}=finalFixture();boss.state=0x44;boss.frame=0;
 for(let i=0;i<5;i++){finalBoss.shotCooldown=0;bosses.state(boss,i);}
 assert.equal(boss.state,0x45);assert.equal(finalBoss.shots,5);assert.equal(enemies.events.filter(e=>e.type==='boss-projectile').length,5);
 assert.equal(enemies.events.find(e=>e.type==='boss-projectile').velocity.z,Math.fround(.8));
 player.position={...boss.position};assert.equal(bosses.attack(boss),true);assert.equal(boss.state,0x46);assert.equal(boss.collisionRadius,1);assert.equal(bosses.hits,0);
 boss.frame=99;bosses.state(boss,6);assert.equal(boss.state,1);assert.equal(boss.cooldown,900);assert.equal(boss.collisionRadius,90);
});
test('final boss cage enters inside210XZ and plays trap motion2 after40ticks',()=>{
 const {boss,bosses,finalBoss,actions}=finalFixture();boss.position={x:178,y:0,z:-217};bosses.post(boss,0);
 assert.equal(finalBoss.cageTicks,0);assert.equal(boss.state,0x48);assert.deepEqual(actions,[['trap',1,0]]);assert.equal(boss.position.y,32);
 for(let i=1;i<=40;i++)bosses.post(boss,i);assert.deepEqual(actions,[['trap',1,0],['trap',2,0]]);
 const saved=bosses.snapshot();finalBoss.selectPath(5);bosses.restore(saved);assert.equal(finalBoss.selectedPath,2);assert.equal(boss.path[0][2],2000);
});
test('source final boss supplies six named records and five alternative patrol paths',()=>{
 const scene=JSON.parse(fs.readFileSync(new URL('../public/assets/scenes/boss.05.json',import.meta.url))),asset=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/boss5/output.bin.json',import.meta.url))),definition=fs.readFileSync(new URL('../decoded/charact/boss5/enemy.def',import.meta.url),'utf8');
 const enemies=new NativeEnemies(scene.enemies.filter(a=>a.id==='boss5'),{models:{boss5:asset},definitions:{boss5:definition},coordinateZ:-1}),bosses=new NativeBosses(enemies,{position:{x:0,y:0,z:0},health:100});
 assert.equal(bosses.finalBoss.paths.size,6);assert.equal(bosses.finalBoss.actor.name,'0');assert.equal(enemies.actors.filter(a=>a.flags&3).length,1);assert.equal(bosses.pending.size,0);
});
