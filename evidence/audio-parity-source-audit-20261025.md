# Six-scene source audio audit and narrow correction

Source-only audit of the preselected Level17,18,29,28 and Boss2,3; no browser,
Wine, audio playback or earned input. Full source/sample/URL/PCM/hash/trigger
inventory: `audio-parity-inventory-20261025.json`. It resolves99 effect samples
and6 music tracks, with no missing assets, broken PCM headers, unresolved script
sound owners or public/dist audio mismatches. All selected model sound-event
rows resolve; no native skipped sound warnings occur in these selected models.

| Scene | Music ADP | Ambient zones | Main spawn ambience | Additional fresh-slot spawn ambience |
|---|---|---:|---|---|
|level.17|17|1|a_lunapb|none|
|level.18|18|13|a_grecja|none|
|level.29|29|16|gorabok|two lava zones, nominal raw.089/.772|
|level.28|28|11|a_trzcin|two lava zones, nominal raw.145/.135|
|boss.02|13|1|sea2|boss walk/attack cues|
|boss.03|19|1|a_grecja|boss fly cue|

The additional-zone estimates use hero+100Y and fresh zero-range slots. Native
zone allocation retains an emitter slot's old range, and loop start offsets use
a process counter, so native/browser process history matters for exact waveform
comparison. Enemy placement center is not the initial path point: Boss2's actual
first path point is509 units from authored spawn, Boss3's598. Earlier preliminary
center-distance estimates210/428 must not be used as initial attack distances.

## Confirmed defects corrected in source

1. Native `004a8810` resets zone flags and starts each sample-bearing zone with
   type bit0x10; `00443340` invokes it after sound clear/object reset. The port
   registered zones but omitted their autoplay bit, so all43 selected zone
   descriptors remained silent without explicit script calls. `setScene` now
   stores `autoPlay: !!(zone.type &0x10)`; the existing once-only scene activation
   and native full-reset hooks start them. Checkpoint restoration gains no new
   autoplay call. Script and autoplay share `object:z_name` handles, preventing
   duplicate active emitters. Type0/manual zones remain script-controlled.
2. Native `004564b0` line118 calls `0045b020` with float constants360/1200;
   `0045b020` writes animation-sound near/far. The main proxy loop used default
   hero distances0/100000. `proxyAnimation` now passes360/1200, and only the
   animated map-proxy call uses it. Hero, enemy, film and named object-sound
   ranges remain unchanged. Affected sampled models: Level17 klapa/szyld,
   Level18 wahadlo.1_2, Level29 klska-52/tocz-kam.54, Level28 kolyska/tasciag.
   These sounds can no longer remain almost full-volume across the entire map.

The `bhall`/`DeepHole` config does **not** justify adding reverb: shipped Windows
`0043ebc0` calls `0049ff80`, which immediately returns. Port DSP no-op matches
that retained source boundary.

Exact pre-change source hashes are in `audio-parity-source-before-20261025.json`;
post-change hashes and native source pointers are in the inventory. Only
`src/game/sound-events.js` and its one call in `src/main.js` changed here.
`audio.js` remains another agent's ownership. Immutable xkOLjxtO stays intact
for before-correction capture.

## Bounded comparison actions and validation

A stationary5–10s sample at each settled spawn captures music plus the main
ambient zone without needing traversal. If the observed floor/state is safe,
short ordinary punch/tail/jump taps produce the model cue samples recorded in
the manifest. One optional checkpoint produces nonpositional engine/flaga.
Boss2 may approach/attack during the stationary sample. Boss3 fly audio occurs
at model frame5; its Normal dive starts after2000ticks (~16s), with electrical
engine/prad from shared class10 activity. No safe route or boss victory is
claimed; stop capture if health/death/fall makes comparison misleading.

Focused source command:
`node --test tests/audio-parity-scene-start.test.js tests/sound-events.test.js`.
All16 tests passed: all43 real zone rows/6 spawn ambiences, repeated activation,
full-reset restart, explicit manual/script duplicate behavior, and actual
kolyska cue rejection beyond1200 while the hero path retains its range.
Main and sound-events syntax checks pass. No broad suite, build or browser
rerun occurred here. Native and browser audible validation belongs to the
parent/native agents and remains pending for this correction.

## Captured menu discrepancy and character correction

The completed immutable `index-xkOLjxtO.js` menu capture (`evidence/browser/audio-parity-browser-menu-xk-a/report.json`) repeatedly outputs `charact/splashb` and `charact/splash` from the authored distant sharks, raw volume about0.912–0.931, with near0/far100000. The native menu baseline has no allocated physical effect buffers. Its logical `engine/prad` emitter remains inaudible; it is not the extra browser sound. This is a concrete routing/range discrepancy, separate from music gain and randomized cue variants.

Native `0043bac0.c` initializes character animation sounds with256/1200 (`0x43800000`/`0x44960000`). `0043cb50.c` obtains the first/source integer animation frame's bounds through4161c0, averages min/max, rotates its midpoint through466840 by character yaw and adds character position. Scale, pitch, roll and target-blend pose do not enter this center computation. `0043be50.c` maps source motion/frame to the fields consumed by43cb50.

`NativeSoundEvents.enemyAnimation` now supplies those ranges and that center in both gameplay and menu/credits dispatches. Hero0/100000 and scenery360/1200 remain separate original constructors. `tools/native/emulate_enemy_sound_center.py` runs the original43cb50 path, original4161c0 bounds lookup and original466840 rotation underPC24, capturing the sound call before output. Only camera culling is stubbed; particles/lights are inactive. `evidence/native/enemy-sound-center-emulated.json` retains14 original-code results across two source frames/motions and seven yaw values. Tests match exactly in both coordinate conventions and reproduce the captured menu camera/shark range failure. Before-source hashes are in `evidence/audio-parity-enemy-source-before-20261025.json`.

Focused checks: `node --test tests/audio-parity-scene-start.test.js tests/sound-events.test.js` passed18/18; main syntax passed. This source fix is pending its separately identified rebuilt browser capture; the old xk capture remains unchanged.

Offline report comparisons use `tools/compare_audio_parity_metadata.mjs native-report.json browser-report.json unique-output.json`. They preserve exact filenames and qualify jump/attack variant families as potentially different animation/RNG histories, not automatic defects. Authored ambient inside-zone presence/raw-volume expectations and bounded listener/emitter geometry matches are reported separately. Native NaN/Infinity memory observations are counted and mapped to null for JSON parsing without changing original evidence bytes. Menu xk and Level17 xk comparison files are retained under `evidence/audio-parity-metadata-*-xk-20261025.json`.

## Animated scenery center and source phase correction

The CUE Level17 recording fixed ambient presence and character ranges, but its near `objects/szyld` effect still used fixed proxy origin `[977,388,321]`. Native physical emitter positions varied with its animation, e.g. native `[957.5,367.5,-242]`. Native4aac30 uses the midpoint of the object's cached world AABB.4ad250 precomputes integer posed world bounds with outward floor/ceil;4aa890 selects current-frame bounds or adjacent-frame union on subframes. Bounds-neighbor wrapping requires0x200000, separately from the always-wrapping animation clock.4485b0 calls sound/frame advancement before scripts, then refreshes bounds.

`src/proxy-sound.js` holds an audio-only cache of those bounds. `SceneEvents` schedules proxy sounds on active quarterticks immediately after advancing the frame and before script execution, with the retained prior bounds. Hidden-but-playing objects are not wrongly muted; difficulty, stopped state, vehicles and world suspension gate the source path. Bounds refresh still follows scripts while suspended. Full native reset restores raw initial bounds; native-world archives do not store the cache; deterministic replay snapshots do. No collision, rendering, hero or global-gain code changes.

`evidence/audio-parity-proxy-fix-20261025.json` records pre/post source hashes, scoped inventory and independent review. Native416440/type6 and4a7cf0 supply354 actual posed bounds across four shipped scaled/rotated models; outward integer rounding matches exactly. Native4aa890/4aac30 supplies128 exact center/selection cases. Host floor/ceil follows4ad250 explicitly; the constructor itself was not emulated. Raw initial bounds are checked within0.001world units, not claimed bit-identical. Eight focused proxy/order and event-control checks pass.

Only the four sampled ordinary levels carry affected model cues:17,5,3,14proxies inLevels17,18,29,28 respectively. Menu has23proxies with no model sound events; credits reuse it. Boss2/Boss3 have none. Their existing CUE captures remain relevant; the four level recordings are separately repeated on the final proxy build. Metadata build identities and pending/final status live in `evidence/audio-parity-metadata-index-20261025.json`; waveform comparisons remain independent evidence.
