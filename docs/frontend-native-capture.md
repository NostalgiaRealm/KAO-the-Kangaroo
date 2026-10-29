# Bounded native submenu capture

`tools/native/capture_frontend_submenus32.py` prepares the focused original32bit
comparison for the rebuilt menus. It uses the same disposable reference clone,
D7VK XP configuration and owned640×480 window checks as the startup capture.

From the project root, inspect the plan without launching:

```sh
python3 tools/native/capture_frontend_submenus32.py frontend-submenus32-20261025-a
```

Once the shared native/UI lease is free, execute the same command with`--run`.
The helper refuses to start if the exact cloned game is already running. It
checks all protected original-source hashes before any launch. Its maximum
observation duration is240seconds, with shorter bounded waits for each step.
It releases keys and closes its exact owned process during cleanup. Screenshots
contain only its640×480 window; all process memory access uses`O_RDONLY`.

The sequence waits through the unskippable AVIs, skips only the in-engine intro,
then follows ordinary menu keys through Options, Controls, sound sliders,
Brightness focus, difficulty selection/cache, fresh Normal gameplay pause,
Back To Map, map pause, named Save, named Load, return to menu and main Load.
It records menu pointer, selected row, transition flag, logo flag, current
scene/map state, volumes, gamma and logical display mode beside screenshots.
Native transition screenshots are sampled during submenu waits. The helper
checks source predictions for Controls default Menu, default Normal difficulty,
remembered Easy difficulty and logo flags for level/map pause.

A private48kHz stereo null sink receives only the launched game's audio. The
helper checks stream ownership and records the submenu sound on that private
monitor; it neither records a microphone nor shared desktop audio. It does
not change the default sink. The original launcher sample-rate setting is
observed, not imposed on the browser port. Brightness is focused but not
changed, avoiding a host display gamma change during this reference capture.

The fresh game and one named slot are written only by the cloned original
through ordinary menus. The helper prefers an unused named slot; if all nine
exist, it reuses slot9 after backing up every save. It restores every original
clone save, INI and SET byte-for-byte, removes newly created files, and restores
all four optical drive links (`e:`, `f:`, `e::`, `f::`) after proving the owned
game closed. The audio module is removed and the default sink is checked again.
Backup files and their digest/link manifest are retained under
`.local/reference/<label>-backup`. No earned browser profile or port4179 data
is read or changed.

Artifacts are written to`evidence/reference/<label>/`: screenshots, submenu
audio, current D7VK format proof and`report.json`. A failure also retains its
partial report and cleanup results. If the process cannot be proven closed,
the helper intentionally refuses to restore files underneath it and reports
the retained backup location. That condition requires explicit owned-process
cleanup before restoring the backed-up clone files.

Preparation validation: Python compilation, native capture imports, and the
plan-only preflight passed. No native launch is implied by those checks. Live
results belong in the report for the actual executed label.

## Executed captures, 2026-10-25

Captures `frontend-submenus32-20261025-c` and`-d` together contain the requested
settled Options, Controls, sliders, difficulty, level pause, map pause, Save and
Load screens. `frontend-submenus32-20261025-analysis.json` indexes these frames,
restoration, native32 format proof and private audio measurements.

The native Controls page initially selects Menu. First difficulty entry selects
Normal; selecting Easy then Escape/re-enter retains Easy. Level pause shows the
logo and centers atY330; map pause omits it and centers atY240. All five static
predictions matched read-only runtime values. Native sliders have transparent
black-key backgrounds, confirming the helper correction. A fresh Normal game
went to the map through Back To Map, saved clone-only slot1 and loaded it
normally. Original source hashes, every backed-up clone file, all four drive
links and the audio routing checks passed after both runs. The temporary named
save was removed during restoration.

The reports accurately retain bounded failures rather than marking entire
scripts passed. Capture c stopped after its gameplay Escape at tick34 was
ignored. Captured paused/menu screens before that are usable; repeated
transition image names in c were overwritten and are excluded from transition
pixel comparisons. Capture d failed at an extra main-menu Load navigation after
its requested gameplay/map/save/load sequence succeeded. An earlier attempta
accepted transient pre-intro `scene=menu` initialization too early; attemptb
stopped on startup focus loss. Those failures sent no keys. The corrected helper
requires visible main-menu state, allows a bounded passive focus-regain wait
without stealing focus, uses unique frame names, and offers`--section gameplay`
to avoid repeating already verified submenus. No further native rerun was
needed for the desired settled evidence.

The tick34 pause failure is consistent with the actual native acceptance gate,
not a generic spawn-animation rule. `44bfa6` rejects nonzero fade mode through
`4541c0` (`55a924`:0inactive,1fade-in,2fade-out; actual alpha is`55a918`); `44bfb3` rejects nonzero transition-mask state through`457b50`;
`44bfc0` rejects the death/life-transition gate`5581f0`. The new-game dispatcher
calls`457ad0(125,0)`; `4578e0` clears the mask only when elapsed world ticks are
strictly greater than125. Capture c did not record those gate values, so this
specific cause remains source-supported inference. Capture d waited past300ticks
and paused normally. Future helper runs include all gate fields in samples.

The17.05-second private stereo48kHz recording in c had no completely silent
100ms windows across its menu sequence. This establishes bounded audible-signal
continuity, not a perceptual music comparison. Sound-test source correlation
peaked near the ordinary Sound Volume focus event but was only0.188 with music
mixed in, insufficient to independently claim exact sound-test parity. The
source callback and recorded timing remain retained. No microphone/shared
desktop audio was captured; the private sink was removed after each run.
