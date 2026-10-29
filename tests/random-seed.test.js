import test from 'node:test';
import assert from 'node:assert/strict';
import {nativeRandomSeed,NativeRandom} from '../src/game/pickups.js';
test('original timeGetTime seed uses integer milliseconds and DWORD addition wrapping',()=>{for(const [ms,want]of[[0,18],[1.99,19],[0xffffffed,0xffffffff],[0xffffffee,0],[0xffffffff,17],[0x100000000,18],[0x100000001+0.9,19]])assert.equal(nativeRandomSeed(ms),want);});
test('recorded native clock seeds can be injected independently of browser clock origin',()=>{const seed=nativeRandomSeed(1700000000);assert.equal(new NativeRandom(seed).state,1700000018);});
