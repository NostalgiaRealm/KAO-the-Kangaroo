# Level11 placed-checkpoint native32 observation

Prepared2026-10-26. This is an unexecuted native comparison plan, not a captured
checkpoint, gameplay completion or newly earned save. The existing native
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
the plan. The plan-only path and seven focused observer guards have passed;
the native observation itself has not run. Use a new label if an attempted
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
count. The corrected plan-only path passes; another native run has not occurred.

Failed-run cleanup proves the exact owned PID27544 closed, all cloned
current/INI/SET files and four drive links restored, private sink removed,
default output unchanged, zero cleanup errors and all21 original files
unchanged. The failure report and screenshots remain in their original folder;
no automatic retry followed. A later leased attempt must use a new label such
as `level11-earned32-checkpoint-20261026-b`.
