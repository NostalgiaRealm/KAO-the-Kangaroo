import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {auditScriptResolvers} from '../tools/audit_script_resolvers.mjs';

test('all shipped commands resolve through production scene handlers with original assets and typed references',()=>{
 const report=auditScriptResolvers();
 assert.equal(report.sceneCount,65);
 assert.equal(report.commands,7959);
 assert.equal(report.verbs.length,80);
 assert.equal(report.references.length,479);
 assert.deepEqual(report.scenes.flatMap(s=>s.diagnostics),[]);
 assert.deepEqual(report.missingAssets,[]);
 assert.deepEqual(report.unresolved,[]);
 assert.deepEqual(report.invalidReferences,[]);
 assert.deepEqual(report.invalidArguments,[]);
 // Prepared programs must cover the same entire verb/call inventory as the
 // independent decoded-source parser audit, including unused branches.
 const source=JSON.parse(fs.readFileSync(new URL('../evidence/native/shipped-script-verb-audit.json',import.meta.url)));
 assert.equal(report.commands,source.verbs.reduce((sum,row)=>sum+row.count,0));
 assert.deepEqual(report.verbs,source.verbs.map(v=>`${v.prefix}.${v.method}`).sort());
 assert.deepEqual([...new Set(report.references.map(r=>`${r.method}:${r.nativeType}:${r.reference.slice(0,2)}`))].sort(),['binside:0:c_','vcameraoriginpos:3:z_','vxor:4:b_']);
});
