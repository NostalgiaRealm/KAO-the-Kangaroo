# Native jump admission and ground events

The original `45d6f0` input sampler does more than copy Space. The port now carries its admission, timeout, stationary recovery and ground-event state through `player.inputState`. `player.airFrames` aliases the corresponding native contact counter. The ordinary, dead-body and attached-vehicle branches feed the same floor-state helper before their local-quarter input sample. The body solver can set the next-floor forced-contact latch. None of this changes the original animation graph or invents a jump trajectory.

Evidence is from the original EXE SHA256 `cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`, executing under the observed gameplay x87 control word `007f`. `tools/native/emulate_player_jump_input.py` executes complete `45d6f0`, `45f4b0` and `460600`; controlled leaves provide keyboard, floor/sea queries and reset logging. The fixture contains 243 sampler/reset steps and 88 floor steps. All 331 outcomes match the helper and the actual `NativePlayer` integration boundaries exactly. This is bounded source execution, not a complete native controller or earned-level traversal.

## Admission and timeout

`45daab..45dc64` tracks a prior effective jump key separately from the final returned `JUMP` bit. A newly pressed airborne key is accepted only while a previously walkable-floor grace remains, or after the original stationary recovery condition. The grace is cleared when the *previous* airborne-sample count reaches eight. This does not add a new graph transition: a falling motion with no authored jump rule remains falling even when its input mask accepts the key.

Walkability is normal Y greater than the double literal `0.8` at `4c77b0`, or polygon flag `0x8000`. A stored float `0.8f` is slightly greater than that double; the original fixture verifies this boundary. An unchanged location across eleven quarter samples enables stationary recovery, with ten moving samples of decay. `46a7b0` measures the full XYZ displacement from the preceding quarter position, before attacks, bonuses and input.

`JmpTimeOut=40` is multiplied by four when loaded, giving 160 physics ticks. At timeout the start value becomes `0xffffffff` and the returned jump bit clears, while the prior-effective-key field retains the value before timeout. Release and floor crossing have distinct resets. The fixture includes held, released, timeout and landing sequences rather than testing a single Boolean expression.

`ONGND` is also distinct from exact floor contact. It remains set unless the airborne counter has exceeded nine and the normal is at or below `0.8`. The actual native contact Boolean still controls attack rearming and the `ICE` condition.

## Floor and collision producers

`45f4b0` determines contact from **pregravity Y <= floor Y + 10**. Its low/high/away flags accumulate between input samples:

- At or below floor Y + 1, it raises `GNDLO`.
- A downward crossing resets jump history. It raises low/high according to the native gravity counter: greater than `GravityTimeGNDLO * 4`, high at or above `GravityTimeGNDHI * 4`.
- A postgravity gap greater than `GravityNOGNDMinH` raises `NOGND`.
- A prior failed body query forces both low and high in the applicable floor tail. Eligible body queries then clear that forced state; failure restores it and clears the gravity counter.

`45d6f0` builds `GNDLO`, `GNDHI`, `GNDXX` and `NOGND` from these latches, then clears all three producers. It does not equate them to the current grounded Boolean. The no-gravity early return resets the gravity counter and normal while retaining contact, jump and event latches. Death mode 2 skips the floor producer entirely.

`460600` clears admission, timeout, stationary and ground-event state, sets the forced-ground latch, and resets the previous-quarter position. It deliberately retains `566c74` / `566b6c` airborne and grounded sample counters. Native world archives omit all these transient fields and invoke the reset. Component replay stores the input record, quarter-position history, direction counters and retained floor-contact inputs.

## Integration validation

`tests/player-jump-input.test.js` compares all original fixture outputs through both the isolated arithmetic and real player methods. Additional cases run original model roots and actual triangle floor geometry, preserve event latches through no-gravity updates, exercise failed/skipped body queries, and verify reset and `SceneEvents` replay boundaries. Delayed controls use `AnimsWithDelay` on the **source** motion, and the new integration tests cover source/target disagreement, both Z conventions, filtered opposite/Look controls, and ordinary/dead/vehicle quarter paths. See `native-player-direction-delay.md` for its separate 283-case original execution proof.

The focused batch in `evidence/native/player-jump-input-focused-tests.txt` passes 108 tests. Existing forward/backward/strafe traces and both tap/held jump position-and-frame replays remain unchanged. The transient ceiling test now explicitly seeds an already-held jump when beginning midway through `jmp2`; entering that animation with no native input history would otherwise correctly reject a fresh airborne press. Initial failed integration-test reports remain alongside the final report; their assertions were corrected to distinguish input admission from authored graph capability and signed zero in geometry.

Full production build/browser validation belongs to the parent batch. This source proof does not claim physical-device validation or completion of the campaign.
