#!/usr/bin/env node
// The browser lane's local website (functional parity, docs/functional-parity.md): serves a folder at /kao/ over HTTP or
// HTTPS as docs/nginx-kao-recomp.conf does on the live host, and lets a check change it while browsers keep it open.
//   - nginx's static answers: ETag "<mtime hex>-<size hex>" and Last-Modified from the file, 304 for If-None-Match /
//     If-Modified-Since, byte ranges (206, 416) with If-Range (a validator that does not match: the whole file, 200),
//     the .gz copy for a request without Range that accepts gzip (gzip_static), Cache-Control by folder
//     (nginx-kao-recomp-cache.conf), the isolation headers.
//   - POST /__ctl/deploy?from=<dir>[&keep=assets,game]: the release upload of docs/recomp.md (rsync -rlc --delete
//     --delay-updates): files whose bytes changed are written anew (new mtime), unchanged ones keep theirs, files the
//     new build lacks are removed, except under the kept folders. All renamed into place at the end.
//   - POST /__ctl/validators?salt=<s>: every ETag and Last-Modified changes while the bytes stay (a re-upload that
//     touched every file); salt= (empty) back to the files' own.
//   - POST /__ctl/fault?status=429|503|drop|cut&match=<regex>&count=<n>[&retryAfter=<s>]: the next n requests whose
//     path matches are refused with that status (drop: connection closed; cut: half of the body, then closed).
//   - GET /__ctl/log?since=<n>: the request log (JSON lines): time, method, path, Range, If-Range, If-None-Match, status,
//     Content-Range, the body bytes actually written, whether the connection ended early.
// Usage: node tools/parity/site-server.mjs --root <served dir> [--port 4183] [--tls <dir with cert.pem key.pem>] [--ctl <port>]
import { createServer as http } from 'node:http';
import { createServer as https } from 'node:https';
import { createReadStream, existsSync, mkdirSync, readdirSync, readFileSync, renameSync, rmSync, statSync, copyFileSync, writeFileSync, utimesSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { dirname, extname, join, normalize, relative } from 'node:path';

const arg = (k, d) => { const i = process.argv.indexOf('--' + k); return i > 0 ? process.argv[i + 1] : d; };
const ROOT = arg('root'), PORT = Number(arg('port', 4183)), TLS = arg('tls'), PREFIX = '/kao/';
if (!ROOT) throw new Error('--root');
mkdirSync(ROOT, { recursive: true });
const TYPES = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript', '.json': 'application/json', '.wasm': 'application/wasm', '.css': 'text/css', '.bin': 'application/octet-stream', '.png': 'image/png', '.ico': 'image/x-icon' };
let kaoData = 'public, max-age=86400';   // POST /__ctl/cache?kaodata=<Cache-Control> (empty: back to this)
const cacheControl = (rel) => (/^(assets|game)\//.test(rel) ? 'public, max-age=31536000, immutable' : /^kao-data\//.test(rel) ? kaoData : 'no-cache');
let salt = '';
let throttle = { latency: 0, bps: 0 };   // POST /__ctl/throttle?latency=<ms>&kbps=<kbit/s>: a slow network (0: off)
const faults = [];
const log = [];

const tagOf = (st) => {
  const m = Math.floor(st.mtimeMs / 1000) + (salt ? 1000 + (parseInt(createHash('sha1').update(salt).digest('hex').slice(0, 4), 16)) : 0);
  return { etag: `"${m.toString(16)}-${st.size.toString(16)}"`, lastModified: new Date(m * 1000).toUTCString(), m };
};

function walk(d, base = d, out = []) {
  if (!existsSync(d)) return out;
  for (const e of readdirSync(d, { withFileTypes: true })) {
    const p = join(d, e.name);
    if (e.isDirectory()) walk(p, base, out); else out.push(relative(base, p));
  }
  return out;
}
const same = (a, b) => {
  const sa = statSync(a), sb = statSync(b);
  if (sa.size !== sb.size) return false;
  const h = (f) => createHash('sha1').update(readFileSync(f)).digest('hex');
  return h(a) === h(b);
};
function deploy(from, keep) {
  const want = new Set(walk(from)), have = walk(ROOT), staged = [];
  let written = 0, kept = 0, removed = 0;
  for (const rel of want) {
    const dst = join(ROOT, rel);
    if (existsSync(dst) && same(join(from, rel), dst)) { kept++; continue; }
    const tmp = join(dirname(dst), '.~tmp~' + rel.replace(/[\\/]/g, '_'));
    mkdirSync(dirname(dst), { recursive: true });
    copyFileSync(join(from, rel), tmp);
    const now = new Date(); utimesSync(tmp, now, now);
    staged.push([tmp, dst]);
  }
  for (const [tmp, dst] of staged) { renameSync(tmp, dst); written++; }   // --delay-updates
  for (const rel of have) if (!want.has(rel) && !keep.some((k) => rel.startsWith(k + '/'))) { rmSync(join(ROOT, rel)); removed++; }
  return { written, kept, removed };
}

function handler(req, res) {
  const u = new URL(req.url, 'http://x'), path = decodeURIComponent(u.pathname);
  const entry = { t: Date.now(), method: req.method, path, range: req.headers.range || null, ifRange: req.headers['if-range'] || null, inm: req.headers['if-none-match'] || null, ims: req.headers['if-modified-since'] || null, status: 0, contentRange: null, bytes: 0, early: false };
  if (path.startsWith('/__ctl/')) {
    const q = Object.fromEntries(u.searchParams);
    let out = {};
    if (path === '/__ctl/deploy') out = deploy(q.from, (q.keep || '').split(',').filter(Boolean));
    else if (path === '/__ctl/validators') { salt = q.salt || ''; out = { salt }; }
    else if (path === '/__ctl/fault') { faults.push({ status: q.status, match: new RegExp(q.match || '.'), count: Number(q.count || 1), retryAfter: q.retryAfter }); out = { faults: faults.length }; }
    else if (path === '/__ctl/clear') { faults.length = 0; out = { ok: true }; }
    else if (path === '/__ctl/cache') { kaoData = q.kaodata || 'public, max-age=86400'; out = { kaoData }; }
    else if (path === '/__ctl/throttle') { throttle = { latency: Number(q.latency || 0), bps: Number(q.kbps || 0) * 125 }; out = throttle; }
    else if (path === '/__ctl/log') { const since = Number(q.since || 0); res.writeHead(200, { 'Content-Type': 'application/json' }); res.end(JSON.stringify({ n: log.length, log: log.slice(since) })); return; }
    res.writeHead(200, { 'Content-Type': 'application/json' }); res.end(JSON.stringify(out)); return;
  }
  log.push(entry);
  const done = (status, headers = {}) => { entry.status = status; entry.contentRange = headers['Content-Range'] || null; };
  res.setHeader('Cross-Origin-Opener-Policy', 'same-origin');
  res.setHeader('Cross-Origin-Embedder-Policy', 'require-corp');
  res.setHeader('Cross-Origin-Resource-Policy', 'same-origin');
  res.on('close', () => { entry.early = !res.writableFinished; });
  const f = faults.find((x) => x.count > 0 && x.match.test(path));
  if (f) {
    f.count--;
    entry.fault = f.status;
    if (f.status === 'drop') { done(0); req.socket.destroy(); return; }
    if (f.status !== 'cut') { const h = f.retryAfter ? { 'Retry-After': f.retryAfter } : {}; done(Number(f.status), h); res.writeHead(Number(f.status), h); res.end(); return; }
  }
  if (path === '/kao') { done(301); res.writeHead(301, { Location: PREFIX }); res.end(); return; }
  if (!path.startsWith(PREFIX) || /\/\./.test(path)) { done(404); res.writeHead(404); res.end(); return; }
  let rel = normalize(path.slice(PREFIX.length));
  if (rel.startsWith('..')) { done(404); res.writeHead(404); res.end(); return; }
  if (path.endsWith('/')) rel = join(rel, 'index.html');
  let file = join(ROOT, rel);
  if (!existsSync(file) || !statSync(file).isFile()) { done(404); res.writeHead(404); res.end(); return; }
  res.setHeader('Content-Type', TYPES[extname(file)] || 'application/octet-stream');
  res.setHeader('Cache-Control', cacheControl(rel));
  const gz = /\bgzip\b/.test(req.headers['accept-encoding'] || '') && !req.headers.range && existsSync(file + '.gz');
  if (existsSync(file + '.gz')) res.setHeader('Vary', 'Accept-Encoding');
  if (gz) { file += '.gz'; res.setHeader('Content-Encoding', 'gzip'); }
  const st = statSync(file), v = tagOf(st);
  res.setHeader('ETag', v.etag);
  res.setHeader('Last-Modified', v.lastModified);
  const inm = req.headers['if-none-match'], ims = req.headers['if-modified-since'];
  if ((inm && inm.split(/\s*,\s*/).includes(v.etag)) || (!inm && ims && Date.parse(ims) >= v.m * 1000)) { done(304); res.writeHead(304); res.end(); return; }
  const size = st.size;
  res.setHeader('Accept-Ranges', 'bytes');
  let r = gz ? null : /^bytes=(\d*)-(\d*)$/.exec(req.headers.range || '');
  const ir = req.headers['if-range'];
  if (r && ir && ir !== v.etag && ir !== v.lastModified) r = null;   // If-Range that does not match: the whole file
  let from = 0, to = size - 1, status = 200;
  if (r) {
    if (r[1] === '') { from = Math.max(0, size - Number(r[2])); } else { from = Number(r[1]); if (r[2]) to = Math.min(size - 1, Number(r[2])); }
    if (from >= size || from > to) { done(416, { 'Content-Range': `bytes */${size}` }); res.writeHead(416, { 'Content-Range': `bytes */${size}` }); res.end(); return; }
    status = 206;
  }
  const headers = { 'Content-Length': to - from + 1 };
  if (status === 206) headers['Content-Range'] = `bytes ${from}-${to}/${size}`;
  done(status, headers);
  res.writeHead(status, headers);
  if (req.method === 'HEAD') { res.end(); return; }
  const cutAt = f && f.status === 'cut' ? Math.floor((to - from + 1) / 2) : Infinity;
  const { latency, bps } = throttle, t0 = Date.now() + latency;
  setTimeout(() => {
    const s = createReadStream(file, { start: from, end: to, highWaterMark: 16384 });
    s.on('data', (c) => {
      if (entry.bytes + c.length > cutAt) { res.write(c.subarray(0, cutAt - entry.bytes)); entry.bytes = cutAt; s.destroy(); req.socket.destroy(); return; }
      entry.bytes += c.length;
      const ok = res.write(c), due = bps ? t0 + (entry.bytes / bps) * 1000 - Date.now() : 0;
      if (!ok || due > 0) { s.pause(); const go = () => setTimeout(() => s.resume(), Math.max(0, due)); if (!ok) res.once('drain', go); else go(); }
    });
    s.on('end', () => res.end());
  }, latency);
}

const server = TLS ? https({ cert: readFileSync(join(TLS, 'cert.pem')), key: readFileSync(join(TLS, 'key.pem')) }, handler) : http(handler);
server.keepAliveTimeout = 5000;
// the checks' control port (plain HTTP, /__ctl/ only)
if (arg('ctl')) http((req, res) => (req.url.startsWith('/__ctl/') ? handler(req, res) : (res.writeHead(404), res.end()))).listen(Number(arg('ctl')), '127.0.0.1');
server.listen(PORT, '127.0.0.1', () => console.log(`${TLS ? 'https' : 'http'}://localhost:${PORT}${PREFIX} -> ${ROOT}`));
process.on('SIGTERM', () => { writeFileSync(join(ROOT, '..', 'server-log.json'), JSON.stringify(log)); process.exit(0); });
