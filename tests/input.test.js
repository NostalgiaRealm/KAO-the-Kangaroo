import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import vm from 'node:vm';
import { ActionInput, ACTIONS, attachInput } from '../src/platform/input.js';
import { menuControls, navigateMenuControls } from '../src/platform/menu-input.js';

const pad = (buttons=[], axes=[0,0], index=0) => ({connected:true,index,axes,buttons:Array.from({length:16},(_,i)=>({pressed:buttons.includes(i),value:buttons.includes(i)?1:0}))});
const state = (...pressed) => ({pressed:new Set(pressed)});
const main = fs.readFileSync(new URL('../src/main.js',import.meta.url),'utf8');
const section = (start,end) => {
  const first=main.indexOf(start),last=main.indexOf(end,first);
  assert.ok(first>=0&&last>first,`source section ${start}`);
  return main.slice(first,last);
};
const event = (type,props={}) => {
  const e=new Event(type,{cancelable:true});
  for(const [key,value] of Object.entries(props))Object.defineProperty(e,key,{value});
  return e;
};

class Control extends EventTarget {
  constructor(tagName,doc,props={}) {
    super();Object.assign(this,{tagName,ownerDocument:doc,disabled:false,hidden:false,value:'',clicks:0,type:'',min:'0',max:'1',step:'0.01',style:{},dataset:{}},props);
    this.classes=new Set();this.captures=new Set();
    this.classList={add:c=>this.classes.add(c),remove:c=>this.classes.delete(c),toggle:()=>{}};
  }
  matches() { return this.disabled; }
  getClientRects() { return this.hidden?[]:[{}]; }
  focus() { this.ownerDocument.activeElement=this; }
  click() { this.clicks++;if(this.tagName==='SUMMARY')this.parentElement.open=!this.parentElement.open;this.onclick?.(); }
  close() { this.open=false;this.dispatchEvent(new Event('close')); }
  setPointerCapture(id) { this.captures.add(id); }
  hasPointerCapture(id) { return this.captures.has(id); }
  releasePointerCapture(id) { this.captures.delete(id);this.dispatchEvent(event('lostpointercapture',{pointerId:id})); }
  stepUp(direction) { this.value=String(Math.max(Number(this.min),Math.min(Number(this.max),Math.round((Number(this.value)+Number(this.step)*direction)*1e6)/1e6))); }
}
function inputDOM() {
  const doc=new EventTarget();doc.activeElement=null;doc.defaultView={Event};
  const target=new EventTarget();target.tagName='CANVAS';
  const touch=new Control('BUTTON',doc,{dataset:{action:'jump'}});
  const saved=globalThis.document;globalThis.document=doc;
  const input=new ActionInput();let blurs=0;
  const detach=attachInput(input,{target,touchRoot:{querySelectorAll:()=>[touch]},onBlur:()=>blurs++});
  return {doc,target,touch,input,get blurs(){return blurs;},dispose(){detach();if(saved===undefined)delete globalThis.document;else globalThis.document=saved;}};
}

test('explicit clears require pad neutral, without blocking another pad or newly pressed actions',()=>{
  const input=new ActionInput();input.gamepads([pad([9],[0,-1])]);
  assert.deepEqual([...input.consume().pressed],['pause','forward']);input.clear();
  for(let i=0;i<8;i++){input.gamepads([pad([9],[0,-1])]);assert.equal(input.consume().pressed.size,0);assert.equal(input.held.size,0);}
  input.gamepads([pad([9,0],[0,-1]),pad([2],[0,0],1)]);
  assert.deepEqual([...input.consume().pressed],['jump','punch']);
  input.gamepads([pad([]),pad([],[0,0],1)]);input.consume();
  input.gamepads([pad([9],[0,-1])]);assert.deepEqual([...input.consume().pressed],['pause','forward']);
});

test('the real pause/resume handlers toggle once per released Start press',()=>{
  const nodes=new Map(),doc={activeElement:null};
  const $=selector=>{if(!nodes.has(selector))nodes.set(selector,new Control('DIV',doc));return nodes.get(selector);};
  const input=new ActionInput(),context=vm.createContext({input,$,syncIntroSkip(){},mode:'playing',priorMode:'menu',settings:{touch:'off'},syncTouchControls(){},scene:null,transitionPresentation:{fade:{mode:0},mask:{mode:0}},filmPreparation:null,pauseView:null,preparePauseMenu(){},nativeBossHud:()=>null,matchMedia:()=>({matches:false}),resize(){},clock:{pause(){},resume(){}},audio:{pause(){},pauseGameplay(){},resumeGameplay(){},resume:()=>Promise.resolve()},lastAudioFrameMilliseconds:0,status(){}});
  vm.runInContext(section('function showMode(', 'function resize(')+section('function pause(',"$('#resume').onclick"),context);
  context.transitionPresentation.mask.mode=1;vm.runInContext('pause()',context);assert.equal(context.mode,'playing');
  context.transitionPresentation.mask.mode=0;context.transitionPresentation.fade.mode=2;vm.runInContext('pause()',context);assert.equal(context.mode,'playing');
  vm.runInContext('pause({focusLoss:true})',context);assert.equal(context.mode,'paused');vm.runInContext('resume()',context);
  context.transitionPresentation.fade.mode=0;
  for(let i=0;i<6;i++){
    input.gamepads([pad([9])]);
    if(input.consume().pressed.has('pause'))vm.runInContext("mode==='paused'?resume():pause()",context);
    assert.equal(context.mode,'paused');
  }
  input.gamepads([pad()]);input.consume();input.gamepads([pad([9])]);
  assert.ok(input.consume().pressed.has('pause'));vm.runInContext('resume()',context);
  input.gamepads([pad([9])]);assert.equal(input.consume().pressed.size,0);assert.equal(context.mode,'playing');
});

test('ordinary consumption and retry held-state copying do not require neutral',()=>{
  const input=new ActionInput();input.key('Space',true);input.gamepads([pad([],[0,-1])]);
  const before=input.consume(),retry={held:new Set(before.held),pressed:new Set(),released:new Set()};
  assert.deepEqual([...retry.held],['jump','forward']);
  for(let i=0;i<5;i++){input.gamepads([pad([],[0,-1])]);const next=input.consume();assert.deepEqual([...next.held],['jump','forward']);assert.equal(next.pressed.size,0);}
});

test('held key repeat cannot enter a new mode, fresh keydown recovers an off-tab release',()=>{
  const dom=inputDOM();try{
    dom.target.dispatchEvent(event('keydown',{code:'Space',repeat:false}));assert.ok(dom.input.consume().pressed.has('jump'));
    dom.input.clear();
    const repeated=event('keydown',{code:'Space',repeat:true});dom.target.dispatchEvent(repeated);
    assert.ok(repeated.defaultPrevented);assert.equal(dom.input.consume().held.size,0);
    dom.target.dispatchEvent(event('keyup',{code:'Space'}));dom.target.dispatchEvent(event('keydown',{code:'Space',repeat:false}));
    assert.ok(dom.input.consume().pressed.has('jump'));
    dom.target.dispatchEvent(new Event('blur'));assert.equal(dom.input.held.size,0);
    dom.target.dispatchEvent(event('keydown',{code:'Space',repeat:false}));assert.ok(dom.input.consume().pressed.has('jump'));
  }finally{dom.dispose();}
});

test('keys handled natively by a button are still suppressed across a modal clear',()=>{
  const dom=inputDOM();try{
    const button=new Control('BUTTON',dom.doc);
    dom.target.dispatchEvent(event('keydown',{code:'Enter',repeat:false,target:button}));
    assert.equal(dom.input.held.size,0);dom.input.clear();
    const repeated=event('keydown',{code:'Enter',repeat:true,target:button});dom.target.dispatchEvent(repeated);
    assert.ok(repeated.defaultPrevented);assert.equal(dom.input.held.size,0);
  }finally{dom.dispose();}
});

test('disconnect removes only that controller, including suppressed state',()=>{
  const dom=inputDOM();try{
    dom.input.gamepads([pad([0]),pad([0],[0,0],1)]);dom.input.consume();
    dom.target.dispatchEvent(event('gamepaddisconnected',{gamepad:{index:0}}));assert.ok(dom.input.held.has('jump'));
    dom.input.clear();dom.input.gamepads([]);assert.equal(dom.input.blockedPads.size,0);
    dom.input.gamepads([pad([0])]);assert.ok(dom.input.consume().pressed.has('jump'));
  }finally{dom.dispose();}
});

for(const boundary of ['blur','orientationchange','visibilitychange','explicit-clear'])test(`${boundary} clears logical touch, visual state and pointer capture`,()=>{
  const dom=inputDOM();try{
    dom.touch.dispatchEvent(event('pointerdown',{pointerId:1}));dom.touch.dispatchEvent(event('pointerdown',{pointerId:2}));
    assert.ok(dom.input.held.has('jump'));assert.ok(dom.touch.classes.has('held'));assert.equal(dom.touch.captures.size,2);
    if(boundary==='explicit-clear')dom.input.clear();
    else if(boundary==='visibilitychange'){dom.doc.hidden=true;dom.doc.dispatchEvent(new Event(boundary));}
    else dom.target.dispatchEvent(new Event(boundary));
    assert.equal(dom.input.held.size,0);assert.equal(dom.touch.classes.size,0);assert.equal(dom.touch.captures.size,0);
    assert.equal(dom.blurs,boundary==='explicit-clear'?0:1);
    dom.touch.dispatchEvent(event('pointerup',{pointerId:1}));assert.equal(dom.input.consume().pressed.size,0);
  }finally{dom.dispose();}
});
test('one touch cancellation does not remove a second finger on the same button',()=>{
  const dom=inputDOM();try{
    for(const pointerId of[1,2])dom.touch.dispatchEvent(event('pointerdown',{pointerId}));
    dom.touch.dispatchEvent(event('pointercancel',{pointerId:1}));assert.ok(dom.input.held.has('jump'));assert.ok(dom.touch.classes.has('held'));
    dom.touch.dispatchEvent(event('lostpointercapture',{pointerId:2}));assert.equal(dom.input.held.size,0);assert.equal(dom.touch.classes.size,0);
  }finally{dom.dispose();}
});

function controlsFixture(){
  const doc={activeElement:null,defaultView:{Event}},select=new Control('SELECT',doc);
  select.options=[{value:'auto'},{value:'disabled',disabled:true},{value:'1920x1080'}];select._index=0;
  Object.defineProperty(select,'selectedIndex',{get(){return this._index;},set(v){this._index=v;this.value=this.options[v].value;}});select.selectedIndex=0;
  const range=new Control('INPUT',doc,{type:'range',value:'0.5',step:'0.01'}),summary=new Control('SUMMARY',doc,{parentElement:{open:false}}),button=new Control('BUTTON',doc);
  const disabled=new Control('BUTTON',doc,{disabled:true}),hidden=new Control('SELECT',doc,{hidden:true});
  const controls=[select,disabled,hidden,range,summary,button],container={ownerDocument:doc,querySelectorAll:()=>controls};
  return {doc,select,range,summary,button,container};
}
test('controller menu navigation reaches visible enabled select/range/summary/buttons and wraps',()=>{
  const f=controlsFixture();assert.deepEqual(menuControls(f.container),[f.select,f.range,f.summary,f.button]);
  for(const expected of[f.select,f.range,f.summary,f.button,f.select]){navigateMenuControls(f.container,state('backward'));assert.equal(f.doc.activeElement,expected);}
  navigateMenuControls(f.container,state('forward'));assert.equal(f.doc.activeElement,f.button);
  f.doc.activeElement=null;navigateMenuControls(f.container,state('forward'));assert.equal(f.doc.activeElement,f.button);
});
test('controller changes select/range with native settings events, respecting bounds and disabled options',()=>{
  const f=controlsFixture(),events=[];
  for(const control of[f.select,f.range])for(const name of['input','change'])control.addEventListener(name,e=>events.push([e.type,control.value,e.bubbles]));
  f.select.focus();navigateMenuControls(f.container,state('turnRight'));
  assert.equal(f.select.value,'1920x1080');assert.deepEqual(events,[['input','1920x1080',true],['change','1920x1080',true]]);
  navigateMenuControls(f.container,state('turnRight'));assert.equal(events.length,2);
  navigateMenuControls(f.container,state('turnLeft'));assert.equal(f.select.value,'auto');
  f.range.focus();navigateMenuControls(f.container,state('turnRight'));assert.equal(f.range.value,'0.51');
  f.range.value='1';const count=events.length;navigateMenuControls(f.container,state('turnRight'));assert.equal(events.length,count);
  navigateMenuControls(f.container,state('turnLeft'));assert.equal(f.range.value,'0.99');
});
test('confirm opens the binding summary and activates buttons without pretending to click select/range',()=>{
  const f=controlsFixture();f.summary.focus();assert.ok(navigateMenuControls(f.container,state(),{confirm:true}).activated);assert.ok(f.summary.parentElement.open);
  f.button.focus();navigateMenuControls(f.container,state(),{confirm:true});assert.equal(f.button.clicks,1);
  for(const control of[f.select,f.range]){control.focus();assert.equal(navigateMenuControls(f.container,state(),{confirm:true}).activated,false);assert.equal(control.clicks,0);}
});

function mainUIFixture(){
  const doc={activeElement:null,querySelector:()=>null,querySelectorAll:()=>[nodes.get('#options')]},nodes=new Map();
  const $=s=>{if(!nodes.has(s))nodes.set(s,new Control('BUTTON',doc,{id:s.slice(1)}));return nodes.get(s);};
  $('#options').tagName='DIALOG';$('#options').open=true;
  const input=new ActionInput(),context=vm.createContext({input,$,document:doc,mode:'paused',captureAction:null,optionsView:null,settings:{bindings:{}},ACTIONS,navigateMenuControls,bindings(){},openOptions(){},openOriginalOptions(){},menuSliderRepeat:{control:null,direction:0,next:0},uiTick:0,menuChange:null,storageProblem:'',audio:{volumes(){}},resize(){},store:{saveSettings:s=>s},showMode(){},window:{addEventListener:(name,fn)=>{if(name==='keydown')context.keyCapture??=fn;}}});
  vm.runInContext(section('function cancelBindingCapture()',"$('#settings-form').oninput"),context);
  vm.runInContext(section("$('#settings-form').oninput",'function bindings()'),context);
  vm.runInContext(section('function restoreBindings()',"$('#load-scene').onclick"),context);
  vm.runInContext(section("window.addEventListener('keydown', e => {",'attachInput(input,'),context);
  vm.runInContext(section('function menuInput(', 'function currentSoundListener('),context);
  return {context,input,$,doc};
}
for(const dismissal of['back','save','cancel','close','restore'])test(`real Options ${dismissal} handler cancels pending capture before another gameplay key`,()=>{
  const f=mainUIFixture();f.context.captureAction='jump';
  if(dismissal==='back')f.$('#close-options').onclick();
  else if(dismissal==='save')f.$('#settings-form').onsubmit({preventDefault(){}});
  else if(dismissal==='restore')f.$('#restore-bindings').onclick();
  else f.$('#options').dispatchEvent(new Event(dismissal));
  assert.equal(f.context.captureAction,null);
  f.context.keyCapture({code:'KeyW',repeat:false,preventDefault(){assert.fail('dismissed capture consumed key');},stopImmediatePropagation(){}});
  assert.equal(f.context.settings.bindings.jump,undefined);assert.deepEqual([...f.input.bindings.jump],['Space']);
});
test('real binding capture ignores repeats and suppresses the accepted key until release',()=>{
  const f=mainUIFixture();f.context.captureAction='jump';
  const key={code:'KeyJ',repeat:true,preventDefault(){},stopImmediatePropagation(){}};
  f.context.keyCapture(key);assert.equal(f.context.captureAction,'jump');
  f.context.keyCapture({...key,repeat:false});assert.equal(f.context.captureAction,null);assert.deepEqual([...f.input.bindings.jump],['KeyJ']);
  f.input.key('KeyJ',true);assert.equal(f.input.held.size,0);
  f.input.key('KeyJ',false);f.input.key('KeyJ',true);assert.ok(f.input.held.has('jump'));
});
test('real modal Pause closes the dialog and cannot resume or pass held controller actions through',()=>{
  const f=mainUIFixture();f.doc.querySelector=()=>f.$('#options');f.context.captureAction='jump';
  f.input.gamepads([pad([9,0])]);f.context.actions=f.input.consume();
  assert.equal(vm.runInContext('menuInput(actions)',f.context),true);assert.equal(f.context.mode,'paused');assert.equal(f.$('#options').open,false);assert.equal(f.context.captureAction,null);
  f.input.gamepads([pad([9,0])]);assert.equal(f.input.consume().held.size,0);
});
test('controller adjustment uses the real settings handler and Save persistence',()=>{
  const f=mainUIFixture(),controls=controlsFixture();controls.range.name='masterVolume';
  controls.range.addEventListener('input',()=>f.$('#settings-form').oninput({target:controls.range}));
  controls.range.focus();navigateMenuControls(controls.container,state('turnRight'));
  assert.equal(f.context.settings.masterVolume,0.51);
  let saved;f.context.store.saveSettings=s=>{saved={...s};return s;};f.$('#settings-form').onsubmit({preventDefault(){}});
  assert.equal(saved.masterVolume,0.51);
});
test('the actual focus/orientation callback cancels binding capture before pausing',()=>{
  const f=mainUIFixture();let callback,pauses=0;
  f.context.attachInput=(_input,options)=>{callback=options.onBlur;};f.context.pause=()=>pauses++;
  vm.runInContext(main.split('\n').find(line=>line.startsWith('attachInput(input,')),f.context);
  f.context.captureAction='jump';callback();assert.equal(f.context.captureAction,null);assert.equal(pauses,1);
});
test('every shipped original action has keyboard, standard controller and touch access',()=>{
  const html=fs.readFileSync(new URL('../index.html',import.meta.url),'utf8');
  const touch=new Set([...html.matchAll(/data-action="([^"]+)"/g)].map(m=>m[1]));
  //The movement stick declares the four tank directions it drives.
  for(const m of html.matchAll(/data-stick-actions="([^"]+)"/g))for(const action of m[1].split(' '))touch.add(action);
  assert.ok(html.includes('id="pause-button"'));touch.add('pause');
  const controller=new Set();for(let button=0;button<16;button++){const input=new ActionInput();input.gamepads([pad([button])]);for(const action of input.held)controller.add(action);}
  for(const [action,definition] of Object.entries(ACTIONS)){
    assert.ok(controller.has(action),`${action}: controller`);assert.ok(touch.has(action),`${action}: touch`);
    const input=new ActionInput();input.key(definition.keys[0],true);assert.ok(input.held.has(action),`${action}: keyboard`);
  }
});

test('original menu navigation stops at first and last enabled controls',()=>{
  const f=controlsFixture();f.select.focus();
  navigateMenuControls(f.container,state('forward'),{wrap:false});assert.equal(f.doc.activeElement,f.select);
  f.button.focus();navigateMenuControls(f.container,state('backward'),{wrap:false});assert.equal(f.doc.activeElement,f.button);
  navigateMenuControls(f.container,state('forward'),{wrap:false});assert.equal(f.doc.activeElement,f.summary);
});
