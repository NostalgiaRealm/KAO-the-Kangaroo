#!/usr/bin/env node
// Serves dist/site below a path, as docs/nginx-kao-recomp.conf does: the isolation headers, byte ranges, the .gz copy
// for a browser that accepts gzip, no fallback to index.html. For checking a production build locally.
// Usage: node tools/recomp/serve-site.mjs [--port 4180] [--prefix /kao-recomp/] [--dir dist/site]
import { createServer } from 'node:http';
import { createReadStream, existsSync, mkdirSync, statSync, writeFileSync } from 'node:fs';
import { dirname, extname, join, normalize, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const arg = (k, d) => { const i = process.argv.indexOf('--' + k); return i > 0 ? process.argv[i + 1] : d; };
const PORT = Number(arg('port', 4180)), PREFIX = arg('prefix', '/kao-recomp/');
const SITE = resolve(arg('dir', resolve(dirname(fileURLToPath(import.meta.url)), '../../dist/site')));
const TYPES = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript', '.json': 'application/json', '.wasm': 'application/wasm', '.css': 'text/css', '.bin': 'application/octet-stream', '.png': 'image/png', '.webp': 'image/webp', '.jpg': 'image/jpeg', '.wav': 'audio/wav', '.ico': 'image/x-icon', '.avi': 'video/x-msvideo', '.bmp': 'image/bmp' };
// an error is never kept (docs/hosting.md): one no-store, no validator
const gone = (res, status = 404, extra = {}) => { res.removeHeader('Accept-Ranges'); res.writeHead(status, { 'Cache-Control': 'no-store', 'Content-Type': 'text/plain; charset=utf-8', ...extra }); res.end(status === 416 ? 'Range Not Satisfiable\n' : 'Not Found\n'); };

createServer((req, res) => {
  res.setHeader('Cross-Origin-Opener-Policy', 'same-origin');
  res.setHeader('Cross-Origin-Embedder-Policy', 'require-corp');
  res.setHeader('Cross-Origin-Resource-Policy', 'same-origin');
  const url = decodeURIComponent(req.url.split('?')[0]);
  // with KAO_SNAP_DIR set: the page's ?dev pictures (window.__shot), as the dev server takes them
  if (url === '/kao-dev/snap' && req.method === 'POST' && process.env.KAO_SNAP_DIR) {
    const name = (new URL(req.url, 'http://x').searchParams.get('name') || 'snap.png').replace(/[^\w.-]/g, '_');
    const parts = [];
    req.on('data', (c) => parts.push(c));
    req.on('end', () => { mkdirSync(process.env.KAO_SNAP_DIR, { recursive: true }); writeFileSync(join(process.env.KAO_SNAP_DIR, name), Buffer.concat(parts)); res.end('ok'); });
    return;
  }
  if (url === PREFIX.slice(0, -1)) { res.writeHead(301, { Location: PREFIX }); res.end(); return; }
  if (!url.startsWith(PREFIX) || /\/\./.test(url)) { gone(res); return; }
  let file = normalize(join(SITE, url.slice(PREFIX.length)));
  if (!file.startsWith(SITE)) { gone(res); return; }
  if (url.endsWith('/')) file = join(file, 'index.html');
  if (!existsSync(file) || !statSync(file).isFile()) { gone(res); return; }
  const zipped = existsSync(file + '.gz');
  res.setHeader('Content-Type', TYPES[extname(file)] || 'application/octet-stream');
  res.setHeader('Cache-Control', /\/(assets|game)\//.test(url) ? 'public, max-age=31536000, immutable' : 'no-cache');
  if (zipped) res.setHeader('Vary', 'Accept-Encoding');
  if (/\bgzip\b/.test(req.headers['accept-encoding'] || '') && zipped && !req.headers.range) {
    res.setHeader('Content-Encoding', 'gzip');
    res.setHeader('Content-Length', statSync(file + '.gz').size);
    createReadStream(file + '.gz').pipe(res);
    return;
  }
  const size = statSync(file).size;
  res.setHeader('Accept-Ranges', 'bytes');
  const r = /^bytes=(\d*)-(\d*)$/.exec(req.headers.range || '');
  if (r && (r[1] || r[2])) {
    const from = r[1] ? Number(r[1]) : Math.max(0, size - Number(r[2])), to = Math.min(size - 1, r[1] && r[2] ? Number(r[2]) : size - 1);
    if (from >= size || from > to) { gone(res, 416, { 'Content-Range': `bytes */${size}` }); return; }
    res.writeHead(206, { 'Content-Range': `bytes ${from}-${to}/${size}`, 'Content-Length': to - from + 1 });
    createReadStream(file, { start: from, end: to }).pipe(res);
  } else {
    res.writeHead(200, { 'Content-Length': size });
    createReadStream(file).pipe(res);
  }
}).listen(PORT, '127.0.0.1', () => console.log(`dist/site at http://127.0.0.1:${PORT}${PREFIX}`));
