import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerActionAudio} from '../src/game/player-action-audio.js';
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {NativeVehicles} from '../src/game/vehicles.js';
import {NativePlayerContacts} from '../src/game/player-contacts.js';
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const model=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('public/assets/text/charact/denis.win/anim3.def');
const assets=json('public/assets/manifest.json').audio;
function setup(animation='jmp4'){
  const p=new NativePlayer(model,definition,{initialAnimation:animation,position:{x:12.25,y:34.5,z:56.75}});
  Object.assign(p,{phase:4,tick:100,rootScale:0,noGndFrames:8});
  const sounds=new NativeSoundEvents(assets),audio=new NativePlayerActionAudio(p,{sounds});return {p,sounds,audio};
}
const adapter=floor=>({move:(from,to)=>({position:{...from},floorHeight:floor,floorQueryFound:Number.isFinite(floor),grounded:Number.isFinite(floor),collisionSucceeded:true})});

test('real quarter graph emits the native impact for ground, prolonged fall and both death paths',()=>{
  for(const kind of ['ground','fall','death','death-mode2']){
    const {p,sounds}=setup();
    if(kind==='fall')p.noGndFrames=15;
    if(kind.startsWith('death'))p.health=0;
    if(kind==='death-mode2')p.deathMode=2;
    p.update({held:new Set()},adapter(kind==='ground'?p.position.y:null));
    const cue=sounds.drain();
    assert.equal(p.animation,kind==='ground'?'stop':kind==='fall'?'fly':'falldie',kind);
    assert.deepEqual(cue.map(e=>e.type),['play','update'],kind);
    assert.equal(cue[0].sample,'engine/impact');assert.equal(cue[0].near,512);assert.equal(cue[0].far,1024);
    assert.equal(cue[1].volume,kind==='fall'?1:0.9000000357627869,kind);
  }
});

test('impact capture follows mode controls and precedes ledge selection, only on quarter wraps',()=>{
  for(const mode of ['control-clear','ledge-clear','between-wrap']){
    const {p,sounds}=setup();
    if(mode==='control-clear')p.sliding={advance(){p.transition({target:'snowbord',targetFrame:0,blend:0,multipliers:[0,0,0,0],rootScale:0});return true;}};
    if(mode==='ledge-clear')p.ledge={applyCorrection(){},tryCatch(){p.transition({target:'hang',targetFrame:0,blend:0,multipliers:[0,0,0,0],rootScale:0});return true;}};
    if(mode==='between-wrap')p.phase=3;
    p.update({held:new Set()},adapter(null));
    const cues=sounds.drain().filter(e=>e.type==='play');
    assert.equal(cues.length,mode==='ledge-clear'?1:0,mode);
    if(cues.length)assert.equal(cues[0].sample,'engine/impact');
  }
});

test('real vehicle displacement probes push before obstacle and quarter input release',()=>{
  const {p,sounds,audio}=setup('stop'),order=[];
  const push={active:{id:1},records:new Map([[1,{bounds:{min:[90,200,280],max:[110,220,320]}}]]),
    advance(position,{testOnly}){order.push(['push-test',testOnly]);return 0;},release(){order.push(['release']);this.active=null;}};
  p.pushables=push;
  const play=sounds.play.bind(sounds);sounds.play=(...args)=>{order.push(['play',args[0]]);return play(...args);};
  const board=json('public/assets/models/objects/decha/output.bin.json'),control=read('public/assets/text/objects/decha/control.def');
  const vehicles=new NativeVehicles(p,[{model:'decha',name:'board',sourceOffset:7,flags:0x2000,position:[12.25,34.5,56.75],rotationRaw:[0,0,0]}],{
    models:{decha:board},definitions:{decha:control},floorAt:()=>({y:34.5,surfaceFlags:8,normal:{x:0,y:1,z:0}}),
    sphereContacts:()=>{order.push(['obstacle']);assert.equal(audio.pushActive,!!push.active);return [];}});
  vehicles.attach(7);p.update({held:new Set()});
  assert.deepEqual(order.slice(0,4),[['push-test',true],['play','engine/push'],['obstacle'],['release']]);
  assert.equal(order.filter(e=>e[0]==='push-test').length,1);
  assert.equal(audio.pushActive,true,'input clears pointer after this tick sound producer');
  p.update({held:new Set()});assert.equal(audio.pushActive,false);
  assert.equal(sounds.drain().filter(e=>e.type==='play').length,1);
});

// Original push-input-release-next-tick: the rollback probe/audio precedes
// input; released ownership prevents the later four-unit translation.
test('quarter release prevents push commit while held input commits only after sampling',()=>{
  for(const forward of [false,true]){
    const {p,sounds}=setup('stop'),order=[];let committed=0;
    const push={active:{id:1},records:new Map([[1,{bounds:{min:[90,200,280],max:[110,220,320]}}]]),
      advance(position,{testOnly}){order.push(testOnly?'probe':'commit');if(!testOnly)committed=4;return 0;},
      release(){order.push('release');this.active=null;}};
    const contacts=new NativePlayerContacts(p,{pushables:push});
    p.update({held:new Set(forward?['forward']:[])},{
      move:(from,to)=>{contacts.beforeMove(to);contacts.afterMove();order.push('body-return');return {position:{...from},floorHeight:from.y,grounded:true,collisionSucceeded:true};},
      afterInput:()=>order.push('input-sampled')});
    assert.equal(committed,forward?4:0);
    assert.equal(order.filter(e=>e==='probe').length,1);
    if(forward)assert.ok(order.indexOf('commit')>order.indexOf('input-sampled'));
    else assert.deepEqual(order,['probe','body-return','release','input-sampled']);
    assert.equal(sounds.drain().filter(e=>e.type==='play'&&e.sample==='engine/push').length,1);
  }
});
