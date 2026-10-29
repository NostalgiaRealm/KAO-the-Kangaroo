# Checkpoint retry: first render and next dispatch

Ordinary retry state7 differs from bonus-return state13. With a restored
checkpoint tick T greater than0, the original renders T without calling the
world dispatcher. It then advances the outer clock to T+1. A checkpoint at0,
or a retry without a checkpoint, takes the general tick-zero bootstrap: refresh
input, dispatch once at0, render0, then increment to1.

Ordinary fresh main/bonus entry creates a silent tick0 checkpoint even before
the player places a marker. Its retry therefore takes the checkpoint-load
branch, setting the last-load tick to0. Suspension starts at elapsed4;
it is inactive during the initial dispatch at0. The no-checkpoint case below is a
separate source fallback. See `native-level-entry.md` for14 original entry
traces and the post-`prog_ini` automatic archive API.

`tools/native/emulate_checkpoint_retry.py` executes20 cases from the original
EXE (SHA256 `cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`).
It runs `0044aad0`, `00443340`, `00448490`, `0041bc60`, `0046d2f0`, the actual
`00418140` archive reader, `00460600`, and dispatcher `004485b0`. Unrelated
subsystem, inventory/disk and device bodies are captured. Its controlled player
callback executes original `004695f0` and the unchanged counter-increment
instruction from `0046b664`; movement and animation-graph bodies are outside
this fixture. Results are in `evidence/native/checkpoint-retry-dispatch-emulated.json`.

## Verified order

The state7 branch temporarily saves the decremented lives count, tests the
original count, and reapplies the decrement when retrying. Infinite-lives mode
preserves the count. It clears pending state before the full reset and its
initialization script, unlike state13's guarded warmup. It then:

1. Runs `00443340`, including live player reset and health100.
2. When a checkpoint exists, runs `0041bc60`: restores T, archive payloads and
   player pose, invokes player reset a second time, and sets last-load time T.
3. Carries inventory, resets the plain fade, and opens the125-tick mask.
4. Calls `0045d2a0`, an audio-mode reset through DirectSound helper `00406b00`.
   This is not a keyboard-cache clear.
5. Refreshes input through `0044e140`.
6. Executes the generic world bootstrap only if restored T is0, then renders.
7. In the unpaused outer branch, increments T to T+1 after rendering.

Synthetic application-paused execution retains T instead of incrementing it.
Player-disabled tick0 still dispatches the world but does not refresh the
player snapshot. Mask/menu/player-enable variations do not add an extra
nonzero-T simulation step. The bounded callback sees the refreshed action
cache in tick0 bootstrap. It is not a native device or full input-graph test.

The preceding dying tick must also finish. A separate16-case original
`004485b0` fixture (`checkpoint-retry-arm-emulated.json`) observes the actual
write to `00557d38`: player → camera → state7 store → `00429330` → unsuspended
enemies `0040c800` → attachments `0043cb50` → quarter-only `00419840`. All tail
calls see pending7. Fade, mask, prior-transition, suspension and counter500
boundary cases exercise the guards. An immediate reset after player update
would incorrectly skip camera/AI and reset before those final side effects.

## Draw fields survive reset

Every byte in `00566028..0056607f` survives the executed full reset and archive
load. The fixture seeds a distinct88-byte pattern and verifies it unchanged
at first render for every nonzero-T case. The region contains:

| Address | Draw state |
| --- | --- |
| `00566028` | Local quarter phase |
| `0056602c..3c` | Body XYZ and packed angles |
| `00566040..54` | Source frame/motion, target frame/motion, blend progress/duration |
| `00566058..64` | Body alpha, reflection/head/eye flags, reflection Y, head offset, eye frame |
| `00566068..7e` | Angel frame, XYZ, angles and alpha |

Live phase resets to0, live entry keys to0/1, and live position becomes the
checkpoint pose. Those changes do not overwrite the preceding draw. Moreover,
`004695f0` only copies body pose/keys when body alpha is nonzero; phase and alpha
still update for an invisible body. Rendering uses live reset health for the
hurt-shell eligibility test, and live leave state for scale. Reset clears leave,
so scale is1; it is not part of the retained draw region.

## Runtime adapter

`NativePlayer.snapshotDraw` keeps the small completed body/angel presentation
record. Lifecycle retains it immediately before world reset. `retryPresentation`
returns a detached record; `visualState`, death-angel rendering and idle props
read that record until the next actual `player.update`. Physics and input use
the restored live state. The latch does not cause a simulation warmup.

`lifecycle.update({deferRetry:true})` runs after camera and only emits
`retry-pending`. The caller holds native state7 through the AI/attachment tail
and late request processing, then calls `commitRetry()` before the normalized
particle render pass. `vBonus` rejects state7; `vNext` may supersede it and must
call `cancelRetry()`. Inventory and collections are captured at commit, after
that tail. The default synchronous update is retained for isolated callers.

Respawn emits `{renderTick:T,nextTick:T+1,bootstrap:T===0}`. The outer loop
discards old accumulator catch-up, preserves physical held input, and uses
empty input-edge sets for the optional tick0 shared dispatch. For nonzero T,
it advances the next-dispatch counters without updating physics, renders at T
with retained body XYZ/angles and no position interpolation, and uses the live
leave scale. First normal dispatch starts at T+1 and replaces the latch.
`SceneEvents.playerDraw` is component-replay state; native-world archives omit
and ignore it. Current native-world reset retains the current draw instead.

Nine focused tests cover original order/snapshot cases, real lifecycle reset at
all four clock residues, hidden-body snapshot behavior, accumulator reset and
next-tick ownership, actual SceneEvents replay/native-world separation, late
world side effects before commit, and cancellation when vNext supersedes7.
The controlled scheduling tool now commits state4 before the next global
quarter and starts postretry simulation at T+1. Its seven schedules remain a
CPU determinism check, not native full-world execution or an emitted GPU frame.
The subsequent `index-CSdXgknD.js` production run passes both delayed-original-
command retry fixtures and a fresh keyboard-only ordinary-death route. The latter
places checkpoint132, retains17coins, spends one life and restores health100.
Its first captured frame is next133 with live phase0, particle tick131 and the
retained death mesh/angel; the next real update releases it.201 sampled fade
values match the500-tick arithmetic, followed by the125-tick opening. See
`evidence/browser/fresh-checkpoint-CSdXgknD.json`. No new live Wine retry was
captured, and these checks do not establish whole-scene native pixel equality.
