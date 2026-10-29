import test from 'node:test';
import assert from 'node:assert/strict';
import {NativeProxyQueryBounds} from '../src/proxy-query-bounds.js';
import {OriginalScene} from '../src/scene.js';

test('PD094: query bounds are stored as independent copies; unusual shapes still deep-clone',()=>{
 const q=Object.create(NativeProxyQueryBounds.prototype);q.current=null;q.version=0;
 const input={min:[1,2,3],max:[4,5,6]};assert.equal(q.set(input),true);
 assert.notEqual(q.current,input);assert.notEqual(q.current.min,input.min);assert.deepEqual(q.current,input);
 input.min[0]=99;assert.equal(q.current.min[0],1,'mutating the reused union does not change the stored bounds');
 assert.equal(q.set({min:[1,2,3],max:[4,5,6]}),false);assert.equal(q.version,1);
 const odd={min:[0,2,3],max:[4,5,6],extra:{a:1}};assert.equal(q.set(odd),true);assert.deepEqual(q.current,odd);assert.notEqual(q.current.extra,odd.extra);
 assert.equal(q.set(null),true);assert.equal(q.current,null);
});

test('PD095: object-state mesh lists are cached and rebuilt when the name list changes',()=>{
 const mesh=(id)=>({userData:{sourceOffset:id}}),a=mesh(7),b=mesh(8),c=mesh(7),list=[a,b];
 const scene={named:new Map([['crate',list]])},state={name:'Crate',id:7},get=()=>OriginalScene.prototype.stateMeshes.call(scene,state);
 const first=get();assert.deepEqual(first,[a]);assert.equal(get(),first,'cached');
 list.push(c);assert.deepEqual(get(),[a,c],'length change rebuilds');
 scene.named.set('crate',[b]);assert.deepEqual(get(),[],'replaced list rebuilds');
 assert.deepEqual(OriginalScene.prototype.stateMeshes.call(scene,{name:'none',id:1}),[]);
});
