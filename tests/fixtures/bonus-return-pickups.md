# Prepared browser regression: conditional bonus-return pickups

Status: source fixture review and focused browser verification on DAkDqJGT.
Original failed reports are retained; revised diagonal-spawn results are
recorded below. No live campaign access or product modification by this test.

Run against a build containing the conditional restore, in a separate test
browser. The coordinator authorized this isolated run with the earned campaign
paused; the test neither continues it nor requires its completion:

```sh
npx playwright test tests/browser/bonus-return-pickups.spec.js --workers=1
```

This runs only the two new cases. The existing Playwright configuration starts
its own4173 preview server against the already-built dist. Do not use
`npm run test:browser`, which also rebuilds and selects the broader suite.
The test never accesses the owned4179 run or its9229 inspector. Its CDP session
belongs to the new Playwright page only.

Startup waits for both AVIs to finish naturally, then uses Escape only in the
in-engine intro. The return check waits for the125-tick opening mask and fade
to finish before ordinary Pause, matching the production pause admission gate.

## Fixture and assertions

Both cases use the established Level1 portal support-activation response
fixture, with spawn [-1390,6.514678955078125,3038], yaw24576, on the same
original platform. They change existing pickup slot0 to health50, preserving
the item count, and position it28 units east of the hero and32 units above
the floor. A one-item visibility
zone hides it until tick320, when original script commands hurt the hero65
and reveal the item. The production quarter-step pickup raises health35→85.
The original bonus entrance remains disabled until tick640, allowing a normal
UI pause and read-only inspection of the consumed pickup before leaving.

Bonus01 uses an authored floor point X430, Z−2303.161865, just outside its
original exit boundary X464.632111, with yaw49152. Its original running scripts
are untouched. This shortened approach is deliberately an integration fixture,
not an earned route or proof of the full original Bonus01 geography.

- Death-free: native scripted damage50 at bonus tick320 lowers85→35. Trusted
  forward is held toward the original return zone; native hurt root motion
  can also contribute to this short departure. On parent return, the pickup
  must still be inactive/collected, and health35 must carry back.
- Committed retry: native scripted damage200 at bonus tick320 kills the hero.
  The test requires the production tick0 `retryDispatch`, health100, and one
  life spent, with the parent archive retained. Trusted forward input then
  returns before tick320 can trigger another fixture death. Parent pickup
  must be active again, still marked collected by the bitmap reapplication.

The restored parent pose is more than30 X units from the relocated item, so
it cannot immediately recollect the respawn before inspection. This distance
is asserted. Both cases check no Current/settings storage change between the
pre-entry pause and returned parent pause, no unsupported systems, no runtime
errors or failed asset requests. The retry variant does not use a fake retry
flag, direct lifecycle call, health write, clock step or runtime item edit.

Read-only closure inspection follows the existing checkpoint-texture test:
get the current scene through CDP scope inspection, then copy pickup/getter
state. All writes are confined to intercepted asset responses before scene
construction, test-owned observation logs, ordinary UI input and evidence.

Each run writes a uniquely named JSON report under `evidence/browser`, attaches
it to the test, records source/fixture response hashes and the actual served
bundle hash, and retains a screenshot in the Playwright output directory.
Failures retain logs too. The tests are expected to fail the death-free case
against D7's unconditional old restore, and to fail the retry case if the
integration incorrectly always preserves the archived inactive item.

## Checks already performed

- Syntax of the new browser test and fixture module.
- Fixture copies leave original parsed assets unchanged.
- Parent pickup count is unchanged and the visibility zone is unique.
- Both altered initialization scripts parse without diagnostics.
- Bonus running scripts are byte-identical to the source response; spawn is
  less than35 units outside the original return boundary.
- Static triangle query found supporting floorY−155.933672 at the fixture
  bonus point; the prepared spawn uses its float32 value.

## First browser failure and fixture correction

The original DAkDqJGT run failed both cases before bonus entry. Failure evidence
is retained in `.local/test-results/DAkDqJGT-bonus-return/` and the corresponding
unique JSON reports. At tick320, scripted damage correctly selected `fallfrnt`.
Its roughly90-unit original root displacement carried the old fixture spawn
south off the small portal platform before activation640; falling retries
repeated the fixture. This was not a demonstrated bonus-return product defect.

The corrected fixture changes spawn/yaw to traverse the platform diagonally
while the damage animation settles. Static queries confirmed original floor
owner984 along [-1390,3038] → [-1454,2974], height6.514678955078125. The original
portal bounds, collision mesh, damage animation and timing are unchanged.
Moving the health pickup28 units east also keeps it clear of the eventual
restored portal-center pose. The actual browser test still asserts this gap.

The corrected fixture passed **2/2** browser cases against unchanged bundle
`index-DAkDqJGT.js` (SHA-256
`69303cab0dd2c26770f4580d5f4cafa3aa0cdaf0bfd4bb14e050ac9baf4859e3`).
Death-free return: health35, lives3, parent healing inactive and collected.
Committed retry: observed production retry tick0, lives3→2, return health100,
parent healing active and collected. Both returned at parent tick923, retained
identical durable storage and had no runtime errors or failed asset requests.

The revised Playwright report is retained at
`evidence/browser/bonus-return-pickups-DAkDqJGT-diagonal-results.json`.
`evidence/browser/bonus-return-pickups-DAkDqJGT-validation.json` lists the exact
successful and failed case evidence, screenshots, fixture/source hashes and
scope. These are isolated integration cases, not completion of an earned route.
No further test runs or product edits were needed.

