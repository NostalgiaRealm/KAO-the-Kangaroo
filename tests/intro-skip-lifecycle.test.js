import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import vm from 'node:vm';
import {MovieSkipControl} from '../src/platform/movie-skip.js';
import {SimulationClock} from '../src/platform/clock.js';
import {nativeMusicURL,nativeMusicTrack,nativeMusicLoops} from '../src/audio.js';

const source=fs.readFileSync(new URL('../src/main.js',import.meta.url),'utf8');
const section=(start,end)=>{const a=source.indexOf(start),b=source.indexOf(end,a);assert(a>=0&&b>a);return source.slice(a,b);};
const gate=()=>{let resolve,reject;const promise=new Promise((a,b)=>{resolve=a;reject=b;});return {promise,resolve,reject};};
const event=(type,props={})=>{const e=new Event(type,{cancelable:true});for(const [k,v]of Object.entries(props))Object.defineProperty(e,k,{value:v});return e;};
function fixture({tap=false}={}){
 const doc=new EventTarget(),target=new EventTarget(),nodes=new Map(),frames=new Map();let now=0,frameId=0;
 const node=id=>{if(!nodes.has(id)){const n=new EventTarget(),classes=new Set(),captures=new Set();Object.assign(n,{hidden:true,style:{},dataset:{},value:0,textContent:'',disabled:false,classList:{add:v=>classes.add(v),remove:v=>classes.delete(v),toggle(){}},setAttribute(){},focus(){},getBoundingClientRect:()=>({left:0,right:200,top:0,bottom:100}),setPointerCapture:id=>captures.add(id),hasPointerCapture:id=>captures.has(id),releasePointerCapture:id=>{captures.delete(id);n.dispatchEvent(event('lostpointercapture',{pointerId:id}));}});nodes.set(id,n);}return nodes.get(id);};
 doc.hidden=false;const button=node('#movie-skip-button'),root=node('#movie-skip'),progress=node('#movie-skip-progress');
 const movieSkip=new MovieSkipControl({duration:1500,root,button,progress,target,document:doc,isTapMode:()=>tap,now:()=>now,requestFrame:fn=>{frames.set(++frameId,fn);return frameId;},cancelFrame:id=>frames.delete(id)});
 const state={loadGate:null,artGate:null,menuGate:null,failLoad:false,failTake:false,menuCalls:0,outroCalls:0,mapCalls:0,messages:[]};
 const candidate=()=>({props:{sound_track:'80'},data:{camera:{tracks:[{frameCount:30}]}},activate(){},dispose(){},applyCamera(){}});
 class Collection {constructor(){this.shots=[];}async load(shots){if(state.loadGate)await state.loadGate.promise;if(state.failLoad)throw Error('film load failed');this.shots=shots.map(candidate);}take(index){if(state.failTake)throw Error('shot activation failed');return this.shots[index];}dispose(){}}
 const clock=new SimulationClock(1/125),context=vm.createContext({
  movieSkip,nativeMusicURL,nativeMusicTrack,nativeMusicLoops,$:node,document:doc,AbortController,filmKind:'intro',filmFinishing:false,filmCollection:null,filmPreparation:null,filmShotDurations:[],loading:null,mode:'video',priorMode:'intro',clock,
  manifest:{intro:[{scene:'intro1'},{scene:'intro2'},{scene:'intro3'}],outro:[{scene:'outro1'},{scene:'outro2'}],music:[{track:80,url:'80.wav'}]},
  audio:{pause(){},sceneReset(){},pauseGameplay(){},resumeGameplay(){},playMusic:()=>Promise.resolve(),resume:()=>Promise.resolve()},input:{clear(){}},scene:null,player:null,hero:null,pickups:null,lifecycle:null,checkpointGraphic:null,followCamera:null,combat:null,heroShadow:null,gloveGraphic:null,pendingTransition:null,renderer:null,gloveSmokeState:{},enemyHistory:{},sceneTicks:0,sceneTime:0,lastAudioFrameMilliseconds:null,cutIndex:0,
  proceduralResources:{dispose(){}},resetProceduralResources(){},videoPlayback:null,startupLogos:null,
  PreparedFilmCollection:Collection,OriginalScene:class {constructor(){this.proceduralCollection={dispose(){}};}dispose(){}},loadingView:{show:()=>state.artGate?.promise??Promise.resolve()},startupUI:{loading:{text:'Loading'}},nativeFilmOpening:()=>null,transitionPresentation:{clear(){},open(){},advance(){},fade:{mode:0},mask:{mode:0}},renderTransitionPresentation(){},resize(){},preparePauseMenu(){},pauseView:null,settings:{touch:'off'},syncTouchControls(){},matchMedia:()=>({matches:false}),nativeBossHud:()=>null,bootStarted:true,
  status:text=>state.messages.push(text),campaign:{finishOutro(){state.outroCalls++;}},
  async mainMenu(){state.menuCalls++;if(state.menuGate)await state.menuGate.promise;context.showMode('menu');},async openWorldMap(){state.mapCalls++;context.showMode('worldmap');},
 });
 vm.runInContext(section('function showMode(', 'function resize(')+section('function pause(',"$('#resume').onclick")+section('async function loadScene(', 'function refreshSaveButtons(')+section('function syncIntroSkip(', 'async function newGame('),context);
 target.addEventListener('blur',()=>context.pause({focusLoss:true}));doc.addEventListener('visibilitychange',()=>{if(doc.hidden)context.pause({focusLoss:true});});
 const key=(type,repeat=false)=>{const e=event(type,{code:'KeyE',repeat});target.dispatchEvent(e);return e;};
 const touch=type=>button.dispatchEvent(event(type,{pointerId:1,button:0,buttons:1,isPrimary:true,clientX:50,clientY:50}));
 const advance=ms=>{now+=ms;const queued=[...frames.values()];frames.clear();for(const fn of queued)fn();};
 return {context,state,doc,target,button,root,progress,movieSkip,node,key,touch,advance,dispose:()=>movieSkip.dispose()};
}

test('first intro waits for loading and requires a fresh hold after the Tate boundary',async()=>{
 const f=fixture();try{
  f.movieSkip.begin(()=>assert.fail('old movie callback'));f.key('keydown');f.advance(300);f.state.loadGate=gate();
  const loading=f.context.playIntro();assert.equal(f.root.hidden,true);f.advance(3000);f.state.loadGate.resolve();await loading;
  assert.equal(f.context.mode,'intro');assert.equal(f.root.hidden,false);f.key('keydown',true);f.advance(2000);assert.equal(f.state.menuCalls,0);assert.equal(f.progress.value,0);
  f.key('keyup');f.key('keydown');f.advance(1499);assert.equal(f.state.menuCalls,0);f.advance(1);assert.equal(f.state.menuCalls,1);assert.equal(f.root.hidden,true);await Promise.resolve();
 }finally{f.dispose();}
});
test('one touch hold survives a synchronous internal shot cut and skips the collection once',async()=>{
 const f=fixture();try{await f.context.playIntro();f.touch('pointerdown');f.advance(800);const hold=f.movieSkip.hold;
  await f.context.playIntro(1);assert.equal(f.context.cutIndex,1);assert.equal(f.movieSkip.hold,hold);assert.equal(f.progress.value,800);
  f.context.showMode('intro');assert.equal(f.movieSkip.hold,hold);f.advance(699);assert.equal(f.state.menuCalls,0);f.advance(1);assert.equal(f.state.menuCalls,1);assert.equal(f.root.hidden,true);await Promise.resolve();
 }finally{f.dispose();}
});
for(const boundary of ['blur','visibilitychange'])test(`${boundary} pauses and hides intro control; resume requires a new hold`,async()=>{
 const f=fixture();try{await f.context.playIntro();f.key('keydown');f.advance(900);
  if(boundary==='blur')f.target.dispatchEvent(new Event(boundary));else{f.doc.hidden=true;f.doc.dispatchEvent(new Event(boundary));}
  assert.equal(f.context.mode,'paused');assert.equal(f.root.hidden,true);assert.equal(f.progress.value,0);f.advance(3000);f.doc.hidden=false;f.context.resume();
  assert.equal(f.context.mode,'intro');assert.equal(f.root.hidden,false);f.key('keydown',true);f.advance(2000);assert.equal(f.state.menuCalls,0);
  f.key('keyup');f.key('keydown');f.advance(1500);assert.equal(f.state.menuCalls,1);await Promise.resolve();
 }finally{f.dispose();}
});
test('replaying intro resets the target; entering ordinary scene loading cancels its hold immediately',async()=>{
 const f=fixture();try{await f.context.playIntro();f.key('keydown');f.advance(1000);await f.context.playIntro();
  assert.equal(f.progress.value,0);f.key('keydown',true);f.advance(2000);assert.equal(f.state.menuCalls,0);f.key('keyup');f.key('keydown');f.advance(500);
  f.state.artGate=gate();const loading=f.context.loadScene('menu','menu');assert.equal(f.root.hidden,true);assert.equal(f.progress.value,0);
  f.context.loading.abort();f.state.artGate.resolve();await loading;f.advance(3000);assert.equal(f.state.menuCalls,0);
 }finally{f.dispose();}
});
test('finishFilm hides the control and pauses before awaiting menu, rejecting duplicate finishes',async()=>{
 const f=fixture();try{await f.context.playIntro();f.state.menuGate=gate();f.key('keydown');f.advance(700);
  const finishing=f.context.finishFilm();assert.equal(f.root.hidden,true);assert.equal(f.context.clock.suspended,true);assert.equal(f.context.filmFinishing,true);
  f.context.syncIntroSkip();await f.context.finishFilm();assert.equal(f.state.menuCalls,1);assert.equal(f.root.hidden,true);
  f.state.menuGate.reject(Error('menu failed'));await finishing;assert.equal(f.context.filmFinishing,false);assert.equal(f.root.hidden,true);assert.equal(f.state.messages.at(-1),'menu failed');
 }finally{f.dispose();}
});
test('completed startup does not block a later outro, which never exposes hold control',async()=>{
 const f=fixture();try{await f.context.playIntro();await f.context.finishFilm();assert.equal(f.state.menuCalls,1);assert.equal(f.context.filmFinishing,false);
  await f.context.playIntro(0,'outro');assert.equal(f.context.mode,'intro');assert.equal(f.root.hidden,true);assert.equal(f.key('keydown').defaultPrevented,false);f.advance(3000);assert.equal(f.state.menuCalls,1);
  await f.context.finishFilm();assert.equal(f.state.outroCalls,1);assert.equal(f.state.mapCalls,1);assert.equal(f.state.menuCalls,1);assert.equal(f.context.filmFinishing,false);
 }finally{f.dispose();}
});
test('natural final-shot completion and a due hold or Escape finish dispatch only once',async()=>{
 for(const winner of ['natural','hold']){const f=fixture();try{await f.context.playIntro();await f.context.playIntro(2);f.state.menuGate=gate();f.key('keydown');f.advance(1499);
  const natural=winner==='natural'?f.context.playIntro(3):null;f.advance(1);const duplicate=f.context.finishFilm();
  if(winner==='hold')await f.context.playIntro(3);
  assert.equal(f.state.menuCalls,1);assert.equal(f.root.hidden,true);assert.equal(f.context.filmFinishing,true);
  f.state.menuGate.resolve();await Promise.all([natural,duplicate]);await Promise.resolve();assert.equal(f.context.filmFinishing,false);assert.equal(f.context.mode,'menu');
 }finally{f.dispose();}}
});
test('preparation and shot activation failures leave no active skip target',async()=>{
 for(const failure of ['load','cut']){const f=fixture();try{
  if(failure==='load'){f.state.failLoad=true;await f.context.playIntro();assert.equal(f.context.mode,'gate');}
  else{await f.context.playIntro();f.key('keydown');f.advance(900);f.state.failTake=true;await assert.rejects(f.context.playIntro(1),/shot activation failed/);}
  assert.equal(f.root.hidden,true);assert.equal(f.movieSkip.callback,null);f.advance(3000);assert.equal(f.state.menuCalls,0);
 }finally{f.dispose();}}
});

test('touch tap mode: a press skips the intro at once and also the outro, which has no hold control',async()=>{
 const f=fixture({tap:true});try{
  const press=()=>f.doc.dispatchEvent(event('pointerdown',{pointerId:7,button:0,isPrimary:true,pointerType:'touch',target:{closest:()=>null}}));
  await f.context.playIntro();assert.equal(f.context.mode,'intro');assert.equal(f.root.hidden,true);
  press();await Promise.resolve();assert.equal(f.state.menuCalls,1);
  await f.context.playIntro(0,'outro');assert.equal(f.context.mode,'intro');assert.equal(f.root.hidden,true);
  press();await Promise.resolve();await Promise.resolve();assert.equal(f.state.outroCalls,1);assert.equal(f.state.mapCalls,1);assert.equal(f.state.menuCalls,1);
 }finally{f.dispose();}
});
