import test from 'node:test';import assert from 'node:assert/strict';import {InventoryHUD,nativeRaceText} from '../src/hud.js';
//PD102: the dimmed heart backdrop is pre-rendered on its own canvas.
globalThis.document??={createElement:()=>({width:0,height:0,getContext:()=>({drawImage(){},fillRect(){}})})};
test('source timer uses7200tick origin and original signed C integer formatting',()=>{
 const state={countStopped:true,countResults:false,countDownTicks:0,countElapsed:0};assert.equal(nativeRaceText(state),null);
 state.countStopped=false;assert.equal(nativeRaceText(state),'57:60');state.countElapsed=125;assert.equal(nativeRaceText(state),'56:60');
 state.countDownTicks=1200;assert.equal(nativeRaceText(state),'48:00');state.countDownTicks=0;state.countElapsed=7204;assert.equal(nativeRaceText(state),'0:-3');
 state.countStopped=true;state.countResults=true;assert.equal(nativeRaceText(state),'0:-3');
});
test('original boss prefix hides glove/checkpoint artwork while bonus and ordinary scenes draw them',()=>{
 const drawn=[],context={setTransform(){},clearRect(){drawn.length=0;},scale(){},drawImage(image){drawn.push(image);},save(){},beginPath(){},rect(){},clip(){},restore(){}};
 const hud=new InventoryHUD({width:640,height:480,getContext:()=>context,setAttribute(){}});hud.width=640;hud.height=480;
 hud.coin={frames:[{url:'coin',delay:1}]};hud.life={frames:[{url:'life',delay:1}]};hud.glyphs={};
 for(const key of ['mul',...'0123456789'])hud.glyphs[key]={url:`glyph-${key}`,left:0,advance:20};
 const glove='images/bonus/pictgrms/glove.bmp.keyed.png',checkpoint='images/bonus/pictgrms/chkpnt.bmp.keyed.png';
 for(const url of ['coin','life','images/misc/heart.bmp.keyed.png',glove,checkpoint,...Object.values(hud.glyphs).map(g=>g.url)])hud.images.set(url,url);
 const player={lives:3,health:100,gloves:1,coins:50,checkpoints:1};
 for(const [scene,extraInventory]of [['boss.04',false],['bonus.01',true],['level.01',true],['boss.01',false]]){
  hud.draw(player,500,scene);assert.equal(drawn.includes(glove),extraInventory,scene);assert.equal(drawn.includes(checkpoint),extraInventory,scene);
  assert.ok(drawn.includes('life'),scene);assert.ok(drawn.includes('coin'),scene);assert.equal(drawn.filter(x=>x==='glyph-mul').length,extraInventory?4:2,scene);
 }
});
test('PD102: an unchanged HUD is not redrawn; any drawn value changing redraws it',()=>{
 let clears=0;const context={setTransform(){},clearRect(){clears++;},scale(){},drawImage(){},save(){},beginPath(){},rect(){},clip(){},restore(){}};
 const hud=new InventoryHUD({width:640,height:480,getContext:()=>context,setAttribute(){}});hud.width=640;hud.height=480;
 hud.coin={frames:[{url:'coin',delay:1000}]};hud.life={frames:[{url:'life',delay:1}]};hud.glyphs={};
 for(const key of ['mul',...'0123456789'])hud.glyphs[key]={url:`glyph-${key}`,left:0,advance:20};
 const player={lives:3,health:100,gloves:1,coins:50,checkpoints:1};
 hud.draw(player,5000,'level.01');assert.equal(clears,1);hud.draw(player,5000,'level.01');hud.draw(player,5004,'level.01');assert.equal(clears,1);
 player.coins=51;hud.draw(player,5008,'level.01');assert.equal(clears,2);hud.draw(player,5008,'level.01',null,null,{pauseFont:{draw(){}}});assert.equal(clears,3);
});
