# Next earned native32 comparison: Level12

Preparation only. Wine has not been started for this comparison. The existing
Level11 native entry already matches the transferred Level10 earned save,
initial inventory, player pose and camera closely; repeating it without a new
question is not useful. The current Level11 mid-stage checkpoint is transient
and cannot be recovered from that durable Level10 save. Native traversal to
the remaining stones would require an independently observed ordinary route.
No teleport or manufactured native checkpoint is part of this plan.

## Bind the earned boundary first

After ordinary Level11 completion and named save, use the root's existing
`capture_owned_completion.mjs` export. The required files are its actual
`earned-…-completion-summary.json`, matching storage JSON and `-slot0.sav`.
`tools/prepare_native_level12_profile.mjs SUMMARY OUTPUT` reads them, checks
Current and the named slot against the completion receipt, and emits a profile
only for uncheated Normal Level12 selection. It never alters the bytes or
browser storage. Use a fresh output under `evidence/reference/`.

The profile binds the exact save size/SHA256, completion receipt SHA256,
map index11, scene `level.12`, and earned coins/lives. Health100 is the expected
ordinary fresh-stage reset. No runnable Level12 profile has yet been created:
the required completion has not been supplied to this preparation task.

The existing capture helper now accepts that optional profile:

```bash
python3 tools/native/capture_level11_earned32.py level12-earned32-entry-a --profile evidence/reference/level12-earned32-profile.json
```

This command is plan-only. Once the root grants the shared UI/CPU lease,
the same command with `--run` performs the bounded capture. The old Level11
default remains available, with its original save/inventory contract. Level12
profiles reject `--route`; movement needs a separately observed native start.

## Questions and observation sequence

1. Does unchanged earned Level11 completion load through ordinary Continue,
   select map index11, and preserve earned coins and reserve lives?
2. Does ordinary Enter load `level.12` with health100 and the expected authored
   player/camera pose? Compare native XYZ after reflecting Z, yaw and camera
   angles against the root's ordinary browser entry on its exact current
   bundle. Do not compare to the older D7 sampler for a new-build claim.
3. Capture entry near tick300 and idle presentation near1000: hero texture,
   HUD, industrial terrain/objects, fog and configured sea, plus isolated
   48kHz stereo game audio. Any moving object claim is limited to what is
   visible in those captures. The entry is at browser
   [-16715.140625,-342.38525390625,414.0780029296875], yaw49152; camera configuration
   is fixed follow0 with angle180. These are authored expectations, not yet
   native runtime observations.

The helper keeps the launcher-selected640×480×32 mode and verifies a fresh
D7VK output-format log. It records ordinary menu input and read-only process
state; screenshots and samples remain nearby observations, not atomic frames.
The private audio sink does not change the host default or capture microphones.
The same300-second cap, exact process ownership, unconditional key release,
clone save/settings/link backup and restoration, and21 original-source hash
checks remain in force. It additionally checks inventory at map, entry and
end of stationary observation. No movement or key is sent to port4179.

## Highest-impact remaining parity question

Level12 contains11 moving objects: `szalupa_1` through `szalupa_6`,
`szalupa_end1/2`, and `podest_1/2/3`. The recently integrated motion precision
correction has original-instruction sampler evidence
(`docs/native-level12-motion-sampler.md`), but that does not establish live
platform collision/carry, script-trigger phase, or interpolation visibility.
The first ordinary reachable platform contact is the most useful subsequent
runtime comparison: capture its actual support owner, player displacement,
grounding and platform phase through one cycle. It requires a newly observed
native approach, not reuse of browser key timing or forced position.
This is an unresolved comparison gap, not an established product defect.

## Preparation verification

Python compilation and JavaScript syntax checks pass. Existing Level11
plan-only preflight passes without launching Wine. Five focused offline profile
guards pass: bound header/receipt acceptance, altered save rejection, inventory
rejection, noncompletion rejection and path escape rejection. Their synthetic
save exists only inside an automatically removed temporary test directory;
it is never used as earned evidence or installed into Wine. No broad suite,
new product build, or runtime parity claim was added.

## Prepared ordinary-input platform observer (not run)

`tools/native/platform_route_observer.py` is now wired into the existing owned
clone lifecycle through a separate `--platform-route PATH` option. It requires
`--profile`; the old `--route` still rejects Level12. Existing Level11 behavior
is unchanged. The default Level12 entry/idle run now also records all11 named
boat/lift poses and actual support/carry fields from worldTick300 onward. This
supplies the native starting phase needed before a subsequent route can be
admitted; it does not itself board a platform.

The proposed first contact is `szalupa_1`, authored owner375092, initially
centered at[-13291.128,325.118,384.183]. Ordinary reachability proceeds through
the lower opening, possible movable-step climb, western stairs and central
decks to `quadpatch09` nearX−13477,Z384. The continuous climb is still unverified
(see `campaign-level12-handoff.md`), so no executable path or fabricated native
start is included. Its entry zone starts the boat after100ticks. Its160-frame,
non-looping track takes640ticks, moving west/down; a740-tick passive window
from zone entry would cover delay plus track only if actual contact remains.
The observer permits up to800 passive ticks and stops if support changes.

The callback runner accepts at most80 ordinary key segments, each1..250ticks,
with3000 route ticks overall. Every segment has an observed start XYZ/radius,
expected end XYZ/radius, health, minimumY, and grounded endpoint requirement.
A named `supportEnd` requires grounded arrival on that exact native object.
The route references one retained `evidence/reference/.../report.json` by hash
and sample index and binds the earned save SHA. The source report must prove
Level12,640×480×32, unchanged originals, grounded native entry, and measured
target-platform phase. The first actual pose/health and platform frame/motion/
frozen/reverse/position must agree before any key is pressed. A route longer
than the current bound needs an explicitly reviewed continuation design; this
helper does not automatically broaden the budget or synthesize intermediate
starts. No runnable route can be provided before actual native observation.

On execution, focus/identity remain owned by the existing lifecycle callbacks.
The runner releases keys on every exit and stops on any health decrease,
including heal-then-hit, scene/menu/display change, tick rewind or gap>12,
missing progress, fall, endpoint mismatch, or wrong support. It never writes
process memory, injects player state, changes a camera or skips a collision.
The enclosing helper retains the same300-second deadline, clone restoration,
private audio and original-source protections. A failure retains the sampled
report for diagnosis and is not retried automatically.

Recorded platform fields reuse `capture_reference_view.py`'s original table
layout (base global00635754, count00635750, stride0x200): name+0x98, frame+0x100, motion+0x104,
frozen+0x10c, ended+0x110, reverse+0x8c, position+0x178 and matrix+0xb8.
Support owner00565964 is matched to table names, not confused with prepared
sourceOffset IDs. Additional fields are floor face00566098, local position
005669f4/f8/fc, heading anchors005660c4/c8/cc and prior normal0056699c, from
`native-level12-platform-carry.md`. Tick brackets mark cross-tick samples;
even equal-tick reads are not an atomic physics-step trace.

For the eventual comparison, match object names and measured frame/motion
state first, then compare each observed matrix/position to the exact candidate
browser bundle's sampler. Compare native player displacement and retained
support during key-free intervals against the port's actual carry path, with
exact source/bundle hashes and the observed tick gaps. Screenshots complement
these measurements; they cannot establish support or subframe ordering alone.
Do not compare the corrected current sampler to a live D7 browser and label it
the same build. Record trigger delay, support acquisition, carry, departure and
rendering as separate observed outcomes.

Verification performed without Wine/browser: Python syntax checks, unchanged
Level11 plan-only path, and seven synthetic observer contract checks covering
bounded controls/passive support, heal-then-hit, wrong owner, observation gap,
support loss, initial phase mismatch before input, and decoded field layout.
These establish tool guards only. Earlier retained Level02 fall-platform
screens are32-bit ordinary-input observations, but lack the Level12 motion,
carry anchors and matching route needed for this comparison; they do not close
this remaining runtime requirement.

## Loaded-map guard correction carried into Level12 preparation

The bounded Level11 checkpoint comparison exposed a capture-helper mistake:
the original Continue map has not initialized the player inventory globals.
The failed attempt and source-backed correction are retained in
`level11-checkpoint-native-plan.md`; the separately leased corrected attempt
proved the original loaded-map coins544 while player coins still read0,
then ordinary gameplay entry initialized the player's544.

The shared helper derives `expected_saved_map` from the payload returned by
`load_profile` before any launch. Thus a future genuine Level12 profile uses
its own exact coins, gloves, reserve lives, selected index11, difficulty,
cheat status, Current slot0 and all31 unlock records. The map observer reads
the original loaded-save fields, then the existing scene-entry guard checks
the player's fresh-stage health and bound earned inventory independently.
The stronger map check also requires the exact native trailer length. No
Level11 inventory constant is used in the profile branch.

One additional focused offline integration test passes for this join:
`python3 -m unittest tools.native.test_earned_entry_profile.ProfileGuards.test_level12_profile_reaches_exact_saved_map_guard`.
It takes a checksum/receipt-bound synthetic Level12 payload through the
profile loader and map decoder, accepts its own587coins/2lives/index11 while
player globals remain0, then rejects stale Level11 selection/inventory,
a locked selected record and the wrong loaded slot. Synthetic files remain
inside an automatically removed temporary directory. This is a tool contract
check, not an earned completion or runtime comparison.

The evidence is
`evidence/native/level12-saved-map-profile-readiness-20261026.json`. The same
profile preparation and plan/run commands above remain ready once an actual
Level11 completion receipt is available. No runnable profile was manufactured,
no additional Wine/browser capture was run, and the existing large route
workflow was not duplicated for the opening penguin. A bounded combat
comparison remains a possible separate question if an observed discrepancy
requires it; the next earned Level12 boundary has higher reuse value.
