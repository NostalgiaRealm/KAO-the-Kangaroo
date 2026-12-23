// electron-builder's afterPack hook: before a package is archived or signed, its resources/site must be dist/site byte
// for byte, less what only a web server uses (the .gz copies; kao-data/pak/, the packed kao.pak: the app reads the
// original from disk), and app.asar must hold only the shell. Writes integrity-<platform>-<arch>.json beside the
// packages. gameTreeSha256 is equal on every platform: files.json counts without `pack`, whose sizes depend on the
// deflate of the Node.js that built it.
//   node tools/verify-desktop-package.mjs release/<version>/linux-unpacked/resources
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { createReadStream } from 'node:fs';
import { readdir, readFile, writeFile } from 'node:fs/promises';
import path from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { extractFile, listPackage } from '@electron/asar';
import { Arch } from 'builder-util';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const webOnly = (name) => name.endsWith('.gz') || name.startsWith('kao-data/pak/');
async function files(root, prefix = '') {
  const out = [];
  for (const e of await readdir(path.join(root, prefix), { withFileTypes: true })) {
    const name = prefix ? prefix + '/' + e.name : e.name;
    if (e.isDirectory()) out.push(...await files(root, name));
    else { assert.ok(e.isFile(), `Unexpected non-regular file: ${name}`); out.push(name); }
  }
  return out.sort();
}
async function hash(file) { const h = createHash('sha256'); for await (const c of createReadStream(file)) h.update(c); return h.digest('hex'); }

export async function verifyDesktopPackage(resources) {
  const source = process.env.KAO_SITE ? path.resolve(process.env.KAO_SITE) : path.join(ROOT, 'dist/site'), packed = path.join(resources, 'site');
  const names = (await files(source)).filter((n) => !webOnly(n));
  assert.deepEqual(await files(packed), names, 'The package must hold every file of dist/site');
  const build = JSON.parse(await readFile(path.join(packed, 'build.json'), 'utf8')), own = JSON.parse(await readFile(path.join(ROOT, 'package.json'), 'utf8'));
  for (const n of ['index.html', build.module + 'kao.wasm', 'kao-data/game/kao.pak']) assert.ok(names.includes(n), `The package lacks ${n}`);
  assert.equal(build.version, own.version, 'dist/site is of another version: npm run recomp:package');
  const tree = createHash('sha256');
  for (const n of names) {
    const want = await hash(path.join(source, n));
    assert.equal(await hash(path.join(packed, n)), want, `Packaged file differs: ${n}`);
    const { pack, ...lists } = n === 'kao-data/files.json' ? JSON.parse(await readFile(path.join(packed, n), 'utf8')) : {};
    tree.update(n + '\0' + (pack ? createHash('sha256').update(JSON.stringify(lists)).digest('hex') : want) + '\n');
  }
  const asar = path.join(resources, 'app.asar'), shell = ['desktop/icons/icon.png', ...(await files(path.join(ROOT, 'electron'))).map((n) => 'electron/' + n)];
  const entries = new Set(['/package.json']);
  for (const n of shell) {
    for (const parts = n.split('/'); parts.length; parts.pop()) entries.add('/' + parts.join('/'));
    assert.deepEqual(extractFile(asar, path.normalize(n)), await readFile(path.join(ROOT, n)), `The shell differs: ${n}`);
  }
  assert.deepEqual(listPackage(asar).map((n) => n.replaceAll('\\', '/')).sort(), [...entries].sort(), 'Unexpected files in app.asar');
  const meta = JSON.parse(extractFile(asar, 'package.json'));
  assert.equal(meta.main, 'electron/main.mjs');
  assert.equal(meta.version, own.version);
  assert.equal(meta.devDependencies, undefined, 'Development dependencies must not ship');
  return { status: 'passed', version: own.version, commit: build.commit, module: build.module, gameFiles: names.length, gameTreeSha256: tree.digest('hex') };
}

export default async function afterPack(context) {
  const mac = context.electronPlatformName === 'darwin';
  const resources = mac ? path.join(context.appOutDir, context.packager.appInfo.productFilename + '.app', 'Contents', 'Resources') : path.join(context.appOutDir, 'resources');
  const report = await verifyDesktopPackage(resources), platform = context.electronPlatformName, arch = Arch[context.arch];
  await writeFile(path.join(path.dirname(context.appOutDir), `integrity-${platform}-${arch}.json`), JSON.stringify({ ...report, platform, arch }, null, 2) + '\n');
  console.log(`Verified the packaged game: ${report.gameFiles} files, tree ${report.gameTreeSha256.slice(0, 16)}`);
}

if (process.argv[1] && import.meta.url === pathToFileURL(path.resolve(process.argv[1])).href) {
  if (!process.argv[2]) throw new Error('Usage: node tools/verify-desktop-package.mjs /path/to/app/resources');
  console.log(JSON.stringify(await verifyDesktopPackage(path.resolve(process.argv[2])), null, 2));
}
