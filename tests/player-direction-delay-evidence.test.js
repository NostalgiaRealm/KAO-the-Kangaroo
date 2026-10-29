import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {compareDirectionDelay} from '../tools/compare_player_direction_delay.mjs';
test('original direction wrap/displacement cases and release/repress sequences match exactly',()=>{
 const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/player-direction-delay-emulated.json',import.meta.url)));
 assert.equal(evidence.coefficient,.0625);assert.deepEqual(evidence.delayedAnimations,['jmp1','jmp2','jmp3','jmp4']);
 const result=compareDirectionDelay(evidence);assert.equal(result.compared,283);assert.deepEqual(result.errors,[]);
});
