import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
const read=p=>fs.readFileSync(new URL(p,import.meta.url),'utf8');
//4434bd: MOV [5431ac],EDI after prog_ini, on both load and retry resets.
test('caseRandom is cleared after prog_ini on start and restart',()=>{
  const s=read('../src/scene-events.js');
  assert.match(s,/start\(\)\{[^\n]*this\.events\.start\(\);this\.caseRandom=0;/);
  assert.match(s,/restart\(\)\{[^\n]*this\.events\.start\(0\);this\.caseRandom=0;/);
});
//40ab7c (first contact branch) and40ac5a (state4 branch) both call4a3b30.
test('both chase contact branches return the enemy to its path',()=>{
  const s=read('../src/game/enemies.js');
  assert.match(s,/if\(primary\)this\.bosses\?\.afterContact\(a\);\n\s*\/\/[^\n]*\n\s*this\.returnToPath\(a\);\}\}/);
});
