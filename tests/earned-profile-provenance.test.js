import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import vm from 'node:vm';

// Exercise the actual report assignment without importing the persistent
// browser harness, launching a browser, or reading/writing a saved game.
const source=fs.readFileSync(new URL('../tools/interactive_playthrough.mjs',import.meta.url),'utf8');
const assignment=source.match(/report\.migration=\{method:[^\n]+?};/)?.[0];
assert(assignment,'Reused-profile provenance assignment must be discoverable');
function metadata(stage,previous){
 const report={},env=previous===undefined?{}:{KAO_PREVIOUS_BUNDLE:previous};
 vm.runInNewContext(assignment,{report,stage,profilePath:'/earned/profile',process:{env},
  stage11SaveSha:'actual-stage11-save',stage10SaveSha:'actual-stage10-save',
  stage9SaveSha:'actual-stage9-save',stage8SaveSha:'actual-stage8-save'});
 return JSON.parse(JSON.stringify(report.migration));
}
test('later earned stages retain explicit previous bundle without inventing one',()=>{
 for(const stage of [12,13,30,31]){
  assert.equal(metadata(stage,'index-CcNev4b6.js').oldBundle,'index-CcNev4b6.js');
  assert.equal(metadata(stage).oldBundle,null);
  assert.equal(metadata(stage).profile,'/earned/profile');
  assert.equal(Object.hasOwn(metadata(stage),'verifiedSaveHashes'),false,
   'later saved-state evidence comes from earnedBoundary, not historical fixed hashes');
 }
});
test('previous bundle extension preserves earlier earned-profile provenance',()=>{
 const stage11=metadata(11,'index-D7-wt8RR.js');
 assert.equal(stage11.oldBundle,'index-D7-wt8RR.js');
 assert.deepEqual(stage11.verifiedSaveHashes,{current:'actual-stage11-save',slot1:'actual-stage11-save'});
 assert.equal(metadata(11).oldBundle,null);
 assert.equal(metadata(10,'index-ignored.js').oldBundle,'index-CRP2wjzP.js');
 assert.equal(metadata(9,'index-ignored.js').oldBundle,'index-0uLME36y.js');
 assert.equal(metadata(8,'index-ignored.js').oldBundle,'index-Bq65D7IE.js');
});
