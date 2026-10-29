import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';import {NativePlayerSliding} from '../src/game/sliding.js';import {TriangleWorld} from '../src/game/collision.js';
const modelPath=new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url),textPath=new URL('../decoded/charact/denis.win/anim3.def',import.meta.url),available=fs.existsSync(modelPath)&&fs.existsSync(textPath);
const model=available?JSON.parse(fs.readFileSync(modelPath)):null,text=available?fs.readFileSync(textPath,'utf8'):null;
const input={held:new Set(),pressed:new Set(),released:new Set()};
test('original ice material selects unattached SnowbordAni and applies momentum before body collision',{skip:!available},()=>{
 const p=new NativePlayer(model,text,{initialAnimation:'stop'}),sliding=new NativePlayerSliding(p),world=new TriangleWorld([{positions:[-1000,0,-1000,1000,0,-1000,1000,0,1000,-1000,0,1000],indices:[0,2,1,0,3,2],types:[5<<2,5<<2]}]);
 p.phase=4; //This fixture isolates the source graph-wrap sliding entry.
 p.update(input,world);assert.equal(sliding.mode,1);assert.equal(p.animation,'snowbord');assert.equal(p.sourceFrame,1);assert.equal(p.targetFrame,2);assert.equal(p.vehicle,undefined);
 const before=p.position.z;p.update(input,world);assert.equal(p.position.z-before,-3);assert.equal(p.health,100);
 const saved=sliding.snapshot();sliding.reset();sliding.restore(saved);assert.deepEqual(sliding.snapshot(),saved);
});
test('steep mode requires16 sampled frames, normalY below.8, ground and movement',{skip:!available},()=>{
 const p=new NativePlayer(model,text,{initialAnimation:'stop'}),s=new NativePlayerSliding(p);s.normal={x:.8,y:.6,z:0};s.floorPresent=true;
 for(let i=0;i<15;i++){p.position.x+=2;s.advance();assert.equal(s.mode,0);}
 p.position.x+=2;s.advance();assert.equal(s.mode,3);assert.equal(p.animation,'snowbord');
 const point={x:0,y:0,z:0};s.beforeCollision(point,{floorHeight:0,normal:{x:.8,y:.6,z:0},surfaceFlags:0});assert.deepEqual(point,{x:Math.fround(.8),y:Math.fround(.6),z:0});
 s.normal.y=.8;p.position.x+=2;s.advance();assert.equal(s.mode,0);assert.equal(p.animation,'stop');assert.equal(p.blendFrames,10);
});
