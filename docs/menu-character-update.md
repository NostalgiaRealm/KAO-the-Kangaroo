# Original menu character updates

The menu is an ordinary scene (`menu.enable=1`, `denis.enable=0`) under the
non-recorded main loop in0044aad0. Each logical tick executes004485b0. Menu mode
disables checkpoint suspension. That loop calls0040c800 for enemies and then
0043cb50 for character attachments, after world scripts and camera updates.
The presentation pass renders the resulting actors normally. Recorded movie
playback uses a separate branch; this finding does not change its timing.

Disabling Denis does not leave his authored save position as the AI target.
00461220 writes native XYZ `[999999,999999,999999]` before returning. The world
reset00443340 assigns health100 and00460600 then returns without simulating
the disabled character. `createNativeDisabledPlayerContext` provides those
query values with the requested Z convention. Its `enabled:false` represents
the `denis.enable` configuration, distinct from the saved `4daacc` update flag.

0040c800 explicitly bypasses fog-distance culling when denis.enable is zero.
`NativeEnemies.update(context,{playerEnabled:false,...})` implements that
source condition. Zone suppression, frozen destroyable actors, active/visible
flags, animation updates, ordinary AI and attachment activation remain their
existing source paths. The sentinel keeps the authored menu actors far from
contact and chase conditions; it is unnecessary to invent a special menu AI.

The supplied menu contains two `orzel-m` birds and two `rekin-m` sharks. Both
definitions are ordinary enemy type0 with no gravity. Birds walk along their
paths at speed5. Sharks use animation1 with zero path speed and attach class17
emitters to their animated emitter triangles. Initial scripts control shark
visibility/activation, including the authored delayed enables; they still run
through the scene EventSys.

Integration into the non-playing menu branch: create one disabled-player
query context, pass it to the ordinary enemy update with `playerEnabled:false`,
then update character attachments and schedule enemy sounds at their normal
source positions in the tick. Render enemies every display frame. Do not run
the player controller or player-only particle producers for this context.

`emulate_menu_enemies.py` executes the unmodified disabled-player branch and57
original enemy dispatch cases. Those cover fog boundary rounding, enabled and
disabled player configurations, inactive and zone-suppressed actors, quarter
ticks, and freeze exceptions. AI, floor, model, audio and attachment calls are
captured boundaries; their internal behavior is not revalidated by this gate
fixture. Existing enemy and attachment tests cover those separate kernels.
The shipped-menu test also advances all four original models for120 ticks,
checking moving birds, animated sharks and60 pose-derived attachment updates.

A subsequent bounded original capture used the validated Wine desktop at
640×480,32bpp and the30fps wrapper limit. It records96 samples over ticks666–1033,
four animated enemies and two active class17 groups. Hero XYZ is999999 on all
native axes. `menu-actors-32bit-view.json/.png` independently records the menu,
45° projection and32bpp. Only one Escape press skipped the visible intro before
sampling; the sampler performs no input or process-memory writes. The owned
Wine instance was stopped, and all21 protected source files plus the clone save
and configuration retained their previous hashes (`menu-actors-cleanup.json`).

`compare_menu_reference.mjs` seeds the first captured enemy state and replays367
ticks. XYZ, yaw, every checked actor field and the separate enemy RNG agree
within the explicitly retained preceding-two-tick read window. Raw mismatches
remain in the report because the process continued updating during the reads.
The192 character attachment poses, calculated independently from the supplied
model and captured actor state, differ by at most0.000547 world units after one
adjacent-key read alignment. The raw mismatched position differed by77.298 units
while its separately sampled frame had already changed; that sample is retained.
The small remaining floating-point pose residual is not claimed to be bit exact.

The report also keeps an independent unseeded startup diagnostic. This exposed
the additional0040b420 initialization pass at the end of0040e5f0: birds initially
lagged one animation frame while their clocks matched, whereas the later
script-activated sharks matched. Startup and subsequent replay are deliberately
reported separately so the seeded trace cannot hide initialization differences.
The resulting `NativeEnemies.initialize` correction is now integrated before
initial scripts, after all gameplay helpers are attached. Its original reset
traversal and one-time lifecycle are covered by
`tests/enemy-initialization.test.js`. The retained unseeded startup comparison
now matches all four actors' XYZ, animation frame and clock exactly at the
first captured sample; this resolves the reported one-frame startup gap.

```sh
re-python tools/native/emulate_menu_enemies.py '/path/to/original/kao.exe'
node --test tests/menu-enemies.test.js tests/enemies.test.js tests/character-particle-attachments.test.js
node tools/compare_menu_reference.mjs
```
