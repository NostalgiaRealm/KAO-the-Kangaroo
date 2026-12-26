// The one gate all downloads of the game go through (PD210), the page's (main.js, chooser.js, pak.js) and the game
// thread's (worker.js): after a refusal (429, 503…), a failed or cut-off request nobody asks the server again until the
// wait is over: Retry-After (seconds or a date, at most LONGEST), else 1, 2, 4, 8, 16, 30 s. After the last of them the
// gate stays shut and the page offers a new try; the game waits meanwhile and loses nothing. An answer is taken only
// with the status, the Content-Range and the length that were asked for, so an error page never becomes game data.
//
// Shared words (Int32Array GATE.SIZE): UNTIL when the wait ends, in ms since `epoch` (Date.now, the same in both threads);
// STRIKES refusals in a row; GEN counts the holds, so that requests under way together count as one; SHUT 1 after the
// last try, until the page opens it (Atomics.notify).
export const GATE = { UNTIL: 0, STRIKES: 1, GEN: 2, SHUT: 3, REQUESTS: 4, REFUSED: 5, SIZE: 8 };
export const WAITS = [1000, 2000, 4000, 8000, 16000, 30000];
export const LONGEST = 120000;
const AGAIN = new Set([0, 408, 425, 429, 500, 502, 503, 504]);

/** Retry-After in ms: seconds or an HTTP date; 0 when there is none. */
export function retryAfter(value, now = Date.now()) {
  if (!value) return 0;
  const s = Number(value);
  const ms = Number.isFinite(s) ? s * 1000 : Date.parse(value) - now;
  return ms > 0 ? Math.min(LONGEST, ms) : 0;
}

/** Whether a 206's Content-Range is the range asked for (of a file of `size` bytes, when known). */
export function rangeIs(header, from, to, size) {
  const m = /^bytes (\d+)-(\d+)\/(\d+|\*)$/.exec(header || '');
  return !!m && +m[1] === from && +m[2] === to && (m[3] === '*' || size === undefined || +m[3] === size);
}

/** An answer that is not what was asked: tried again like a refusal. */
export class BadAnswer extends Error { constructor(what) { super(what); this.status = what; } }

export function openGate(words = new Int32Array(new SharedArrayBuffer(GATE.SIZE * 4)), epoch = Date.now(), report = () => {}) {
  const now = () => Date.now() - epoch;
  const gate = {
    words, epoch,
    shut: () => Atomics.load(words, GATE.SHUT) !== 0,
    /** ms to wait before a request may start (at most LONGEST, should the system's clock be set back). */
    wait: () => Math.min(LONGEST, Math.max(0, Atomics.load(words, GATE.UNTIL) - now())),
    /** The hold a request starts under; to be given to refused() and ok(). */
    ticket: () => { Atomics.add(words, GATE.REQUESTS, 1); return Atomics.load(words, GATE.GEN); },
    ok: (ticket) => { if (ticket === Atomics.load(words, GATE.GEN) && Atomics.exchange(words, GATE.STRIKES, 0)) report({ waiting: false }); },
    refused(ticket, status, file, after = 0) {
      Atomics.add(words, GATE.REFUSED, 1);
      // one of several refused together: the others already set the wait (a longer Retry-After still counts)
      if (Atomics.compareExchange(words, GATE.GEN, ticket, ticket + 1) !== ticket) {
        if (after && now() + after > Atomics.load(words, GATE.UNTIL)) Atomics.store(words, GATE.UNTIL, now() + after);
        return;
      }
      const k = Atomics.add(words, GATE.STRIKES, 1);
      if (k >= WAITS.length) { Atomics.store(words, GATE.SHUT, 1); report({ shut: true, status, file }); return; }
      const ms = after || WAITS[k];
      Atomics.store(words, GATE.UNTIL, now() + ms);
      report({ waiting: true, status, file, ms });
    },
    /** The page's "Try again". */
    open() {
      Atomics.store(words, GATE.UNTIL, 0); Atomics.store(words, GATE.STRIKES, 0); Atomics.store(words, GATE.SHUT, 0);
      Atomics.notify(words, GATE.SHUT);
    },
    /** Until a request may start: the page. */
    async pass() {
      for (;;) {
        const ms = gate.shut() ? 250 : gate.wait();
        if (!ms) return;
        await new Promise((r) => setTimeout(r, Math.min(ms, 1000)));
      }
    },
    /** The same in a worker, blocking. */
    passSync() {
      for (;;) {
        if (gate.shut()) { Atomics.wait(words, GATE.SHUT, 1, 1000); continue; }
        const ms = gate.wait();
        if (!ms) return;
        Atomics.wait(words, GATE.SHUT, 0, Math.min(ms, 1000));
      }
    },
  };
  return gate;
}

const nameOf = (url) => decodeURIComponent(String(url).split(/[?#]/)[0].split('/').pop()) || 'index.html';

/** fetch through the gate. read(response) takes the body, so that a body cut off half-way is tried again as well. Any
 *  other status than 200 (404, 403…) is an error at once, with .status. */
export async function gateFetch(gate, url, read, init) {
  for (let again = false; ; again = true) {
    await gate.pass();
    const ticket = gate.ticket();
    let status = 0, after = 0;
    try {
      // again: past the browser's cache, which may have kept a body that ended early
      const r = await fetch(url, again ? { ...init, cache: 'reload' } : init);
      status = r.status;
      if (r.ok) {
        const body = await read(r);
        gate.ok(ticket);
        return body;
      }
      after = retryAfter(r.headers.get('Retry-After'));
    } catch (e) {
      // a page instead of the file (HTML where JSON or Wasm belongs) is as good as none
      status = e instanceof TypeError ? 0 : 'bad answer';
    }
    if (typeof status === 'number' && !AGAIN.has(status)) throw Object.assign(new Error(`${nameOf(url)}: ${status}`), { status });
    gate.refused(ticket, status, nameOf(url), after);
  }
}

/**
 * The address for asking again after a short answer: a synchronous request cannot pass the cache in every browser
 * (WebKit and Firefox may hand back the short body they kept), another address does. Servers ignore the addition.
 */
const askAgain = (url) => `${url}${String(url).includes('?') ? '&' : '?'}retry=${Date.now().toString(36)}`;

/** A synchronous request through the gate, for the game thread: the whole file (size: its length), or bytes from..to of it. */
export function gateGetSync(gate, url, size, from, to) {
  for (let again = false; ; again = true) {
    gate.passSync();
    const ticket = gate.ticket();
    let status = 0, after = 0;
    try {
      const x = new XMLHttpRequest();
      x.open('GET', again ? askAgain(url) : url, false);
      x.responseType = 'arraybuffer';
      if (from !== undefined) x.setRequestHeader('Range', `bytes=${from}-${to}`);
      x.send();
      status = x.status;
      after = retryAfter(x.getResponseHeader('Retry-After'));
      if (status === 200 || status === 206) {
        const b = new Uint8Array(x.response);
        if (status === 200) {
          // a server without ranges sends the whole file; `whole` lets the caller keep it
          if (size === undefined || b.length === size) { gate.ok(ticket); return { bytes: from === undefined ? b : b.subarray(from, to + 1), whole: b }; }
          status = 'incomplete';
        } else if (from !== undefined && b.length === to - from + 1 && rangeIs(x.getResponseHeader('Content-Range'), from, to, size)) {
          gate.ok(ticket);
          return { bytes: b, whole: null };
        } else status = 'wrong range';
      }
    } catch { status = 0; }                       // no connection
    if (typeof status === 'number' && !AGAIN.has(status)) throw new Error(`${nameOf(url)}: ${status}`);
    gate.refused(ticket, status, nameOf(url), after);
  }
}
