# Non-full-campaign UI, input, settings and persistence ledger

Scope2026-10-25: the user stopped campaign traversal and requested remaining
original-prompt verification without requiring every level's completion. The
D7 earned pause at tick23783 is preserved by root; this audit did not connect
to it. The initial source audit performed no browser, model, test suite or product edit.
The subsequent bounded browser checks below used a fresh isolated profile; no
product source was changed.
Film/intro and representative runtime/timing/resource checks are coordinated
separately; do not duplicate those owners' runs.

## Source identity and evidence boundary

Current built document identifies `index-ooNM-ht5.js`. Read-only comparison of
all183 `src/` records against the DAkDqJGT archive finds only the reviewed
`src/game/collision.js` carry cutoff change. Main UI, original menu helper/CSS,
input/settings/storage, campaign/native-save modules and `index.html` all match
DAk byte-for-byte. Exact hashes, runtime bundle hash and comparison-index hash
are in `evidence/browser/noncampaign-ui-source-audit-ooNM-ht5.json`.

This retains relevant earlier evidence without pretending it ran on ooNM.
The new archive/build verification belongs to root. A collision-only product
change does not justify replaying every unchanged UI test or every stage.
Historical runtime failures and fixture limitations remain part of the record.

## Initial audit: requirement / evidence / bounded gap

| Original prompt requirement | Existing evidence | Remaining representative gap / decision |
|---|---|---|
|Original startup, menus, loading, pause, ending|`startup-menu-loading.md`; native32 menu captures; `frontend-menus.spec.js`; retained frontend report identifies of-cUQJ6, no page/asset errors|Film agent owns current startup/film checks. Original menu integrated flow can be reused once if not included there. No earned final boss/outro claim is needed for this revised scope; distinguish direct ending fixture from progression.|
|Keyboard actions and pointer menus, visible configurable bindings|`input-coverage.md`, source all-action inventory, focused input tests; original Controls test covers bind, delete/unbind and restore Space|Original native-page controller interaction and actual restart persistence of a changed original binding are not established by the older modern-settings controller check.|
|Gamepad menus/actions, deadzones and disconnect|CPU deadzone/disconnect/multi-source tests; virtual-pad held Start and modern Options browser tests, retained DSZTXMt6 reports|No physical controller claim. A small virtual-pad native Options/Controls/save-slot flow would cover the new DOM/navigation path; add disconnect during held movement in that same isolated test only if needed.|
|Simultaneous touch, cancellation, orientation, camera/checkpoint/special actions|14 gameplay touch actions +Pause; CPU mappings; CDP forward+jump and controlled orientation cancellation, DSZTXMt6|All buttons mapped does not prove every action on real phone hardware. Do not replay whole scene/vehicle matrix. Physical mobile Safari/Chrome remains unverified; selected viewport checks remain emulation.|
|Portrait/landscape, responsive readable controls/HUD/safe areas|Original Controls portrait44CSS-pixel row checks;390×844 touch layout; original loading4:3 fit in portrait/wide; boss HUD source/layout tests|Current UI hashes unchanged. Reuse one original-menu portrait screenshot/interaction from integrated flow if available; actual device safe-area behavior is not established by desktop viewport alone.|
|Auto/native DPR once; explicit base dimensions;25–200% scale; effective sizes; fallback|`tests/platform.test.js` DPR/scale/fallback arithmetic; historical Chromium1280×720 at25/100/200% and672×504 persisted controller setting|No current browser DPR2 Auto check or forced texture-limit UI fallback identified. A browser check can inspect actual effective dimensions; artificially capped GPU limit must be labeled a boundary fixture, not physical hardware.|
|Persistent audio/control/display settings|Browser settings reload tests, original gamma slider source/UI test; platform/source tests; unforced48k actual output report|Full process-close/reopen retaining changed original binding/brightness plus modern settings is a useful combined isolated check. Actual96k output and audible parity remain unverified; do not constrain sample rate or reduce full-color output.|
|New game, Current/named save, Continue and entry resets|`campaign.spec.js`; native-save/campaign source tests; multiple actual earned boundary restart records throughLevel10; original save/load preview integration|No repeat full campaign needed. Fresh New Game →Back to Map →named save →process-close/reopen →Continue/manual slot load is a representative unchanged-source flow. Preview must remain read-only.|
|Game over/retry and multiple progression points|Retained natural earned retries/game-over and checkpoint fixtures; recent bonus-return two-case integration|Do not deliberately exhaust the preserved zero-reserve campaign. Historical actual multi-point evidence remains scoped; no new level completion is required.|
|Visible save failures; preserve valid progress on failure|`BrowserStore` throws StorageFailure; campaign test proves failed commit leaves state pending without duplicate collection; main UI catches settings/named-save errors|No actual browser UI failure report found. A fresh isolated Storage.setItem failure fixture can check visible error, unchanged slot bytes and successful ordinary retry after removing the failure. No live-profile storage overrides.|
|Browser reload/restart and target environments|Historical Linux Chromium and Firefox158 isolated flows; earned reload/restart records|Firefox harness copies production runtime and uses isolated profile, but older helpers/timing need audit before use. Windows/macOS/Safari/Android/iOS and physical high-refresh remain explicit unavailable/unverified coverage, not inferred from Linux tests.|

## Initial proposed isolated checks (subsequently completed below)

The following was the initial plan. Items2–3 were combined in one targeted
standalone harness; item1 was not repeated.

1. **Current original UI baseline**, if not already covered by film agent:
   `tests/browser/frontend-menus.spec.js` is the freshest integrated helper.
   It waits for natural AVI completion, then uses native options/control rows,
   verifies keyboard rebinding/unbinding, gamma, portrait controls, difficulty
   focus, paused inventory, original save and read-only load preview. It also
   opens modern settings. Existing evidence filenames are fixed; preserve/copy
   them before a new run and write a build-specific results path.
2. **One new isolated persistence/failure scenario**: make a fresh profile,
   natural startup, change a native binding/brightness and modern resolution/
   audio, ordinary New Game/Back to Map/named Save. Record Current and named
   hashes. Close that owned browser process, reopen its isolated profile and
   verify settings, Continue and named Load. In the same isolated context,
   temporarily fail only the relevant Storage.setItem calls to verify visible
   native-save and settings errors without changing old slot bytes; remove the
   fixture and retry through ordinary UI. This requires a small focused harness;
   existing `campaign.spec.js` alone does not close/reopen a browser process.
3. **One new virtual-pad native-page scenario**: navigate native Options and
   volume/brightness rows, enter/leave Controls, navigate save/load slots and
   cancel without selection writes. Retain held Start suppression and one
   disconnect/release observation. Modern-options pad tests alone do not cover
   this original-menu hierarchy. Treat supplied Gamepad API data as a fixture.

Use an owned fresh profile and unoccupied isolated port after the lease is released; never attach
to4179 or the earned profile. Direct Playwright invocation avoids the package
`test:browser` script's rebuild. Pin the served ooNM bundle and preserve report
paths/fixtures. The current Playwright config starts its own preview and refuses
server reuse, so do not start it while the other agent owns4173.

## Harness caveats and stale wording corrected

- Older `platform.spec.js`, `campaign.spec.js` and `input-devices.spec.js` menu
  helpers still press Escape during both AVIs and assume older modal/pause
  timing. AVI Escape is currently ignored; incidental waiting is not skip
  evidence. Audit selectors and wait for settled mask/fade before reusing their
  later steps. Do not launch their whole batch blindly.
- `intentional-differences.md` previously listed AVI skipping as an open gap;
  it now marks that as corrected historical behavior with source/evidence links.
- `input-coverage.md`'s7Ff1pqH5 "final build" wording now explicitly refers to
  its historical checkpoint. Later retained input reports identify DSZTXMt6;
  neither is relabeled as ooNM or physical-device coverage.
- The old full-campaign preparation document is marked superseded. Its route
  ordering and EXTRA deficits are historical planning, not this task's finish
  criteria or permission to advance the stopped game.


## Completed focused Chromium check: frozen ooNM

`tools/validate_noncampaign_ui.mjs` ran once on port4186 and a unique isolated
persistent profile. All7 checks passed, with zero page errors and missing
resources. No broad frontend suite, build, runtime-state assignment or earned
campaign access occurred. The exact bundle SHA is
`44f935ebfe57028b9200fd15ff3a76f0ca4adc2ec28f5a9beb9c26e0dc832714`.

Evidence directory:
`evidence/browser/noncampaign-ui-ooNM-ht5-a19b8bca-b50a-449a-8d30-175260f1c8e8/`.
`report.json` records checks, serialized settings, save hashes, both browser
contexts, the two injected failing Storage calls and cleanup. The exact executed
harness is retained as `harness-used.mjs`; screenshots are `native-options.png`,
`settings-failure.png`, `named-save-failure.png` and `load-preview.png`.

The passing checks cover:

- Virtual standard-pad navigation through original Options, Controls and slots;
  ordinary keyboard rebinding Jump toJ, native slider adjustments, held Start
  suppression and disconnect during held forward input.
- Selective `Storage.setItem` failures at settings and named-slot boundaries:
  visible errors, unchanged existing persisted bytes, dialog retained, then
  successful ordinary UI retry after removing the boundary failure.
- Full Playwright persistent-context close and relaunch of the same isolated
  profile. Settings (including brightness.4, JumpJ, master.73 and640×480 at150%)
  and exact Current/Slot1/Slot2 bytes survived. The effective render size was
  960×720 before and after. Continue and named Load restored the same map;
  preview/cancel left storage unchanged.

Evidence qualification: the initial `/proc` ownership scanner had an escaped
regular-expression error and returned an empty list even while the browser was
open. Its empty-after-close result is therefore not independent process-identity
proof. The actual awaited persistent-context close/relaunch and restored UI/bytes
remain passing observations. The scanner is corrected for future use and now
requires a nonempty pre-close process list; this small harness correction was
syntax-checked, not used to relabel or rerun the passing7 checks. No audible menu
or pause-audio parity, physical controller, phone, Safari or campaign-completion
claim follows from this run. Root separately owns the discovered pause-audio
comparison/correction and any subsequent build.

Reproduction (when the exact frozen ooNM bundle is intentionally available and
an isolated browser lease is free): `node tools/validate_noncampaign_ui.mjs`.
The harness refuses an occupied4186 port and creates unique evidence/profile
paths. It never rebuilds the product.


## Firefox preparation (historical; completed result below)

`tools/validate_firefox.mjs` now uses natural supplied-AVI completion, settled
original Options/Controls and native pause/slot selectors, and waits for playable
tick>=300 with mask/fade idle before Pause. It preserves the bounded historical
movement/checkpoint/map/save/reload flow and adds only native submenu coverage.
The harness copies production dist to its own site, requires an explicit frozen
`FIREFOX_EXPECTED_BUNDLE`, defaults to port4183, refuses an occupied port or an
existing evidence-tag prefix, and retains a unique isolated Firefox profile.
No runtime/game-state or storage fixture is used. Static syntax passes; runtime
execution waits for root's pause-audio correction, new bundle and browser lease.

Intended invocation after that release (replace the bundle/tag with the actual
frozen values):

```
FIREFOX_EXPECTED_BUNDLE=index-<approved>.js FIREFOX_TEST_TAG=firefox-<approved>-<unique> FIREFOX_HTTP_PORT=4183 node tools/validate_firefox.mjs
```

This is a focused Linux Firefox representative flow. It does not rerun the7
Chromium checks, a campaign route, or the browser test matrix.


## Ending transition preparation (historical; completed result below)

`tests/browser/outro.spec.js` retains its explicitly synthetic Normal campaign
and controlled boss.05 initialization response that appends the shipped
`vNext("")` command. It bypasses the fight, so it cannot establish earned victory
or completed campaign. All4 outro scripts/responses remain unchanged. The
updated helper allows both AVIs to finish naturally and skips only the separate
in-engine intro. It verifies exact4 source hashes independent of response-observer
callback order, all4 scene responses prepared before first-shot playback,
no loading surface between shots, authored shot order/tails/masks, unchanged save
until the final return, and the fixture's EXTRA/map/save commit.

Passive resource timing capacity is raised solely for response observation;
engine fields, clocks and film advance methods are never assigned/invoked.
The unique output directory records fixture scope, exact bundle and harness
hashes, report and screenshots. Historical `outro-playthrough.json` remains
untouched. Syntax checks passed; no ending browser case has run yet.

`tools/playwright.outro.config.mjs` selects only this case, with retries disabled,
a fresh test context and owned static server on4185; it performs no build and
refuses occupied server/output paths. Run after the approved build and lease:

```
OUTRO_EXPECTED_BUNDLE=index-<approved>.js OUTRO_TEST_TAG=outro-<approved>-<unique> npx playwright test --config tools/playwright.outro.config.mjs
```

Firefox on4183 and this ending case on4185 run sequentially under one lease;
neither connects to the stopped earned campaign.


## Completed corrected-build Firefox check

`firefox-xkOLjxtO-native-ui-20261025-validation.json` records a passing installed
Firefox158.0.1 run on exact bundle `index-xkOLjxtO.js`, SHA256
`77bb395ef603f03de315c3436860ac75bbd5bffcbdf38205ab7122896501cd1b`.
Its23 trusted-input actions covered natural AVIs, original Options/Controls
including default focus and visible Jump binding, Normal Level1 entry,
checkpoint placement and movement, native pause/map/save, reload/Continue,
manual named Load and re-entry reset. Zero console/page errors or failed network
requests were recorded. Actual output was48,000Hz, RGB8/8/8 and8-bit stencil.
The owned Firefox PID and server PID were both confirmed stopped. Screenshots
share the report prefix under `evidence/browser/`; isolated production snapshot
and profile locations are recorded in the report. No full campaign, physical
mobile or controller, pixel parity or audio parity inference is made.

The ending follow-up's first orchestration attempt,
`outro-xkOLjxtO-prepared-20261025-results.json`, stopped at0ms before case execution:
the output reuse guard was re-evaluated inside the Playwright worker after the
coordinator created its output directory. The guard now executes only in the
coordinator. The failed record remains; a fresh `outro-xkOLjxtO-prepared-v2-20261025`
tag is used for the actual bounded ending run. This was a harness configuration
failure, not an observed game defect.


## Completed corrected-build ending transition check

The actual bounded case passed1/1 against the same xkOLjxtO hash in
`evidence/browser/outro-xkOLjxtO-prepared-v2-20261025/report.json`; runner status is
`evidence/browser/outro-xkOLjxtO-prepared-v2-20261025-results.json`.
Observed shot intervals were0..2399,1..3199,1..799 and1..3839, matching all4 authored
tails within sampling resolution. All4 exact scene responses finished before
first-shot playback, there were no sampled loading frames between shots, and
natural playback took81.947seconds. Opening/final closing masks matched source;
Current stayed unchanged through the film, then the fixture committed EXTRA
unlock/map selection30 and native save level30. There were no page/console errors
or failed HTTP responses. Screenshot `committed-map.png` retains the resulting
map. The initial opening screenshot is intentionally captured during its source
mask; these are flow checks, not full pixel/audio synchronization parity.

The controlled Boss5 exit and supplied campaign remain synthetic. This proves
ending presentation and persistence integration only, not earned Boss5 victory,
a traversed full campaign or EXTRA gameplay. The old historical ending evidence
was not overwritten. Playwright exited0, and isolated ports4183/4185 were both
confirmed closed before releasing the lease to root. No product source edits or
additional campaign inputs occurred.
