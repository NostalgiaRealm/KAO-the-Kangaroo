# Bounded Boss2 observation and input tool

Prepared2026-10-26 for the upcoming earned Boss2 entry. No Boss2 browser or
Wine runtime was opened or controlled while preparing this tool. The earlier
seed1 full-fight study remains hypothetical. Actual full-fight, failure/retry,
original-game comparison, exit and durable save verification remain pending.

`tools/campaign_boss02_attempt.mjs` fills the missing transport layer between
the existing native-checked observation/pure key candidate and the owned
campaign browser. It offers an explicit read-only observation mode and an
explicit attempt that stops after one newly accepted hit. It cannot create a
browser, load a save, alter a player/boss field or inject a snapshot.

## Entry and usage

First reach Boss2 through the actual Level12 exit and save boundary. Retain the
earned completion receipt and existing profile. Enter Boss2 on the exact
reviewed build through the ordinary menu, wait for entry suspension to finish,
and pause. Refresh its existing inspector handle:

```sh
node tools/capture_owned_scene_handle.mjs "$KAO_RUN_LABEL" boss.02
node tools/campaign_boss02_attempt.mjs "$KAO_RUN_LABEL" index-CcNev4b6.js entry --observe
```

`KAO_RUN_LABEL` is the actual owner label already used by
`interactive_playthrough.mjs`, not a newly created profile or save. The new
helper checks that label against the owned Node process arguments, selects
the named interactive harness rather than the first inspector target, requires
the exact4179 origin and a matching Boss2 handle, and rejects an active harness
command or held keys. It checks the reviewed index and all184 archived/current
product sources, then hashes the served bundle and scene while the game stays
paused. The observation must leave the public tick/state unchanged.

After reviewing the detached entry observation and ordinary movement on the
central floor, an explicit bounded candidate attempt is:

```sh
node tools/campaign_boss02_attempt.mjs "$KAO_RUN_LABEL" index-CcNev4b6.js hit1-attempt1 --one-hit
```

Every tag must be unique. The tool refuses an existing evidence filename. The
same command works from a later accepted-hit boundary by observing the actual
current hit count; it never writes or supplies the desired count. Inspect the
paused result after every attempt. A retry or changed scene invalidates the
old scene handle and requires a fresh capture. Do not run it concurrently with
the harness command-file driver, another route driver or native input testing.

## Guard and evidence scope

The candidate uses the existing quick-turn/retreat/early-punch policy. Its
distances remain empirical choices from the old seeded study. New guards stop
on damage, death/fall or life changes; checkpoint/lifecycle changes; pending or
unsupported systems; missing observations; tick rewind or an observation gap
over32ticks; unexpected hit counts/phases; or loss of the conservative grounded
central deck. Both the current position and proposed target must stay within
the inset static floor survey, X7155..7995/Z155..995. Actual grounded owner must
be33884,35582 or36948 with normalY at least.98. This does not prove a swept path
through moving ice or a future enemy attack.

The driver requires unchanged default keyboard bindings and sends only
ordinary forward/back/turn/quick-turn/punch keys. It reads the latest integer
motion bounds into detached values and calls the previously native-checked
melee predicate. No live floor query is issued because those queries mutate
collision scratch. It observes every16ms, with logical tick gaps checked
independently, and has bounds of3000ticks and45seconds.

On the first newly accepted hit it releases every controlled key, pauses
through the ordinary UI and rechecks the post-release boundary. The last hit
also pauses: the owner must separately resume/observe the death animation,
celebration, original exit dispatch, world map and ordinary saved completion.
`campaignCompletionVerified` always remains false here. If the outer caller
loses its inspector reply, the inner owned process still retains its own wall
deadline and cleanup. Its report is also available as the Node-only
`__referenceBoss02Attempt` global; no game global is changed.

Four lightweight tests in `tests/boss02-earned-guard.test.js` passed during
preparation, covering the one-hit stop, missing/unsafe observations, support
and target boundaries, entry suspension and nonmutating detached capture.
The tool syntax check passed. Those checks do not establish that a real fight
or the new browser transport has run successfully.

Related evidence and strategy: `boss02-earned-strategy.md`,
`native-boss2-validation.md`, `tools/observe_boss02.mjs` and
`tools/observed_boss02_candidate.mjs`.
