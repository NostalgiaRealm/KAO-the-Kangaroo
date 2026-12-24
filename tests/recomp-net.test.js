// The shared gate of the recompiled port's downloads (recomp/web/net.js, PD210) and its page texts (text.js, PD209).
import test from 'node:test';
import assert from 'node:assert/strict';
import { gateFetch, GATE, LONGEST, openGate, rangeIs, retryAfter, WAITS } from '../recomp/web/net.js';
import { LANGS, textKeys } from '../recomp/web/text.js';
import { LANGUAGES } from '../recomp/host/language.js';

test('Retry-After: seconds, a date, nothing, a cap', () => {
  assert.equal(retryAfter('3'), 3000);
  const now = Date.parse('2026-12-23T12:00:00Z');
  assert.equal(retryAfter('Wed, 23 Dec 2026 12:00:07 GMT', now), 7000);
  assert.equal(retryAfter('Wed, 23 Dec 2026 11:00:00 GMT', now), 0);
  assert.equal(retryAfter(null), 0); assert.equal(retryAfter('soon'), 0);
  assert.equal(retryAfter('86400'), LONGEST);
});
test('Content-Range: exactly the range asked for', () => {
  assert.ok(rangeIs('bytes 10-19/100', 10, 19, 100)); assert.ok(rangeIs('bytes 10-19/*', 10, 19, 100));
  for (const h of ['bytes 10-18/100', 'bytes 11-19/100', 'bytes 10-19/101', '', null, 'bytes */100']) assert.ok(!rangeIs(h, 10, 19, 100), String(h));
});
test('waits 1, 2, 4, 8, 16, 30 s, then shuts; requests refused together count once; opens again', () => {
  const seen = [], gate = openGate(undefined, undefined, (m) => seen.push(m));
  const a = gate.ticket(), b = gate.ticket();
  gate.refused(a, 429, 'x'); gate.refused(b, 429, 'x');
  assert.equal(seen.length, 1);
  for (let k = 1; k < WAITS.length; k++) gate.refused(gate.ticket(), 429, 'x');
  assert.deepEqual(seen.map((m) => m.ms), [1000, 2000, 4000, 8000, 16000, 30000]);
  assert.ok(gate.wait() > 29000 && !gate.shut());
  gate.refused(gate.ticket(), 503, 'kao.pak');
  assert.ok(gate.shut()); assert.deepEqual(seen.at(-1), { shut: true, status: 503, file: 'kao.pak' });
  gate.open();
  assert.equal(gate.wait(), 0); assert.ok(!gate.shut()); assert.equal(gate.words[GATE.STRIKES], 0);
});
test('gateFetch: an error page or a cut-off body is no data; 404 is an error at once', async () => {
  const real = globalThis.fetch, waits = [...WAITS]; WAITS.fill(1);
  try {
    let n = 0;
    const answers = [() => new Response('<h1>busy</h1>', { status: 429 }), () => new Response('<h1>hello</h1>', { status: 200 }), () => { throw new TypeError('no connection'); }, () => new Response('{"a":1}')];
    globalThis.fetch = async () => answers[n++]();
    assert.deepEqual(await gateFetch(openGate(), 'files.json', (r) => r.json()), { a: 1 });
    assert.equal(n, 4);
    globalThis.fetch = async () => new Response('', { status: 404 });
    await assert.rejects(gateFetch(openGate(), 'x/build.json?1', (r) => r.json()), /build\.json: 404/);
  } finally { globalThis.fetch = real; waits.forEach((w, k) => { WAITS[k] = w; }); }
});
test('every page text in the seven languages of the game, with the same places to fill', () => {
  assert.deepEqual(Object.keys(LANGS).sort(), [...LANGUAGES].sort());
  for (const [k, row] of textKeys()) {
    assert.equal(row.length, 7, k);
    const holes = row.map((s) => (s.match(/\{\w+\}/g) || []).sort().join());
    assert.ok(row.every(Boolean) && holes.every((h) => h === holes[0]), k);
  }
});
