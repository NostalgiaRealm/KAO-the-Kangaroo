# Historical Level11 work stop and integrated corrections

This records the earlier pause19492/DAk closure. It was superseded by a resumed campaign and then the latest user-requested stop at23783. Current preservation and remaining non-campaign work are in `PLAN.md`, `level11-playthrough.md` and `verification-without-campaign.md`. The historical evidence below is unchanged.

The latest user instruction supersedes the continuous-playthrough request:
stop the current level playthrough, finish fixing encountered issues, and
let every subagent complete and integrate its work, including previously
interrupted integrations. This document records that closure; it is not a
claim that Level11 or the full port is verified.

## Preserved earned run

`earned-level11-course2-latest` remains on D7-wt8RR at
http://127.0.0.1:4179/, paused through the ordinary Pause action at tick19492.
Position is[8008.484375,-357.7536926269531,-1781.8870849609375], yaw33433,
50health,587coins,2reserve lives,0carried checkpoints and no fall/death state.
All input is released and the active command is cleared. The middle checkpoint
pickup has not been collected; the real placed checkpoint remains2472.

The run has completed the full Bonus11 snowboard course and normal return,
with11/100bonus coins. It then reached the second ice and middle enemy area.
Damage, health recovery, earlier natural death/retry and failed predictions
remain recorded. See [the playthrough record](level11-playthrough.md).

Current and Slot1 still contain the1296-byte completed Level10 boundary,
SHA256 `27f6b518c097b6b88664cf3ca51ade0965449239c81108f860755a804159c357`:
544coins,0reserve lives and11unlocks. Current Level11 gains are live only.
Do not refresh or close this paused browser to adopt another build. No
fabricated save, injected inventory or transferred checkpoint was used.

The independent read-only closure check confirms identical tick, player state,
lifecycle and every saved-slot hash, with no held keys, active command, pending
systems, missing models, unsupported events, browser errors or asset failures.
Evidence: `evidence/browser/level11-user-stop-preservation.json`. Naturally
retained geometry/texture counts are837/89; these counts alone are not a
resource-leak test.

## Product corrections

DAkDqJGT contains two source-backed fixes relative to D7:

- Bonus returns now preserve the archived parent pickup state when no bonus
  retry occurred. A committed bonus retry enables the original collected-state
  respawn rules. All22 original item outcomes match;23 campaign/return and12
  adjacent lifecycle/transition checks pass. See
  [the original return semantics](bonus11-return-semantics.md).
- Moving-platform translation now uses the original intermediate precision
  and Hermite accumulation order. All486 sampled positions across17Level11
  stones and11Level12lifts/boats match the original executable. Fourteen
  focused motion, collision and checkpoint-suspension checks pass. This does
  not establish complete boat/platform traversal or collision-mesh precision.
  See [the native arithmetic evidence](native-level12-motion-sampler.md).

Only five product files changed: `src/game/campaign.js`,
`src/game/lifecycle.js`, `src/game/pickups.js`, `src/main.js` and
`src/object-motion.js`. The build succeeds and both isolated bonus-return
browser cases pass on it, including real retry/life loss, conditional pickup
restoration, unchanged storage and zero browser/asset errors. The initial
fixture's off-platform knockback failures are retained and explained; its
revised spawn/heading stays on original geometry. These are controlled
fixtures, not campaign progress. The final source/runtime archive is recorded
in [validation](validation.md). No broad suite, full-scene sweep or device
matrix was repeated.

## Investigation and tool scope

The route observer now detects damage after healing and during final pause,
and supports an explicit health floor while retaining fall/death guards.
Three targeted checks pass. Capture helpers refuse overwriting existing
observations; one earlier naming collision and its exact historical data
loss are recorded in `evidence/browser/level11-capture-name-collision.json`.

The completed snowball investigation reproduces all four observed animated
collision bounds exactly. It confirms that `kula4` is the authored20-damage
hazard sweeping the post-snowman corridor. It does not identify the owner of
an individual historical hit or prove the earlier timing prediction safe.
No product defect was found or hazard weakened. The read-only diagnostic and
its four geometry/phase invariants pass; see
[the completed investigation](level11-middle-snowball-diagnostic.md).

Future earned startup can verify a recorded completion receipt and existing
profile through ordinary Continue. Reader acceptance/rejection and syntax
checks pass; future-stage browser startup is unexercised. Boss2 and Level12
preparation remain hypothetical or source-only work, not earned progress.

The previously interrupted generic push-planning integration is now wired
into a shared ordinary-scene engine behind the explicit experimental option.
It restores push geometry, previous transforms, scratch classifications and
owner flags, with the original single probe/commit order. The combined frozen
D7 fixture matches153consecutive full component snapshots after an active-push
split, including scene events, enemies, camera, particles and effects. Nine
focused checks include acquisition/release, missing-owner/direction rejection,
the default refusal path and damage after healing. Earlier isolated mechanics
checks cover blocked rollback, pain/activation release and support carry.
See `tools/campaign_push_context.md` for reproduction and retained evidence.

The default planner still refuses active pushes. Experimental use is limited
to the explicitly admitted D7 runtime; the newer product build is not silently
added to that allowlist. Audio continuity, actual paused-browser push replay
and earned Level12 traversal remain unvalidated. No campaign input was used
to finish this integration.

The original32-bit-color Level11 entry accepted the exact earned save and
matched player pose, direction and inventory; camera-position residual was
below0.00002world units. This was a bounded entry comparison, not a full native
course or audiovisual parity check. Cleanup restored cloned reference files
and left all21protected originals unchanged. See
[the native reference record](level11-native-reference.md).

The remaining Level11 course, durable completion, later levels, optional
collection, full original-game comparison and untested devices remain open.
Any future continuation needs a new user instruction; this closure does not
resume the paused campaign.

All three finishing agent tasks completed: the bounded hazard investigation,
the focused bonus-return browser check, and the previously interrupted generic
push integration. Their changes are integrated in the shared workspace.
The exact updated source/runtime archive and copied-file hashes are indexed
in `evidence/browser/DAkDqJGT-validation-index.json`; validation scope is
`evidence/browser/DAkDqJGT-validation-scope.txt`.
