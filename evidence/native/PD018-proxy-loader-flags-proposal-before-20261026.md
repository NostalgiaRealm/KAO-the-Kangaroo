# Proxy loader interpolation flags — prospective PD018

This proposal was recorded on 2026-10-26 before any PD018 product edits. The
confirmed difference is initialization of a proxy's runtime source flags, not
the interpretation of raw map bytes. The original loader always enables
`0x100000`; the port's animation actor currently retains the raw flag word.

## Original instructions and current boundary

The installed `kao.exe` has SHA256
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
Its proxy loader `004564b0` reads the placement record and writes its raw flag
word to owner `+0x34` at `00456556`. Instruction `00456565` has bytes
`81 ca 00 00 10 00` (`OR EDX,0x100000`); `00456570` has bytes `89 53 34`
and stores that result back to `+0x34`. This occurs for every loaded proxy,
before the later vehicle-bit test, regardless of motion count or script state.
The retained C says `puVar1[0xd] = local_414 | 0x100000`. The evidence checks
these instruction bytes directly against the original PE, separately from the
exported assembly.

`tools/kao_formats.py` correctly preserves the raw flag word in prepared
`proxies`, `objectStates`, and sound metadata. In `src/scene.js`, the separate
animation actor is constructed with `flags: p.flags`, losing the loader step.
`NativeObjectStates` already initializes `nativeFlags` with the original OR for
proxy and moving owners. Its `flags` remains raw metadata; `runtimeFlags` is
the distinct native `+0` collision/zone mask. These three meanings must remain
separate.

`004ac6e0` reads `+0x34`, tests `0x100000` at `004ac976`, and admits the quarter
tick only while unpaused. Its flag-clear path calls `00413360` rather than the
interpolated `004136d0` path. Support selector `00466f50` independently tests
the same bit at `00466f9a`. The port's explicit selector now implements that
branch correctly, but receives the wrong initialized flag word from the scene.
PD018 should correct that input, without removing the valid flag-clear branch.

## Static shipped scope

The retained inventory scans all 65 prepared scene JSON files. Forty-nine
contain a total of 2,001 proxy records. Each prepared flag word equals the
original map's little-endian word at `sourceOffset + 0x3c`; the original map,
scene and referenced model hashes are retained. Of those records:

| Static category | Count |
| --- | ---: |
| Raw `0x100000` clear | 1,877 |
| Have a motion table | 1,915 |
| Raw bit clear and have a motion table | 1,791 |
| Above, excluding vehicle bit `0x2000` | 1,784 |
| Above nonvehicle records with matching authored `a_name.vPlay(` text | 1,141 |

The text count is presence in prepared initialization/run script text, not
parsed execution or reachability. These counts do not establish difficulty
admission, different successive keys, visible interpolation, traversal,
checkpoint correctness, or campaign completion.

For example, Level1 `maxobj14` uses ROS4 with three 41-frame motions. Its raw
flags are 69,679; native loading produces 1,118,255. The script text includes
`a_MAXOBJ14.vPlay (0,9)`. Bonus2 `maxobj9` has one 61-frame motion, raw flags
65,551, loaded flags 1,114,127, and `a_maxobj9.vPlay(0,20)`.

The retained PD016 direct-callback cases deliberately include both enabled
and flag-clear inputs. A callback invoked with `maxobj14`'s raw clear flags
bypasses native loader initialization; it is a controlled branch case, not
evidence of a normally loaded flag-clear owner. Conversely, the controlled
clear BOX_1 case remains valid. Existing immutable captures should stay intact
with this qualification; no fixture should silently be relabeled or deleted.

## Mutation, ownership and archive boundaries

Native `0043fcf0` (`vPlay`) writes motion, integer frame, pause and completion
fields; `0043fca0` (`vPause`) writes pause/completion; `0043ff40` (`vReverse`)
writes `+0x8c`. None writes `+0x34`. The proxy loop in reset `004a8310`
applies `& 0x7fffffff` to `+0x34`, preserving `0x100000`. The corresponding
port script handlers also leave actor flags unchanged. The inspected direct
mutations and literal-mask search found no interpolation-bit clearing path;
this is not a proof against arbitrary indirect writes or unsupported code.

SceneEvents rendering and scene collision/support-pose setup both consume the
actor flags. The animation clock, visibility/difficulty checks and endpoint
loop bit `0x200000` have separate controls. Vehicle bit `0x2000` continues to
select dedicated vehicle ownership; the new collision-plane producer marker
also excludes it. Static models retain no motion to interpolate. Proxy sound
bounds already implement the loader's forced bit and need no change.

Actor capture/restore stores motion, frame, playing, reverse, completion and
visibility, leaving flags initialized from the scene. NativeObjectStates
capture likewise stores mutable runtime state rather than replacing raw or
native source flags. No archive-format change is indicated. Ordinary proxy
actors are distinct from enemy/vehicle-state objects with their own mutable
flag fields; those fields must not be globally rewritten.

The separate moving-world loader `00455a60` also sets the bit when its kind
argument is one. That is corroboration for existing NativeObjectStates logic,
not authorization to alter moving-world interpolation in this proposal.

## Smallest proposed correction and focused validation

Set only the scene's newly created proxy animation actor flags to
`p.flags | 0x100000`. Keep prepared data and placement flags unchanged. Do not
force playback, change frame clocks, alter loop/reverse behavior, bypass the
vehicle owner, or OR the bit inside the generic selector. PD013 support,
PD015 selection, PD016 canonical world arithmetic and PD017 plane arithmetic
should receive the corrected owner input through their existing interfaces.

Before accepting that change, add focused checks of the actual actor creation
boundary using an original raw-clear placement and an already-set control.
Assert only the native bit is added, raw metadata remains unchanged, and the
actor agrees with NativeObjectStates.nativeFlags. Then exercise that actor's
render and collision/support consumers against retained enabled original
selection cases across fractional quarters, pause and reversal. Keep a direct
flag-clear selector control, static and vehicle ownership controls, and a
capture/restore check that initialized flags survive. Retained native fixtures
can be reused; broad suites, native launches and campaign replay are not
required by this proposal. No PD018 implementation or tests have occurred.

Evidence and reproducible read-only inventory:
`evidence/native/PD018-proxy-loader-flags-proposal-20261026.json` and
`tools/native/review_proxy_loader_flags.py`. Root owns registration of the
proposal in `docs/post-decompilation-changes.md` before product edits.
