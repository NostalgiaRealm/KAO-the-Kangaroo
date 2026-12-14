// Makes recomp/web/pak-scenes.json (PD196, PD198): every world-map level entered from a new start (fresh mode of
// tools/recomp/pak-scenes.mjs, several at a time), then the route with those reads merged in. About 2 minutes.
//   node tools/recomp/pak-scenes-all.mjs [--jobs 8] [--save evidence/browser/earned-level10-crp-slot0.sav]
// The save (read only) is a recorded player save that has a map to continue to; the levels are opened in memory.
import { spawn } from 'node:child_process';
import { mkdtempSync, writeFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const ROOT = join(dirname(fileURLToPath(import.meta.url)), '..', '..');
const arg = (name, def) => { const k = process.argv.indexOf('--' + name); return k < 0 ? def : process.argv[k + 1]; };
const JOBS = Number(arg('jobs', 8));
const SAVE = resolve(ROOT, arg('save', 'evidence/browser/earned-level10-crp-slot0.sav'));
const HOOK = join(ROOT, 'tools', 'recomp', 'pak-scenes.mjs');

const run = (env, frames) => new Promise((ok, fail) => {
  const p = spawn(process.execPath, [join(ROOT, 'tools', 'recomp', 'run-headless.mjs'), '--hook', HOOK, '--frames', String(frames)],
    { cwd: ROOT, env: { ...process.env, ...env }, stdio: ['ignore', 'pipe', 'inherit'] });
  let out = '';
  p.stdout.on('data', (d) => { out += d; });
  p.on('close', (code) => (code === 0 ? ok(out) : fail(new Error('run-headless exit ' + code + '\n' + out.slice(-2000)))));
});
const freshOf = async (i) => {
  const line = (await run({ PAK_SCENES_LEVEL: String(i), PAK_SCENES_SAVE: SAVE }, 30000)).split('\n').find((l) => l.startsWith('FRESH '));
  if (!line) throw new Error('no FRESH line for map index ' + i);
  return JSON.parse(line.slice(6));
};

const first = await freshOf(0);
const fresh = { 0: first.reads };
const rest = [...Array(first.count).keys()].slice(1);
await Promise.all([...Array(JOBS)].map(async () => {
  while (rest.length) { const i = rest.shift(); const r = await freshOf(i); fresh[i] = r.reads; console.log('fresh', i, r.reads.length, 'members'); }
}));
const dir = mkdtempSync(join(tmpdir(), 'pak-scenes-'));
try {
  const file = join(dir, 'fresh.json');
  writeFileSync(file, JSON.stringify(fresh));
  const out = await run({ PAK_SCENES_FRESH: file }, 200000);
  for (const l of out.split('\n')) if (/^(MAP|NEW GAME|FRESH|BONUS|WROTE|NO )/.test(l)) console.log(l.slice(0, 300));
} finally {
  rmSync(dir, { recursive: true, force: true });
}
