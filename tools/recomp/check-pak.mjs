#!/usr/bin/env node
// Checks recomp/web/pak.js (PD196, PD198, PD199) end to end: the worker side (pakReader) in a worker thread, the page side
// (startPakFetcher) here with fetch answered from the original kao.pak after a random delay; N random reads compared
// with the file, read-ahead lists and world-map selections (each dropping the previous one's queued pages) between them.
// With the packed archive of tools/recomp/package.mjs (dist/kao-pakz/) when it is there (PACKED=0: kao.pak only).
//   node tools/recomp/check-pak.mjs            (FAILP=0.1: a tenth of the requests fail; N=1500 reads)
import { Worker, isMainThread, parentPort, workerData } from 'node:worker_threads';
import { existsSync, openSync, readFileSync, readSync, fstatSync } from 'node:fs';
import { join, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';
const ROOT = join(dirname(fileURLToPath(import.meta.url)), '..', '..');
const { pakReader, startPakFetcher, PAGE } = await import(new URL('../../recomp/web/pak.js', import.meta.url));
const { openGate, WAITS } = await import(new URL('../../recomp/web/net.js', import.meta.url));
const PZ = join(ROOT, 'dist', 'kao-pakz');
const packed = process.env.PACKED !== '0' && existsSync(join(PZ, 'index.json')) ? { ...JSON.parse(readFileSync(join(PZ, 'index.json'), 'utf8')), file: 'kao.pakz', url: 'kao.pakz' } : null;
const pfd = packed ? openSync(join(PZ, 'kao.pakz'), 'r') : null;
const fd = openSync(join(ROOT, 'original-game', 'installed', 'kao.pak'), 'r'), size = fstatSync(fd).size;
if (isMainThread) {
  let requests = 0;
  globalThis.fetch = async (url, { headers } = {}) => {
    const [, a, b] = /bytes=(\d+)-(\d+)/.exec(headers.Range).map(Number);
    requests++;
    await new Promise((r) => setTimeout(r, 5 + Math.random() * 30));
    if (Math.random() < Number(process.env.FAILP || 0)) return new Response('refused', { status: 503 });
    const f = url === 'kao.pakz' ? pfd : fd, all = url === 'kao.pakz' ? fstatSync(pfd).size : size, u = new Uint8Array(b - a + 1);
    readSync(f, u, 0, u.length, a);
    // now and then an answer of another range, or a body cut off half-way (PD210)
    const odd = Math.random() < Number(process.env.FAILP || 0) ? 1 + Math.floor(Math.random() * 2) : 0;
    return new Response(odd === 2 ? u.subarray(0, u.length >> 1) : u, { status: 206, headers: { 'Content-Range': `bytes ${odd === 1 ? a + 1 : a}-${b}/${all}` } });
  };
  WAITS.fill(5);   // the gate's waits, short here
  const pak = startPakFetcher(openGate());
  const workerData0 = { N: Number(process.env.N || 1500) };
  const w = new Worker(new URL(import.meta.url), { workerData: workerData0 });
  w.on('message', (m) => { if (m.t === 'done') { const st = pak.stats; if (!st.cancelled) { console.log('FAIL: no map pages were dropped'); process.exit(1); } console.log('pak ok' + (packed ? ' (kao.pakz):' : ' (kao.pak):'), workerData0.N, 'reads,', st.packed, 'packed pages,', m.gets, 'synchronous gets,', st.requests, 'requests,', st.pages, 'pages,', st.cancelled, 'map pages dropped,', st.failed, 'failed requests,', st.held || 0, 'asked again'); process.exit(0); } else if (m.t === 'err') { console.log('FAIL', m.e); process.exit(1); } else pak(m); });
} else {
  let gets = 0;
  const get = (a, b) => { const u = new Uint8Array(b - a + 1); readSync(fd, u, 0, u.length, a); gets++; return u; };
  const scenes = { size, page: PAGE, boot: [[0, 50], [3000, 40]], scenes: [{ trigger: 1234567, runs: [[100, 300]] }, { trigger: 9000000, runs: [[1500, 200], [3500, 50]] }, { trigger: 7000000, runs: [[2200, 250]] }], map: [1234567, 9000000, 7000000] };
  const rr = pakReader({ url: 'x', size, packed, get, post: (m) => parentPort.postMessage(m), scenes });
  let seed = 11; const rnd = () => (seed = (seed * 1103515245 + 12345) >>> 0) / 2 ** 32;
  try {
    for (let i = 0; i < workerData.N; i++) {
      if (i % 37 === 0) rr.mapSelected(Math.floor(rnd() * 3));
      if (i % 5 === 0) Atomics.wait(new Int32Array(new SharedArrayBuffer(4)), 0, 0, 2);   // let the page work
      const pos = i % 50 === 3 ? 9000000 : Math.floor(rnd() * (size - 1)), n = Math.min(size - pos, Math.floor(rnd() * 300000) + 1);
      const a = new Uint8Array(n + 8), b = new Uint8Array(n);
      const got = rr(pos, n, a, 8); readSync(fd, b, 0, n, pos);
      if (got !== n) throw new Error('count ' + got + ' ' + n);
      if (Buffer.compare(a.subarray(8, 8 + n), b)) throw new Error('mismatch in ' + pos + '+' + n);
    }
    parentPort.postMessage({ t: 'done', gets });
  } catch (e) { parentPort.postMessage({ t: 'err', e: String(e.stack) }); }
}
