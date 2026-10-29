import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeEvents,parseEventProgram} from '../src/game/events.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/event-booleans-emulated.json',import.meta.url)));

test('Boolean spellings match the original literal parser, including mixed-case FALSE',()=>{
 for(const row of fixture.literals){
  const c=parseEventProgram(`b_test.vSet(${row.text})`).rules[0].actions[0];
  if(row.result===3)assert.equal(c.args[0],Boolean(row.value),row.text);
  else assert.deepEqual(c.args[0],{reference:row.text.toLowerCase()},row.text);
 }
});
test('all original Boolean handlers match native execution, including aliasing',()=>{
 for(const row of fixture.operations){
  const e=new NativeEvents('','');e.variables.set('b_left',Boolean(row.left));e.variables.set('b_right',Boolean(row.right));
  const arg=['bvalue','vnot'].includes(row.method)?'':row.method==='vset'?(row.right?'TRUE':'FALSE'):row.same?'b_left':'b_right';
  const c=parseEventProgram(`b_left.${row.method}(${arg})`).rules[0].actions[0];
  assert.equal(Number(e.invoke(c)),row.result,JSON.stringify(row));assert.equal(Number(e.variables.get('b_left')),row.stored);assert.equal(Number(e.variables.get('b_right')),row.source);
 }
});
test('delayed Boolean copy and XOR read the source at execution time',()=>{
 const e=new NativeEvents('b_src.vSet(TRUE), b_dst.vCopy(b_src):2, b_flip.vXor(b_src):2, b_src.vSet(FALSE):1','');e.start();
 e.update(4);e.update(8);assert.equal(e.variables.get('b_dst'),false);assert.equal(e.variables.get('b_flip'),false);assert.equal(e.unsupported.size,0);
});
test('shipped Level3 plates2/3 open the gate after65 frames and can toggle again',()=>{
 const scene=JSON.parse(fs.readFileSync(new URL('../public/assets/scenes/level.03.json',import.meta.url))),standing=new Set(),paused=new Map(),calls=[];
 // Geometry is represented by controlled bHeroStand/bPause observations.
 // This is the real shipped script, not a completed gameplay route.
 const e=new NativeEvents(scene.scripts.prog_ini,scene.scripts.prog_run,{resolve:c=>()=>{
  if(c.method==='bherostand')return standing.has(c.object);
  if(c.method==='bpause')return paused.get(c.object)??true;
  if(c.method.startsWith('b'))return false;
  if(c.method==='vpause'){paused.set(c.object,c.args[0]);calls.push({tick:e.tick,object:c.object,paused:c.args[0]});}
  return true;
 }});e.start();standing.add('o_podest2');e.update(0);standing.delete('o_podest2');standing.add('o_podest3');e.update(4);standing.clear();
 assert.equal(e.variables.get('b_p2'),true);assert.equal(e.variables.get('b_p3'),true);assert.equal(e.variables.get('b_krata4down'),false);
 for(let tick=8;tick<=328;tick+=4)e.update(tick);
 assert.deepEqual(calls.filter(c=>c.object==='o_krata4'&&!c.paused),[{tick:264,object:'o_krata4',paused:false}]);
 assert.equal(e.variables.get('b_anim2'),false);assert.equal(e.variables.get('b_anim3'),false);
 standing.add('o_podest2');e.update(332);assert.equal(e.variables.get('b_p2'),false);assert.equal(e.unsupported.size,0);
});
