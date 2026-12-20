#!/usr/bin/env node
// Release assets from the committed tree into release/<version>/ (docs/releasing.md):
//   -web.zip                     the recompiled port's site (dist/site from tools/recomp/package.mjs), folder kao/
//   -source.tar.gz               the commit without recovered-source/, evidence/ and .local/; with original-game/
//                                (kao.pak as pieces in large-files/, restored by npm ci)
//   -recovered-source.tar.gz, .manifest.json, .sha256   everything committed under recovered-source/
//   CHANGELOG-<version>.md, BUILD-INFO-<version>.json. SHA256SUMS.txt is written by tools/publish-release.sh
//   node tools/package-release.mjs [--ref HEAD]
import { execFileSync, spawnSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { createReadStream, cpSync, mkdirSync, mkdtempSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, relative } from 'node:path';
import { fileURLToPath } from 'node:url';

const ROOT = fileURLToPath(new URL('..', import.meta.url));
const opt = (name, def) => { const k = process.argv.indexOf('--' + name); return k < 0 ? def : process.argv[k + 1]; };
const ref = opt('ref', 'HEAD');
const pkg = JSON.parse(readFileSync(join(ROOT, 'package.json'), 'utf8'));
const version = pkg.version;
const prefix = `KAO-the-Kangaroo-${version}`;
const out = join(ROOT, 'release', version);
rmSync(out, { recursive: true, force: true });
mkdirSync(out, { recursive: true });
const sh = (cmd, args, o = {}) => execFileSync(cmd, args, { cwd: ROOT, encoding: 'utf8', maxBuffer: 1 << 30, ...o });
const must = (cmd, args, o = {}) => {
  const r = spawnSync(cmd, args, { cwd: ROOT, stdio: 'inherit', ...o });
  if (r.status !== 0) throw new Error(`${cmd} ${args.slice(0, 3).join(' ')} failed`);
};
async function sha(file) {
  const h = createHash('sha256');
  for await (const c of createReadStream(file)) h.update(c);
  return h.digest('hex');
}
const walk = dir => readdirSync(dir, { withFileTypes: true }).sort((a, b) => (a.name < b.name ? -1 : 1))
  .flatMap(e => (e.isDirectory() ? walk(join(dir, e.name)) : [join(dir, e.name)]));
const TAR = (stamp) => ['--sort=name', '--format=gnu', `--mtime=${stamp}`, '--owner=0', '--group=0', '--numeric-owner', '--mode=u+rw,go+r,a+X'];

const commit = sh('git', ['rev-parse', ref]).trim();
const stamp = sh('git', ['log', '-1', '--format=%cI', ref]).trim();
if (ref === 'HEAD' && sh('git', ['status', '--porcelain']).trim()) throw new Error('Commit the release first: the working tree is not clean');

// Source of the port, buildable by itself with the original files it carries.
{
  const tar = join(out, `${prefix}-source.tar`);
  must('git', ['archive', '--format=tar', `--prefix=${prefix}/`, '-o', tar, ref, '--', '.',
    ':(exclude)recovered-source', ':(exclude)evidence', ':(exclude).local']);
  must('pigz', ['-9', '-n', tar]);
}

// Decompile: everything committed under recovered-source/.
{
  const tracked = sh('git', ['ls-tree', '-r', '--name-only', '-z', ref, '--', 'recovered-source']).split('\0').filter(Boolean).sort();
  const name = `${prefix}-recovered-source.tar.gz`;
  const file = join(out, name), tar = file.replace(/\.gz$/, '');
  const list = join(out, '.decompile'); writeFileSync(list, tracked.join('\0') + '\0');
  must('tar', ['--create', '--file', tar, ...TAR(stamp), '--directory', ROOT, '--no-recursion', '--null', '--files-from', list]);
  rmSync(list);
  must('pigz', ['-9', '-n', tar]);
  const files = []; let bytes = 0;
  for (const n of tracked) { const size = statSync(join(ROOT, n)).size; bytes += size; files.push({ path: n, size, sha256: await sha(join(ROOT, n)) }); }
  const digest = await sha(file);
  writeFileSync(`${file}.sha256`, `${digest}  ${name}\n`);
  writeFileSync(join(out, `${prefix}-recovered-source.manifest.json`), JSON.stringify({
    version, commit, archive: name, sha256: digest, archiveBytes: statSync(file).size, fileCount: files.length, contentBytes: bytes, files,
  }) + '\n');
}

// Static site: the recompiled port, dist/site as tools/recomp/package.mjs builds it from this commit. Its game module is
// public/game (tools/recomp/build.py, reproducible from the commit's recovered-source/ and original-game/).
must('node', ['tools/recomp/package.mjs']);
const SITE = join(ROOT, 'dist/site');
const dist = walk(SITE);
{
  const tmp = mkdtempSync(join(tmpdir(), 'kao-web-'));
  const site = join(tmp, 'kao');
  cpSync(SITE, site, { recursive: true });
  const names = walk(site).map(f => relative(tmp, f));
  must('touch', ['-h', '-d', stamp, site, ...walk(site)]);
  const zip = join(out, `${prefix}-web.zip`);
  const r = spawnSync('zip', ['-X', '-9', '-q', zip, '-@'], { cwd: tmp, input: names.join('\n') + '\n', stdio: ['pipe', 'inherit', 'inherit'], env: { ...process.env, TZ: 'UTC' } });
  rmSync(tmp, { recursive: true, force: true });
  if (r.status !== 0) throw new Error('zip failed');
}

// Changelog section, build identity.
{
  const changelog = readFileSync(join(ROOT, 'CHANGELOG.md'), 'utf8');
  const start = changelog.indexOf(`## ${version}`);
  if (start < 0) throw new Error(`CHANGELOG.md has no section for ${version}`);
  const next = changelog.indexOf('\n## ', start + 3);
  writeFileSync(join(out, `CHANGELOG-${version}.md`), changelog.slice(start, next < 0 ? undefined : next).trim() + '\n');
  const tree = createHash('sha256');
  for (const f of dist) tree.update(`${relative(SITE, f)}\0${await sha(f)}\n`);
  const inputs = {};
  for (const n of readdirSync(join(ROOT, 'original-game/installed')).sort()) inputs[n] = await sha(join(ROOT, 'original-game/installed', n));
  const build = JSON.parse(readFileSync(join(SITE, 'build.json'), 'utf8'));
  const module = {};
  const own = build.module || build.game;   // PD204: module (this build's), game (read by 2.1.3 and earlier pages)
  for (const n of ['kao.wasm', 'kao.meta.json', 'kao.codemap.bin']) module[n] = await sha(join(SITE, own, n));
  const bundle = readFileSync(join(SITE, 'index.html'), 'utf8').match(/assets\/index-[\w-]+\.js/)?.[0];
  writeFileSync(join(out, `BUILD-INFO-${version}.json`), JSON.stringify({
    product: 'KAO the Kangaroo, recompiled (kao.exe and rdx6f.dll as WebAssembly)', version, tag: `v${version}`, commit, commitDate: stamp,
    node: process.version, vite: pkg.devDependencies.vite,
    bundle, gameModule: own, gameModuleSha256: module, siteFiles: dist.length, siteTreeSha256: tree.digest('hex'), originalInstalled: inputs,
  }, null, 2) + '\n');
}
for (const n of readdirSync(out).sort()) if (statSync(join(out, n)).isFile()) console.log(`${String(statSync(join(out, n)).size).padStart(11)}  ${n}`);
