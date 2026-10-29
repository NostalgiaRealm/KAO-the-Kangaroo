// Inclusive time of the direct and second-level children under a target function.
import fs from 'node:fs';
import {SourceMapConsumer} from 'source-map-js';
const [file, mapFile, target, depth='2'] = process.argv.slice(2);
const p = JSON.parse(fs.readFileSync(file)), map = new SourceMapConsumer(JSON.parse(fs.readFileSync(mapFile)));
const byId = new Map(p.nodes.map(n => [n.id, n])), parent = new Map();
for (const n of p.nodes) for (const c of n.children || []) parent.set(c, n.id);
const name = n => { const cf = n.callFrame; if (!cf.url.includes('index-')) return `${cf.functionName || '(anon)'}`;
  const o = map.originalPositionFor({line: cf.lineNumber + 1, column: cf.columnNumber}); return `${o.name || cf.functionName || '(anon)'} ${(o.source || '?').replace(/^.*?(src|node_modules)\//, '$1/')}:${o.line}`; };
const res = new Map(); let total = 0;
for (let i = 0; i < p.samples.length; i++) { const dt = p.timeDeltas[i] || 0; let id = p.samples[i]; const chain = [];
  while (id !== undefined) { chain.push(name(byId.get(id))); id = parent.get(id); }
  let j = chain.length - 1; while (j >= 0 && !chain[j].startsWith(target)) j--; if (j < 0) continue; total += dt;
  for (let d = 1; d <= +depth; d++) { const k = j - d >= 0 ? chain.slice(j - d, j).reverse().join(' > ') : '(self)'; if (d === +depth || j - d < 0) { res.set(k, (res.get(k) || 0) + dt); break; } }
}
console.log('total', (total / 1000).toFixed(0) + 'ms');
for (const [k, v] of [...res].sort((a, b) => b[1] - a[1]).slice(0, 30)) console.log((v / 1000).toFixed(0).padStart(6) + 'ms', k);
