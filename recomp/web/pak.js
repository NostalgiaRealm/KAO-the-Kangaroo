// kao.pak over the network (PD196). The game thread (worker.js) reads the archive synchronously, as the original reads
// its file; each read that missed the cache used to wait for one 256 KB range request, one after another, so a phone
// spent most of a scene's loading on round trips (intro: 62 requests in a row).
//
// Now the worker keeps the archive's pages in shared memory and the page fetches them, several requests at a time:
//   - worker side (pakReader): an LRU of SLOTS pages of PAGE bytes in a SharedArrayBuffer, with a state per slot
//     (READY, PENDING while the page fetches it, FAILED). A read of a pending page waits for it (Atomics.wait); a read
//     of a page that is not there fetches it at once with a synchronous request, together with the next few pages
//     (the game reads its members whole and mostly in order).
//   - read-ahead (pak-scenes.json, made by tools/recomp/pak-scenes.mjs from a headless route): at the start the pages
//     of the start, the intro and the menu; when the intro film begins, those of the level New game enters; when the game begins reading a scene's first archive member (a level, the
//     map, …), that scene's pages. They go to the page as one list.
//   - page side (startPakFetcher): fetches the listed pages, adjacent pages joined into requests of up to RUN pages, at
//     most PARALLEL at a time, in the order given; a page the game waits for goes to the front.
//   - packed pages (PD199): kao-data/pak/kao.pakz holds every page deflated (or as it is when that saves little),
//     files.json's pak the end of each (tools/recomp/package.mjs). The page then requests the same runs of pages from
//     that file and inflates them (DecompressionStream): the lists take about 68 % of the bytes. Synchronous reads stay
//     byte ranges of kao.pak, and so does every page after kao.pakz is missing (404).
// Nothing of the game changes: it reads the same bytes, only sooner.
export const PAGE = 64 * 1024;
const SLOTS = 1024;                 // 64 MB of pages
const READY = 0, PENDING = 1, FAILED = 2;
const RUN = 16, PARALLEL = 6, AHEAD = 3;

/**
 * Worker side. get(from, to): a synchronous range request (worker.js syncGet). post(msg): to the page. scenes: the
 * read-ahead lists (pak-scenes.json) when they match this archive's size. Returns the vfs rangeRead.
 */
export function pakReader({ url, size, packed, get, post, scenes, onWait = () => {} }) {
  const data = new SharedArrayBuffer(PAGE * SLOTS), state = new Int32Array(new SharedArrayBuffer(4 * SLOTS));
  const bytes = new Uint8Array(data);
  const slotOf = new Map();         // page -> slot, oldest use first
  const pageOf = new Int32Array(SLOTS).fill(-1);
  const unread = new Uint8Array(SLOTS);  // fetched ahead and not read yet
  const free = [];
  let used = 0, waited = 0, dropped = 0;
  const last = Math.ceil(size / PAGE) - 1;
  if (packed && (packed.size !== size || packed.page !== PAGE || packed.ends.length !== last + 1)) packed = null;
  post({ t: 'pak-init', url, size, data, state: state.buffer, packed });
  const span = (p) => Math.min(PAGE, size - p * PAGE);

  // a free slot, else the least recently used page that is not on its way: one the game has read before one fetched
  // ahead for it (dropped: such pages lost before use)
  const take = () => {
    if (free.length) return free.pop();
    if (used < SLOTS) return used++;
    for (const keepUnread of [true, false]) {
      for (const [p, s] of slotOf) {
        if (Atomics.load(state, s) === PENDING || (keepUnread && unread[s])) continue;
        if (unread[s]) dropped++;
        slotOf.delete(p); pageOf[s] = -1; unread[s] = 0;
        return s;
      }
    }
    throw new Error('kao.pak: every cache page is still loading');
  };
  const place = (p) => { const s = take(); slotOf.set(p, s); pageOf[s] = p; return s; };

  // pages first..first+count-1 (all missing) by one synchronous request
  const fetchNow = (first, count) => {
    const b = get(first * PAGE, Math.min(size, (first + count) * PAGE) - 1);
    // all placed before any is filled, each pending meanwhile: with the cache full of pages on their way or not yet
    // read, placing the next page could otherwise take the slot of the one before (PD199)
    const slots = [];
    for (let i = 0; i < count; i++) { const s = place(first + i); Atomics.store(state, s, PENDING); slots.push(s); }
    for (let i = 0; i < count; i++) {
      bytes.set(b.subarray(i * PAGE, i * PAGE + span(first + i)), slots[i] * PAGE);
      Atomics.store(state, slots[i], READY);
    }
  };
  const slot = (p) => {
    let s = slotOf.get(p);
    if (s !== undefined) {
      slotOf.delete(p); slotOf.set(p, s); unread[s] = 0;
      if (Atomics.load(state, s) === PENDING) {
        const t = performance.now();
        post({ t: 'pak-urgent', page: p });
        Atomics.wait(state, s, PENDING, 30000);
        waited += performance.now() - t;
        onWait(performance.now() - t);
        post({ t: 'pak-waited', ms: waited, dropped });
      }
      const st = Atomics.load(state, s);
      if (st === READY) return s;
      // failed or dropped: read it here, the slot free again; still on its way after 30 s: the slot is given up (the
      // page may still write it)
      slotOf.delete(p); pageOf[s] = -1; unread[s] = 0;
      if (st === FAILED) free.push(s);
      s = undefined;
    }
    let n = 1;
    while (n < 1 + AHEAD && p + n <= last && !slotOf.has(p + n)) n++;
    fetchNow(p, n);
    return slotOf.get(p);
  };
  // kind 'map' (a world-map selection, PD198): the page drops what it has not yet requested of the previous one
  const ahead = (runs, kind) => {
    const list = [];
    for (const [first, count] of runs) for (let p = first; p < first + count && p <= last; p++) {
      if (list.length / 2 >= SLOTS / 2) break;                     // at most half the cache per list (2 numbers a page)
      let s = slotOf.get(p);
      if (s === undefined) s = place(p);
      else if (Atomics.load(state, s) === FAILED) { slotOf.delete(p); slotOf.set(p, s); }   // dropped or failed: again
      else continue;
      unread[s] = 1;
      Atomics.store(state, s, PENDING);
      list.push(p, s);
    }
    if (list.length || kind) post({ t: 'pak-fetch', list, kind });
  };

  const triggers = new Map();
  if (scenes && scenes.size === size && scenes.page === PAGE) {
    for (const s of scenes.scenes) triggers.set(s.trigger, s.runs);
    // the level New game enters: when the intro film begins, so that it loads while the intro plays
    const ng = scenes.newGame;
    if (ng && triggers.has(ng.after)) triggers.set(ng.after, [...triggers.get(ng.after), ...ng.runs]);
    ahead(scenes.boot);
  }
  const read = (pos, n, u8, dst) => {
    if (triggers.size) { const runs = triggers.get(pos); if (runs) ahead(runs); }
    let done = 0;
    n = Math.max(0, Math.min(n, size - pos));
    while (done < n) {
      const at = pos + done, p = Math.floor(at / PAGE), s = slot(p), o = at % PAGE, k = Math.min(n - done, span(p) - o);
      u8.set(bytes.subarray(s * PAGE + o, s * PAGE + o + k), dst + done);
      done += k;
    }
    return done;
  };
  // the world map's selection (worker.js): fetch the scene entering map index i begins
  read.mapSelected = (i) => {
    const runs = triggers.size && scenes.map ? triggers.get(scenes.map[i]) : null;
    ahead(runs || [], 'map');
  };
  return read;
}

/** Page side: answers the worker's pak-init / pak-fetch / pak-urgent messages. */
export function startPakFetcher() {
  let url = '', bytes = null, state = null, packed = null;
  const queue = [];                 // [page, slot, list, kind] in order (list: which pak-fetch message)
  let lists = 0;
  let active = 0;
  // what the page did: requests, pages and bytes fetched, pages the game asked for first, failed requests, map pages
  // dropped before their request, the game's total wait for pages on their way (ms); for checks (window.__kao.pak)
  // (bytes: as transferred; packed: pages that came from kao.pakz)
  const stats = { cancelled: 0, dropped: 0, requests: 0, pages: 0, bytes: 0, packed: 0, urgent: 0, failed: 0, waitedMs: 0, log: [] };
  // pages first.. of kao.pakz bytes z (from the start of the first): each inflated or as it is, in page order
  const unpack = (first, n, z) => {
    const at = first ? packed.ends[first - 1] : 0, out = [];
    for (let i = 0; i < n; i++) {
      const p = first + i, a = (p ? packed.ends[p - 1] : 0) - at, e = packed.ends[p] - at, part = new Uint8Array(z, a, e - a);
      const len = Math.min(PAGE, packed.size - p * PAGE);
      out.push(part.length === len ? part
        : new Response(new Blob([part]).stream().pipeThrough(new DecompressionStream('deflate-raw'))).arrayBuffer().then((b) => new Uint8Array(b)));
    }
    return Promise.all(out);
  };
  const finish = (pairs, ok, buf) => {
    for (let i = 0; i < pairs.length; i++) {
      const [, s] = pairs[i];
      if (ok) bytes.set(new Uint8Array(buf, i * PAGE, Math.min(PAGE, buf.byteLength - i * PAGE)), s * PAGE);
      Atomics.store(state, s, ok ? READY : FAILED);
      Atomics.notify(state, s);
    }
  };
  // PD204: after a refusal (429, 503…) or a failed request no new request for the server's Retry-After or a growing
  // pause (the game reads what it needs meanwhile with its own waits, worker.js syncGet)
  let holdUntil = 0, holdTimer = 0, strikes = 0;
  const hold = (r) => {
    const ra = r ? Number(r.headers?.get?.('Retry-After')) : 0;
    strikes++;
    holdUntil = performance.now() + (ra > 0 ? Math.min(30000, ra * 1000) : Math.min(8000, 250 * 2 ** strikes));
    stats.held = (stats.held || 0) + 1;
  };
  const pump = () => {
    const wait = holdUntil - performance.now();
    if (wait > 0) { if (!holdTimer) holdTimer = setTimeout(() => { holdTimer = 0; pump(); }, wait); return; }
    while (active < PARALLEL && queue.length) {
      const pairs = [queue.shift()];
      while (queue.length && pairs.length < RUN && queue[0][0] === pairs[pairs.length - 1][0] + 1) pairs.push(queue.shift());
      const p0 = pairs[0][0], pn = pairs[pairs.length - 1][0], pk = packed;
      const from = pk ? (p0 ? pk.ends[p0 - 1] : 0) : p0 * PAGE, to = pk ? pk.ends[pn] - 1 : (pn + 1) * PAGE - 1;
      active++;
      const t0 = performance.now();
      stats.requests++;
      fetch(pk ? pk.url : url, { headers: { Range: `bytes=${from}-${to}` } })
        .then((r) => {
          if (r.status !== 206) {
            if (pk && r.status === 404) packed = null;   // no kao.pakz: kao.pak from now on
            else if (r.status === 429 || r.status >= 500) hold(r);
            throw new Error((pk ? 'kao.pakz: ' : 'kao.pak: ') + r.status);
          }
          strikes = 0;
          return r.arrayBuffer();
        })
        .then((b) => {
          stats.bytes += b.byteLength;
          if (!pk) return finish(pairs, true, b);
          return unpack(p0, pairs.length, b).then((pages) => {
            stats.packed += pairs.length;
            for (let i = 0; i < pairs.length; i++) { bytes.set(pages[i], pairs[i][1] * PAGE); Atomics.store(state, pairs[i][1], READY); Atomics.notify(state, pairs[i][1]); }
          });
        })
        .then(() => { stats.pages += pairs.length; if (stats.log.length < 400) stats.log.push([Math.round(t0), Math.round(performance.now() - t0), p0, pairs.length]); },
          (e) => { stats.failed++; if (e instanceof TypeError) hold(null); finish(pairs, false); })   // TypeError: no connection
        .finally(() => { active--; pump(); });
    }
  };
  const handle = (d) => {
    switch (d.t) {
      case 'pak-init': url = d.url; bytes = new Uint8Array(d.data); state = new Int32Array(d.state); packed = d.packed || null; return true;
      case 'pak-fetch': {
        if (d.kind) {   // a new world-map selection: the previous one's pages not yet requested are dropped
          for (let i = queue.length - 1; i >= 0; i--) {
            if (queue[i][3] !== d.kind) continue;
            const s = queue[i][1];
            queue.splice(i, 1); stats.cancelled++;
            Atomics.store(state, s, FAILED); Atomics.notify(state, s);
          }
        }
        lists++;
        for (let i = 0; i < d.list.length; i += 2) queue.push([d.list[i], d.list[i + 1], lists, d.kind]);
        pump();
        return true;
      }
      case 'pak-waited': stats.waitedMs = Math.round(d.ms); stats.dropped = d.dropped; return true;
      case 'pak-urgent': {
        stats.urgent++;
        if (stats.log.length < 400) stats.log.push([Math.round(performance.now()), 0, d.page, -1]);   // count -1: asked for
        const i = queue.findIndex((q) => q[0] === d.page);
        if (i > 0) {   // from that page to the end of its list: what the game reads next (later lists keep their place)
          let j = i;
          while (j < queue.length && queue[j][2] === queue[i][2]) j++;
          queue.unshift(...queue.splice(i, j - i));
        }
        pump();
        return true;
      }
      default: return false;
    }
  };
  handle.stats = stats;
  return handle;
}
