# Completion records and terminal stages

`tools/capture_owned_completion.mjs` reads the owned page and exports actual
world-map state, current native save and an identical ordinary named save. It
does not write the game, select a level, save a slot, or drive input. Its four
existing arguments remain owner label, new receipt label, named slot1–9 and
completed stage1–31. Complete the exit and ordinary save UI before capture.

The new pure `tools/completion_contract.mjs` validates **map/save consistency**.
It verifies inventory, unlocks, selected stage and uncheated status. Source
authority is `src/game/native-save.js:completeNativeLevel` (native `004b18e0`),
`src/game/campaign.js:finishScene/finishOutro/_commitCompletion`, and the shipped
`public/assets/progression.json`. This is not a new progression rule.

| Completed stage | Accepted selected index / map scene |
|---|---|
|1–29 ordinary first-progress boundary|stage number, preserving the existing contract|
|30 Boss5, EXTRA locked|29 / `boss.05`|
|30 Boss5, EXTRA unlocked|30 / `extra`|
|31 EXTRA|30 / `extra`, unlocked|

Both terminal cases require all30 regular stages unlocked. There is no index31
successor. Boss5's exit first marks `awaitingOutro`; completion commits only
when `finishOutro()` opens the map. Captures in `intro`, loading, gameplay or
pause reject. Current/named saves must be byte-identical. The receipt now adds
`completionContract`, whose scope explicitly states the evidence limit.

**A consistent world map does not prove completion.** The native save has no
Boss5-defeated, EXTRA-completed or four-shot-playback bit. Back to Map, a
manually selected unlocked level, or an early permitted film skip can produce
the same durable shape. The historical receipt `scope` string is retained for
`earned_boundary.mjs` compatibility; it describes the operator's intended
capture procedure, not an assertion independently proved by this validator.
Retain the actual owned input/transition journal and ending captures separately.
No terminal earned run or outro verification was performed for this change.

## Optional supplemental trace index

A fifth positional argument can identify a JSON observation index. It is
checked before reading the browser, embedded in the receipt, and hashed.
Each referenced file is hashed; paths must resolve beneath `evidence/browser`.
The fixed schema deliberately does not accept a Boolean as proof of a natural
ending. Required fields are:

- `schema`: `kao-completion-observation-index-v1`.
- `owner`: the same owned harness label.
- `completedStage`: the same stage number.
- `scope`: `Supplemental read-only observations; not standalone completion proof.`
- `artifacts`: nonempty list of `{path, sha256, description}`. Describe what each
  actual journal, screenshot, clip or read-only transition capture establishes
  and what it misses. Hashes are lower-case SHA-256; duplicate paths reject.

Example command shape, **not an executed terminal capture**:

```sh
node tools/capture_owned_completion.mjs earned-boss05 earned-boss05-completed 2 30 evidence/browser/earned-boss05-observation-index.json
```

Before the final fight, prepare recording of the earned boss entry, actual
defeat/exit transition, all four outro shots in sequence, their final timing,
absence of skip input, map transition and ordinary named-save operation. The
current sparse `interactive_playthrough` samples alone do not establish every
shot's natural final frame. Extend read-only recording against the actual
available hooks at that boundary; do not manufacture an observation index now.
For EXTRA, retain actual unlocked entry, vehicle traversal and original exit.

## Early EXTRA and revisits

EXTRA requires Normal/Hard (not Easy), no cheat, all30 regular entries unlocked,
and each entry's configured coin total satisfied. Defeating Boss5 is not itself
part of that predicate. Level29 completion can therefore unlock and select
EXTRA before the Boss5 fight. The ordinary1–29 capture contract intentionally
still rejects this nonsequential selection; extend it using the actual observed
boundary when encountered rather than quietly treating EXTRA as Boss5.

`readEarnedBoundary` expects the *selected* next stage's index. It is not an
all-purpose proof of which stage was completed. The interactive startup also
expects unlocked-count equal to selected stage number, which is unsuitable for
some revisits or an already-unlocked EXTRA followed by Boss5. Those exceptional
starts need a reviewed explicit navigation contract using the unchanged earned
profile and ordinary map input. No save fabrication is necessary or allowed.

Focused validation: `node --test tests/completion-contract.test.js` passes six
pure tests covering ordinary stages, both terminal selections, locked/mismatched
states, premature outro, early EXTRA rejection and supplemental index guards.
`node --check tools/capture_owned_completion.mjs` passes. No browser, build,
native launch, live receipt or campaign storage change was made.
