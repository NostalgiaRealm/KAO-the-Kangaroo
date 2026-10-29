# Native player surface animation flags

The Level 5 chute exposed a port mapping error: the animation sampler treated
material 5 as `ICE`. That selects the authored `ice` motion while Kao is still
roughly 1,870 units above the chute. Its original tiny positive root Y values
suppress ordinary gravity; an ordinary walk then hovered around Y−92.
The executable does not make that mapping. This is a port correction, not a
change to an original-game defect or a justification for filtering root motion.

The original flag table starts at`004dab18`. Relevant entries are:

|Name|Table entry|Mask|Producer|
|---|---|---|---|
|ICE|004dab90|00010000|565a6c inertia latch AND566198 floor contact|
|ANIM0..ANIM6|004dab98..004dabc8|00020000 through00800000|Current material0..6 booleans|
|ANIM5|004dabc0|00400000|Material5; distinct from ICE|

`45f4b0` stores the previous material1 boolean(`5668bc`) in`565a6c`
before replacing the material booleans. The contact test uses the position
before gravity and the queried floor+10, including equality. `45d6f0` tests
that retained latch and current contact at`45dcdf..45dcf4`. Its material
ANIMn tests follow at`45dd24..45dd7f`. Thus the first successful material1
query has no ICE latch; the next query can set it, and one successful query
after leaving material1 still retains it. Airborne queries do not satisfy ICE.

The states are deliberately separate:

- `surfaceMaterial` corresponds to565914. A floor miss while the target
  animation is SnowbordAni retains value5, while the named material flag is
  ANIM0.
- `surfaceAnimationMaterial` represents the mutually exclusive material
  booleans. It starts unset with BSS and is retained by460600 player reset.
- `iceInertiaActive` corresponds to565a6c; a miss clears it and player reset
  clears it. This condition-state latch also gates the separate material1
  momentum helper documented in [native-player-ice.md](native-player-ice.md).
- `surfaceGrounded` is the source floor-contact classification. It is supplied
  by the floor callback before body collision, independently of later root
  motion/landing classification. Player reset clears it.

The no-gravity early return clears565914 but retains the material booleans,
565a6c and566198. The implementation preserves these observed distinctions.
Component replay needs all three condition-state fields; a native-world load
must retain the booleans and clear the latch/contact through player reset.

`tools/native/emulate_player_surface_flags.py` executes the complete original
45f4b0 with controlled geometry and sea-query leaves, the original input-mask
instruction block, and complete460600 reset with unrelated observer leaves
captured. `evidence/native/player-surface-flags-emulated.json` records31 named
flag-table entries and48 executable cases under the measured FPCW007f. Cases
cover all materials0..7, exact contact threshold and its next float, far-below
floors, material1→5 and5→1, floor misses, snowboard misses, no-gravity and reset.
All state/flag outputs match the focused tests. The original root threshold and
root tables remain unchanged.

A separate regression uses the real Level5 collision asset and hero model,
starts an isolated player at[-2300,−32,−2993] facing west, and applies ordinary
forward input for600 logical ticks. Kao drops onto the real material5 surface
and enters SnowbordAni; ICE never appears. This is a CPU collision/controller
regression, not an earned route or original native-pixel comparison.

The production browser fixture in `tests/browser/level05-descent.spec.js` changes
only the Level 5 spawn in an isolated scene response, then uses trusted ArrowUp
input to walk off the plateau. The old `CSdXgknD` build fails because it selects
`ice`; the corrected `TU7z1OEN` and final `7Ff1pqH5` builds pass, drops below Y−1800, enters
`snowbord`, and retains 100 health with no page or network errors. The failing
report, screenshot and trace are preserved in
`evidence/browser/level05-descent-before-fix/`. This local fixture does not
establish earned bridge traversal, a full chute run, or native pixel equality.

The earlier full-opening CPU candidate depended on the wrong hover after its
bridge had expired. Its result is retained as
`evidence/browser/level05-descent-rejected-pre-surface-fix.json` and must not be
used as a successful route. The corrected full-opening candidate falls onto
the lower chute before its nominal plateau waypoint. Live replay must observe
its own bridge timing and positions.

The later material1 inertia batch implements4644c0's separate momentum vector
(`566c64/68/6c`) and root-motion compensation under565a6c, with624 exact native
comparisons and actual ordinary/vehicle/death caller checks. It is unrelated to
material5 snowboard motion. See [native-player-ice.md](native-player-ice.md) for
its source evidence, archive boundaries and still-pending browser validation.
