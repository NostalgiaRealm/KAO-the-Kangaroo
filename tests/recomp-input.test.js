// Short presses reach the game (recomp/web/shared.js, PD213).
import test from 'node:test';
import assert from 'node:assert/strict';
import { IN, SRC, agePresses, setJoyButton, setKeyBits } from '../recomp/web/shared.js';

const ENTER = [0x0D, 0x1C], fresh = () => ({ input: new Int32Array(new SharedArrayBuffer(IN.SIZE * 4)), aged: new Uint8Array(IN.SIZE) });
const down = (s, i = IN.DIK + 0x1C) => s.input[i] !== 0, frame = (s) => agePresses(s.input, s.aged);

test('a press let go before the game looked stays for one whole frame, then ends', () => {
  const s = fresh();
  setKeyBits(s.input, ENTER, SRC.KEYBOARD, true); setKeyBits(s.input, ENTER, SRC.KEYBOARD, false);
  assert.ok(down(s)); frame(s); assert.ok(down(s) && down(s, IN.VK + 0x0D)); frame(s); assert.ok(!down(s) && !down(s, IN.VK + 0x0D));
});
test('a held key stays down as long as it is held and ends at once', () => {
  const s = fresh();
  setKeyBits(s.input, ENTER, SRC.KEYBOARD, true);
  for (let k = 0; k < 5; k++) { frame(s); assert.ok(down(s)); }
  setKeyBits(s.input, ENTER, SRC.KEYBOARD, false); assert.ok(!down(s));
});
test('another source still holding the key keeps it down', () => {
  const s = fresh();
  setKeyBits(s.input, ENTER, SRC.PAD, true); setKeyBits(s.input, ENTER, SRC.KEYBOARD, true); setKeyBits(s.input, ENTER, SRC.KEYBOARD, false);
  for (let k = 0; k < 4; k++) frame(s);
  assert.ok(down(s));
});
test('controller buttons: read many times a frame, the same rule; the stick and the counter are left alone', () => {
  const s = fresh(), i = IN.JOY_BUTTONS;
  s.input[IN.JOY_X] = -10000; s.input[IN.SEQ] = 16;
  setJoyButton(s.input, 0, true); setJoyButton(s.input, 0, true); setJoyButton(s.input, 0, false);
  frame(s); assert.ok(down(s, i)); setJoyButton(s.input, 0, false); frame(s); assert.ok(!down(s, i));
  setJoyButton(s.input, 0, true); for (let k = 0; k < 4; k++) { frame(s); setJoyButton(s.input, 0, true); assert.ok(down(s, i)); }
  setJoyButton(s.input, 0, false); assert.ok(!down(s, i));
  assert.deepEqual([s.input[IN.JOY_X], s.input[IN.SEQ]], [-10000, 16]);
});
