import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativePlayerEffects} from '../src/game/player-effects.js';
import {NativePlayer} from '../src/game/player.js';
const make=()=>({position:{x:0,y:0,z:0},health:100,tick:0,yawUnits:0,config:{NoHurtTime:62}});
test('c_denis script damage respects native interval, kill100, and no-op visibility',()=>{
 const p=make(),effects=new NativePlayerEffects(p),call=(method,args=[])=>effects.resolve({object:'c_Denis',method,args})();
 assert.equal(call('bAlive'),true);call('vVisible',[false]);assert.equal(call('bVisible'),true);
 call('vHurt',[20]);assert.equal(p.health,80);p.tick=247;call('vHurt',[20]);assert.equal(p.health,80);
 p.tick=248;call('vHurt',[20]);assert.equal(p.health,60);call('vKill');assert.equal(p.health,0);assert.equal(call('bAlive'),false);
});
test('lava material9 overrides configured energy, uses40tick gate and10-unit height gate',()=>{
 const p=make(),effects=new NativePlayerEffects(p,{difficulty:1});p.config.LavaHurtEnergy=30;
 effects.applySurface({floorHeight:0,surfaceFlags:9<<2,position:{x:0,y:10,z:0}});assert.equal(p.health,85);assert.equal(p.lavaActive,true);
 p.tick=39;effects.applySurface({floorHeight:0,surfaceFlags:9<<2});assert.equal(p.health,85);
 p.tick=40;effects.applySurface({floorHeight:0,surfaceFlags:9<<2});assert.equal(p.health,70);
 effects.applySurface({floorHeight:0,surfaceFlags:9<<2,position:{x:0,y:10.001,z:0}});assert.equal(p.lavaActive,false);
});
test('floor damaging flag overrides object amount, recent activation uses unsigned62tick comparison',()=>{
 const p=make(),effects=new NativePlayerEffects(p);effects.applySurface({floorHeight:0,surfaceFlags:0x1000,objectDamage:100});assert.equal(p.health,80);
 p.tick=300;const object={bounds:{min:[-10,50,-10],max:[10,70,10]},nativeFlags:0x200,damage:15,activatedTick:238};
 effects.applyRecentObjects([object]);assert.equal(p.health,80);object.activatedTick=239;effects.applyRecentObjects([object]);assert.equal(p.health,65);
});
test('ordinary damage changes to source-defined directional pain with2-frame blend',()=>{
 const model=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url)));
 const text=fs.readFileSync(new URL('../decoded/charact/denis.win/anim3.def',import.meta.url),'utf8');
 const p=new NativePlayer(model,text,{initialAnimation:'stop'}),effects=new NativePlayerEffects(p);
 p.tick=252;p.phase=4; // Beyond the release's first250-tick damage gate, on a pose update.
 effects.hurt(20);p.update({held:new Set()});assert.equal(p.animation,'fallback');assert.equal(p.blendFrames,2);assert.equal(p.hurtDirection,0);
});
