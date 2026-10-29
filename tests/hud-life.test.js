import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {InventoryHUD} from '../src/hud.js';
import {damagePlayer,NativePickups} from '../src/game/pickups.js';
import {SimulationClock} from '../src/platform/clock.js';
import {NativePlayer} from '../src/game/player.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/hud-life-emulated.json',import.meta.url)));
function setup(){
 const draws=[],context={setTransform(){},clearRect(){draws.length=0;},scale(){},drawImage(...args){draws.push(args);}};
 const hud=new InventoryHUD({width:640,height:480,getContext:()=>context,setAttribute(){}});hud.width=640;hud.height=480;
 hud.coin={frames:[{url:'coin',delay:1}]};hud.life={frames:fixture.frames.map(([frame,delay])=>({url:`life${frame}`,delay}))};hud.glyphs={};
 for(const key of ['mul',...'0123456789'])hud.glyphs[key]={url:`glyph-${key}`,left:0,advance:20};
 for(const frame of hud.life.frames)hud.images.set(frame.url,frame.url);
 const player={health:100,lives:3,coins:0,gloves:0,checkpoints:0,position:{x:0,y:0,z:0},yawUnits:0,config:{NoHurtTime:62},onDamage:tick=>hud.damage(tick)};
 return {hud,player,frame(tick){hud.draw(player,tick,'level.01');return Number(draws[0][0].slice(4));}};
}
test('life icon uses the original hurt timestamp, unsigned age, one-shot sequence and reset across130 native draws',()=>{
 const s=setup();let count=0;
 for(const timeline of fixture.timelines){s.hud.resetLevel();s.hud.damage(timeline.start);for(const row of timeline.samples){assert.equal(s.frame(row.tick),row.frame,`${timeline.name}/${row.tick}`);count++;}}
 s.hud.resetLevel();for(const row of fixture.reset){assert.equal(s.frame(row.tick),row.frame,`reset/${row.tick}`);count++;}assert.equal(count,130);
});
test('production player damage inherits ReleaseVersion and triggers the icon only for accepted hits, matching10 original cases',()=>{
 const model=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url)));
 const definition=fs.readFileSync(new URL('../decoded/charact/denis.win/anim3.def',import.meta.url),'utf8');
 for(const c of fixture.damage){const s=setup(),player=new NativePlayer(model,definition,c.releaseVersion?{}:{releaseVersion:0});
  Object.assign(player,{health:c.health,lastDamageTick:c.lastDamageTick,onDamage:tick=>s.hud.damage(tick)});
  assert.equal(damagePlayer(player,c.amount,{tick:c.tick,invincible:c.invincible}),c.accepted,c.name);
  assert.equal(player.health,c.nativeHealth,c.name);assert.equal(s.hud.lifeStart,c.start,c.name);assert.equal(s.frame((c.tick+40)>>>0),c.frameAfter40,c.name);
 }
});
test('life pickups and coin awards never start the hurt icon or mutate its timestamp during drawing',()=>{
 const s=setup(),pickups=new NativePickups(s.player,[{type:2,difficulty:7,position:[0,50,0]},{type:0,difficulty:7,position:[0,50,0]}]);
 s.frame(0);pickups.collect(pickups.items[0],4);s.frame(4);assert.equal(s.frame(44),0);s.player.coins=49;
 pickups.collect(pickups.items[1],100);s.frame(100);assert.equal(s.frame(140),0);assert.equal(s.player.lives,5);
 assert.equal(s.hud.lifeStart,0x80000000);damagePlayer(s.player,20,{tick:200});assert.equal(s.frame(240),1);
 const before=s.hud.lifeStart;for(let i=0;i<200;i++)s.frame(240);assert.equal(s.hud.lifeStart,before);
 s.hud.resetLevel();assert.equal(s.frame(240),0);
});
test('damage-driven icon keeps the same tick history across seven rendering schedules',()=>{
 function run(schedule){const s=setup(),clock=new SimulationClock(.008),rows=[];let time=0,tick=0,index=0;clock.frame(0,()=>{});
  while(tick<2000){time+=schedule[index++%schedule.length];clock.frame(time,()=>{if(tick>=2000)return;
   if([100,400,1000,1500].includes(tick))damagePlayer(s.player,20,{tick});if(tick===800)s.player.lives++;
   if(tick===1200)s.hud.resetLevel();rows.push([s.hud.lifeStart,s.frame(tick++)]);
  });s.frame(tick);}
  return rows;
 }
 const expected=run([.008]);for(const schedule of [[1/30],[1/60],[1/120],[1/144],[1/240],[.004,.01,.033,.011,.018]])assert.deepEqual(run(schedule),expected);
});
