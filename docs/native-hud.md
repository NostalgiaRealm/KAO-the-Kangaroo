# Original inventory HUD visibility

`0041ab90` compares exactly four bytes of the current scene name at `0055a888`
with the literal at `004cf11c`, using `004c0fb0`. The original-disc executable
contains `62 6f 73 73 00` (`boss\0`) at that address. Its SHA256 is
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
The retained decompilation is `evidence/native/pseudocode/0041ab90.c`.

Lives and coins always draw in this routine. Both the glove at `(300,410)`
and its count at `(354,432)`, and the checkpoint at `(520,410)` and its count
at `(584,432)`, draw only when that four-byte comparison is unequal.
There is no elapsed-time or inventory-count condition around these draws.
Thus boss scenes hide the two inventory fields; bonus scenes show them.

`src/hud.js` previously tested the `bonus` prefix, which reversed the intended
scene-specific behavior. The correction uses `boss`. The canvas-draw regression
in `tests/hud-timer.test.js` exercises boss, bonus and ordinary scenes, then
returns to a boss. It checks the actual icon and multiplication-glyph draws,
including that lives and coins remain present. This is a source/UI adapter
check, not a GPU or native screenshot comparison.

## Heart depletion and texture crop

Original `00454010` owns displayed health at `0055a8fc` and a damage timestamp
at `0055a8c4`. Healing raises the displayed value immediately. Damage starts
the timestamp on the first lower-health sample, then subtracts
`unsigned(currentTick-damageTick)/20` from the already-depleted displayed
value on each call, truncating integer division. Reaching actual health clears
the timestamp to-1. This cumulative subtraction is intentionally preserved in
`nativeHudHealthStep`; it is not a linear interpolation. Native global state
persists across scenes and is not part of the player/checkpoint archive.

The original routine runs once per rendered frame through `00448d60`, so the
depletion speed depends on render rate. Original-code fixtures quantify it:
100→20 sampled every4 ticks settles after120ticks; sampling everytick settles
after66ticks. To meet the requested frame independence, the port samples this
UI kernel on the same four-tick31.25Hz visual clock used for normalized visual
effects, close to the bounded30FPS native reference. Initial player entry is
sampled immediately after scene-entry/archive restoration and respawn, before
the first visible frame (which can precede a simulation step). This is an explicit timing adaptation, not a recovered
original fixed HUD cadence. Pause does not advance it. Repeated draws are pure;
seven2000-tick render schedules produce identical display states.

The colored heart uses integer-truncated destination Y/height and the original
PC24 texture crop, rather than clipping an unsnapped full rectangle. The gray
base remains48×48 at(582,8) with RGB100. `emulate_hud_health.py` executes the
original state and sprite arithmetic in28cases/440calls, including healing,
clock rewind, unsigned subtraction and controlled low-health gating; all state,
rectangle and UV outputs match exactly. The final sprite submission and device
state are intercepted; original integer-conversion instructions execute.

`0055a900` can suppress colored fill when actual health≤40. A direct executable
instruction-reference scan found only its read at4540c5; no live producer has
been established. It is zero-initialized BSS. The fixture tests both values as
controlled inputs, but the port does not invent a blinking timer. A live
low-health visual comparison remains outstanding.

## Life icon hurt animation

The face icon at(0,10) uses `bonus/pictgrms/zycie.at`, whose four image delays
are10,3,3,5 quarter ticks. Despite the filename and its position beside the
life count, the animated expression is triggered by damage, not a life award.
`00463690` calls `0041aea0` after each accepted hurt; the latter writes the
current tick to `00523654`. An instruction-reference scan finds no other
writer except the reset in `0041be00`. Rejected cooldown/zero/early-release hits do
not trigger it; accepted invincible hits do, even without health loss.

`0041ab90` computes unsigned(tick-start)>>2, selects frame0 when that value
is at least the total21 quarter ticks, and otherwise calls the ordinary
`00454550` texture selector. The sequence lasts84 ticks and does not loop.
`0041be00`, called by the full world reset `00443340`, resets its timestamp to
0x80000000. A checkpoint archive does not serialize it; the preceding full
reset clears it, while an archive-only restoration leaves it unchanged.

The port now sends accepted damage directly from `damagePlayer` to the HUD
at the damage tick. Gaining lives does not change the icon clock. New scene
entry and full world reset clear this clock while preserving the separate
process-owned health easing state. Drawing no longer mutates the icon clock.

`tools/native/emulate_hud_life.py` executes the original damage handler,
timestamp setter/reset, HUD age gate and texture selector.130 selections
cover every ordinary sequence boundary, unsigned wrap and clock rewind;
ten damage cases cover accepted/rejected/invincible/lethal hits. Native
texture handles are controlled frame identifiers; device/font/sprite output
and the death log are intercepted. `tests/hud-life.test.js` matches those
outputs, exercises actual life/coin pickups, checks reset and repeated draws,
and compares seven2000-tick rendering schedules. The full focused HUD/pickup
batch passes19 tests (`evidence/native/hud-tests.txt`). This remains source
and canvas-adapter evidence rather than a native pixel comparison.

This comparison also corrected the damage handler's existing mislabelled
`demo` gate. `00557d44` is ReleaseVersion, also used by the ready animation
and checkpoint suspension. The shipped player rejects all damage before
tick250, including otherwise-unconditional lethal hits. Production calls now
inherit `NativePlayer.releaseVersion`; they no longer require an explicit
option that gameplay never supplied. The fixture checks tick249/250 with
actual `NativePlayer` instances, ordinary and lethal damage, health and the
HUD callback. This restores source behavior rather than adding a new grace
period or an intentional original-defect correction.

## Browser presentation check

`node tools/validate_hud_presentation.mjs` passes nine isolated Chromium
Canvas2D samples using36 loaded original-art images, real `InventoryHUD`,
`NativePlayer`, the accepted-damage path and actual life/coin pickup handlers.
It checks sprite submissions and pixel hashes for depletion/crop, a healed
replacement and same-player respawn before any tick, hurt animation versus
life awards, boss/bonus inventory gates, and repeated draws at a frozen tick.
The labelled contact sheet is `evidence/browser/hud-presentation.png`; JSON
and logs are adjacent. Zero browser errors occurred. This is browser/artwork
integration, not a native pixel match or an earned campaign run. Application
pause/restore is separately exercised by the production browser suite.


The separate original boss remaining-hit row is now restored. Its native
initializer/draw evidence is in `native-boss-hud.md`; port integration,
responsive control placement and the four focused source checks plus
original-art/browser entry check are in `boss-hud-port.md`. The earlier
inventory-prefix tests did not cover this separate row.
