// PD204: fetch with the waits of worker.js syncGet for the start's files (build.json, files.json, the game module): a
// refused (429, 503) or failed request is tried again after Retry-After (at most 30 s) or 0.5, 1, 2, 4, 8 s…, for up to
// two minutes; any other answer is returned as it is. onWait(status, ms) while it waits.
const AGAIN = new Set([408, 425, 429, 500, 502, 503, 504]);
export async function fetchRetry(url, init, onWait = () => {}, limitMs = 120000) {
  const t0 = performance.now();
  for (let k = 0; ; k++) {
    let r = null, wait = Math.min(8000, 500 * 2 ** k);
    try { r = await fetch(url, init); } catch (e) { if (performance.now() - t0 + wait > limitMs) throw e; }
    if (r) {
      if (!AGAIN.has(r.status)) return r;
      const ra = Number(r.headers.get('Retry-After'));
      if (ra > 0) wait = Math.min(30000, ra * 1000);
      if (performance.now() - t0 + wait > limitMs) return r;
    }
    onWait(r ? r.status : 0, wait);
    await new Promise((res) => setTimeout(res, wait));
  }
}
