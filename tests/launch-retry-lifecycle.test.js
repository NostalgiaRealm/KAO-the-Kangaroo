import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import vm from 'node:vm';

const source=fs.readFileSync(new URL('../src/main.js',import.meta.url),'utf8');
const section=(start,end)=>{const a=source.indexOf(start),b=source.indexOf(end,a);assert(a>=0&&b>a);return source.slice(a,b);};
const deferred=()=>{let resolve;const promise=new Promise(r=>{resolve=r;});return{promise,resolve};};
function nodes(){
  const entries=new Map();
  const get=id=>{
    if(!entries.has(id))entries.set(id,{id,hidden:true,disabled:false,src:'logo.png',children:[],listeners:[],style:{},classList:{add(){},toggle(){}},replaceChildren(...children){this.children=children;},append(...children){this.children.push(...children);},addEventListener(...args){this.listeners.push(args);},focus(){}});
    return entries.get(id);
  };
  return{get,entries};
}
function startupFixture({failFont=false,pendingFont=null}={}){
  const dom=nodes(),counts={manifest:0,font:0,fontLoads:0,menus:0,loading:0,frontend:0,intro:0},messages=[];
  const manifest={fontGlyphs:{},scenes:[],videos:[]};
  const context=vm.createContext({
    $:dom.get,document:{querySelectorAll:()=>[]},mode:'boot',bootStarted:false,originalFont:null,mainMenuView:null,difficultyView:null,loadingView:null,transitionOverlay:null,mapView:null,creditsView:null,startupUI:null,creditsMetadata:null,campaign:null,manifest:null,store:{},
    status:text=>messages.push(text),showMode:mode=>{context.mode=mode;},audio:{ensureContext(){}},inventory:{async load(){}},async createNativeTransitionMaskOverlay(){return{};},
    async loadJSON(path){if(path==='manifest.json'){counts.manifest++;return manifest;}if(path==='startup-ui.json')return{main:[],difficulty:[]};return{};},
    NativeCampaign:class{constructor(){this.metadata={};}},WorldMapView:class{async load(){}},CreditsView:class{async load(){}},
    OriginalFont:class{constructor(){counts.font++;}async load(){counts.fontLoads++;if(pendingFont)await pendingFont.promise;if(failFont){failFont=false;throw Error('font decode failed');}}},
    OriginalMenu:class{constructor(){counts.menus++;}},OriginalLoading:class{constructor(){counts.loading++;}},
    async initializeFrontend(){counts.frontend++;},refreshSaveButtons(){},async playStartupLogos(){},startupLogosSeen(){return false;},rememberStartupLogos(){},async playIntro(){counts.intro++;context.mode='intro';},Option:class{},startSelectedLevel(){},pause(){},
  });
  vm.runInContext(section('async function start()','async function playSplash('),context);
  return{context,counts,messages,dom};
}

test('font decode failure leaves a retryable startup and publishes UI only after success',async()=>{
  const f=startupFixture({failFont:true});await f.context.start();
  assert.equal(f.context.mode,'gate');assert.equal(f.context.bootStarted,false);assert.equal(f.dom.get('#retry-start').disabled,false);
  assert.equal(f.context.originalFont,null);assert.equal(f.context.loadingView,null);assert.equal(f.counts.frontend,0);assert.equal(f.messages.at(-1),'font decode failed');
  await f.context.start();
  assert.equal(f.context.mode,'intro');assert.equal(f.context.bootStarted,true);assert(f.context.originalFont);assert(f.context.loadingView);
  assert.deepEqual(f.counts,{manifest:2,font:2,fontLoads:2,menus:2,loading:1,frontend:1,intro:1});
});

test('an in-flight automatic or retry startup rejects duplicate starts before its first pending load',async()=>{
  const pending=deferred(),f=startupFixture({pendingFont:pending});
  const first=f.context.start();
  while(f.counts.fontLoads===0)await Promise.resolve();
  await f.context.start();assert.equal(f.counts.manifest,1);assert.equal(f.counts.fontLoads,1);assert.equal(f.counts.intro,0);
  pending.resolve();await first;await f.context.start();assert.equal(f.counts.intro,1);assert.equal(f.counts.menus,2);
});

function frontendFixture(failure){
  const dom=nodes(),counts={views:0,loads:0,audio:0,metadata:0},messages=[];let fail=true;
  const context=vm.createContext({
    $:dom.get,frontendReady:false,optionsView:null,slotsView:null,pauseView:null,frontendMetadata:null,menuTransition:null,menuSounds:null,difficultyAdapter:null,originalFont:{},creditsMetadata:{},difficultyView:{draw(){}},difficultyFocus:1,campaign:{},settings:{},manifest:{audio:[]},menuChange:null,sceneTicks:0,
    document:{createElement:()=>({}),querySelectorAll:()=>[]},async loadJSON(){counts.metadata++;return{};},NativeMenuTransition:class{},applyBrightness(){},
    FrontendMenuView:class{constructor(root){counts.views++;this.root=root;root.append({kind:'canvas'},{kind:'controls'});}async load(){counts.loads++;if(failure==='image'&&fail){fail=false;throw Error('slider decode failed');}}},
    NativeSoundEvents:class{},audio:{attachSounds(){},async prepare(){counts.audio++;if(failure==='audio'&&fail){fail=false;throw Error('menu audio failed');}}},
    previewSlotMap(){},closeNativeDialog(){},openNativeSubpage(){},restoreBindings(){},savePreferences(){},frontendSound(){return{play(){}};},status:text=>messages.push(text),
  });
  vm.runInContext(section('async function initializeFrontend()','function frontendSound('),context);
  return{context,counts,dom,messages};
}
for(const failure of ['image','audio'])test(`frontend ${failure} failure retries existing views and installs listeners once`,async()=>{
  const f=frontendFixture(failure);
  await assert.rejects(f.context.initializeFrontend(),failure==='image'?/slider decode failed/:/menu audio failed/);
  assert.equal(f.context.frontendReady,false);assert.equal(f.counts.views,3);assert.equal(f.counts.loads,3);assert.equal(f.counts.audio,1);
  assert.equal([...f.dom.entries.values()].reduce((n,node)=>n+node.listeners.length,0),0);
  const views=[f.context.optionsView,f.context.slotsView,f.context.pauseView];
  await f.context.initializeFrontend();
  assert.equal(f.context.frontendReady,true);assert.deepEqual([f.context.optionsView,f.context.slotsView,f.context.pauseView],views);
  assert.deepEqual(f.counts,{views:3,loads:6,audio:2,metadata:1});
  assert.equal([...f.dom.entries.values()].reduce((n,node)=>n+node.listeners.length,0),8);
  for(const id of ['#frontend-options','#save-slots'])assert.equal(f.dom.get(id).children.length,2);
  assert.equal(f.dom.get('#pause').children.length,3);
  await f.context.initializeFrontend();assert.deepEqual(f.counts,{views:3,loads:6,audio:2,metadata:1});
  assert.equal([...f.dom.entries.values()].reduce((n,node)=>n+node.listeners.length,0),8);
});

test('world-map loading consumes navigation, confirmation and pause before active campaign selection',()=>{
  const dom=nodes(),calls=[],context=vm.createContext({
    $:dom.get,mode:'worldmap',document:{querySelector:()=>null},menuChange:null,
    cheatMatcher:null,campaign:{active:{},select(direction){calls.push(['select',direction]);if(this.active)throw Error('not-on-map');},mapState:()=>({selected:0})},
    mapView:{show(){calls.push(['show']);},focusSelected(){calls.push(['focus']);},activate(){calls.push(['activate']);}},
  });
  vm.runInContext(section('function menuInput(','function currentSoundListener('),context);
  const actions={pressed:new Set(['forward','jump','checkpoint','pause'])};
  for(const [loading,active]of [[true,{}],[false,{}],[true,null]]){
    dom.get('#loading').hidden=!loading;context.campaign.active=active;
    assert.equal(context.menuInput(actions),true,'consumes frame pause fallthrough as well');assert.deepEqual(calls,[]);
  }
  dom.get('#loading').hidden=true;context.campaign.active=null;
  //PD055: Return (checkpoint) alone enters a level (4588f0); jump never does.
  assert.equal(context.menuInput({pressed:new Set(['forward','jump']),held:new Set(['jump'])}),undefined);
  assert.deepEqual(calls,[['select','up'],['show'],['focus']]);calls.length=0;
  assert.equal(context.menuInput({pressed:new Set(['forward','checkpoint']),held:new Set()}),undefined);
  assert.deepEqual(calls,[['select','up'],['show'],['focus'],['activate']]);
});
