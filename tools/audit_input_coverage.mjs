/** Bounded CPU audit of the actual input module and extracted UI functions.
 * Synthetic DOM/Gamepad records; no GPU, browser or physical-device claim. */
import fs from 'node:fs';
import vm from 'node:vm';
import crypto from 'node:crypto';
import {ACTIONS,ActionInput,attachInput} from '../src/platform/input.js';
import {menuControls,navigateMenuControls} from '../src/platform/menu-input.js';
const main=fs.readFileSync('src/main.js','utf8'),html=fs.readFileSync('index.html','utf8');
const section=(start,end)=>main.slice(main.indexOf(start),main.indexOf(end,main.indexOf(start)));
const pad=(button)=>({connected:true,index:0,axes:[0,0],buttons:Array.from({length:16},(_,i)=>({pressed:i===button,value:i===button?1:0}))});
const buttonCoverage={};for(let i=0;i<16;i++){const input=new ActionInput();input.gamepads([pad(i)]);for(const action of input.held)(buttonCoverage[action]??=[]).push(i);}
const touchActions=[...html.matchAll(/data-action="([^"]+)"/g)].map(m=>m[1]);
for(const m of html.matchAll(/data-stick-actions="([^"]+)"/g))touchActions.push(...m[1].split(' '));
if(html.includes('id="pause-button"'))touchActions.push('pause');
const report={scope:'CPU-only source audit: imported ActionInput/attachInput plus unchanged extracted showMode/pause/resume/menuInput/key-capture callbacks with minimal DOM stubs. Not browser or hardware validation.',
 sourceSHA256:crypto.createHash('sha256').update(main).digest('hex'),actions:Object.entries(ACTIONS).map(([action,d])=>({action,keys:d.keys,padButtons:buttonCoverage[action]??[],touch:touchActions.includes(action)}))};

const nodes=new Map(),node=()=>({hidden:false,style:{},classList:{toggle(){}},focus(){},close(){this.open=false;},textContent:''});
const $=s=>{if(!nodes.has(s))nodes.set(s,node());return nodes.get(s);};
const input=new ActionInput(),context=vm.createContext({input,$,mode:'playing',priorMode:'menu',settings:{touch:'off'},syncTouchControls(){},matchMedia:()=>({matches:false}),resize(){},clock:{pause(){},resume(){}},audio:{pause(){},resume:()=>Promise.resolve()},lastAudioFrameMilliseconds:0,status(){}});
vm.runInContext(section('function showMode(', 'function resize(')+section('function pause()', "$('#resume').onclick"),context);
report.heldControllerPause=[];
for(let i=0;i<6;i++){
 input.gamepads([pad(9)]);const actions=input.consume();
 if(actions.pressed.has('pause'))vm.runInContext("mode==='paused'?resume():pause()",context);
 report.heldControllerPause.push({poll:i,pressed:actions.pressed.has('pause'),mode:context.mode});
}

const controls=['SELECT','INPUT','SUMMARY','BUTTON'].map(tagName=>({tagName,type:tagName==='INPUT'?'range':'',value:tagName==='SELECT'?'auto':'0.2',clicks:0,getClientRects:()=>[{}],focus(){doc.activeElement=this;},click(){this.clicks++;},dispatchEvent(){},stepUp(n){this.value=String(Number(this.value)+n*.01);}}));
controls[0].options=[{value:'auto'},{value:'1920x1080'}];controls[0]._index=0;
Object.defineProperty(controls[0],'selectedIndex',{get(){return this._index;},set(v){this._index=v;this.value=this.options[v].value;}});
const doc={activeElement:controls[0],querySelector:()=>({querySelectorAll:()=>controls})};
const ui=vm.createContext({document:doc,mode:'paused',input,$,navigateMenuControls});
vm.runInContext(section('function menuInput(', 'function currentSoundListener('),ui);
report.controllerOptions=[];
input.gamepads([pad(0)]);
for(const action of['turnRight','jump']){
 ui.actions={pressed:new Set([action])};vm.runInContext('menuInput(actions)',ui);
 report.controllerOptions.push({focused:doc.activeElement.tagName,action,values:controls.map(c=>c.value),clicks:controls.map(c=>c.clicks)});
}
report.controllerOptionsSummaryIncluded=menuControls({querySelectorAll:()=>controls}).includes(controls[2]);

let captureHandler;const bindInput=new ActionInput(),bindings={};
const bind=vm.createContext({window:{addEventListener:(_event,callback)=>{captureHandler=callback;}},captureAction:'jump',settings:{bindings},input:bindInput,bindings(){},openOptions(){},$,mode:'playing'});
vm.runInContext(section("window.addEventListener('keydown', e => {",'attachInput(input,'),bind);
vm.runInContext(section('function cancelBindingCapture()',"$('#pause-settings').onclick"),bind);
vm.runInContext(main.split('\n').find(line=>line.startsWith("$('#pause-settings').onclick =")),bind);
$('#close-options').onclick();let prevented=false;
captureHandler({code:'ArrowUp',preventDefault(){prevented=true;},stopImmediatePropagation(){}});
report.closedBindingCapture={binding:bindings.jump,captureAction:bind.captureAction,preventedGameplayKey:prevented};

const target=new EventTarget(),documentStub=new EventTarget(),touch=new EventTarget();
const classes=new Set();Object.assign(touch,{dataset:{action:'jump'},setPointerCapture(){},classList:{add:c=>classes.add(c),remove:c=>classes.delete(c)}});
const savedDocument=globalThis.document;globalThis.document=documentStub;
try{
 const touchInput=new ActionInput();let pauses=0;
 const detach=attachInput(touchInput,{target,touchRoot:{querySelectorAll:()=>[touch]},onBlur:()=>pauses++});
 const event=(name,id)=>{const e=new Event(name,{cancelable:true});Object.defineProperty(e,'pointerId',{value:id});return e;};
 touch.dispatchEvent(event('pointerdown',1));target.dispatchEvent(new Event('orientationchange'));
 report.orientationClear={held:[...touchInput.held],buttonHeld:classes.has('held'),pauseCalls:pauses};
 detach();
}finally{if(savedDocument===undefined)delete globalThis.document;else globalThis.document=savedDocument;}
fs.writeFileSync('evidence/input-coverage-audit.json',JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
