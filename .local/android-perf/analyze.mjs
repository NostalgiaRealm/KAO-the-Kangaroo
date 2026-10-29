// Inclusive/self time per source function from a .cpuprofile, mapped through the build's source map.
import fs from 'node:fs';
import {SourceMapConsumer} from 'source-map-js';
const [file, mapFile] = process.argv.slice(2);
const p = JSON.parse(fs.readFileSync(file)), map = new SourceMapConsumer(JSON.parse(fs.readFileSync(mapFile)));
const byId = new Map(p.nodes.map(n => [n.id, n])), parent = new Map();
for (const n of p.nodes) for (const c of n.children || []) parent.set(c, n.id);
const name = n => { const cf = n.callFrame; if (!cf.url.includes('index-')) return `${cf.functionName || '(anon)'} [${cf.url.split('/').pop() || 'native'}]`;
  const o = map.originalPositionFor({line: cf.lineNumber + 1, column: cf.columnNumber});
  return `${o.name || cf.functionName || '(anon)'} ${(o.source || '?').replace(/^.*?(src|node_modules)\//, '$1/')}:${o.line}`; };
const self = new Map(), incl = new Map(); let total = 0;
for (let i = 0; i < p.samples.length; i++) {
  const dt = p.timeDeltas[i] || 0; total += dt; let id = p.samples[i]; const seen = new Set();
  const leaf = name(byId.get(id)); self.set(leaf, (self.get(leaf) || 0) + dt);
  while (id !== undefined) { const k = name(byId.get(id)); if (!seen.has(k)) { seen.add(k); incl.set(k, (incl.get(k) || 0) + dt); } id = parent.get(id); }
}
const fmt = m => [...m].sort((a, b) => b[1] - a[1]).slice(0, +(process.argv[4] || 45)).map(([k, v]) => `${(v / 1000).toFixed(0).padStart(6)}ms ${(100 * v / total).toFixed(1).padStart(5)}% ${k}`).join('\n');
console.log(`total ${(total / 1000).toFixed(0)}ms\n--- inclusive ---\n${fmt(incl)}\n--- self ---\n${fmt(self)}`);
