#!/usr/bin/env node
// kao.pak is over GitHub's 100 MB limit per file, so git holds it in pieces under large-files/.
//   node tools/large-files.mjs split    pieces from original-game/installed/kao.pak, with checksums
//   node tools/large-files.mjs restore  original-game/installed/kao.pak from the pieces (runs on npm ci)
import { createHash } from 'node:crypto';
import { existsSync, mkdirSync, readFileSync, readdirSync, statSync, writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';

const ROOT = fileURLToPath(new URL('..', import.meta.url));
const STORE = join(ROOT, 'large-files');
const PIECE = 64 * 1024 * 1024;
const NAME = 'kao.pak';
const SUMS = join(STORE, 'SHA256SUMS');
const TARGET = join(ROOT, 'original-game/installed/kao.pak');
const sha = (bytes) => createHash('sha256').update(bytes).digest('hex');

if (process.argv[2] === 'split') {
  const whole = readFileSync(TARGET);
  mkdirSync(STORE, { recursive: true });
  const lines = [`${sha(whole)}  ${NAME}`];
  for (let k = 0, at = 0; at < whole.length; k++, at += PIECE) {
    const name = `${NAME}.part-${String(k).padStart(2, '0')}`;
    const piece = whole.subarray(at, at + PIECE);
    writeFileSync(join(STORE, name), piece);
    lines.push(`${sha(piece)}  ${name}`);
  }
  writeFileSync(SUMS, lines.join('\n') + '\n');
  console.log(lines.join('\n'));
} else if (process.argv[2] === 'restore') {
  // A release archive of the port alone has no original-game folder.
  if (!existsSync(SUMS) || !existsSync(dirname(TARGET))) process.exit(0);
  const want = new Map(readFileSync(SUMS, 'utf8').trim().split('\n').map((l) => l.split('  ').reverse()));
  const parts = readdirSync(STORE).filter((n) => n.startsWith(NAME + '.part-')).sort();
  const size = parts.reduce((a, n) => a + statSync(join(STORE, n)).size, 0);
  if (existsSync(TARGET) && statSync(TARGET).size === size) process.exit(0);
  const whole = Buffer.concat(parts.map((n) => readFileSync(join(STORE, n))));
  if (sha(whole) !== want.get(NAME)) throw new Error(`${NAME}: the pieces in large-files/ do not match SHA256SUMS`);
  writeFileSync(TARGET, whole);
  console.log(`${NAME} restored: original-game/installed/kao.pak`);
} else {
  console.error('Usage: node tools/large-files.mjs split|restore');
  process.exit(1);
}
