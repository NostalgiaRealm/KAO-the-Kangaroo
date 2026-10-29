# Live original32-bit jump controls

Five bounded native cases were captured after the actually earned browser
Boss1 save had been closed and preserved. The original-disc clone ran in the
host-display Wine desktop640×480, launcherBPP32, unchanged D7VK configuration,
and runtime presentation cap30fps. The original game process was untraced.
Memory was read through `/proc/PID/mem`; scheduled ordinary XTest keys were the
only gameplay input. No memory, pose, animation, hit-count or saved-progress
writes were used.

## Tool and validation

`tools/native/capture_player_controls.py` verifies the exact cloned executable,
process UID/start identity and absence of a tracer. Its X11 guard requires the
active640×480 KAOReference window and a window-owner process with the same
copied WINEPREFIX. It refuses already-held capture keys. Before key delivery it
requires level.01, a living grounded hero and source/target stop animation.
Ordinary idle gestures are allowed to finish without input, under a bounded
wait. Current display globals640/480/32 and fresh D7VK
X8R8G8B8→B8G8R8A8 output are retained.

The49 original control/phase/pose fields are recorded together. After the first
stationary tap, five additional fields were added for direct horizontal-kernel
comparison: forward/backward cached speeds, forward/strafe displacement, and
yaw step. Existing successful cases were not repeated just to add fields.

The tool checks scene/mode, damage/life changes, finite coordinates, local
phase, a bounded travel region, clock rewind, observation gaps and scheduled
transition lateness. Every owned key is released in `finally`; all failures
write an evidence report. Seven specific CPU checks cover the schedules,
ownership refusal, field map, guards and cleanup on focus failure. Syntax and
these focused checks passed; no broad source/browser suite was run for this
tool change.

## Actual cases

| Trace | Stable observations | Observed tick interval | Sampled maximum rise | Result |
| --- | ---: | --- | ---: | --- |
| `jump32-tap4.json` |45|194–377|38.3153915|Stationary requested4-tick Space tap, landed at initial position |
| `jump32-held50-c.json` |54|9152–9373|156.9475327|Stationary requested50-tick hold, landed at initial position |
| `jump32-forward-repress-c.json` |64|9423–9685|156.9362869|Forward press/release/repress during held jump; delayed forward counter reaches17 |
| `jump32-forward-reverse.json` |64|11523–11785|156.9362869|Forward→Backward during held jump; both delayed counters reach16 |
| `jump32-held216.json` |93|11835–12219|156.9475555|Space held across landing; airborne timeout sentinel was not observed |

All cases retained health100 and three lives. The horizontal cases ended
approximately138.53 and39.09 native Z units from their respective starting
positions. These are descriptive observations, not a whole-controller
comparison. `evidence/reference/jump32-observations.json` includes source-file
hashes, requested and observed key transition times, state changes and results.

The successful runs contain320 stable rows and43 crossed-tick rows. Stable
observations are separated by4–5 native ticks at the capped presentation rate;
their maximum sampled Y is not guaranteed to be the exact apex. Crossed-tick
rows remain in the artifacts but never drive an input decision. Reading the
same tick before and after a record reduces torn observations, but does not
make separately read fields atomic. XTest request time can precede the
effective input sample. No every-tick coverage or exact audiovisual timing is
claimed.

The first `held50`, `forward-repress` and their `-b` attempts were refused at
preflight with no key events because the original had entered idle animation39.
The later `-b` reports retain the observed state. The final harness waits
boundedly for stop; the successful `-c` records remain separate, with earlier
rejections preserved. A menu Down sent during a transition also failed to
select NewGame; the UI log records returning from the resulting Continue map
and explicitly selecting NewGame→Normal before any successful jump case.

The parent separately compared the recorded native forward displacement with
the source-derived helper in `tools/compare_live_direction_delay.mjs` and
`evidence/reference/live-direction-delay-comparison.json`. All275 rows from the
four54-field captures match exactly, including130 delayed-source rows. The
declared stability subset requires identical seven control operands in the
immediately preceding/current/following observations, each gap at most5ticks.
All168 such rows match, including61 delayed-source rows.

| Case | All compared | Stable compared | Delayed compared | Stable delayed | Nonzero delayed | Nonzero stable delayed |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| held50 |54|43|22|15|0|0|
| forward-repress |64|30|22|2|19|2|
| forward-reverse |64|27|22|0|19|0|
| held216 |93|68|64|44|0|0|
| Total |275|168|130|61|38|2|

The independent read-only review is retained in
`evidence/reference/live-direction-delay-review.json`. Reversal has22 delayed
matches, including19 nonzero outputs with both signs, but **no stable delayed
plateau**: its counters change between successive observations. Absence of that
coverage is reported explicitly rather than treated as a mismatch or filled
with invented samples. Of the61 stable delayed rows,59 are stationary
zero-counter/output cases; the two nonzero stable rows are in release/repress.
Thus the aggregate count alone would overstate varied stable arithmetic
coverage. Counter17 was observed at ticks9489,9494,9498 and9502.

All275 retained rows have equal before/current/after tick values, local/draw
phase pairs1/0 through4/3, material0, and sampled FORW/BACK mask bits agreeing
with their effective input globals. This supports the bounded comparison but
does not make those asynchronous reads atomic. Identical surrounding operands
also do not prove they never changed and changed back between observations.
The comparator checks cached465740 forward output **given captured operands**;
it does not replay the counter producer, input admission, animation selection,
XYZ trajectory, strafe or yaw output. The two cached speed globals, source
motion and counters are read from the native process rather than reconstructed
from the requested keyboard schedule.

Delayed-source classification uses the shipped `AnimsWithDelay` list and model
motion names. The native motion-flag byte and camera-relative bypass5669e4 were
not captured. Ordinary keyboard controls, the captured materials/motions and
the varied nonzero matching outputs support the intended normal branch, but
the comparison is not a direct measurement of those branch guards or alternate
control modes. These limits do not invalidate the exact observed arithmetic
matches; they prevent extending them to unmeasured controller/geometry parity.

## What remains unmeasured

The216-tick hold lands before the160-tick airborne limit and never records
`jumpStart=-1`; it therefore does not validate the timeout boundary. A late
edge admission and an authored ceiling/ANIMBREAK transition still need safe
ordinary approaches. The existing original-instruction fixtures cover their
bounded source rules, not those live situations. Boss1 audiovisual/full-native
fight work is also separate and was not performed here.

## Reproduce and cleanup

Launch as documented in `reference-environment.md`, enter NewGame→Normal and
use the newly observed owned PID/window IDs, not the historical numbers below:

```bash
python3 tools/native/capture_player_controls.py --pid "$KAO_PID" --window "$KAO_WINDOW_ID" --case forward-repress --label jump32-forward-repress-new --d7vk-log .local/reference/logs/jump-controls32.log
```

Supported cases are `tap4`, `held50`, `forward-repress`, `forward-reverse`, and
`held216`. The tool does not launch or close Wine, does not rewrite save/config
files, and deliberately refuses an existing evidence label. It only closes its
memory/X handles and releases its keys. The surrounding reference session owns
normal game exit and exact clone backup restoration.

The original's Pause→MainMenu→Exit closed the game normally. No owned Wine
process remained; a subsequent prefix-specific wineserver shutdown reported
no active server. The clone's prior current.sav,kao.ini andkao.set were restored
byte-for-byte (they had not changed during the captures), BPP32 remains, and all
21 protected original files match their original hashes. See
`evidence/reference/jump32-cleanup.json`. The genuine earned browser profile
and current/Slot7 were untouched. GPU ownership was returned to the parent.
