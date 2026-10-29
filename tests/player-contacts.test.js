import test from 'node:test';import assert from 'node:assert/strict';
import {nativeWallTurn,nativePushAcquisition,NativePlayerContacts} from '../src/game/player-contacts.js';
const player=()=>({position:{x:20,y:0,z:0},yawUnits:16384,coordinateZ:1,health:100,tick:0,phase:0,config:{},sampledFlags:new Set(['FORW']),grounded:true});
const wall={sourceOffset:5,kind:'pushable',normal:{x:1,y:0,z:0},polygon:[{x:0,y:0,z:-50},{x:0,y:100,z:-50},{x:0,y:100,z:50},{x:0,y:0,z:50}],type:0x40};
test('wall turn uses open45..90degree sector and caps each correction1024',()=>{const direction={x:Math.sin(Math.PI/3),y:0,z:Math.cos(Math.PI/3)};assert.equal(nativeWallTurn(0,direction),64512);assert.equal(nativeWallTurn(0,{x:1,y:0,z:0}),0); /*PD062 D1: 46a285 FPATAN; PC24 FMUL 65536 -> 102943.7109375; FMUL 1/(2pi) -> 16384.0, so the relative angle 16384 is outside the open sector (old double product gave 16383)*/assert.equal(nativeWallTurn(8192,{x:1,y:0,z:0}),8192);});
test('push acquisition requires facing within22.5degrees and spanning face interior',()=>{const p=player();assert.deepEqual(nativePushAcquisition(p,wall),{yawUnits:16384,direction:[-1,0,0]});p.position.z=60;assert.equal(nativePushAcquisition(p,wall),null);p.position.z=0;p.yawUnits+=4096;assert.equal(nativePushAcquisition(p,wall),null);});
test('contact damages and activates owner before last qualifying vehicle acquisition',()=>{const p=player(),actions=[],objects=new Map([[5,{flags:0xa000,damage:30}],[6,{flags:0x2000}]]),c=new NativePlayerContacts(p,{objects,hurt:(n,o)=>{actions.push(['hurt',n,o.direction]);return true;},activate:(id,o)=>actions.push(['activate',id,o.flags])});const result=c.process([{item:wall,mode:0},{item:{...wall,sourceOffset:6},mode:2}]);assert.deepEqual(actions,[['hurt',30,32768],['activate',5,32768]]);assert.equal(result.vehicleCandidate,6);assert.equal(result.ceiling,true);p.tick=1;p.phase=1;assert.equal(c.process([{item:wall,mode:0}]).vehicleCandidate,null);});
test('first push contact acquires source axis and holds yaw; turning contacts use direction',()=>{const p=player(),begins=[],c=new NativePlayerContacts(p,{objects:new Map([[5,{flags:15}]]),pushables:{begin:(...args)=>{begins.push(args);return true;}}});c.process([{item:wall,mode:1,direction:{x:1,y:0,z:0}}]);assert.deepEqual(begins,[[5,[20,0,0],[-1,0,0]]]);assert.equal(p.pushStarted,true);});
test('push probe excludes owner only for body resolution and restores its flags without an early commit',()=>{
 const p=player(),owner={runtimeFlags:0x40},calls=[],push={active:{id:5},advance:(position,options)=>{calls.push([position,options.testOnly,owner.runtimeFlags]);return 0;},release(){this.active=null;}};
 const c=new NativePlayerContacts(p,{objects:new Map([[5,owner]]),pushables:push});
 c.beforeMove({x:19,y:0,z:0});assert.equal(owner.runtimeFlags,0x48);
 c.afterMove({x:19.5,y:0,z:0});assert.equal(owner.runtimeFlags,0x40);
 assert.deepEqual(calls,[[[19,0,0],true,0x40]]);
 push.advance=()=>1;c.beforeMove({x:18,y:0,z:0});assert.equal(owner.runtimeFlags,0x40);assert.equal(p.pushBlocked,true);
 c.afterMove({x:19.5,y:0,z:0});owner.runtimeFlags=1;c.beforeMove({x:18,y:0,z:0});assert.equal(push.active,null);
});
