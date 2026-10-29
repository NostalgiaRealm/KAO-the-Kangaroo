import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {nativeBackgroundSplitFraction} from '../src/render-passes.js';

// evidence/native/background-split-emulated.json: the unchanged 004a3190 run
// in Unicorn at PC24 for every pitch and sky type at 640x480.
const report=JSON.parse(fs.readFileSync(new URL('../evidence/native/background-split-emulated.json',import.meta.url)));

test('the port split row equals the original clear row for every pitch and sky type',()=>{
  assert.equal(report.function,'0x4a3190');
  for(const [sky,rows] of Object.entries(report.rowsBySkyType)){
    assert.equal(rows.length,65536);
    for(let pitch=0;pitch<65536;pitch++){
      const fraction=nativeBackgroundSplitFraction(Number(sky),pitch);
      //render-passes.js: row=Math.trunc(viewport height*fraction); no split means one colour.
      const row=fraction===null?480:Math.trunc(480*fraction);
      if(row!==rows[pitch])assert.fail(`sky ${sky} pitch ${pitch}: port ${row}, original ${rows[pitch]}`);
    }
  }
});
