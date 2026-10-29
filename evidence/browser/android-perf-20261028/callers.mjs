import fs from 'node:fs';
import {SourceMapConsumer} from 'source-map-js';
const [file, mapFile, target] = process.argv.slice(2);
const p = JSON.parse(fs.readFileSync(file)), map = new SourceMapConsumer(JSON.parse(fs.readFileSync(mapFile)));
const byId = new Map(p.nodes.map(n => [n.id, n])), parent = new Map();
for (const n of p.nodes) for (const c of n.children || []) parent.set(c, n.id);
const name = n => { const cf = n.callFrame; if (!cf.url.includes('index-')) return `${cf.functionName || '(anon)'}`;
  const o = map.originalPositionFor({line: cf.lineNumber + 1, column: cf.columnNumber}); return `${o.name || cf.functionName || '(anon)'} ${(o.source || '?').replace(/^.*?(src|node_modules)\//, '$1/')}:${o.line}`; };
const res = new Map();
for (let i = 0; i < p.samples.length; i++) { const dt = p.timeDeltas[i] || 0; let id = p.samples[i]; const chain = [];
  while (id !== undefined) { chain.push(name(byId.get(id))); id = parent.get(id); }
  const k = chain.findIndex(c => c.startsWith(target)); if (k < 0) continue;
  // outermost occurrence of target, then its two callers
  let j = chain.length - 1; while (!chain[j].startsWith(target)) j--;
  const key = chain.slice(j + 1, j + 4).join(' <- '); res.set(key, (res.get(key) || 0) + dt); }
for (const [k, v] of [...res].sort((a, b) => b[1] - a[1]).slice(0, 12)) console.log((v / 1000).toFixed(0).padStart(6) + 'ms', k);
