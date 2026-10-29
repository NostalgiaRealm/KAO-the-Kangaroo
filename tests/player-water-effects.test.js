import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayerWaterEffects} from '../src/game/player-water-effects.js';
import {NativeRandom} from '../src/game/pickups.js';
import {NativePlayer} from '../src/game/player.js';
import {NativeCamera} from '../src/game/camera.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/player-water-emulated.json',import.meta.url)));
const object=p=>({x:p[0],y:p[1],z:p[2]});
function normalized(e){
  if(e.sound)return e;
  const r={classId:e.classId};if(e.classId!==27)r.position=e.position;
  if(e.classId===25)r.max=e.max;
  if(e.classId===6)r.parameters=[e.param1,e.param2,e.param3];
  if(e.classId===5)Object.assign(r,{min:e.min,max:e.max,parameters:[e.param1,e.param2,e.param4],flags:e.flags});
  return r;
}

test('50 original water-height and strict underwater decisions preserve32tick probe threshold',()=>{
  for(const c of evidence.floorCases){
    const queries=[],p={position:object(c.position),tick:c.tick,coordinateZ:1},fx=new NativePlayerWaterEffects(p,{waterEnabled:c.enabled??1,floorAt:(pos,options)=>{queries.push({position:Object.values(pos),...options});return c.floor===null?null:{y:c.floor,surfaceFlags:(c.floorMaterial??6)*4};}});
    Object.assign(fx,{previousMaterial:c.previousMaterial,lastProbeTick:c.lastProbeTick??0,waterHeight:c.waterHeight??50});
    fx.floor({position:{...p.position,y:c.resolvedY},preGravityPosition:p.position,surfaceFlags:c.material*4});
    assert.equal(fx.waterHeight,c.native.waterHeight);assert.equal(fx.lastProbeTick,c.native.lastProbeTick);
    assert.equal(p.underwater,c.native.underwater);assert.deepEqual(queries,c.native.queries);
  }
});

test('43 original4689f0 cases match entry latches, sounds, periodic descriptor fields and RNG',()=>{
  for(const c of evidence.producerCases){
    const queries=[],events=[],random=new NativeRandom(c.seed??1),p={position:object(c.position),tick:c.tick,health:c.health??100,coordinateZ:1};
    const sounds={active:new Map(c.loopActive?[[77,{}]]:[]),play(sample){events.push({sound:'play',sample});sounds.active.set(77,{});return 77;},stop(id){events.push({sound:'stop',id});sounds.active.delete(id);}};
    const fx=new NativePlayerWaterEffects(p,{random,sea:{enabled:c.seaHeight!=null,height:c.seaHeight??0},sounds,
      floorAt:(pos,options)=>{queries.push({position:Object.values(pos),...options});return c.floor===null||c.floor===undefined?null:{y:c.floor};},spawn:r=>events.push(normalized(r))});
    Object.assign(fx,{waterHeight:c.waterHeight??50,seaInside:!!c.seaInside,wadingInside:!!c.wadingInside,loopSound:c.loopActive?77:null});p.underwater=!!c.underwater;
    fx.step();for(const e of fx.events)if(e.classId===27)events.push({classId:27});
    assert.deepEqual(events,c.native.events,JSON.stringify(c));assert.deepEqual(queries,c.native.queries);
    assert.equal(fx.seaInside,c.native.seaInside);assert.equal(fx.wadingInside,c.native.wadingInside);
    assert.equal(random.state,c.native.randomState);
  }
});

test('water reset preserves source cache and live voice, while replay capture preserves all latches',()=>{
  const p={tick:70,health:100,coordinateZ:-1,position:{x:10,y:20,z:30}},audio=[],fx=new NativePlayerWaterEffects(p,{random:new NativeRandom(1),sounds:{stop:id=>audio.push(id)}});
  Object.assign(fx,{waterHeight:80,lastProbeTick:64,previousMaterial:7,seaInside:true,wadingInside:true,loopSound:'voice'});p.underwater=true;
  const snapshot=fx.capture();fx.reset();assert.equal(fx.waterHeight,80);assert.equal(fx.lastProbeTick,64);assert.equal(fx.loopSound,null);assert.equal(p.underwater,false);assert.deepEqual(audio,[]);
  fx.restore(snapshot);assert.deepEqual(fx.capture(),snapshot);assert.equal(p.waterHeight,80);
});

test('player invokes water producer in the floor phase before contact resolution and camera uses HeadY clamp',()=>{
  const json=p=>JSON.parse(fs.readFileSync(new URL(p,import.meta.url))),model=json('../public/assets/models/charact/denis.win/output.bin.json'),definition=fs.readFileSync(new URL('../public/assets/text/charact/denis.win/anim3.def',import.meta.url),'utf8');
  const p=new NativePlayer(model,definition,{initialAnimation:'stop',position:{x:1,y:20,z:30},coordinateZ:-1});p.tick=20;
  const order=[],fx=new NativePlayerWaterEffects(p,{random:new NativeRandom(1),floorAt:(q,o)=>{order.push(['floor',o.above]);return{y:200,surfaceFlags:24};},spawn:r=>order.push(['spawn',r.classId])});
  p.update({}, {move(from,to,actor,context){context.afterFloor(to,{surfaceFlags:28,floorHeight:20});order.push(['contact']);return{position:to,floorHeight:20,surfaceFlags:28};}});
  assert.deepEqual(order,[['floor',150],['spawn',25],['floor',50],['spawn',6],['spawn',5],['contact']]);
  assert.equal(p.underwater,true);assert.equal(p.waterHeight,200);
  const camera=new NativeCamera(p,{'cma.target':60,'cma.origin':200});camera.update({},p);
  assert.equal(camera.target.y,Math.max(p.position.y,Math.fround(200-p.config.HeadY))+60);
  p.reset({x:0,y:0,z:0},0,'stop');assert.equal(p.underwater,false);assert.equal(fx.seaInside,false);
});
