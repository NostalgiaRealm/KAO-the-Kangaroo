import fs from 'node:fs';
import crypto from 'node:crypto';
import {keyQuaternion, nativeSlerp} from '../src/animation.js';

const [input, output] = process.argv.slice(2);
if (!input || !output) throw new Error('Usage: node tools/compare_animation_quaternions.mjs input.json output.json');
const sha = path => crypto.createHash('sha256').update(fs.readFileSync(path)).digest('hex');
const native = JSON.parse(fs.readFileSync(input));
for (const file of native.inputs) if (sha(file.path) !== file.sha256) throw new Error(`Input changed: ${file.path}`);
const compare = (rows, calculate) => {
  const records = rows.map((row, index) => {
    const actual = calculate(row), errors = actual.map((v, i) => Math.abs(v - row.native[i]));
    return {index, actual, native: row.native, differentComponents: errors.filter(Boolean).length, maxAbsoluteError: Math.max(...errors)};
  });
  return {cases: records.length, differingCases: records.filter(r => r.differentComponents).length, differingComponents: records.reduce((n, r) => n + r.differentComponents, 0), maxAbsoluteError: Math.max(...records.map(r => r.maxAbsoluteError)), records};
};
const report = {schema:1, scope: 'Equal-input arithmetic comparison only; sampled key pairs are not recorded full trajectories, and numerical differences do not establish a visible pixel defect.', input: {path: input, sha256: sha(input)}, source: {path: 'src/animation.js', sha256: sha('src/animation.js')}, tool: {path: 'tools/compare_animation_quaternions.mjs', sha256: sha('tools/compare_animation_quaternions.mjs')}, packedKeys: compare(native.keyCases, r => keyQuaternion(r.key)), slerp: compare(native.slerpCases, r => nativeSlerp(r.a, r.b, r.t))};
fs.writeFileSync(output, `${JSON.stringify(report, null, 2)}\n`, {flag:'wx'});
console.log(JSON.stringify({output, packedKeys: {...report.packedKeys, records: undefined}, slerp: {...report.slerp, records: undefined}}));
