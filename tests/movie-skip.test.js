import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import vm from 'node:vm';
import {MovieSkipControl} from '../src/platform/movie-skip.js';
import {StartupVideoPlayback} from '../src/platform/startup-playback.js';

const event=(type,props={})=>{const e=new Event(type,{cancelable:true});for(const [key,value]of Object.entries(props))Object.defineProperty(e,key,{value});return e;};
function fixture(){
  const target=new EventTarget(),doc=new EventTarget(),button=new EventTarget(),root={hidden:true},progress={value:0};
  const classes=new Set(),captures=new Set(),frames=new Map();let wall=100,id=0,skips=0;
  doc.hidden=false;button.classList={add:c=>classes.add(c),remove:c=>classes.delete(c)};
  button.getBoundingClientRect=()=>({left:10,top:20,right:130,bottom:70});
  button.setPointerCapture=id=>captures.add(id);button.hasPointerCapture=id=>captures.has(id);
  button.releasePointerCapture=id=>{captures.delete(id);button.dispatchEvent(event('lostpointercapture',{pointerId:id}));};
  const control=new MovieSkipControl({duration:1500,root,button,progress,target,document:doc,now:()=>wall,requestFrame:fn=>{frames.set(++id,fn);return id;},cancelFrame:id=>frames.delete(id)});
  const key=(type,code='KeyE',props={})=>{const e=event(type,{code,repeat:false,...props});target.dispatchEvent(e);return e;};
  const pointer=(type,props={})=>{const e=event(type,{pointerId:1,button:0,buttons:1,isPrimary:true,clientX:40,clientY:40,...props});button.dispatchEvent(e);return e;};
  const advance=ms=>{wall+=ms;const queued=[...frames.values()];frames.clear();for(const fn of queued)fn(wall);};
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

function logoFixture({playError=false}={}){
 const f=fixture();f.doc.createElement=()=>({getContext:()=>({putImageData(){}}),toDataURL:()=>'data:image/png;base64,'});const requests=[],cleanups={pause:0,load:0},image={style:{},decode:()=>Promise.resolve()};
 const element={play:()=>playError?Promise.reject(Error('play failed')):Promise.resolve(),pause:()=>cleanups.pause++,removeAttribute(){delete this.src;},load:()=>cleanups.load++};
 const source=fs.readFileSync(new URL('../src/main.js',import.meta.url),'utf8');
 const section=(a,b)=>source.slice(source.indexOf(a),source.indexOf(b,source.indexOf(a)));
 const context=vm.createContext({
  $:selector=>selector==='#splash img'?image:element,document:f.doc,movieSkip:f.control,StartupVideoPlayback,
  settings:{masterVolume:1,videoVolume:1},assetURL:url=>{requests.push(url);return url;},status(){},
  showMode(mode){context.mode=mode;context.syncIntroSkip();},mediaPaused:false,movieResolve:null,videoPlayback:null,startupLogos:null,
  manifest:{videos:[{url:'x-ray.mp4',source:'x-ray.avi'},{url:'tate.mp4',source:'tate.avi'}]},
  startupUI:{splash:{image:'titus.bmp.png',fadeInTicks:1,holdTicks:1,fadeOutTicks:1,ticksPerSecond:10}},splashOpacity:()=>1,
  //PD083: the splash is resized with the original 004479d0 before display.
  Image:class{decode(){return Promise.resolve();}},nativeRescaleImage:()=>({}),
  requestAnimationFrame:f.control.requestFrame,cancelAnimationFrame:f.control.cancelFrame,
  mode:'boot',filmKind:'intro',filmCollection:null,filmPreparation:null,filmFinishing:false,finishFilm(){},
 });
 vm.runInContext(section('async function playStartupLogos(', 'async function start()')+section('async function playSplash(', "$('#retry-start').onclick")+section('function syncIntroSkip(', 'async function finishFilm('),context);
 const flush=async()=>{for(let i=0;i<8;i++)await Promise.resolve();};
 const advance=async ms=>{f.advance(ms);await flush();};
 const finishSplash=async()=>{for(let i=0;i<4;i++)await advance(100);};
 return {...f,context,element,image,requests,cleanups,flush,advance,finishSplash};
}
test('one Titus hold cancels its frame and bypasses both movies; the intro needs a fresh hold',async()=>{
 const f=logoFixture(),playing=f.context.playStartupLogos();await f.flush();
 assert.equal(f.context.mode,'splash');assert.equal(f.root.hidden,false);f.key('keydown');await f.advance(1500);await playing;
 assert.deepEqual(f.requests,['titus.bmp.png']);assert.equal(f.frames.size,0);assert.equal(f.context.startupLogos,null);assert.equal(f.root.hidden,true);
 let introSkips=0;f.control.begin(()=>introSkips++);f.key('keydown','KeyE',{repeat:true});await f.advance(2000);assert.equal(introSkips,0);
 f.key('keyup');f.key('keydown');await f.advance(1500);assert.equal(introSkips,1);f.control.dispose();
});
test('a partial hold spans the natural Titus-to-X-Ray boundary and skips all remaining logos once',async()=>{
 const f=logoFixture(),playing=f.context.playStartupLogos();await f.flush();f.key('keydown');await f.finishSplash();
 assert.equal(f.context.mode,'video');assert.equal(f.element.src,'x-ray.mp4');assert.equal(f.progress.value,400);
 await f.advance(1100);await playing;assert.deepEqual(f.requests,['titus.bmp.png','x-ray.mp4']);assert.deepEqual(f.cleanups,{pause:1,load:1});assert.equal(f.context.movieResolve,null);assert.equal(f.context.videoPlayback,null);assert.equal(f.frames.size,0);f.control.dispose();
});
test('one X-Ray hold bypasses Tate and releases the current video handlers',async()=>{
 const f=logoFixture(),playing=f.context.playStartupLogos();await f.flush();await f.finishSplash();
 f.key('keydown');await f.advance(1499);assert.equal(f.element.src,'x-ray.mp4');await f.advance(1);await playing;
 assert.deepEqual(f.requests,['titus.bmp.png','x-ray.mp4']);assert.equal(f.element.src,undefined);assert.equal(f.element.onended,null);assert.equal(f.element.onerror,null);assert.equal(f.root.hidden,true);f.control.dispose();
});
test('natural AVI boundaries preserve a partial group hold and natural completion remains ordered',async()=>{
 const f=logoFixture(),playing=f.context.playStartupLogos();await f.flush();await f.finishSplash();
 f.key('keydown');await f.advance(1000);f.element.onended();await f.flush();assert.equal(f.element.src,'tate.mp4');assert.equal(f.progress.value,1000);
 f.key('keyup');assert.equal(f.progress.value,0);f.element.onended();await playing;
 assert.deepEqual(f.requests,['titus.bmp.png','x-ray.mp4','tate.mp4']);assert.deepEqual(f.cleanups,{pause:2,load:2});assert.equal(f.root.hidden,true);assert.equal(f.context.startupLogos,null);f.control.dispose();
});
for(const finish of ['media-error','play-error'])test(`logo ${finish} ends the group cleanly and a later startup can retry`,async()=>{
 const f=logoFixture({playError:finish==='play-error'}),playing=f.context.playStartupLogos(),rejected=assert.rejects(playing);await f.flush();await f.finishSplash();
 if(finish==='media-error')f.element.onerror();await rejected;
 assert.equal(f.root.hidden,true);assert.equal(f.context.startupLogos,null);assert.equal(f.context.movieResolve,null);assert.equal(f.element.src,undefined);assert.deepEqual(f.cleanups,{pause:1,load:1});
 f.element.play=()=>Promise.resolve();const retry=f.context.playStartupLogos();await f.flush();f.key('keydown');await f.advance(1500);await retry;assert.equal(f.context.startupLogos,null);f.control.dispose();
});
test('touch tap mode: hidden button, one fresh press anywhere skips at once and its pointerup/click are swallowed',()=>{
 const target=new EventTarget(),doc=new EventTarget(),button=new EventTarget(),root={hidden:false},progress={value:0};doc.hidden=false;
 button.classList={add(){},remove(){}};button.hasPointerCapture=()=>false;
 let tap=true,allow=true,wall=0,skips=0;
 const control=new MovieSkipControl({duration:1500,root,button,progress,target,document:doc,isTapMode:()=>tap,canTap:()=>allow,now:()=>wall,requestFrame:()=>0,cancelFrame:()=>{}});
 const press=(type,props={})=>{const e=event(type,{pointerId:3,button:0,isPrimary:true,pointerType:'touch',...props});doc.dispatchEvent(e);return e;};
 control.begin(()=>skips++);assert.equal(root.hidden,true,'the Skip button and hint stay hidden on touch');
 allow=false;assert.equal(press('pointerdown').defaultPrevented,false);assert.equal(skips,0,'controls/dialogs keep their taps');allow=true;
 assert.equal(press('pointerdown',{isPrimary:false}).defaultPrevented,false);assert.equal(skips,0);
 assert.equal(press('pointerdown').defaultPrevented,true);assert.equal(skips,1);assert.equal(control.callback,null);
 assert.equal(press('pointerup').defaultPrevented,true);assert.equal(press('click').defaultPrevented,true,'the same tap cannot activate the next screen');
 assert.equal(press('click').defaultPrevented,false,'only one click is swallowed');
 press('pointerdown');assert.equal(skips,1,'nothing to skip until the next group begins');
 wall=1000;control.begin(()=>skips++);press('pointerdown');assert.equal(skips,2,'a fresh press skips the next group');
 wall=1200;assert.equal(press('click').defaultPrevented,true);wall=2000;assert.equal(press('pointerup').defaultPrevented,false,'swallowing ends after its window');
 tap=false;control.begin(()=>skips++);assert.equal(root.hidden,false,'mouse/keyboard keep the hold button');
 assert.equal(press('pointerdown',{pointerType:'mouse'}).defaultPrevented,false);assert.equal(skips,2);control.dispose();
});
test('PD160: the default hold is 2 seconds and fills the ring and its progressbar value',()=>{
 const target=new EventTarget(),doc=new EventTarget(),button=new EventTarget(),root={hidden:true},bar={value:null,setAttribute:(k,v)=>{bar[k]=v;}};
 const progress={value:0,style:{strokeDashoffset:''},closest:()=>bar};let wall=0,frame=null,skips=0;doc.hidden=false;button.classList={add(){},remove(){}};
 const control=new MovieSkipControl({root,button,progress,target,document:doc,now:()=>wall,requestFrame:fn=>(frame=fn,1),cancelFrame:()=>{frame=null;}});
 assert.equal(control.duration,2000);control.begin(()=>skips++);
 const e=new Event('keydown',{cancelable:true});Object.defineProperty(e,'code',{value:'KeyE'});Object.defineProperty(e,'repeat',{value:false});target.dispatchEvent(e);
 wall=500;frame();assert.equal(progress.style.strokeDashoffset,'75');assert.equal(bar['aria-valuenow'],'25');
 wall=1999;frame();assert.equal(skips,0);wall=2000;frame();assert.equal(skips,1);assert.equal(progress.style.strokeDashoffset,'100');assert.equal(bar['aria-valuenow'],'0');
 control.dispose();
});
