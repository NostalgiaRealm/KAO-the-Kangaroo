/** Read-only admission survey; useful before any capture or route prediction. */
import fs from 'node:fs';
import {readImmutableInputs,ordinaryAdmission} from './campaign_contract.mjs';
const [scene,bundle='index-D7-wt8RR.js',snapshot]=process.argv.slice(2),inputs=readImmutableInputs(process.cwd(),bundle,scene),definitions=new Map();
for(const e of inputs.data.enemies.filter(e=>e.enabledWin))definitions.set(e.id,fs.readFileSync(`${inputs.assetRoot}/text/charact/${e.id}/enemy.def`,'utf8'));
const context=snapshot?JSON.parse(fs.readFileSync(snapshot)):null;
console.log(JSON.stringify({scope:'Static admission and optional captured-context check only; no traversal or live capture.',bundle,scene,bundleSha256:inputs.bundleSha256,sceneSha256:inputs.sceneSha256,admission:ordinaryAdmission(inputs.data,context,{definitions}),missingSnapshot:!context},null,2));
