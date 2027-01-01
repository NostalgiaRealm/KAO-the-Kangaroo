// The music's queue on the page (recomp/web/audio.js, PD215) against a fake AudioContext: the pieces' places in time.
import { test } from 'node:test';
import assert from 'node:assert/strict';

const node = () => ({ gain: { value: 0 }, connect() {}, disconnect() {} });
const ctx = { currentTime: 0, state: 'running', destination: {}, createGain: node, createAnalyser: node, createChannelSplitter: node, createChannelMerger: node,
  createBuffer: (c, frames, rate) => ({ duration: frames / rate, getChannelData: () => new Float32Array(frames) }),
  createBufferSource: () => ({ connect() {}, start(at, off) { heard.push([at, at + this.buffer.duration - off]); } }) };
let heard = [];
globalThis.window = { AudioContext: function () { return ctx; } };
const { createAudioSink } = await import('../recomp/web/audio.js');

const pcm = (seconds) => ({ bytes: new Uint8Array(Math.round(44100 * seconds) * 2), fmt: { channels: 1, rate: 44100, bits: 16 } });
let s = 0;
const frame = (sink, seconds, piece = seconds) => { ctx.currentTime += seconds; sink.handle([{ t: 'stream', id: 1, s: ++s, ...pcm(piece) }]); };
const whole = (from) => { for (let i = from + 1; i < heard.length; i++) assert.ok(Math.abs(heard[i][0] - heard[i - 1][1]) < 1e-6, `piece ${i} starts ${heard[i][0] - heard[i - 1][1]} s after the one before it`); };

test('a picture of 0.35 s at the start of a level leaves no hole in the music', () => {
  const sink = createAudioSink();
  for (const seconds of [1 / 60, 0.35, ...Array(60).fill(1 / 60), 0.35, ...Array(60).fill(1 / 60)]) frame(sink, seconds);
  whole(0);
});

test('music that starts while the end of the last is still queued has the whole lead', () => {
  const sink = createAudioSink();
  heard = [];
  for (let i = 0; i < 30; i++) frame(sink, 1 / 60);
  sink.handle([{ t: 'stop', id: 1 }]);
  const first = heard.length;
  frame(sink, 0.3, 1 / 60);   // the load; the new music began just before this picture
  assert.ok(heard[first][0] >= heard[first - 1][1], 'over the music before it');
  for (const seconds of [0.3, ...Array(30).fill(1 / 60)]) frame(sink, seconds);
  whole(first);
});
