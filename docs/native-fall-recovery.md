# Abyss and underwater recovery

The earned Level2 route exposed a missing browser implementation: after
leaving the first stepping-stump platform, Kao fell indefinitely with full
health. This is a port defect, not a correction to the original game.

`0045f4b0` maintains the independent unsigned counter `00578d84` on the
four-tick boundary. A missing floor does not itself kill Kao. The function
scans all three original object arrays, including invisible/noncollidable
objects, excluding the attached vehicle. A possible support object has
`minY < heroY` and an XZ box overlapping the hero's ±600-unit range. If none
exists, the counter increases by4. Finding a possible support object leaves
the counter unchanged, unless the sea test also requests an increment.

`004a09f0` returns a sea height only when the authored sea and runtime sea are
enabled and the player is below `sea.point1.y`. The height is that authored Y
plus10 times the original sine-table value indexed by `(tick*25)&8191`.
With a floor, being more than96 units below that wave increases the counter
by4; otherwise it resets to0. Without a floor but with possible nearby
support, the corresponding strict threshold is32. No-gravity animations and
the three intervening physics ticks leave the counter unchanged.

`004485b0` begins the fall fade at counter126..134. With remaining lives the
fade is black over125 logical ticks (one second); the zero-life path uses a
white500-tick fade plus the game-over model mask. A counter greater than500
enters the retry/game-over branch only after the corresponding fade or mask
is inactive. The ordinary falling retry's125-tick fade finishes before that
counter threshold; the zero-life mask lasts longer. See
[native-transition-mask.md](native-transition-mask.md) for original execution
fixtures and the explicit display-independent completion policy.
Health is unchanged. Retry uses the same initial-world reset and checkpoint
archive reconstruction as ordinary death. `00460600` resets the counter.
`0046d050/00426eb0` keep the camera endpoint while the counter is positive;
target composition and smoothing continue.

## Evidence

- `tools/native/emulate_fall_recovery.py` executes original45f4b0 through
 45f9e3, including all three object-array scans and the actual4a09f0 sea
 query. The floor query is controlled. All73 cases match exactly at PC24,
 covering boundary inclusion, attached-object exclusion, phase gating,
 previous counters, sea depth and wave phase.
- The live32bpp reference entered Level2 from the unchanged earned Level1
 save and used trusted controls to reach and leave the same platform.
 Health stayed100. Observed counter4 at tick11477/y−883.56,128 at
11602/y−4308.56,496 at11968/y−32307.54, then504 and checkpoint recovery.
 Lives changed3→2. See `evidence/reference/level02-fall-drop.json` and
 `level02-fall-recovery.json`.
- The live240-object bounds capture agrees with the port's240 authored
 owners. The deepest nearby support at the gap is `detach3`, whose minimum
 Y is−845.3935546875. No invented global kill plane is used.
- Integration tests verify recovery while health remains positive, one-life
 consumption, collected inventory retention and the separate camera gate.
 The updated earned browser route is tracked separately from these fixtures.
- The earned browser route on index-Sz0-0Ekm.js now repeats the checkpoint
 fall successfully. Checkpoint7404 is restored with the first observed tick7405,
 enter frame4, health100 and lives3→2;57 collected coins remain. The captured
 fall counter includes8 at tick9601/y−929.26 and132 at9726/y−4429.26. This
 confirms recovery in the live route; it does not claim identical input timing
 or trajectory to the separately controlled Wine run.

The source's sentinel floor height−65536 and other specialized water/angel
presentation branches are not established by this counter fixture. This
result does not certify every vehicle course or underwater interaction.
