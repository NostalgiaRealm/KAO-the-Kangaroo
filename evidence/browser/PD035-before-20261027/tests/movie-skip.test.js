import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import vm from 'node:vm';
import {MovieSkipControl} from '../src/platform/movie-skip.js';

const event=(type,props={})=>{const e=new Event(type,{cancelable:true});for(const [key,value]of Object.entries(props))Object.defineProperty(e,key,{value});return e;};
function fixture(){
  const target=new EventTarget(),doc=new EventTarget(),button=new EventTarget(),root={hidden:true},progress={value:0};
  const classes=new Set(),captures=new Set(),frames=new Map();let wall=100,id=0,skips=0;
  doc.hidden=false;button.classList={add:c=>classes.add(c),remove:c=>classes.delete(c)};
  button.getBoundingClientRect=()=>({left:10,top:20,right:130,bottom:70});
  button.setPointerCapture=id=>captures.add(id);button.hasPointerCapture=id=>captures.has(id);
  button.releasePointerCapture=id=>{captures.delete(id);button.dispatchEvent(event('lostpointercapture',{pointerId:id}));};
  const control=new MovieSkipControl({root,button,progress,target,document:doc,now:()=>wall,requestFrame:fn=>{frames.set(++id,fn);return id;},cancelFrame:id=>frames.delete(id)});
  const key=(type,code='KeyE',props={})=>{const e=event(type,{code,repeat:false,...props});target.dispatchEvent(e);return e;};
  const pointer=(type,props={})=>{const e=event(type,{pointerId:1,button:0,buttons:1,isPrimary:true,clientX:40,clientY:40,...props});button.dispatchEvent(e);return e;};
  const advance=ms=>{wall+=ms;const queued=[...frames.values()];frames.clear();for(const fn of queued)fn();};
  const begin=()=>control.begin(()=>skips++);
  return {target,doc,button,root,progress,control,classes,captures,frames,key,pointer,advance,begin,get skips(){return skips;}};
}
test('E requires 1500 ms of continuous real elapsed time, emits once and blocks gameplay propagation',()=>{
 const f=fixture();let leaked=0;f.target.addEventListener('keydown',()=>leaked++);f.begin();
 assert.equal(f.key('keydown').defaultPrevented,true);f.advance(1499);assert.equal(f.skips,0);assert.equal(f.progress.value,1499);
 f.key('keydown','KeyE',{repeat:true});f.advance(1);assert.equal(f.skips,1);assert.equal(f.root.hidden,true);assert.equal(leaked,0);
 f.advance(10000);assert.equal(f.skips,1);assert.equal(f.key('keyup').defaultPrevented,true);f.control.dispose();
});
test('short E release resets progress, repeated held E cannot skip the next movie',()=>{
 const f=fixture();f.begin();f.key('keydown');f.advance(800);f.key('keyup');assert.equal(f.progress.value,0);f.advance(1500);assert.equal(f.skips,0);
 f.key('keydown');f.advance(1500);f.begin();f.key('keydown','KeyE',{repeat:true});f.advance(3000);assert.equal(f.skips,1);
 f.key('keyup');f.key('keydown');f.advance(1499);assert.equal(f.skips,1);f.advance(1);assert.equal(f.skips,2);f.control.dispose();
});
test('natural movie transition cancels an unfinished hold and does not accumulate across movies or inputs',()=>{
 const f=fixture();f.begin();f.key('keydown');f.advance(1000);f.control.end();f.begin();f.key('keydown','KeyE',{repeat:true});f.advance(2000);assert.equal(f.skips,0);
 f.key('keyup');f.pointer('pointerdown');f.advance(900);f.key('keydown');f.pointer('pointerup');f.advance(1000);assert.equal(f.skips,0);
 f.key('keyup');f.key('keydown');f.advance(1500);assert.equal(f.skips,1);f.control.dispose();
});
test('a touch hold skips at 1500 ms, while taps, secondary pointers and ordinary clicks do not',()=>{
 const f=fixture();f.begin();f.pointer('click');f.pointer('pointerdown',{isPrimary:false});f.advance(2000);assert.equal(f.skips,0);
 f.pointer('pointerdown');f.advance(300);f.pointer('pointerup');f.pointer('click');f.advance(2000);assert.equal(f.skips,0);assert.equal(f.captures.size,0);
 f.pointer('pointerdown');f.advance(1499);assert.equal(f.skips,0);f.advance(1);assert.equal(f.skips,1);assert.equal(f.captures.size,0);f.control.dispose();
});
for(const type of ['pointercancel','pointerleave','lostpointercapture','outside-move','buttons-released'])test(`${type} cancels touch progress and requires a new press`,()=>{
 const f=fixture();f.begin();f.pointer('pointerdown');f.advance(1400);
 if(type==='outside-move')f.pointer('pointermove',{clientX:131});else if(type==='buttons-released')f.pointer('pointermove',{buttons:0});else f.pointer(type);
 assert.equal(f.progress.value,0);assert.equal(f.captures.size,0);f.advance(2000);assert.equal(f.skips,0);
 f.pointer('pointermove');f.advance(2000);assert.equal(f.skips,0);f.control.dispose();
});
for(const boundary of ['blur','visibilitychange','orientationchange','button-blur'])test(`${boundary} discards hold time and does not resume on a repeated key`,()=>{
 const f=fixture();f.begin();f.key('keydown');f.advance(1499);
 if(boundary==='visibilitychange'){f.doc.hidden=true;f.doc.dispatchEvent(new Event(boundary));f.advance(5000);f.doc.hidden=false;}
 else (boundary==='button-blur'?f.button:f.target).dispatchEvent(new Event(boundary==='button-blur'?'blur':boundary));
 f.advance(5000);f.key('keydown','KeyE',{repeat:true});f.advance(2000);assert.equal(f.skips,0);assert.equal(f.progress.value,0);
 f.key('keydown');f.advance(1500);assert.equal(f.skips,1);f.control.dispose();
});
test('focused accessible button supports Space/Enter holds; normal keys are untouched outside videos',()=>{
 const f=fixture();assert.equal(f.key('keydown').defaultPrevented,false);
 for(const code of ['Space','Enter']){f.begin();f.key('keydown',code,{target:f.button});f.advance(1500);f.key('keyup',code);}
 assert.equal(f.skips,2);assert.equal(f.key('keydown','Escape').defaultPrevented,false);f.control.dispose();
});
test('tracked button Enter stays quarantined but cannot restart a hold after focus moves elsewhere',()=>{
 const f=fixture();f.begin();f.key('keydown','Enter',{target:f.button});f.advance(1500);f.begin();
 assert.equal(f.key('keydown','Enter').defaultPrevented,true);f.advance(2000);assert.equal(f.skips,1);assert.equal(f.progress.value,0);
 f.key('keyup','Enter');f.key('keydown','Enter',{target:f.button});f.advance(1500);assert.equal(f.skips,2);f.control.dispose();
});
test('ending a movie cancels the queued frame even when that old callback is already detached',()=>{
 const f=fixture();f.begin();f.key('keydown');const old=[...f.frames.values()][0];f.control.end();f.begin();old();f.advance(2000);assert.equal(f.skips,0);assert.equal(f.progress.value,0);
 f.key('keyup');f.key('keydown');f.advance(1000);const current=f.control.frame;old();assert.equal(f.frames.size,1);assert.equal(f.control.frame,current);f.advance(499);assert.equal(f.skips,0);f.advance(1);assert.equal(f.skips,1);f.control.dispose();
});

test('real playVideo handlers clean hold/media state on natural end, skip and media errors',async()=>{
 const source=fs.readFileSync(new URL('../src/main.js',import.meta.url),'utf8'),first=source.indexOf('async function playVideo('),last=source.indexOf('async function start()',first);
 for(const finish of ['natural','skip','media-error','play-error']){
  const f=fixture();let paused=0,loaded=0;
  const element={play:()=>finish==='play-error'?Promise.reject(Error('play failed')):Promise.resolve(),pause:()=>paused++,removeAttribute(){delete this.src;},load:()=>loaded++};
  const context=vm.createContext({$(){return element;},movieSkip:f.control,settings:{masterVolume:1,videoVolume:1},assetURL:url=>url,status(){},showMode(){},mediaPaused:false,movieResolve:null});
  vm.runInContext(source.slice(first,last),context);const playing=context.playVideo({url:'one.mp4',source:'one.avi'});
  if(finish==='natural'){f.key('keydown');f.advance(1000);element.onended();}else if(finish==='skip'){f.key('keydown');f.advance(1500);}else if(finish==='media-error'){f.pointer('pointerdown');f.advance(1000);element.onerror();}
  if(finish.endsWith('error'))await assert.rejects(playing);else await playing;
  assert.equal(f.root.hidden,true);assert.equal(f.control.callback,null);assert.equal(context.movieResolve,null);assert.equal(element.onended,null);assert.equal(element.onerror,null);assert.equal(element.src,undefined);assert.equal(paused,1);assert.equal(loaded,1);f.control.dispose();
 }
});
