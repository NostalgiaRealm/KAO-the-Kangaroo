import { createReadStream } from 'node:fs';
import { readFile, realpath, stat } from 'node:fs/promises';
import { Readable } from 'node:stream';
import path from 'node:path';
import { GAME_SCHEME } from './runtime.mjs';

// kao://game/... is the packaged website (dist/site) from disk, with what the web server sends too (docs/hosting.md):
// the isolation headers for the shared memory, single byte ranges for kao.pak, and each file's type.
const TYPES = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript; charset=utf-8', '.css': 'text/css; charset=utf-8',
  '.json': 'application/json', '.wasm': 'application/wasm', '.webp': 'image/webp', '.ico': 'image/x-icon', '.png': 'image/png', '.wav': 'audio/wav' };
const within = (base, file) => file === base || file.startsWith(base + path.sep);

export const ISOLATION = Object.freeze({ 'Cross-Origin-Opener-Policy': 'same-origin',
  'Cross-Origin-Embedder-Policy': 'require-corp', 'Cross-Origin-Resource-Policy': 'same-origin' });

// 'wasm-unsafe-eval': the worker compiles the recompiled game. blob: the chooser's pictures and sounds, read through the
// page's request gate (recomp/web/chooser.js).
export const POLICY = ["default-src 'self'", "script-src 'self' 'wasm-unsafe-eval'", "worker-src 'self'", "style-src 'self' 'unsafe-inline'",
  "img-src 'self' data: blob:", "media-src 'self' blob:", "connect-src 'self'", "object-src 'none'", "frame-src 'none'",
  "base-uri 'none'", "form-action 'none'"].join('; ');

/** One range: { start, end }; null without a header; false when it cannot be met. */
export function byteRange(value, size) {
  if (value === null) return null;
  const m = value.trim().match(/^bytes=(\d*)-(\d*)$/);
  if (!m || (!m[1] && !m[2]) || size === 0) return false;
  if (!m[1]) { const n = Number(m[2]); return Number.isSafeInteger(n) && n > 0 ? { start: Math.max(0, size - n), end: size - 1 } : false; }
  const start = Number(m[1]), end = m[2] ? Number(m[2]) : size - 1;
  if (!Number.isSafeInteger(start) || !Number.isSafeInteger(end) || start >= size || end < start) return false;
  return { start, end: Math.min(end, size - 1) };
}

/** A handler for protocol.handle, without importing Electron. */
export async function createGameProtocolHandler({ root }) {
  const base = await realpath(root);
  const security = { ...ISOLATION, 'Content-Security-Policy': POLICY, 'X-Content-Type-Options': 'nosniff', 'Cache-Control': 'no-cache' };
  const error = (status, text, extra = {}) => new Response(text, { status, headers: { ...security, 'Content-Type': 'text/plain; charset=utf-8', ...extra } });
  return async (request) => {
    if (!['GET', 'HEAD'].includes(request.method)) return error(405, 'Method not allowed', { Allow: 'GET, HEAD' });
    let url, name;
    try { url = new URL(request.url); name = decodeURIComponent(url.pathname); } catch { return error(400, 'Invalid URL'); }
    if (url.protocol !== GAME_SCHEME + ':' || url.hostname !== 'game' || url.port || url.username || url.password) return error(403, 'Forbidden');
    if (/[\\\0]/.test(name) || name.split('/').some((p) => p.startsWith('.'))) return error(403, 'Forbidden');
    const file = path.resolve(base, name.endsWith('/') ? name.slice(1) + 'index.html' : name.slice(1));
    if (!within(base, file)) return error(403, 'Forbidden');
    try {
      const real = await realpath(file);
      if (!within(base, real)) return error(403, 'Forbidden');
      const info = await stat(real);
      if (!info.isFile()) return error(404, 'Not found');
      const range = byteRange(request.headers.get('range'), info.size);
      if (range === false) return error(416, 'Range not satisfiable', { 'Content-Range': `bytes */${info.size}` });
      const start = range?.start ?? 0, end = range?.end ?? info.size - 1;
      const headers = { ...security, 'Content-Type': TYPES[path.extname(real).toLowerCase()] || 'application/octet-stream',
        'Accept-Ranges': 'bytes', 'Content-Length': String(info.size ? end - start + 1 : 0) };
      if (range) headers['Content-Range'] = `bytes ${start}-${end}/${info.size}`;
      // an already aborted signal would end the stream before Readable.toWeb listens for its error
      const body = request.method === 'HEAD' || info.size === 0 || request.signal?.aborted ? null
        : Readable.toWeb(createReadStream(real, { start, end, signal: request.signal }));
      return new Response(body, { status: range ? 206 : 200, headers });
    } catch { return error(404, 'Not found'); }
  };
}

/** The packaged site is there and whole. */
export async function assertGameRuntime({ root }) {
  let build;
  try { build = JSON.parse(await readFile(path.join(root, 'build.json'), 'utf8')); } catch (e) { throw new Error(`The packaged site is missing or damaged (${root}).\n${e.message}`); }
  if (!/^game\/[0-9a-f]{12}\/$/.test(build.module)) throw new Error('Invalid build.json in the packaged site.');
  const missing = [];
  for (const f of ['index.html', build.module + 'kao.wasm', build.module + 'kao.meta.json', build.module + 'kao.codemap.bin', 'kao-data/files.json', 'kao-data/game/kao.pak', 'kao-data/disc/kao.dat'])
    if (!await stat(path.join(root, f)).then((s) => s.isFile(), () => false)) missing.push(f);
  if (missing.length) throw new Error(`Game files are missing from ${root}:\n${missing.join('\n')}`);
  return build;
}
