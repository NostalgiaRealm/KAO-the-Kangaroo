import test from 'node:test';
import assert from 'node:assert/strict';
import {stickActions,isTouchDevice,touchControlsEnabled,attachTouchStick,STICK_ACTIONS} from '../src/platform/touch-controls.js';
import {ActionInput} from '../src/platform/input.js';

test('the stick gives eight-way tank directions with a dead zone',()=>{
  const r=100,at=deg=>stickActions(Math.cos(deg*Math.PI/180)*80,-Math.sin(deg*Math.PI/180)*80,r);
  assert.deepEqual(stickActions(10,-10,r),[]);
  assert.deepEqual(at(90),['forward']);assert.deepEqual(at(270),['backward']);
  assert.deepEqual(at(180),['turnLeft']);assert.deepEqual(at(0),['turnRight']);
  assert.deepEqual(at(45),['forward','turnRight']);assert.deepEqual(at(135),['forward','turnLeft']);
  assert.deepEqual(at(225),['backward','turnLeft']);assert.deepEqual(at(315),['backward','turnRight']);
  assert.deepEqual(at(80),['forward']);assert.deepEqual(at(60),['forward','turnRight']);
  for(let deg=0;deg<360;deg+=3)for(const a of at(deg))assert.ok(STICK_ACTIONS.includes(a));
});

test('touch screens are detected from the device, and Auto also follows a real touch',()=>{
  const media=matches=>()=>({matches});
  assert.equal(isTouchDevice({navigator:{userAgent:'Mozilla/5.0 (Linux; Android 14) Mobile',maxTouchPoints:5},matchMedia:media(true)}),true);
  assert.equal(isTouchDevice({navigator:{userAgent:'Mozilla/5.0 (Macintosh)',platform:'MacIntel',maxTouchPoints:5},matchMedia:media(false)}),true);
  assert.equal(isTouchDevice({navigator:{userAgent:'Mozilla/5.0 (X11; Linux x86_64)',maxTouchPoints:0},matchMedia:media(false)}),false);
  assert.equal(isTouchDevice({navigator:{userAgent:'Mozilla/5.0 (Windows NT 10.0)',maxTouchPoints:10},matchMedia:media(true)}),true);
  assert.equal(touchControlsEnabled('auto',{device:false,touched:false}),false);
  assert.equal(touchControlsEnabled('auto',{device:false,touched:true}),true);
  assert.equal(touchControlsEnabled('off',{device:true,touched:true}),false);
  assert.equal(touchControlsEnabled('on',{}),true);
});

function stickDom(){
  const listeners=new Map(),captures=new Set(),classes=new Set(),knob={style:{}};
  const stick={dataset:{},querySelector:()=>knob,classList:{toggle:(c,on)=>on?classes.add(c):classes.delete(c)},
    addEventListener:(t,f,o)=>{(listeners.get(t)||listeners.set(t,[]).get(t)).push(f);o?.signal?.addEventListener('abort',()=>listeners.set(t,[]));},
    getBoundingClientRect:()=>({left:0,top:0,width:140,height:140}),setPointerCapture:id=>captures.add(id),
    hasPointerCapture:id=>captures.has(id),releasePointerCapture:id=>captures.delete(id)};
  const fire=(t,e)=>{for(const f of listeners.get(t)||[])f({button:0,preventDefault(){},...e});};
  return {stick,knob,captures,classes,fire};
}

test('the stick holds directions while dragged and releases them on lift or input clear',()=>{
  const input=new ActionInput(),dom=stickDom(),detach=attachTouchStick(input,dom.stick);
  dom.fire('pointerdown',{pointerId:7,clientX:70,clientY:20});
  assert.deepEqual([...input.held],['forward']);assert.ok(dom.classes.has('is-pressed'));assert.match(dom.knob.style.transform,/translate/);
  dom.fire('pointermove',{pointerId:7,clientX:130,clientY:70});assert.deepEqual([...input.held],['turnRight']);
  dom.fire('pointermove',{pointerId:8,clientX:0,clientY:70});assert.deepEqual([...input.held],['turnRight'],'a second finger does not steer');
  dom.fire('pointerup',{pointerId:7});assert.equal(input.held.size,0);assert.equal(dom.knob.style.transform,'');assert.equal(dom.captures.size,0);
  dom.fire('pointerdown',{pointerId:9,clientX:70,clientY:130});assert.deepEqual([...input.held],['backward']);
  input.clear();assert.equal(input.held.size,0);assert.equal(dom.captures.size,0);assert.ok(!dom.classes.has('is-pressed'));
  dom.fire('pointermove',{pointerId:9,clientX:70,clientY:20});assert.equal(input.held.size,0,'a cleared stick needs a new touch');
  detach();
});
