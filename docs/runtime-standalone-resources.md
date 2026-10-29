# Copied runtime and bounded resource check

The latest `index-xkOLjxtO.js` build ran twelve ordinary Normal Level1 entries
and Back to Map transitions in a fresh isolated Chromium process. This was
not campaign traversal. All 2,931 production files were copied without links
and served under `/port/` by a standalone static server. The observed 562 unique
requests stayed within that copied site, with no page errors, failed HTTP
responses or outside requests. Wine, the original installation and mounted
media were not runtime services. An independent post-run hash check verified
all 2,931 files, including the exact tested bundle.

## Declared criteria and observations

The criteria were written before the run. Each of the twelve returns released
all scene geometries, textures, active audio voices, physical sound slots,
emitters and owners. The intentional decoded-audio cache stayed at 97 buffers.
The final nine cycles, after three warm-up cycles, meet the following bounds:

| Diagnostic after forced collection | Criterion | Observation |
| --- | --- | --- |
| Heap range | At most greater of 2 MiB or 10% warm median | 456,092 bytes |
| Heap regression slope | At most 65,536 bytes/cycle | 60,759.27 bytes/cycle |
| DOM node range | At most 20 | 2 |
| DOM listener range | At most 8 | 0; 197 listeners |

The positive heap slope is fairly close to the declared bound. This is a
bounded criteria pass, not proof that memory can never grow over a longer run.
Naturally retained and forced-collection measurements remain separate in the
raw report. The preserved live campaign was never collected or manipulated.

The run lasted 112.045 seconds, including startup/loading/transitions and four
seconds of active observation per cycle. Reported callback-count/elapsed
estimates range from 59.76 to 60.27 FPS; successive callback p95 intervals are
16.7–16.8 ms. The offline report excludes the first interval, whose callback
timestamp was compared with a different `performance.now()` sample. Main-thread
task duration was about 3.43–3.65 seconds per active sample. These are Linux
headless Chromium 155 / SwiftShader measurements at 640×480 on a Ryzen 9 5950X
with 32 logical processors and 32 GiB RAM. They do not certify physical GPU,
mobile, high-refresh-display or native audiovisual performance. Output was
RGB8/8/8 and device-rate 48 kHz.

## Retained classifier failure and offline review

The raw run remains `passed:false`. Its last network assertion allowed startup
music cancellation but incorrectly rejected the ordinary Level1/map music
replacements. All 25 recorded failures are `net::ERR_ABORTED`, in exact order
80, 100, then (1,101) eleven times, then 1. That corresponds to twelve Level1
departures and eleven map departures. Every active sample advances Level1
music; every settled map has unpaused track101 with positive media time. The
copied bundle replaces the media source in `playMusic`.

An independent review supports classification as expected cancellation. This
attribution is based on order/count and media observations; the raw request
records lack individual timestamps. No raw result was rewritten, and the
twelve cycles were not repeated. The final success screenshot and in-harness
bundle recheck were skipped after the failed assertion. The independent full
copied-file hash audit explicitly closes the latter check. There is no success
screenshot for this run.

Evidence in `evidence/browser/`:

- `runtime-soak-xkoljxto-a.json`: unchanged raw run and declared criteria.
- `runtime-soak-xkoljxto-a-executed.mjs`: exact executed tool, matching its recorded hash.
- `runtime-soak-xkoljxto-a-copied-files.json`: copied production inventory.
- `runtime-soak-xkoljxto-a-independent-review.json`: independent rehash and assessment.
- `runtime-soak-xkoljxto-a-adjudication.json`: separate bounded acceptance and interval statistics.

The future harness now recognizes the four music tracks used by this flow;
that edit is not represented as another executed test. The source and runtime
are frozen in `evidence/browser/xkOLjxtO-validation-index.json` with other
focused checks and their exact historical build boundaries.
