import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import { NativeEvents, parseEventProgram } from '../src/game/events.js';

test('event macros retain quoted strings, concatenation and nested difficulty masks', () => {
  const p = parseEventProgram(`define n 01
define rule b_flag##n.bValue() -> vText("n, ? unchanged"), b_flag##n.vSet(F):10:20:30
#if skill12
rule
if medium
b_inner.vSet(T)
el
b_other.vSet(T)
fi
#endif`);
  assert.deepEqual(p.diagnostics, []);
  assert.deepEqual(p.rules.map(r => r.mask), [6, 2, 4]);
  assert.equal(p.rules[0].conditions[0].object, 'b_flag01');
  assert.equal(p.rules[0].actions[0].args[0], 'n, ? unchanged');
  assert.deepEqual(p.rules[0].actions[1].delays, [10, 20, 30, 30]);
});
test('native delayed commands run before conditions and preserve swap removal order', () => {
  const seen = [];
  const e = new NativeEvents('vText("a"):2, vText("b"):2, vText("c"):2, b_ready.vSet(T):1',
    'b_ready.bValue() -> vText("rule"), b_ready.vSet(F)', {
      resolve: c => c.method === 'vtext' ? () => seen.push(c.args[0]) : undefined,
    });
  e.start(); e.update(0); assert.deepEqual(seen, []);
  e.update(4); assert.deepEqual(seen, ['rule']);
  e.update(8); assert.deepEqual(seen, ['rule', 'a', 'c', 'b']);
});
test('seconds delays truncate to native animation frames before scheduling', () => {
  const program = parseEventProgram('vText("later"):1s:0.5s');
  assert.deepEqual(program.diagnostics, []);
  assert.deepEqual(program.rules[0].actions[0].delays, [31,15,15,15]);
});
test('unsupported predicates never activate a false branch or invent gameplay state', () => {
  const e = new NativeEvents('', 'c_boss.bDead() -> b_win.vSet(T) ? b_lose.vSet(T)');
  e.start(); e.update(4);
  assert.equal(e.variables.size, 0); assert.equal(e.unsupported.size, 1);
});
test('Windows object suffix selection matches original resolver and omits only excluded commands',()=>{
  const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/event-platform-emulated.json',import.meta.url)));
  for(const c of fixture.cases.filter(c=>c.platformFlag===0)){
    const p=parseEventProgram(`${c.object}.vPlay(0,0)`);assert.deepEqual(p.diagnostics,[]);
    assert.equal(p.rules[0].actions.length,c.result===3?1:0,c.object);
    assert.equal(p.platformExcluded.length,c.result===1?1:0,c.object);
    if(c.result===3)assert.equal(p.rules[0].actions[0].object,c.object.toLowerCase());
  }
  const seen=[],e=new NativeEvents('a_owl$dc.vPlay(0,0), vText("$dc stays literal")',
    'a_owl$dc.bFrame(1) & b_ready.bValue() -> vText("ready") ? vText("waiting")',
    {resolve:c=>c.method==='vtext'?()=>seen.push(c.args[0]):undefined});
  e.start();e.update(0);assert.deepEqual(seen,['$dc stays literal','waiting']);assert.equal(e.unsupported.size,0);
});
test('shipped scripts in every scene parse without dropping statements', () => {
  const file = new URL('../public/assets/manifest.json', import.meta.url);
  if (!fs.existsSync(file)) return;
  const manifest = JSON.parse(fs.readFileSync(file)); let rules = 0;
  for (const item of manifest.scenes) {
    const scene = JSON.parse(fs.readFileSync(new URL('../public' + item.url, import.meta.url)));
    const e = new NativeEvents(scene.scripts.prog_ini, scene.scripts.prog_run);
    assert.deepEqual(e.diagnostics, [], item.id); rules += e.initial.rules.length + e.running.rules.length;
  }
  assert.equal(manifest.scenes.length, 65); assert.equal(rules, 3272);
});
