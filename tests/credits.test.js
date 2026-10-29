import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { NativeCredits, layoutCreditsPage } from '../src/credits.js';

const metadata = JSON.parse(readFileSync(new URL('../public/assets/credits.json', import.meta.url)));
const settled = () => new NativeCredits(metadata, 0, { enterTransition: false });

test('extracted credits preserve all18 linked pages and the shipped names/spelling', () => {
  assert.equal(metadata.pages.length, 18);
  assert.equal(metadata.pages[0].address, '0x004d6238');
  assert.equal(metadata.pages[4].rows[0].text, 'PROGRAMMING');
  assert.deepEqual(metadata.pages[4].rows.slice(1, 3).map(row => row.text), ['MARCIN KLIMEK', 'JAKUB KOJDER']);
  assert.equal(metadata.pages[14].rows[0].text, 'MARKETING|ASSISTENT');
  for (const [i, page] of metadata.pages.entries()) {
    assert.equal(page.timeoutTicks, 250); assert.equal(page.escapeTarget, 'mainMenu');
    assert.equal(page.rows.filter(row => row.selectable).length, 1);
    assert.equal(page.rows.at(-1).targetAddress, metadata.pages[i + 1]?.address ?? '0x004d5ff8');
  }
  assert.equal(metadata.pages.at(-1).rows.at(-1).text, 'MENU');
  assert.deepEqual(metadata.music, { behavior: 'retain', track: 100 });
});

test('entry contracts the old menu through31 then expands first credits page', () => {
  const credits = new NativeCredits(metadata, 100);
  assert.equal(credits.update(100).page, null); assert.equal(credits.view().phase, 1);
  assert.equal(credits.update(131).page, null); assert.equal(credits.view().phase, 0);
  const first = credits.update(132);
  assert.equal(first.pageIndex, 0); assert.ok(first.phase > 0 && first.phase < .051);
  assert.equal(credits.update(162).phase, 1); assert.equal(credits.view().transitioning, true);
  assert.equal(credits.update(163).transitioning, false);
  assert.equal(credits.settledAt, 163);
});

test('strict timeout begins at251 ticks after the page settles', () => {
  const credits = settled();
  assert.equal(credits.update(250).transitioning, false);
  assert.equal(credits.update(251).transitioning, true);
  assert.equal(credits.view().pageIndex, 0);
  assert.equal(credits.update(282).phase, 0);
  assert.equal(credits.update(283).pageIndex, 1);
  assert.equal(credits.update(314).transitioning, false);
  assert.equal(credits.update(564).transitioning, false);
  assert.equal(credits.update(565).transitioning, true);
});

test('Enter advances; repeated input and Escape are ignored during transitions', () => {
  const credits = settled();
  assert.equal(credits.next(20), true);
  assert.equal(credits.next(20), false); assert.equal(credits.escape(40), false);
  assert.equal(credits.update(52).pageIndex, 1);
  assert.equal(credits.update(83).transitioning, false);
  assert.equal(credits.next(83), true);
  assert.equal(credits.update(115).pageIndex, 2);
});

test('Escape from every settled credits page targets the main menu', () => {
  for (let page = 0; page < 18; page++) {
    const credits = settled(); credits.update(page * 314);
    const now = credits.tick; assert.equal(credits.view().pageIndex, page);
    assert.equal(credits.escape(now), true);
    assert.equal(credits.update(now + 31).pageIndex, page);
    assert.equal(credits.update(now + 32).page, null); assert.equal(credits.view().done, false);
    assert.equal(credits.update(now + 63).done, true);
  }
});

test('automatic final Menu returns after all18 pages without looping', () => {
  const credits = new NativeCredits(metadata, 0);
  const finalTick = 63 + 18 * (251 + 63);
  assert.equal(credits.update(finalTick - 64).pageIndex, 17);
  assert.equal(credits.update(finalTick - 63).transitioning, true);
  assert.equal(credits.update(finalTick).done, true);
  assert.equal(credits.update(finalTick + 1000).done, true);
  assert.equal(credits.next(finalTick + 1000), false);
});

test('logical tick boundaries are independent of render cadence', () => {
  const dense = new NativeCredits(metadata, 0), sparse = new NativeCredits(metadata, 0);
  for (let tick = 0; tick <= 987; tick++) dense.update(tick);
  for (const tick of [17, 67, 355, 802, 987]) sparse.update(tick);
  assert.deepEqual(sparse.view(), dense.view());
  assert.deepEqual(sparse.takeEvents(), dense.takeEvents());
});

test('timer clock rejects rollback, fractional and non-finite ticks', () => {
  const credits = settled(); credits.update(20);
  for (const tick of [19, -1, 20.5, NaN, Infinity]) assert.throws(() => credits.update(tick), RangeError);
});

test('native multiline layout uses distinct centering and cursor offsets', () => {
  const layout = layoutCreditsPage(metadata.pages[0], metadata);
  assert.equal(layout.height, 229); assert.deepEqual(layout.center, [320, 330]);
  assert.deepEqual(layout.rows.flatMap(row => row.lines.map(line => line.y)), [216, 256, 327, 365, 420]);
  assert.equal(layout.rows.at(-1).lines[0].scaleX, Math.fround(metadata.pages[0].rows.at(-1).scale * metadata.layout.selectedScale));
  assert.deepEqual(layout.rows[0].lines[0].color, [180, 180, 180]);
  assert.deepEqual(layout.rows.at(-1).lines[0].color, [255, 200, 180]);
});

test('transition collapses Y and height but retains X scale and tint', () => {
  const normal = layoutCreditsPage(metadata.pages[4], metadata, 1);
  const collapsed = layoutCreditsPage(metadata.pages[4], metadata, 0);
  for (let i = 0; i < normal.rows.length; i++) {
    assert.equal(collapsed.rows[i].lines[0].y, 330);
    assert.equal(collapsed.rows[i].lines[0].scaleY, 0);
    assert.equal(collapsed.rows[i].lines[0].scaleX, normal.rows[i].lines[0].scaleX);
    assert.deepEqual(collapsed.rows[i].lines[0].color, normal.rows[i].lines[0].color);
  }
});

test('transition events preserve native confirmation-sound trigger cadence', () => {
  const credits = new NativeCredits(metadata, 5);
  assert.deepEqual(credits.takeEvents(), [{ type: 'transition', from: null, to: 0, tick: 5, reason: 'enter' }]);
  credits.update(319);
  assert.deepEqual(credits.takeEvents(), [{ type: 'transition', from: 0, to: 1, tick: 319, reason: 'timeout' }]);
  assert.deepEqual(credits.takeEvents(), []);
});
