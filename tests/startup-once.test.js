import test from 'node:test';
import assert from 'node:assert/strict';
import {BrowserStore} from '../src/platform/storage.js';
import {installClickFullscreen,rememberStartupLogos,startupLogosSeen} from '../src/platform/startup-once.js';

const memory=()=>{const map=new Map();return {getItem:k=>map.has(k)?map.get(k):null,setItem:(k,v)=>map.set(k,String(v)),map};};
test('PD158: startup logos show until remembered, then not again',()=>{
 const backing=memory(),store=new BrowserStore(backing);
 assert.equal(startupLogosSeen(store),false);assert.equal(rememberStartupLogos(store),true);
 assert.equal(startupLogosSeen(new BrowserStore(backing)),true,'a later page load reads it back');
 assert.equal(backing.map.has('kao-port-v1:startupLogos'),true);
});
test('PD158: unusable storage keeps showing the logos',()=>{
 const broken=new BrowserStore({getItem(){throw new Error('blocked');},setItem(){throw new Error('blocked');}});
 assert.equal(startupLogosSeen(broken),false);assert.equal(rememberStartupLogos(broken),false);
 assert.equal(startupLogosSeen(undefined),false);
 const damaged=memory();damaged.setItem('kao-port-v1:startupLogos','{');assert.equal(startupLogosSeen(new BrowserStore(damaged)),false);
});
function fixture({fullscreen=null,supported=true}={}){
 let listener;const requests=[];
 const target={addEventListener:(type,fn,capture)=>{assert.equal(type,'pointerup');assert.equal(capture,true);listener=fn;},removeEventListener(){listener=null;}};
 const element=supported?{requestFullscreen:()=>{requests.push(1);return Promise.resolve();}}:{};
 const exclude=event=>event.target==='button';
 installClickFullscreen({target,element,document:{fullscreenElement:fullscreen},exclude});
 return {requests,fire:event=>listener({isTrusted:true,button:0,target:'game',...event})};
}
test('PD159: only the first trusted primary click outside the Fullscreen button enters fullscreen',()=>{
 const a=fixture();a.fire({isTrusted:false});a.fire({button:2});a.fire({target:'button'});assert.equal(a.requests.length,0);
 a.fire({});assert.equal(a.requests.length,1);a.fire({});assert.equal(a.requests.length,1,'never forced back after the user leaves');
 const b=fixture({fullscreen:{}});b.fire({});assert.equal(b.requests.length,0);
 const c=fixture({supported:false});assert.doesNotThrow(()=>c.fire({}));
});
