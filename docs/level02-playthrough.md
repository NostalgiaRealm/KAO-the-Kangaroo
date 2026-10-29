# Earned Level 2 route and persistence

The normal Level 2 route completed in the isolated production snapshot `index-Sz0-0Ekm.js`. The result unlocked Level 3 and retained93 coins,0 gloves and3 lives. The successful attempt collected43 of the level's60 coins, took one 20-point hit, and finished with80 health. It used keyboard movement, jumps, ordinary punches, the in-game checkpoint action, and visible menu buttons. Read-only telemetry guided those inputs; no player position, health, clock, collected items or unlock state was injected.

The starting campaign came from the genuinely earned Level 1 completion in `index-DSwgMJJq.js`, explicitly migrated to the isolated browser profile. This is a continuation of earned progress, not a new native campaign run. A named save of that baseline was created through the normal map menu. Earlier attempts learned the jumps and exposed the missing abyss-recovery counter. The final successful attempt began through ordinary **Back to map → Start LEVEL.02**, which restored the saved entry inventory. All failed attempts remain in the evidence; the successful-attempt boundary is recorded in [`earned-level02-completion-summary.json`](../evidence/browser/earned-level02-completion-summary.json).

The route crossed the opening stairs, stump chains, both wooden bridges and the higher islands. Kao defeated the flea and pig with the regular punch control and placed a checkpoint near the upper island's center. The cave route crossed authored camera zones, triggered the first gate, stepped into the button zone, and crossed the three platforms raised by the script's delayed actions. Standing on the moving button carried Kao vertically. The final `vNext` zone produced the ordinary world map with exactly three campaign entries unlocked.

The result was saved through **Menu → Save game → Slot 2**. The browser was then closed and its existing profile reopened. Both **Continue** and **Load game → Slot 2** restored the same Level 3 selection,93 coins and3 lives. The original-format save parser verifies its checksum and43 collected main-level coins. The reload verifier reported no JavaScript or HTTP errors.

| Evidence | Scope |
|---|---|
| [`earned-level02-completion-summary.json`](../evidence/browser/earned-level02-completion-summary.json) | Authoritative build hash, successful-attempt boundary, counts and limits |
| [`earned-level02-course2.json`](../evidence/browser/earned-level02-course2.json) | Trusted input events, commands, read-only samples, earlier retry, successful route and final storage |
| [`earned-level02-completed-storage.json`](../evidence/browser/earned-level02-completed-storage.json) | Actual earned current/named save records |
| [`earned-level02-reload.json`](../evidence/browser/earned-level02-reload.json) | Existing-profile Continue and named-slot reload assertions |
| [`raised platforms`](../evidence/browser/earned-level02-course2-raised-final-bridges.png) | Final script-controlled bridge platforms and opened exit |
| [`completed map`](../evidence/browser/earned-level02-course2-completed-world-map.png) | Level 3 selection and earned inventory |
| [`native fall comparison`](../evidence/reference/level02-fall-comparison.json) | Separate 32-bit original/browser observations of the discovered first-stump recovery defect and correction |

The compact route notes in [`tools/routes/level02-course.json`](../tools/routes/level02-course.json) are input guidance, not a deterministic replay: animation blending, input polling, enemy position and collision can change the exact approach. [`tools/drive_playthrough.py`](../tools/drive_playthrough.py) stops and requests the ordinary pause menu after a detected fall. [`tools/verify_earned_level02.mjs`](../tools/verify_earned_level02.mjs) reopens the retained earned profile and verifies its result without rewriting storage.

Optional branches, 17 remaining coins, 2 gloves and `bonus.02` were not completed. This is one full browser main-stage route on the identified build, not a full native Level 2 comparison, complete campaign or boss-victory claim. The earlier first-stump failure and source-backed correction are described in [`reference-environment.md`](reference-environment.md).
