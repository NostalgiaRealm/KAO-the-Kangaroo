# Level11 placed-checkpoint native32 observation

Prepared and executed2026-10-26. The successful bounded checkpoint observation
is recorded below; it is not gameplay completion or a newly earned save. The existing native
Level11 entry already matches the genuine completed-Level10 save; its entry
does not need repeating as a separate parity claim.

The smallest useful new observation is the placed checkpoint at fresh spawn.
It answers the remaining native presentation question without traversing the
enemy/ice corridor or deliberately losing a life when reserve lives are zero.

## Exact bounded command

From the project root, after the campaign owner is safely paused and the root
has granted exclusive native UI/audio access:

```sh
python3 tools/native/capture_level11_earned32.py level11-earned32-checkpoint-20261026-a --checkpoint-preview --run
```

Without `--run`, this command only checks original/save identities and prints
the plan. The plan-only path and seven focused observer guards passed before
the first attempt. Use a new label if an attempted
capture directory already exists; failed captures must remain intact.

The helper transfers unchanged `evidence/browser/earned-level10-crp-slot0.sav`
(1296bytes, SHA256 `27f6b518c097b6b88664cf3ca51ade0965449239c81108f860755a804159c357`)
only to the writable clone. It follows ordinary Continue and map Enter into
Level11, checks100health/544coins/0reserve lives, then requires one carried
checkpoint, no visible placed marker, safe grounded support and a cleared
entry mask. It has no contact with the browser profile or port4179.

The opt-in observer requests only ordinary Return, releasing it after at
least8 observed ticks. Placement must occur within64ticks. It then observes
372ticks, three authored124-tick animation cycles, with an overall12-second
post-entry deadline. It samples about every4ms and captures the owned640×480
window every31ticks. There is no movement, jump, retry, health/life write,
process-memory write or manufactured checkpoint. A request does not imply
acceptance: the report requires the actual inventory decrement, visible type11
marker and populated native archive state.

## What is recorded and what it proves

`tools/native/checkpoint_preview_observer.py` is independent of process/window
ownership and reads only through the lifecycle helper's existing `O_RDONLY`
descriptor. Source addresses are established by `00419260`, `00419de0`,
`004136d0`, `00413dd0` and `0041b9a0`:

| Read | Native address / field | Purpose |
|---|---|---|
| Carried count / next admission |00566b74 /00566bb0|Ordinary placement acceptance and cooldown|
| Pending state / archive present |00557d38 /00523660,0052366c|Deferred checkpoint capture context|
| Marker XYZ / type / visibility |00523618 /00523628 /00523641|Placed position, type11 and visible state|
| Available / active model pointer |00522e8c /00522f4c|Loaded original model identities|
| Shared texture handles |model+0x28|Original explicit texture alias, nonzero and equal|
| Active model scale |00522f50|Original0.5 scale|
| Animation0 frame count |`*(model+0x38)`|Original31-frame active motion|
| Last draw request |model+0x8c, five floats|Source/target animation/frame and blend weight written by004136d0|

The marker/model fields have before/after tick brackets. A coherent draw
request has animation0, adjacent frames modulo31 and zero blend weight. Raw
pre-first-draw or cross-tick samples remain retained. At least two distinct
coherent source frames are required to demonstrate advancement; the result
lists every observed frame rather than claiming unseen ones.

Screenshots and state are asynchronous. The last presented image may lag the
model draw request by a30Hz presentation interval. These data can establish
actual texture presence, shared texture binding and observed discrete frame
advancement; they do not establish synchronized pixel equality or every frame
at high refresh. The private audio file is contextual capture, not a calibrated
sound-level comparison. No checkpoint retry or persistence claim follows.

## Guards and restoration

Before and throughout the observation, the lifecycle verifies exact owned
process identity and window focus. The observer stops on a scene/menu/display
change, active transition mask, health/coin/life change, lost grounded support,
floor normalY below0.8, movement more than4units from spawn, tick rewind, a
sample gap over12ticks, invalid model metadata or missing texture alias.
All held keys release on every observer exit.

The existing enclosing300-second lifecycle backs up and restores every cloned
save, `kao.ini`, `kao.set` and all four optical-drive links. It temporarily uses
the workspace disc-files copy when the mounted disc is absent, retaining the
validated Wine/D7VK setup and launcher-selected32-bit mode. Fresh runtime mode
and D7VK format evidence are required. The private48kHz stereo sink excludes
desktop/microphone audio and never changes the default output.

Cleanup closes only the exact owned process, removes the private sink, checks
the default output and all21 protected original hashes, and verifies each
cloned file/link restoration. If owned process closure cannot be proved, it
retains backups and refuses to restore underneath a live process. Failures
retain their report and are not converted to successful observations.

## Remaining route comparison

Level11's first moving stones cannot be reached from the durable save through
a short already-established native route. The existing3000-tick route option
requires observed per-segment starts and stops on damage/fall. Browser route
predictions are not native route evidence, and the prior live browser
checkpoint is not serialized in the save. Native moving-platform comparison
therefore needs independently observed ordinary traversal and a separately
reviewed bounded continuation. This preview does not pretend to cover it.

After an actual Level11 completion receipt exists, the existing Level12
earned-entry profile generator and all11-platform pose observer are ready as
described in `level12-native-reference-plan.md`. That route provides a nearer
future carry/trigger comparison tied to the actual earned boundary.

## Retained first attempt and corrected map observer

The leased2026-10-26 attempt `level11-earned32-checkpoint-20261026-a` stopped
before gameplay entry or checkpoint input. Ordinary Continue selected the
correct map index10, but the existing helper compared the uninitialized
player-global coin count0 against the saved544. This was a capture-tool guard
error, not altered saved progress or evidence of a game defect. The successful
historical `level11-earned32-20261025-a` likewise records map player coins0,
then actual Level11 entry coins544.

Original loader004af120 writes saved coins to00644dd8(low16), gloves to00647344
(byte), lives to00644f74(byte), selected map to006473c4, difficulty to004d2d48,
and cheat status to00647340. It copies31 unlock flags to00645264 with0x110
stride, and writes loaded slot00644f70 only after successfully loading the
record/trailer data. These are the correct map-context fields. Player inventory
is separately initialized on gameplay entry.

`tools/native/saved_map_observer.py` now checks all those loaded values against
the exact unchanged save header and unlock records, including Current slot0.
It does not remove or relax the genuine-save guard. The existing gameplay
entry100health/544coins/0lives checks remain unchanged. Five focused tests
cover real save parsing, exact native field widths, mismatched inventory/
selection/unlocks/slot, checksum corruption and refusing an arbitrary record
count. The corrected plan-only path passed before the separately leased second
attempt below.

Failed-run cleanup proves the exact owned PID27544 closed, all cloned
current/INI/SET files and four drive links restored, private sink removed,
default output unchanged, zero cleanup errors and all21 original files
unchanged. The failure report and screenshots remain in their original folder;
no automatic retry followed. A later leased attempt must use a new label such
as `level11-earned32-checkpoint-20261026-b`.

## Successful separately leased native observation

`evidence/reference/level11-earned32-checkpoint-20261026-b/report.json` completed
after a new explicit root lease. Its loaded map context matches the genuine
save exactly:544coins,0gloves,0reserve lives, Normal, no cheat, Current slot0,
selected index10 and exactly11 unlocked stages. The player-global count still
reads0 on the map and becomes544 at Level11 entry, directly confirming the
corrected observer distinction.

Ordinary Return was held from tick306 to314. The first observed committed
marker is at318, with carried count1→0, type11, scale0.5 and position
`[121.62889099121094,-237.75448608398438,124.24468994140625]`, exactly the
stationary native hero position plus120Y. The available and active model
texture handles are both18. The bounded observation ends at693 with unchanged
100health/544coins/0lives and the player still grounded at the same position.

There are560 bounded observer samples and13 checkpoint screenshots. Of540
visible-marker samples,539 contain coherent last-draw requests; the first
visible state precedes the first model draw. All31 source frames0–30 occur,
with adjacent target frames modulo31 and zero interpolation weight. This is
observed native draw-request coverage, not a claim that each frame has its own
screen capture or matches the browser pixel for pixel.

Visual inspection of `checkpoint-01.png`, `-02.png`, `-03.png` and`-12.png`
shows the blue/white checkered flag, red boxing glove and brown pole in visibly
different poses. The original is textured. `checkpoint-00.png` still shows
the preceding presentation with the inventory icon at1 and no placed marker,
even though its nearby memory sample already records the commit. This retained
example demonstrates why same-sample screenshot/state equality is not claimed.

The fresh log confirms640×480×32 with requestedX8R8G8B8 and actualB8G8R8A8,
retaining the configured2560×1440 internal D7VK rendering. The exact owned
PID29686 is absent after cleanup. Current/INI/SET, all four drive links and
default output were restored; the private sink was removed, all21 original
files remain unchanged and cleanup errors are empty. No browser profile,
earned campaign state or product source was changed. The native UI/audio
lease was released before offline inspection and documentation.

## Link to the retained port correction and current build

`evidence/native/level11-checkpoint-presentation-continuity-20261026.json`
records an offline comparison of the hashed D7 and Cc archives. Eighteen
relevant files are byte-identical: the production model loader, animation,
draw views, lighting, fog/additive/render/reflection helpers, bonus frame
clock, preparation and presentation tools, dependency lock, both checkpoint
models, shared128×64 image and asset manifest. Four exact source slices also
match: checkpoint setup, render, commit dispatch and placement. Whole
`main.js` and `pickups.js` changed elsewhere; their complete hashes are retained
separately and are not described as unchanged. The verified Cc bundle hash is
`bb9d2a3ecde853afeef37c5c11336e1654d8160c845f8225580e13b6b56abf3a`.

The original `checkpoint-model-presentation.json` is unchanged from its D7
archive. It covers121 available-model ticks and125 active-model ticks,
including all30/31 poses, four-tick holds and wrap, with no failures. The new
native capture independently observes the active31-frame cycle, shared
texture handle18, half scale, original artwork and heroY+120 placement. These
pieces support the checkpoint texture/animation correction in Cc without
rerunning the identical isolated presentation fixture.

The current ordinary campaign screenshot
`earned-level11-course3-latest-first-checkpoint-paused.png` is linked to the
Cc receipt beginning at2795 with the actual checkpoint at2764. It shows the
placed marker behind the pause menu from another angle; that overlay obscures
part of its artwork. It is not an equal-camera pixel comparison. Native
handle identity does not itself prove decoded pixel identity, and asynchronous
last-draw fields do not identify an exact GPU draw tick. No full-course,
checkpoint retry, lighting/filtering or whole-game parity claim follows.

`tools/check_checkpoint_presentation_continuity.py` creates the linkage using
hashes and retained data only. It opens no browser, Wine process or live save.
The successful native run's existing report,25-file summary and completed
document snapshot remain unchanged; this addendum is a separate later record.
