#!/usr/bin/env node
// Runs one case of tools/parity/cases.mjs and writes <out>/<id>.json when it has finished (never before).
//   node tools/parity/run-case.mjs <case id> <results dir>
import { writeFileSync, renameSync, readFileSync, existsSync, mkdirSync } from 'node:fs';
import { join } from 'node:path';
import { execSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { runCase, ROOT } from './driver.mjs';
import { byId } from './cases.mjs';

const [id, out] = process.argv.slice(2);
const c = byId(id);
if (!c) { console.error('unknown case', id); process.exit(2); }
mkdirSync(out, { recursive: true });
const build = createHash('sha256').update(readFileSync(join(ROOT, 'public', 'game', 'kao.wasm'))).digest('hex').slice(0, 12);
const rec = { id, area: c.area, language: (c.ini && c.ini.language) || 'ENG', title: c.title, forced: c.forced || null, lane: c.lane, platform: 'node ' + process.version + ' headless (tools/parity/driver.mjs)',
  edition: 'Windows disc, English (kao.exe cd6b1434)', commit: execSync('git rev-parse --short HEAD', { cwd: ROOT }).toString().trim(),
  wasm: build, started: new Date().toISOString() };
let saves = {};
if (c.needs) {
  const p = join(out, c.needs + '.json');
  const dep = existsSync(p) ? JSON.parse(readFileSync(p, 'utf8')) : null;
  if (!dep || dep.status !== 'pass') {
    Object.assign(rec, { status: 'blocked', error: 'needs ' + c.needs + ' to pass first', finished: new Date().toISOString() });
    writeFileSync(join(out, id + '.json.tmp'), JSON.stringify(rec, null, 1)); renameSync(join(out, id + '.json.tmp'), join(out, id + '.json'));
    process.exit(0);
  }
  for (const [k, v] of Object.entries(dep.result.saves || {})) saves[k] = new Uint8Array(Buffer.from(v, 'base64'));
}
for (const [k, v] of Object.entries(c.saves || {})) saves[k] = new Uint8Array(Buffer.from(v, 'base64'));   // a case's own saves (the earned routes)
if (c.lane === 'browser') {
  const { runBrowserCase } = await import('./browser-cases.mjs');
  const r = await runBrowserCase(c);
  Object.assign(rec, { platform: 'Chromium (host, headless) over local HTTPS, tools/parity/site-server.mjs', edition: 'packaged site dist/site' + (c.release ? ` and release ${c.release}` : ''),
    status: r.status, error: r.error, result: r.result, notes: r.notes, ms: r.ms, finished: new Date().toISOString() });
  writeFileSync(join(out, id + '.json.tmp'), JSON.stringify(rec, null, 1));
  renameSync(join(out, id + '.json.tmp'), join(out, id + '.json'));
  console.log(id, rec.status, rec.error || '');
  process.exit(0);
}
const r = await runCase({ script: c.script, saves, ini: c.ini || {}, frameLimit: c.frameLimit || 60 * 60 * 10 });
Object.assign(rec, { status: r.status, error: r.error, result: r.result, frames: r.frames, ms: r.ms, scene: r.scene,
  heapTopMB: +(r.heap.top / 1048576).toFixed(1), pak: r.io, tail: r.status === 'pass' ? undefined : r.log, finished: new Date().toISOString() });
writeFileSync(join(out, id + '.json.tmp'), JSON.stringify(rec, null, 1));
renameSync(join(out, id + '.json.tmp'), join(out, id + '.json'));
console.log(id, rec.status, rec.error || '');
