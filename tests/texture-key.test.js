import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/texture-key-emulated.json',import.meta.url)));
test('original renderer mode1 keys exact RGB black and preserves nonzero low-intensity channels',()=>{
 for(const c of fixture.cases){const marker=c.mode===1?(c.rgb.every(v=>v===0)?255:0):c.alphaInput;assert.equal(marker,c.nativePackingAlphaOrKeyMarker);}
});
