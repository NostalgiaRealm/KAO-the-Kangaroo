#!/usr/bin/env node
// The macOS apps for Apple silicon and Intel, made on Linux: no Mac and no waiting for one at GitHub. electron-builder makes the
// .app folders, rcodesign signs them ad hoc (Apple silicon starts nothing unsigned), two checks read the signatures back, and
// zip keeps the links inside the framework (electron-builder's own zip on Linux stores the framework three times).
//   node tools/kit/dist-mac.mjs [--config electron-builder.json] [--out release/mac] [--name GAME-1.0.0]
// Not notarized: on first start the player allows it under Privacy & Security. Starting it needs a real Mac.
import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
const opt = (k, d) => { const i = process.argv.indexOf('--' + k); return i > 0 ? process.argv[i + 1] : d; };
const ROOT = path.resolve(opt('port-dir', path.resolve(import.meta.dirname, '../..'))), mac = path.join(import.meta.dirname, 'mac'), pkg = JSON.parse(fs.readFileSync(path.join(ROOT, 'package.json'), 'utf8'));
const out = path.resolve(ROOT, opt('out', 'release/mac')), name = opt('name', `${pkg.name}-${pkg.version}`), ent = path.join(mac, 'entitlements.mac.plist');
const run = (c, a) => execFileSync(c, a, { cwd: ROOT, encoding: 'utf8', stdio: ['ignore', 'pipe', 'inherit'], maxBuffer: 1 << 28 }).trim();
const tool = run('python3', [path.join(mac, 'fetch-codesign.py'), path.join(ROOT, 'work/native-tools')]);
run(path.join(ROOT, 'node_modules/.bin/electron-builder'), ['--mac', 'dir', '--x64', '--arm64', '--publish', 'never', ...(opt('config') ? ['--config', opt('config')] : []), `-c.directories.output=${out}`, '-c.mac.identity=null']);
const inner = (d) => fs.readdirSync(d, { withFileTypes: true }).flatMap((e) => (e.isDirectory() ? [...(e.name.endsWith('.app') ? [path.join(d, e.name)] : []), ...inner(path.join(d, e.name))] : []));
for (const [arch, dir] of [['arm64', 'mac-arm64'], ['x64', 'mac']]) {
  const d = path.join(out, dir), app = path.join(d, fs.readdirSync(d).find((f) => f.endsWith('.app')));
  run(tool, ['--config-file', '/dev/null', 'sign', '--timestamp-url', 'none', '--code-signature-flags', 'runtime', '--entitlements-xml-file', ent, ...inner(app).flatMap((n) => { const r = path.relative(app, n); return ['--code-signature-flags', `${r}:runtime`, '--entitlements-xml-file', `${r}:${ent}`]; }), app]);
  const s = JSON.parse(run('python3', [path.join(mac, 'verify-macos-signatures.py'), app])), r = JSON.parse(run('python3', [path.join(mac, 'verify-mac-resources.py'), app]));
  const zip = path.join(out, `${name}-mac-${arch}.zip`); fs.rmSync(zip, { force: true }); execFileSync('zip', ['-qry6', zip, path.basename(app)], { cwd: d, stdio: 'inherit' });
  console.log(`${path.basename(zip)}: ${(fs.statSync(zip).size / 1e6).toFixed(0)} MB; signature ${s.status}, ${s.binaries.length} programs, ${s.codePages} pages; ${r.resourceHashes} sealed files`);
}
