import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {nativeHudHealthStep,nativeHudHeartDraw,NativeHudHealth} from '../src/game/hud-health.js';
import {SimulationClock} from '../src/platform/clock.js';
import {InventoryHUD} from '../src/hud.js';
//PD102: the dimmed heart backdrop is pre-rendered on its own canvas.
globalThis.document??={createElement:()=>({width:0,height:0,getContext:()=>({drawImage(){},fillRect(){}})})};
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/hud-health-emulated.json',import.meta.url)));

test('health state and integer sprite/UV crop match440 original454010 calls including damage, healing and clock rewind',()=>{
 let count=0;
 for(const c of fixture.cases){const state={displayed:c.displayed??0,damageTick:c.damageTick??0};
  for(const row of c.native){nativeHudHealthStep(state,row.health,row.tick);assert.deepEqual(state,{displayed:row.displayed,damageTick:row.damageTick},`${c.name}/${row.tick}`);
   const fill=nativeHudHeartDraw(state.displayed,row.health,c.blink??0),draw=row.draws[1];assert.equal(fill.visible,!!draw);
   if(draw){assert.equal(fill.y,draw.y);assert.equal(fill.height,draw.height);assert.equal(fill.v,draw.uv[1]);}count++;
  }
 }
 assert.equal(count,440);
});
test('original easing is render-rate dependent, while fixed visual updates preserve one result at all render schedules',()=>{
 const slow=fixture.cases.find(c=>c.name==='damage-quarter-clock/20'),fast=fixture.cases.find(c=>c.name==='native-render-rate-sensitivity-125');
 assert.equal(slow.native.find(r=>r.displayed===20).tick,220);assert.equal(fast.native.find(r=>r.displayed===20).tick,166);
 function run(schedule){const clock=new SimulationClock(.008),hud=new NativeHudHealth(),player={health:100},rows=[];let time=0,index=0,ticks=0;clock.frame(0,()=>{});
  while(ticks<2000){time+=schedule[index++%schedule.length];clock.frame(time,()=>{if(ticks>=2000)return;const tick=ticks++;
   if(tick===100)player.health=20;if(tick===500)player.health=60;if(tick===510)player.health=40;if(tick===1000)player.health=100;if(tick===1500)player.health=0;
   hud.update(player,tick);rows.push({...hud.state,...hud.draw(player.health)});
  });const before={...hud.state};hud.draw(player.health);hud.draw(player.health);assert.deepEqual(hud.state,before);}
  return rows;
 }
 const expected=run([.008]);for(const schedule of [[1/30],[1/60],[1/120],[1/144],[1/240],[.004,.01,.033,.011,.018]])assert.deepEqual(run(schedule),expected);
});
test('display state survives player replacement and checkpoint time rewind; draw calls do not mutate it',()=>{
 const hud=new NativeHudHealth(),first={health:100};hud.update(first,0);hud.update(first,3);first.health=20;hud.update(first,7);hud.update(first,27);
 assert.equal(hud.state.displayed,99);const damageTick=hud.state.damageTick;const second={health:60};hud.update(second,28);
 assert.equal(hud.state.displayed,98);assert.equal(hud.state.damageTick,damageTick);
 hud.update(second,3);assert.deepEqual(hud.state,{displayed:60,damageTick:-1});const old={...hud.state};for(let i=0;i<100;i++)hud.draw(second.health);assert.deepEqual(hud.state,old);
});
test('entry sampling shows a healed replacement on its first zero-step frame and canvas cropping follows depleted health',()=>{
 const draws=[],context={setTransform(){},clearRect(){draws.length=0;},scale(){},drawImage(...args){draws.push(args);}};
 const hud=new InventoryHUD({width:640,height:480,getContext:()=>context,setAttribute(){}});hud.width=640;hud.height=480;
 hud.coin={frames:[{url:'coin',delay:1}]};hud.life={frames:[{url:'life',delay:1}]};hud.glyphs={};
 for(const key of ['mul',...'0123456789'])hud.glyphs[key]={url:`glyph-${key}`,left:0,advance:20};
 const heart={naturalWidth:64,naturalHeight:64};hud.images.set('images/misc/heart.bmp.keyed.png',heart);
 const first={health:20,lives:2,coins:0,gloves:0,checkpoints:0};hud.update(first,0);hud.draw(first,0,'level.01');
 assert.deepEqual(draws.filter(d=>d[0]===heart).map(d=>d.slice(5)),[[582,46,48,9]]);assert.equal(draws.filter(d=>d[0]===hud.heartBackdrop).length,1);
 const replacement={...first,health:100};hud.enter(replacement,0);hud.draw(replacement,0,'level.02');
 assert.deepEqual(draws.filter(d=>d[0]===hud.heartBackdrop||d[0]===heart),[[hud.heartBackdrop,582,8,48,48],[heart,0,0,64,64,582,8,48,48]]);
 replacement.health=20;hud.update(replacement,3);hud.update(replacement,103);hud.draw(replacement,103,'level.02');
 const fill=draws.find(d=>d[0]===heart&&d.length===9);assert.equal(fill[2],3.200000762939453);assert.equal(fill[4],60.79999923706055);
 assert.deepEqual(fill.slice(5),[582,10,48,45]);const state={...hud.health.state};
 for(let i=0;i<100;i++)hud.draw(replacement,103,'level.02');assert.deepEqual(hud.health.state,state);
 replacement.health=100;hud.enter(replacement,0);hud.draw(replacement,0,'level.02');
 assert.deepEqual(draws.find(d=>d[0]===heart&&d.length===9),[heart,0,0,64,64,582,8,48,48]);
});
