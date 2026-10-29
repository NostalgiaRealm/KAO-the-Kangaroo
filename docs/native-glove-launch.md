# Glove launch duration and singular-formula correction

The existing port uses a stable closed form for the quadratic glove path's arc
length. Bounded execution of the complete original `465cb0` now verifies the
regular calculation and establishes an original defect at straight or nearly
straight paths. The implementation already used the corrected formula; this
investigation adds native evidence, explicit intentional-difference status and
regression coverage rather than changing ordinary gameplay again.

Let `a` be the magnitude along the launch direction and `b` the perpendicular
distance. The original splits the target vector into these components, evaluates
the arc length, multiplies by0.05, truncates to an integer, multiplies by4 and
clamps the result to at least5 simulation ticks. The target is recomputed during
flight, but the launch duration remains fixed.

At `4660b3..4660ed` the original formula includes logarithms of
`(sqrt(a²+b²)−a)×a` and `(b+sqrt(a²+b²))×b`. A zero axis makes a logarithm argument
zero. Under the measured24-bit gameplay precision, the first subtraction also
rounds to zero for sufficiently small nonzero `b/a`. Subsequent multiplication
and division no longer produce a valid finite arc length; the original CRT
integer conversion returns low DWORD0, and the duration collapses to5 ticks.

The captured full launch selects an eligible controlled target, consumes one of
three gloves and emits its original class49 trail in every case. At axes100/0
or0/100, it chooses5 ticks; the path's finite limit requires20. At1000/0 and
1000/approximately0.01 or0.1, it chooses5 instead of200. At5000/1, it chooses5
instead of1000. This is executable arithmetic evidence independent of Wine or
the graphics wrapper. It does not claim a recorded live enemy encounter for
each geometry.

`gloveFlightTicks` keeps the existing explicit zero-axis limit and equivalent
`asinh` expression, avoiding the subtractive logarithm singularity. Duration
quantization and the minimum5 remain unchanged. This correction affects only
the numerically degenerate cases represented here; the sampled63 regular or
minimum-duration cases match the original exactly. Arbitrary float-boundary
timing and complete native trajectories remain separate comparison work.

`tools/native/emulate_glove_launch.py` runs complete465cb0, including original
startup trig initialization, launch rotation, sector test, power/logarithm CRT
and glove consumption. The target eligibility/point leaf40f010 is controlled,
and particle allocation4764e0 is captured. Source FPCW is007f; the startup table
uses027f. Captured arc operands and integer-conversion registers remain in
`evidence/native/glove-launch-emulated.json` with the binary hash.

`tools/compare_glove_launch.mjs` reports63 exact cases and six separately labeled
corrections among69 launches, with zero unexplained mismatches. The focused
tests cover the evidence and actual `NativeCombat` launch/finite flight/completion
for all six corrected cases in both coordinate conventions. They do not replace
native collision, moving-target, target-selection or pixel/audio verification.
