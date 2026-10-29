import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import vm from 'node:vm';
const source=fs.readFileSync(new URL('../src/main.js',import.meta.url),'utf8');
const section=(a,b)=>{const i=source.indexOf(a),j=source.indexOf(b,i);assert(i>=0&&j>i);return source.slice(i,j);};
function fixture(){
  const calls=[],node={textContent:''};
  const context=vm.createContext({calls,$:()=>node,status(){},showMode:m=>calls.push(['mode',m]),priorMode:'playing',lastAudioFrameMilliseconds:0,
    clock:{pause:()=>calls.push('clock.pause'),resume:()=>calls.push('clock.resume')},
    audio:{pauseGameplay:()=>calls.push('audio.pauseGameplay'),resumeGameplay:()=>calls.push('audio.resumeGameplay'),resume:()=>{calls.push('audio.resume');return Promise.resolve();}}});
  vm.runInContext(section('function resume() {',"$('#resume').onclick")+';globalThis.state=()=>hotkeyPaused;',context);
  return {context,calls};
}
//4484f0/4484b0 via 405a80: the P bit pauses timer/audio; clearing it resumes both.
test('P toggles a menu-less pause of the timer and audio',()=>{
  const {context,calls}=fixture();
  context.toggleHotkeyPause();assert.equal(context.state(),true);assert.deepEqual(calls,['clock.pause','audio.pauseGameplay']);
  calls.length=0;context.toggleHotkeyPause();assert.equal(context.state(),false);assert.deepEqual(calls,['audio.resumeGameplay','clock.resume','audio.resume']);
});
//The Escape menu clears only its own bit: the game stays held under P.
test('closing the pause menu keeps a P pause held',()=>{
  const {context,calls}=fixture();context.toggleHotkeyPause();calls.length=0;
  context.resume();assert.deepEqual(calls,[['mode','playing']]);assert.equal(context.state(),true);
});
test('the hotkey is limited to gameplay scenes without menu.enable and PAUSE is drawn centred at y200',()=>{
  assert.match(source,/e\.code!=='KeyP'\|\|e\.repeat\|\|mode!=='playing'\|\|!scene\|\|scene\.props\['menu\.enable'\]==='1'/);
  assert.match(fs.readFileSync(new URL('../src/hud.js',import.meta.url),'utf8'),/pauseFont\.draw\(c,'PAUSE',Math\.trunc\(w\/2\),200,1,\[255,255,255\],'center'\)/);
});
