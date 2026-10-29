# Original jump direction delay

`anim3.def` assigns `AnimsWithDelay` to `jmp1`, `jmp2`, `jmp3` and `jmp4`.
The original configuration loader461220 marks these motions with flag0x20.
Control displacement465740 tests the **source** animation5660a4, including
while blending toward a different target. The prior port applied sampled
forward/backward controls immediately for all motions.

After input45d6f0 and the camera-relative adapter46ba60, the local four-tick
wrap updates counters578d9c/578d98. A held direction adds2 while its counter
is below16; a released direction subtracts1 while positive. The comparison
precedes addition, so release at16 then repress at15 yields17. It is not
clamped. These counters advance outside jump motions as well. Player reset
460600 clears both counters.

For a delayed source motion,465740 multiplies each counter by the shipped
float constant0.0625, then by its cached forward/backward speed, and subtracts
the backward product. Operations follow the game's PC24 precision. Strafe
remains immediate. Unflagged source motions retain the ordinary input path.

`tools/native/emulate_player_direction_delay.py` executes the original counter
slice46b04a..46b0a8 and complete465740. Its inputs are already-filtered control
directions; it does not emulate45d6f0 or a whole live level. The fixture uses
the shipped motion table/configuration and records the actual binary constant.
There are218 independent cases and65 sequential wrap/displacement pairs,
covering counter boundaries, all four delayed motions, differing source/target
motions, strafe, fractional speeds, release/repress and direction reversal.
All283 comparisons match the runtime helper exactly under FPCW007f.

Evidence is in `evidence/native/player-direction-delay-emulated.json` and
`player-direction-delay-comparison.json`; the comparison tool and evidence test
are independently runnable. Integration and production/earned route validation
must retain their separate scopes; this helper evidence does not establish
complete jump or campaign parity.

The integrated `DSZTXMt6` production build passes the fresh Normal browser
jump test without asset/save changes. At the authored Level1 spawn, trusted
Space enters `jmp2`; ArrowUp builds the forward counter to16 at tick190.
After release the sampled forward bit is clear while the counter is14 at200,
then11 when paused at211. The full detached controller state stays unchanged
during a250ms pause. Ordinary resume lands at the starting floor height with
counter0,100health and no death at267. There are103 observed frames and zero
JavaScript/HTTP errors. See `browser/player-jump-fixture.json` and its results.

The full source suite passes1,034 tests. The controlled scheduling fixture now
hashes all input, direction-delay, collision-latch and prior-quarter position
state; all seven2,000-tick schedules match exactly. Its short forward press
inside a held jump produces56 sampled release-tail ticks. The power/ice pause
checks also include the new state. This is simulated scheduling, not physical
high-refresh hardware.

## Live32-bit control observations

Five new ordinary-key Wine captures use the launcher's32-bit mode and verified
640x480x32 logical device; D7VK reports full-color output. Four captures include
the cached speed and displacement globals needed for a direct scalar comparison:
held50, forward release/repress, forward/backward reversal and held216. All275
observed displacement rows match the runtime helper exactly, including130 rows
whose source motion has AnimsWithDelay. The release/repress capture reaches17.

Memory reads are asynchronous and observations arrive in4/5-tick batches.
The separately reported stable-operand subset requires the same operands in
three adjacent observations, with each gap no greater than5ticks:168 rows match,
including61 delayed rows. Reversal changes its counters too often to contain a
stable delayed plateau; its22 delayed rows match but do not satisfy that subset.
Of130 delayed rows,38 have nonzero displacement (19 each for release/repress and
reversal). Of61 stable delayed rows, only2 have nonzero displacement; the other59
check stationary zero-counter output. Source motion flags and the camera-relative
bypass global were not captured. Classification uses the shipped motion data and
the ordinary-key branch, so these observations check the cached scalar consumer,
not the complete counter producer or branch guards.
No mismatches are discarded. The first tap4 capture lacks cached scalar operands
and is excluded from this comparison rather than reconstructed after the fact.

See `evidence/reference/live-direction-delay-comparison.json`, the four captured
inputs it names, and [the native capture scope](native-jump-controls32.md).
This confirms observed control scalars, not atomic/every-tick sampling, full
trajectories or pixel parity. Long-held jump lands and repeats before the timeout
boundary; it does not establish live airborne timeout behavior.
