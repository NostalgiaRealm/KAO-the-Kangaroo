# Level11 middle snowball diagnostic

Completed after the user stopped the playthrough. No browser, Wine, live input,
save modification, or additional route execution was used for this diagnostic.

## Confirmed geometry and damage

The four authored `kula1`–`kula4` proxy placements in the archived D7
`scenes/level.11.json` use model `KULA-2_3`, flags 69647, and damage 20.
The shipped prepared model has 121 motion frames. D7 `SceneEvents.update`
advances these actors each fourth unsuspended simulation tick and `render`
samples quarter frames, giving a 484-tick ordinary unsuspended cycle.

Native contact callback `evidence/native/pseudocode/00469ed0.c` reads an object's
damage at owner+0x80 and calls `00463690`; the surface fallback is 0x14 damage.
D7 `src/game/player-contacts.js` likewise obtains the authored owner damage.
The model's placement origin is not its animated collision bounds.

The bounded tool `tools/plan_level11_snowball_sweep.mjs` runs through the frozen
source runner, applies the exact model animation, proxy rotation and scale,
and reconstructs collision vertices with `NativeProxyCollision`. It samples
all 484 quarter-frame poses of each of the four objects. Its focused invariant
checks reproduce all six captured collision-bound values of each object
exactly (maximum error 0) at the actual paused observation tick 16650.
The last simulated pose is frame 77.25: actor frame 77 plus tick 16649's
quarter fraction. The same bounds also occur at frame 42.75, so bounds alone
must not be used to infer animation phase.

The full-cycle bounds of `kula4` (sourceOffset 346924) are:

| Axis | Minimum | Maximum |
| --- | ---: | ---: |
| X | 6703.849 | 7075.942 |
| Y | -431.002 | 129.896 |
| Z | -1675.763 | -759.756 |

This is the moving damaging object crossing the post-snowman corridor toward
the health pickup at X7152/Z-1140. The initially suspected `kula3` instead
sweeps X5911.090–6590.351, to the west. Both retain their authored damage;
this diagnostic provides no reason to remove or weaken either hazard.

## Evidence and limits

- Input: `evidence/browser/level11-course2-latest-middle16650-state.json` and
  the matching `-context.json` (paused health40/coins581/lives2).
- Final result: `evidence/browser/level11-middle16650-snowball-sweep-validated.json`.
- Frozen provenance: `evidence/browser/frozen-planner-D7-wt8RR-plan_level11_snowball_sweep-ede2428b.json`.
- The initial `level11-middle16650-snowball-sweep.json` is retained; the final
  result adds the explicit captured actor/last-simulation phase invariant.

The sweep establishes geometry and its authored damage, not a historical
triangle/player contact. A bounding-box overlap does not prove the source of
an individual hit. No per-hit source-offset trace was captured in this
diagnostic. The live southern route incurred a hit despite an earlier
detached prediction; its prediction must remain scoped as a candidate, not
live safety proof. The later ordinary health recovery succeeded, but this
does not retroactively validate that earlier timing prediction.

No product defect was established, and no product source was changed. The
only added implementation is the read-only diagnostic tool; checks were
limited to its frozen-source execution and its four geometry/phase
invariants. No further campaign work is proposed or performed here.
