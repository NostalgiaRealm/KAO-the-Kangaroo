import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {InventoryHUD,nativeBossHud} from '../src/hud.js';
//PD102: the dimmed heart backdrop is pre-rendered on its own canvas.
globalThis.document??={createElement:()=>({width:0,height:0,getContext:()=>({drawImage(){},fillRect(){}})})};

const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/boss-hud-emulated.json',import.meta.url)));
const types={101:6,102:1,103:3,104:4};
function fixture(){
 const draws=[],context={setTransform(){},clearRect(){draws.length=0;},scale(){},drawImage(image,...args){draws.push({image,args});}};
 const canvas={width:640,height:480,getContext:()=>context,setAttribute(name,value){this[name]=value;}};
 const hud=new InventoryHUD(canvas);hud.width=640;hud.height=480;
 hud.coin={frames:[{url:'coin',delay:1}]};hud.life={frames:[{url:'life',delay:1}]};hud.glyphs={};
 for(const key of['mul',...'0123456789'])hud.glyphs[key]={url:'glyph-'+key,left:0,advance:20};
 for(const url of['coin','life','images/misc/heart.bmp.keyed.png',...[1,2,3,4].map(i=>`images/misc/bosses/${i}.tga.png`),...Object.values(hud.glyphs).map(g=>g.url)])hud.images.set(url,url);
 return {hud,draws,canvas,player:{lives:2,health:100,gloves:0,coins:246,checkpoints:1}};
}

test('actual HUD canvas submissions match original boss draw rectangles/counts across native fixture cases',()=>{
 const {hud,draws,canvas,player}=fixture();
 assert.ok(evidence.renderCases.length>0);
 for(const row of evidence.renderCases){
  // Native handle0 is a controlled valid-device-handle probe, not one of the
  // four loaded asset identifiers returned by this fixture's initializer.
  if(row.texture===0)continue;
  const boss={requiredHits:row.requiredHits,hits:row.hits,enemies:{actors:[{specialType:types[row.texture]??0}]}};
  const before=JSON.stringify(boss);
  hud.draw(player,row.tick,'boss.fixture',null,boss);
  const actual=draws.filter(d=>typeof d.image==='string'&&d.image.includes('/misc/bosses/')).map(d=>({texture:Number(/\/(\d)\.tga/.exec(d.image)[1])+100,x:d.args[0],y:d.args[1],width:d.args[2],height:d.args[3]}));
  const expected=row.native.draws.map(({texture,x,y,width,height})=>({texture,x,y,width,height}));
  assert.deepEqual(actual,expected,JSON.stringify(row));assert.equal(JSON.stringify(boss),before);
  if(types[row.texture])assert.match(canvas['aria-label'],new RegExp(`boss hits remaining ${Math.max(0,row.requiredHits-row.hits)}`));
 }
});

test('boss HUD texture selection matches original initialization actor order and final boss omission',()=>{
 assert.ok(evidence.initialization.length>0);
 for(const row of evidence.initialization){
  const boss={requiredHits:row.requiredHits,hits:row.hits,enemies:{actors:row.types.map(specialType=>({specialType}))}};
  const actual=nativeBossHud(boss);
  assert.equal(actual?.texture??null,row.texture===-1?null:`images/misc/bosses/${row.texture-100}.tga.png`,row.name);
  if(actual)assert.deepEqual(Array.from({length:actual.remaining},(_,i)=>actual.x+i*actual.step),row.nativeDraws.map(d=>d.x),row.name);
 }
 assert.equal(nativeBossHud(null),null);
});

test('remaining boss icons keep their original left edge and center anchor under wide/portrait layout',()=>{
 const boss={requiredHits:4,hits:0,enemies:{actors:[{specialType:6}]}};
 for(const width of[640,1280*480/720]){
  const before=nativeBossHud(boss,width);boss.hits=1;const after=nativeBossHud(boss,width);
  assert.equal(after.x,before.x);assert.equal(after.x,Math.trunc(width/2)-120);assert.equal(after.remaining,3);
  boss.hits=0;
 }
});
