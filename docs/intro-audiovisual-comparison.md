# Intro audiovisual comparison

2026-10-25, browser build `index-D12DEEVQ.js`. This comparison uses the full
unskipped original32-bit recording described in `native-intro-complete32.md`
and a new isolated browser run. Later product changes are outside this build's
scope. The served JavaScript SHA256 was
`20b2d3594d9daa22a6060fb345b9e9f00a96cd6703bfc9ab95be23c754a16a84`.
That response hash was verified during the run; its exact response bytes were
not archived before the next build. Do not reconstruct source and describe it
as those exact bytes.

The capture is `evidence/browser/intro-comparison-D12DEEVQ-a/`. It started
with an empty ephemeral profile, one ordinary Begin click, natural completion
of Titus/X-Ray/Tate, all eight intro shots and the main menu. No campaign save,
runtime state, clock or pose was injected. Its own preview used4180 and was
closed afterward. The earned4179profile was untouched. Browser errors and
failed asset requests are empty, as are final missing models/unsupported
events. The private audio monitor was removed and desktop output stayed
unchanged.

## Timing and audio

First observed intro to menu takes57.107seconds; the native observation takes
56.987325seconds, versus56.896authored seconds. These observations include
different loading/presentation/capture boundaries and do not establish exact
physical latency.

The complete captured browser track80 correlates0.988513 with the decoded
original asset. Six two-second windows at track1/10/20/30/40/50seconds all
resolve the same23.733375-second audio-capture offset. Correlations are
0.9829–0.9902. No intro music observation is paused. This independently
confirms uninterrupted track continuity across the cuts; it is not merely an
HTML media-element state check. Browser output is48kHz; the source soundtrack
is44.1kHz. Menu track100 is already unpaused in this run's final observation.

## Matched presentation and limits

The initial midpoint comparison uses video timestamps and is retained, but
the more reliable visual comparison is `direct-comparison-contact-sheet.png`
and `direct-comparison-shot-1.png` through`-8.png`. These pair the native
directXGetImage PNG and its adjacent memory sample with the nearest retained
browser frame/state timestamp. Matching local ticks are:

| Shot | Native | Browser |
| --- | ---: | ---: |
| 1 | 1502 | 1502 |
| 2 | 6 | 15 |
| 3 | 4 | 14 |
| 4 | 255 | 255 |
| 5 | 262 | 261 |
| 6 | 757 | 757 |
| 7 | 504 | 503 |
| 8 | 258 | 258 |

Shots2/3 are close to cuts, with an additional9/10tick sample gap. The
original last-presented frame may still precede its sampled shot index. They
are therefore useful for artwork/filtering, not precise pose-boundary claims.
Even same-tick pairs are asynchronous presentation samples. A bounded check
of one native directPNG against neighboring video frames finds its closest
video image about133ms earlier than the naive wall-time alignment. The
midpoint video's apparent large pose differences must not be attributed to
the port without correcting that capture alignment.

Full-resolution direct pairs show closely aligned camera/geometry and actor
composition: the first shot's cliffs/trees, shot6's koala/tree/bridge/airborne
Kao, the fists and distant Kao in shot7, and cage/gloves/Kao in shot8. Browser
butterfly eyes and ground textures have different filtering; the original
capture is softer. Small fast-motion pose differences remain within the
uncertain presentation boundary. A downscaled contact sheet initially made
framing differences look larger; full-resolution inspection did not establish
a camera defect.

One concrete residual is the moving cloud pattern. Shot4's butterfly, sun,
cliffs and tree align, but the native upper-left sky contains a bright white
cloud where the browser shows cyan. Related sky-pattern differences appear
in shots6/7. Overall cyan sky, green fog and scene colors are present; this is
a texture phase issue rather than missing sky or an established fog-color
regression.

The retained original `004a2b70.c` lines64–80 adds pending movement to
`005f5148` and mutates the sky quadUVs. `004485b0.c` adds0.07 every fourth
tick to pending`005efba8`. The next-shot routine`0045c630.c` swaps actors,
camera and projection, without rebuilding/resetting that shared sky. In this
browser build, `scene.sky.updateNativeTicks(renderTick)` receives shot-local
time. This evidence supports preserving cumulative sky movement across film
cuts. A later correction should receive a focused comparison before marking
the cloud discrepancy resolved; ordinary scene lifecycle behavior is separate.

## Reproduction helpers

`tools/capture_intro_comparison.mjs` takes a fresh isolated previewURL, unique
`intro-comparison-*`label and exact bundle filename. It refuses port4179,
captures only the owned browser's private audio monitor, and reads`__kao`
getters. `tools/analyze_intro_comparison.py` creates timeline/audio and
midpoint-video comparisons from retained artifacts.
`tools/compare_intro_direct_frames.py` creates the directPNG pairs above.
No full gameplay/test suite was rerun for this comparison.

## Cloud movement correction and focused follow-up

`nativeFilmSkyTick` now carries completed authored shot durations into the
sky-only clock; camera/actor clocks remain local. Two focused tests validate
the eight shipped durations and movement continuity at cut boundaries.

The first integrated follow-up, `intro-sky-v-bqjlfh-a`, retained exact served
bundle bytes and captured only through shot4. It reaches tick254 against the
native direct frame at255 with no browser/asset errors. **Cumulative time
alone did not fix the clouds.** The upper-left sky-region mean absolute RGB
error increased from42.95/21.12/13.39 to61.59/31.49/19.56. The failed comparison
and three-panel image remain retained; this run must not be reported as a
visual parity pass.

Tracing the actual packed quad fields then exposed the second cause. The
original `4a2b70` starts at`005f403c` and updates the preceding field plus its
next three fields. Relative to quad base`005f4018`, these are offsets32,36,40,
44. `4a1fc0` independently maps quad offsets16–28 to rendererU and32–44 to
rendererV. These fields are **V**, correcting the previousU interpretation.
`nativeDomeData` already reflectsV, so positive original motion becomes
`vec2(0,-scroll)` in the browser shader. Panorama scroll remains zero.

The axis correction in`src/sky.js` and the accumulated film clock pass10
focused sky/film-clock checks. The targeted follow-up
`evidence/browser/intro-sky-DJv4uqi0-a/` observes browser tick254 against native
tick255, with no browser/asset errors. Its full-resolution image restores the
native bright upper-left cloud pattern. Using the same sky rectangle as
before, mean absoluteRGB byte error drops from42.95/21.12/13.39 to
9.07/3.13/5.56; whole-image error drops from26.37/15.97/9.16 to
10.57/9.94/7.49. Residual texture sampling and asynchronous presentation
differences remain; this is not pixel-identical parity.

The follow-up retains the exact served`index-DJv4uqi0.js` bytes, SHA256
`0fcac195d1657b0659367ece22dce316b42bad80da5f72032f6c2f4cdfe70fdc`, the
candidate frames, selected frame, two-panel original/browser image, analysis
and manifest. It exercises only natural startup through shot4; the complete
eight-shot/audio evidence above belongs toD12DEEVQ. Its independent preview
and Chromium were closed; no new audio sink was used for this focused visual
capture. `tools/capture_intro_sky_frame.mjs` and
`tools/analyze_intro_sky_frame.py` reproduce this bounded check.
