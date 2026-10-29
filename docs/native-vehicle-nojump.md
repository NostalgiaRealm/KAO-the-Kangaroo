# Native vehicle no-jump zones

The source correction restores the loader's derived zone types and the
attached vehicle's spatial action gate. ProductionChFM9HDm passes one
focused Chromium Level10 snowboard boarding/effect check, at100health with
no pending systems or browser/network errors. This entry is outside its
distant no-jump zone; spatial suppression is established by the native and
source integration fixtures below. FrozenDj and earned profiles are unchanged.

`00456be0` reads the disk type, then independently sets **or clears** five
bits using case-insensitive prefixes: `zone_nojump`→0x20, `zone_kill`→0x40,
`zone_nochkpnt`→0x80, `zone_hole`→0x100, `zone_kill2`→0x200. Other bits
survive. Consequently `zone_kill2` has both0x40 and0x200. The loader sets the
enabled byte to1. Merely ORing recognized flags onto the disk type is wrong.

`00467ce0` and `004681e0` suppress the attached vehicle's fire input when the
current player **base point** lies inside any type0x20 zone. Their real
`004a61d0` call includes all three coordinates and both bounds. They ignore
the zone's enabled byte and difficulty. There is no body-radius expansion,
vertical offset, or camera XZ-only shortcut. The effective actions are Jump,
Punch and Tail; Throw Glove is not one of them. This gate runs in attached
mode2 after the filtered player input. Ordinary jumping and unattached
sliding modes1/3 are not modified.

The two action consumers differ slightly. The hero animation reads the
**object's old animation row** fire flag before choosing its action. The
object receives the spatially filtered fire boolean, then checks its own
row in `0042bf60`. Previously the shared JavaScript animation helper checked
the hero's own old row. Controlled differing-slot cases prove that this can
choose the wrong hero animation; the manager now supplies the object row
eligibility explicitly. Default standalone animation-helper behavior stays
unchanged.

Only two of65 shipped scenes contain no-jump zones, both with disk type0:

| Scene/name | Prepared minimum XYZ | Prepared maximum XYZ |
|---|---|---|
|level.10/zone_nojump00|14162,−2077,13097|16612,1692,17414|
|extra/zone_nojump00|22591.095703125,−18947.923828125,−24647.904296875|25400.904296875,−17577.923828125,−21561.095703125|

Prepared Z is the reflected native coordinate. Player position and zone
bounds must share one convention. The same point predicate works in both;
the runtime provider returns the normalized `SceneEvents.zones` records.
There is no need to rewrite the prepared corpus. This provider is read at
the quarter tail rather than caching membership or enabled state.

Evidence and focused validation:

- `tools/native/emulate_vehicle_nojump.py` executes original `00456be0`
  for30 records, hooking only file reads and allocation. It executes full
  `004681e0`, including `00467ce0`, `0042c3f0`, `0042bf60` and the actual
  `004a61d0`, for60 controlled cases. Trig initialization uses0x027f and
  gameplay uses the observed0x007f FPU control word. Vehicle physics globals
  are controlled; six shipped animation definitions are covered, not six
  complete courses or independent movement-profile validations.
- Cases include exact and one-float-outside bounds on each axis, disabled
  zones, ignored types, multiple-zone order, three accepted action kinds,
  unrelated actions, differing old hero/object slots, all six vehicle
  definitions, and four unattached sliding bypass calls.
- `vehicle-nojump-before-fix.json` preserves60 mismatches among112 actual
  manager comparisons. `vehicle-nojump-comparison.json` records112/112 exact
  results after correction (56 attached calls in each Z convention).
- `node --test tests/vehicle-nojump.test.js
  tests/vehicle-input-boundary.test.js tests/vehicles.test.js` passed24 tests,
  including five new tests. The new integration test constructs real
  `SceneEvents`, uses its real `vEnable(false)` handler, feeds its records to
  real `NativeVehicles`, and executes the actual player quarter update.
  Admitted player flags remain set while the vehicle action is suppressed.

This proves the controlled loader/admission/animation boundary. An initial
Level10 boarding browser check cannot validate the distant finish-zone
suppression, a complete snowboard course, or earned progression.
