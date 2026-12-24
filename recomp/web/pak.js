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
//   - packed pages (PD199): kao-data/pak/kao-<hash>.pakz holds every page deflated (or as it is when that saves little),
//     in the order the game first reads them (PD210), files.json's pack the page at each place and where it ends (tools/recomp/package.mjs). The page then requests the same runs of pages from
//     that file and inflates them (DecompressionStream): the lists take about 68 % of the bytes. Synchronous reads stay
//     byte ranges of kao.pak, and so does every page after kao.pakz is missing (404).
// Nothing of the game changes: it reads the same bytes, only sooner.
//   - PD210: requests of up to 2 MB (1 MB before), so that a start makes fewer of them; each page is handed over as
//     soon as it has arrived, not when its request is complete, and only what is missing of a cut-off one is asked again.
//     Both sides ask through the gate of net.js. A page whose request is refused stays on its way and is asked for
//     again after the wait, before the others; the game thread goes on waiting for it.
import { rangeIs, retryAfter } from './net.js';

export const PAGE = 64 * 1024;
const SLOTS = 1024;                 // 64 MB of pages
const READY = 0, PENDING = 1, FAILED = 2;
const RUN = 32, PARALLEL = 4, AHEAD = 3;

/** The pages of the start: the recorded list and, after it, the first page of every level's folder. The game looks into
 *  each of them once before its menu (scenes of a page or two in the recording), which took a request apiece (PD210). */
export const bootRuns = (scenes) => [...scenes.boot, ...scenes.scenes.filter((x) => x.runs.reduce((n, r) => n + r[1], 0) <= 2).flatMap((x) => x.runs)];

/**
 * Worker side. get(from, to): a synchronous range request (worker.js syncGet). post(msg): to the page. scenes: the
 * read-ahead lists (pak-scenes.json) when they match this archive's size. Returns the vfs rangeRead.
 */
export function pakReader({ url, size, packed, get, post, scenes, holding = () => false, onWait = () => {} }) {
  const data = new SharedArrayBuffer(PAGE * SLOTS), state = new Int32Array(new SharedArrayBuffer(4 * SLOTS));
  const bytes = new Uint8Array(data);
  const slotOf = new Map();         // page -> slot, oldest use first
  const pageOf = new Int32Array(SLOTS).fill(-1);
  const unread = new Uint8Array(SLOTS);  // fetched ahead and not read yet
  const free = [];
  let used = 0, waited = 0, dropped = 0;
  const last = Math.ceil(size / PAGE) - 1;
  if (packed && (packed.size !== size || packed.page !== PAGE || packed.ends.length !== last + 1 || packed.order.length !== last + 1)) packed = null;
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
        // 30 s without an answer, the server's waits (net.js) not counted
        for (let left = 30; left > 0 && Atomics.wait(state, s, PENDING, 1000) === 'timed-out';) if (!holding()) left--;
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
    ahead(bootRuns(scenes));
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
export function startPakFetcher(gate, onPage = null) {   // onPage(page, bytes): for the checks (?dev)
  let url = '', size = 0, bytes = null, state = null, packed = null;
  const queue = [];                 // [page, slot, list, kind] in order (list: which pak-fetch message)
  let lists = 0;
  let active = 0;
  // what the page did: requests, pages and bytes fetched, pages the game asked for first, failed requests, map pages
  // dropped before their request, the game's total wait for pages on their way (ms); for checks (window.__kao.pak)
  // (bytes: as transferred; packed: pages that came from kao.pakz)
  const stats = { cancelled: 0, dropped: 0, requests: 0, pages: 0, bytes: 0, packed: 0, urgent: 0, failed: 0, waitedMs: 0, log: [] };
  // one page as it came, `packed` or not: its bytes
  const inflate = (p, part) => {
    const len = Math.min(PAGE, size - p * PAGE);
    return part.length === len ? part
      : new Response(new Blob([part]).stream().pipeThrough(new DecompressionStream('deflate-raw'))).arrayBuffer().then((b) => { if (b.byteLength !== len) throw new Error(`page ${p}: ${b.byteLength} bytes`); return new Uint8Array(b); });
  };
  const drop = (pairs) => { for (const [, s] of pairs) { Atomics.store(state, s, FAILED); Atomics.notify(state, s); } };
  const place = async ([p, s], part, pk) => {
    const b = pk ? await inflate(p, part) : part;
    if (onPage) onPage(p, b.slice());
    bytes.set(b, s * PAGE);
    Atomics.store(state, s, READY);
    Atomics.notify(state, s);
    stats.pages++; if (pk) stats.packed++;
  };
  const AGAIN = new Set([408, 425, 429, 500, 502, 503, 504]);
  let passing = false;
  const pump = () => {
    if (passing || !queue.length || active >= PARALLEL) return;
    if (gate.shut() || gate.wait()) { passing = true; gate.pass().then(() => { passing = false; pump(); }); return; }
    // after a refusal one request finds out whether the server answers again, then the others follow
    while (active < (gate.words[1] ? 1 : PARALLEL) && queue.length) {
      const pairs = [queue.shift()];
      const pk = packed, at = (p) => (pk ? pk.at[p] : p);   // a page's place in the file asked
      while (queue.length && pairs.length < RUN && at(queue[0][0]) === at(pairs[pairs.length - 1][0]) + 1) pairs.push(queue.shift());
      const p0 = at(pairs[0][0]), pn = at(pairs[pairs.length - 1][0]);
      const from = pk ? (p0 ? pk.ends[p0 - 1] : 0) : p0 * PAGE;
      const whole = pk ? pk.ends[pk.ends.length - 1] : size, to = pk ? pk.ends[pn] - 1 : Math.min(whole, (pn + 1) * PAGE) - 1;
      active++;
      let done = 0;                                       // pages of this request handed over
      const t0 = performance.now(), ticket = gate.ticket(), file = pk ? pk.file : 'kao.pak';
      // asked for again, in front, after the gate's wait
      const again = (status, after) => { stats.held = (stats.held || 0) + 1; queue.unshift(...pairs.slice(done)); gate.refused(ticket, status, file, after); };
      stats.requests++;
      fetch(pk ? pk.url : url, { headers: { Range: `bytes=${from}-${to}` } })
        .then(async (r) => {
          if (r.status !== 206) {
            r.body?.cancel().catch(() => {});             // not a whole archive for a few pages
            if (AGAIN.has(r.status)) return again(r.status, retryAfter(r.headers.get('Retry-After')));
            // no kao.pakz, or a server without ranges: pages of kao.pak; there the game thread asks itself
            if (pk && packed) { packed = null; queue.unshift(...pairs); return undefined; }
            stats.failed++;
            return drop(pairs);
          }
          if (!rangeIs(r.headers.get('Content-Range'), from, to, whole)) { r.body?.cancel().catch(() => {}); return again('wrong range'); }
          const buf = new Uint8Array(to - from + 1), reader = r.body.getReader(), jobs = [];
          let have = 0, cut = false;
          const endOf = (i) => (pk ? pk.ends[p0 + i] : Math.min(whole, (p0 + i + 1) * PAGE)) - from;
          while (!cut) {
            const c = await reader.read().catch(() => null);
            if (!c) cut = true;
            if (!c || c.done) break;
            if (have + c.value.length > buf.length) { reader.cancel().catch(() => {}); cut = true; break; }
            buf.set(c.value, have); have += c.value.length; stats.bytes += c.value.length;
            for (; done < pairs.length && endOf(done) <= have; done++) jobs.push(place(pairs[done], buf.subarray(done ? endOf(done - 1) : 0, endOf(done)), !!pk));
          }
          const bad = (await Promise.allSettled(jobs)).flatMap((j, i) => (j.status === 'rejected' ? [pairs[i]] : []));
          if (bad.length) { stats.failed++; drop(bad); }       // does not inflate: the game thread reads it from kao.pak
          if (have !== buf.length) return again(cut ? 0 : 'incomplete');
          gate.ok(ticket);
          if (stats.log.length < 400) stats.log.push([Math.round(t0), Math.round(performance.now() - t0), pairs[0][0], pairs.length]);
          return undefined;
        })
        .catch((e) => { if (e instanceof TypeError) again(0); else { stats.failed++; drop(pairs.slice(done)); } })   // TypeError: no connection
        .finally(() => { active--; pump(); });
    }
  };
  const handle = (d) => {
    switch (d.t) {
      case 'pak-init': url = d.url; size = d.size; bytes = new Uint8Array(d.data); state = new Int32Array(d.state); packed = d.packed || null; if (packed) { packed.at = new Int32Array(packed.order.length); packed.order.forEach((p, i) => { packed.at[p] = i; }); } return true;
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
