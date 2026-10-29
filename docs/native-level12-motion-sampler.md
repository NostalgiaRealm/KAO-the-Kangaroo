# Moving-platform translation arithmetic: applied source correction

Status: the translation-only correction is applied in `src/object-motion.js`
and covered by focused source tests. It is included in the later **DAkDqJGT**
build; the native comparison itself used no browser, Wine, campaign save or
live input. The paused Level11 D7 campaign and its frozen prediction source
remain unchanged. Build validation is recorded separately in `validation.md`.

The first source review found no new clock/trigger discrepancy: `4aac30`
advances motion frames on the four-tick boundary before the script dispatcher,
matching `SceneEvents.update`. Native `4acd70` uses the global quarter when
interpolation is enabled and the object is playing. The loader `455a60` sets
flag0x100000 for moving objects, so the absence of that bit in some raw assets
does not imply interpolation is disabled at runtime. All eleven Level12
boat/lift records already contain the bit in their authored flags.

## Confirmed bounded discrepancy

`tools/native/emulate_level12_motion.py` executes the original x86 translation
sampler `44ff50`, including original `450100` key selection, `44fe20` easing and
`44fc00` Hermite evaluation. It uses the verified binary SHA-256
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`
and gameplay x87 control word007f. There are no function stubs in these calls.

The inputs cover every Level12 moving object:231 positions at key frames,
segment midpoints, initial/last frames and quarters0/1/3. This includes the
three linear podest tracks and eight Hermite boat tracks. Prepared position,
incoming and outgoing tangent records are packed as native float32, with Z
reflected at the input/output boundary. **Native track loading and tangent
construction are not tested by this fixture.**

Against archived D7 `src/object-motion.js`:

- 168/231 output vectors differ when retaining JavaScript double values.
- 98/231 still differ if only the final output is rounded to float32.
- The largest absolute double difference is 0.00145843754 world units; the
  largest difference after final rounding is 0.001953125 world units.
- Both the separate proposed sampler and the applied product source match all 231 native vectors exactly.

For example, `szalupa_end2` at frame1/quarter1 produces native
`[-17945.0234375,380.1113586425781,146.06289672851562]`; D7 produces
`[-17945.02197906246,380.1113566204183,146.06289672851562]`.
This is a measurable precision discrepancy, not evidence that a boat fails to
carry the player or that a jump is impossible. No traversal failure is claimed.

## Explanation and applied scope

The disassembly at `44ffeb`/`450017` divides the integer subframe offset by the
integer segment duration, then stores a float32 interpolation fraction at
`45001f`. At FPCW007f, subsequent arithmetic also rounds to24 significand bits.
The archived D7 implementation leaves its fraction, coefficients, products and
sum in JavaScript double precision.

The Hermite sum order also differs. Actual instructions `44fc5c..44fc85`
evaluate and add **outgoing tangent, incoming tangent, destination position,
source position**, rounding intermediate products and additions. The archived D7
JavaScript evaluates source, destination, outgoing, incoming. Ghidra's algebraic
pseudocode does not reliably expose this operand order; the retained assembly
does. Merely wrapping the final vector in `Math.fround` cannot reproduce it.

`tools/proposed_motion_sampler.mjs` is the independently callable candidate.
The minimal integration proposal is saved as
[`level12-motion-proposed.patch`](../evidence/native/level12-motion-proposed.patch)
and a complete standalone candidate module as
[`level12-motion-proposed.js`](../evidence/native/level12-motion-proposed.js).
It rounds normalized time, coefficients, products and accumulation in native
order, and adds a translation-specific rounded easing helper. It deliberately
leaves the existing rotation easing, quaternion code, key/clock controls,
prepared tangent generator and moving collision/carry code unchanged. The applied source retains the existing `segment` helper instead of duplicating
its search. This change does not establish complete moving-object parity.

## Level11 coverage and focused checks

The same original-code sampler was run against all 17 Level11 stone tracks,
with key frames, segment midpoints, initial/last frames and quarters 0/1/3:
255 vectors. Archived D7 differs in 204 vectors; 87 still differ after rounding
only the final result. Maximum error is 0.0009765625 world units. The separate
proposal and applied product source both match all 255 native vectors exactly.
Evidence is `level11-motion-sampler.json` and `level11-motion-comparison.json`.
These samples test translation arithmetic, not the complete earned stone route.

`tests/object-motion-native.test.js` checks both scene hashes and every native
vector (486 total), with explicit object/sample counts. The focused command
below passed **14/14** checks, including existing object clocks, full-turn
rotation, moving collision proxy transforms, push rollback and checkpoint
suspension. No broad suite was run. The subsequent DAkDqJGT build does not
extend this arithmetic evidence into a complete moving-platform route claim.

## Reproduction and retained evidence

```sh
re-python tools/native/emulate_level12_motion.py '.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
re-python tools/native/emulate_level12_motion.py '.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe' --scene .local/reference/validated-D7-wt8RR-site/assets/scenes/level.11.json --output evidence/native/level11-motion-sampler.json
node tools/compare_level12_motion.mjs evidence/native/level11-motion-sampler.json evidence/native/level11-motion-comparison.json
node tools/compare_level12_motion.mjs evidence/native/level12-motion-sampler.json evidence/native/level12-motion-applied-comparison.json
node --test tests/object-motion.test.js tests/object-motion-native.test.js tests/dynamic-collision.test.js tests/checkpoint-suspension.test.js
```

The comparator imports archived D7, the separate proposal, and current product
source, verifies the scene hash and records all input/source hashes. The original
proposal comparison, diff, standalone module and provenance remain retained as
historical evidence. `level12-motion-applied-provenance.json` records the applied
source, updated tools, both native fixtures/comparisons and focused check result.
The assembly is retained in `level12-motion-sampler.asm`.

Larger unresolved traversal questions remain the actual push/climb route,
boarding and landing at moving platforms, and native float32 regeneration of
transformed collision vertices/planes. This sampler evidence must not be
reported as validation of those wider systems.
