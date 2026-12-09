import { defineConfig } from 'vite';
import { createReadStream, readdirSync, statSync, existsSync, writeFileSync, mkdirSync } from 'node:fs';
import { join, resolve } from 'node:path';

// The recompiled game (recomp.html) needs cross-origin isolation (SharedArrayBuffer, Atomics.wait in its worker) and the
// original files: /kao-data/game/<name> from original-game/installed, /kao-data/disc/<name> from the disc's DATA folder,
// /kao-data/files.json listing both with their sizes. Byte ranges are served (kao.pak is read by ranges).
const ROOT = resolve('.');
const DIRS = { game: join(ROOT, 'original-game/installed'), disc: join(ROOT, 'original-game/disc/data') };
const SKIP = /\.(exe|dll|com|pif|sp)$/i;
const list = (dir) => Object.fromEntries(readdirSync(dir).filter((n) => !SKIP.test(n) && statSync(join(dir, n)).isFile()).map((n) => [n, statSync(join(dir, n)).size]));

function kaoData() {
  const isolate = (req, res, next) => {
    res.setHeader('Cross-Origin-Opener-Policy', 'same-origin');
    res.setHeader('Cross-Origin-Embedder-Policy', 'require-corp');
    res.setHeader('Cross-Origin-Resource-Policy', 'same-origin');
    next();
  };
  const serve = (req, res, next) => {
    const url = decodeURIComponent((req.url || '').split('?')[0]);
    if (url === '/files.json') {
      res.setHeader('Content-Type', 'application/json');
      res.end(JSON.stringify({ game: list(DIRS.game), disc: list(DIRS.disc) }));
      return;
    }
    const m = /^\/(game|disc)\/([^/]+)$/.exec(url);
    if (!m) return next();
    const file = join(DIRS[m[1]], m[2]);
    if (!existsSync(file) || SKIP.test(m[2])) { res.statusCode = 404; res.end(); return; }
    const size = statSync(file).size;
    res.setHeader('Accept-Ranges', 'bytes');
    res.setHeader('Content-Type', 'application/octet-stream');
    const r = /^bytes=(\d+)-(\d*)$/.exec(req.headers.range || '');
    if (r) {
      const from = Number(r[1]), to = Math.min(size - 1, r[2] ? Number(r[2]) : size - 1);
      res.statusCode = 206;
      res.setHeader('Content-Range', `bytes ${from}-${to}/${size}`);
      res.setHeader('Content-Length', to - from + 1);
      createReadStream(file, { start: from, end: to }).pipe(res);
    } else {
      res.setHeader('Content-Length', size);
      createReadStream(file).pipe(res);
    }
  };
  // development only: POST /kao-dev/snap?name=x.png (a PNG body) saves a check picture under KAO_SNAP_DIR
  const snap = (req, res, next) => {
    const dir = process.env.KAO_SNAP_DIR;
    if (!dir || req.method !== 'POST') return next();
    const name = (new URL(req.url, 'http://x').searchParams.get('name') || 'snap.png').replace(/[^\w.-]/g, '_');
    const parts = [];
    req.on('data', (c) => parts.push(c));
    req.on('end', () => { mkdirSync(dir, { recursive: true }); writeFileSync(join(dir, name), Buffer.concat(parts)); res.end('ok'); });
  };
  const setup = (server) => { server.middlewares.use(isolate); server.middlewares.use('/kao-data', serve); server.middlewares.use('/kao-dev/snap', snap); };
  return { name: 'kao-data', configureServer: setup, configurePreviewServer: setup };
}

export default defineConfig({
  base: './',
  plugins: [kaoData()],
  server: { strictPort: true, port: 5173, watch: { followSymlinks: false, ignored: ['**/.local/**', '**/reference/**', '**/extracted/**', '**/decoded/**', '**/evidence/**', '**/tools/**', '**/public/assets/**', '**/dist/**', '**/original-game/**', '**/recovered-source/**'] } },
  preview: { strictPort: true, port: 4173 },
  build: { target: ['es2022', 'safari16'], chunkSizeWarningLimit: 700, rollupOptions: { input: { main: 'index.html', recomp: 'recomp.html' } } },
  worker: { format: 'es' },
});
