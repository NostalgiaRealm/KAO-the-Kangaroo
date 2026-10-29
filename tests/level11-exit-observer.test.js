import assert from 'node:assert/strict';
import test from 'node:test';
import fs from 'node:fs';
import {createLevel11ExitObserver,validateLevel11ExitRoute} from '../tools/level11_exit_observer.mjs';

const request=()=>({tick:300,mode:'playing',scene:'level.11',state:{x:17130,y:-84,z:-3550,health:50,fallTicks:0},playerLeave:{transition:{kind:'next',target:'statek.24',start:280,due:405}}});
const map=()=>({tick:405,mode:'worldmap',scene:null,state:null,loading:false,playerLeave:null,map:{selected:11,sceneId:'level.12',unlocked:Array.from({length:31},(_,i)=>i<=11)}});
test('dedicated route and actual exact request then map observation; no completion claim',()=>{
 const route=JSON.parse(fs.readFileSync(new URL('../tools/routes/level11-original-finish.json',import.meta.url)));
 assert.equal(validateLevel11ExitRoute(route,'original-finish').target,'statek.24');
 const observer=createLevel11ExitObserver(),pending=observer.update(request());
 assert.equal(pending.kind,'pending');
 assert.equal(observer.update({...request(),tick:350}).kind,'pending');
 const arrived=observer.update(map());assert.equal(arrived.kind,'map-observed');
 assert.equal(arrived.success,undefined);assert.equal(arrived.completed,undefined);
 assert.equal(arrived.request.tick,300);
});
test('wrong transition, volume, death, pause, missing request and map selection reject',()=>{
 assert.equal(createLevel11ExitObserver().update(map()).kind,'error');
 for(const mutate of [o=>o.playerLeave.transition.kind='bonus',o=>o.playerLeave.transition.target='level.12',o=>o.playerLeave.transition.due++,o=>o.state.x=17000,o=>o.state.y=-147,o=>o.state.health=0,o=>o.state.fallTicks=1]){
  const o=request();mutate(o);assert.equal(createLevel11ExitObserver().update(o).kind,'error');
 }
 for(const o of [{mode:'paused'}, {...request(),mode:'paused'}, {...request(),state:{...request().state,health:0}}, {...map(),map:{...map().map,selected:10}}, {...map(),loading:true}]){
  const observer=createLevel11ExitObserver();observer.update(request());assert.equal(observer.update(o).kind,'error');
 }
});
test('ordinary active observations do nothing, cannot invent transition evidence',()=>{
 const observer=createLevel11ExitObserver(),o=request();delete o.playerLeave;
 assert.deepEqual(observer.update(o),{kind:'none',request:null});
 assert.equal(observer.update({...o,mode:'worldmap',map:map().map}).kind,'error');
});
