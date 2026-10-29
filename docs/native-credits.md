# Original credits

The original Windows credits are18 linked menu arrays beginning at `0x4d6238`, reached from the Credits entry in the main menu at `0x4d5ff8`. They remain over the animated shore menu and retain its logo and music track100. This is source evidence, not a native credits playback capture.

`tools/native/export_progression_reference.py` extracts every row from the verified original-disc executable and resolves `#tokens#` through the shipped English localization. The normal asset preparation hook produces `public/assets/credits.json`; a copy with source addresses and hashes is in `evidence/native/credits-reference.json`. Original spelling, capitalization, names, `|` line breaks, float32 scales, gaps and links are retained. The18 pages cover executive producers, Head of Studios, producer, lead programmer, programming, characters, levels, graphics, sound, music, additional art, design, business, Titus business development, marketing, QA manager, QA team and thanks.

Each52-byte menu record contains text at+0, float scale at+4, gap at+8, type at+12, command at+16, selectable at+24, child pointer at+28 and first-row timeout at+32. Type10 terminates a page and its child points back to the main menu. The final selectable row has type6, leading to the next credits page or, on the last page, the main menu. All credits commands are zero, so the generic page change does not load a scene or restart music. The menu scene `misc.def` specifies `sound_track = 100`.

Timing comes from `0x458a90` and `0x459e40`. The UI uses the unpaused real timer `0x4a4c90`, measured in125 ticks/second. A page automatically activates its first type6 row when elapsed ticks are strictly greater than250. Enter activates the same selected Next/Menu row; Escape follows the terminator back to the main menu. Inputs are ignored during a transition. Each transition also plays the ordinary confirmation sound through the handle at`0x4d5d98`. Initialization at`0x458740` resolves this to`engine/mnu_entr`, shipped as`waves.win/engine/mnu_entr.wav`.

For transition elapsed tick`t`, the old page remains through31 and uses `sin((31-t) * float32(1/31) * float32(pi/2))`. The new page is selected at32 and uses `sin((t-31) * float32(1/31) * float32(pi/2))` through62. At63 the transition is cleared and the page timeout starts again. Thus full unattended playback in the browser logical-tick model is5715 ticks (45.72s), including entry and exit transitions. Native input/navigation is sampled on rendered frames, which can add frame-quantization delay; no measured native total duration is claimed.

The renderer `0x4594f0` centers the page around(320,330) while the logo is shown. The logo rectangle is(175,-60,290,290). It measures each row as `trunc(accumulatedHeight + lineCount*scale*48 + gap - 8*(lineCount-1))` and starts at330 minus half the truncated total. Row advancement instead subtracts5 pixels per line break. This distinction is present in the disassembly and is preserved. The sole selected Next/Menu row receives float32 scale multiplier1.1 and RGB(255,200,180); other rows receive RGB(180,180,180). Vertical positions and font height collapse aboutY330 during transitions; X positions/font widths do not collapse. The font routine `0x457bf0` advances multiline text by `trunc(currentY + 48*scaleY - 8)`, crops glyphs using the original alpha bounds, and uses14-pixel unscaled spaces (`0x458080`).

## Browser integration

`src/credits.js` supplies the state machine, source-derived layout and transparent canvas view. Keep the menu scene, original logo and existing music running underneath it. The overlay root should fill the same4:3 logical menu viewport.

```js
const metadata = await loadJSON('credits.json');
const creditsView = new CreditsView(creditsRoot, {
  advance: () => credits?.next(uiTick()),
});
await creditsView.load(manifest.fontGlyphs);
let credits = new NativeCredits(metadata, uiTick());

// Each render: UI clock continues even though gameplay is paused.
const view = credits.update(uiTick());
creditsView.draw(view);
// A null page represents the ordinary main menu during entry/exit.
// Its phase is available to apply the same vertical transition to that menu.
mainMenu.hidden = view.page !== null;
// NativeCredits deliberately does not draw the logo or restart audio.
for (const event of credits.takeEvents()) playMenuConfirm(event);
if (view.done) finishCredits();

// The caller owns input routing. The accessible transparent button invokes next.
if (event.code === 'Enter') credits.next(uiTick());
if (event.code === 'Escape') credits.escape(uiTick());
```

`uiTick()` should return monotonic integer ticks, for example `Math.floor(performance.now()/8)`. `next`/`escape` return false while transitioning. Construction normally includes the transition from the main menu; `enterTransition:false` starts the first page settled and is intended for tests or a caller that already performed entry. `takeEvents()` drains confirmation-sound events, including automatic transitions. Avoid playing the entry confirmation twice if the caller already played it before construction.

`view.layout` contains exact logical rows/lines withX/Y, scaleX/Y and tint, allowing reuse by another renderer. The supplied `CreditsView` loads original font images, applies channel modulation and exposes an accessible Next/Menu button. Pointer activation is an explicit browser adaptation; the recovered native menu handles keyboard input.

Validation:11 focused tests verify all18 source links, title/name preservation, strict timeout boundaries, midpoint/settling behavior, input gating, Escape from every page, final exit, render-cadence independence and the asymmetric multiline geometry. The integrated Playwright test passes entry, Enter, pointer Next and Escape while confirming that the same music element/source continues advancing and the menu scene tick increases. `evidence/browser/credits-integrated.png` shows the result, and `credits-view-smoke.json` records an isolated font/layout check. Native credit playback and end-to-end visual comparison remain unmeasured.
