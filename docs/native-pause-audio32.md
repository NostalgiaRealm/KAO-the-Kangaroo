# Original 32-bit pause audio and menu exceptions

The original ordinary gameplay pause stops existing sound buffers and music,
preserving their play positions. New menu cues remain audible. Selecting the
Music slider explicitly previews the music; leaving it pauses the music again.
Selecting the Sound slider starts `engine/sfx_test`; leaving it stops that test.
Opening Options alone does not resume gameplay music. These are observed
original semantics, not inferred from the port's AudioContext state.

## Retained observations

`evidence/reference/frontend-submenus32-pause-audio-20261025-a/` contains the
successful baseline capture, exact capture helper, WAV, screenshots, report,
D7VK display proof and `pause-audio-analysis.json`. It starts a fresh Normal
game through ordinary menus and holds the hero stationary. The 640×480×32
writable reference clone uses D7VK XP at a 30Hz presentation cap. The private
48kHz stereo capture is the game sink only; no microphone or desktop mix is
recorded. This capture rate is not a port sample-rate restriction.

The 5.007-second pre-pause interval advances world ticks304→928. All315 samples
in the8.006-second ordinary pause hold tick937; the5.007-second resumed interval
advances954→1583. The central6.006 seconds contain288283 stereo frames with
**zero nonzero PCM channel samples**. The complete recorded silence lasts8.27
seconds. Source-track correlation measures a source/capture offset change from
0.90725 to9.17725 seconds, matching the8.26659-second Escape→Continue request
interval within capture/control precision. Therefore the music resumes its
prior position; it does not silently continue or restart from its beginning.

The declared correlation criterion remains≥0.9 with a≥0.1 margin over competing
lags outside±1 second. One pre-pause window (.954308 correlation,.121579 margin)
and one resumed window (.939973,.127093) independently pass. Two additional
musical windows have ambiguous competing peaks and are reported but excluded
from the classification. The initial analyzer's undefined silence correlation
is preserved in `pause-audio-analysis-initial-zero-variance.json`; the corrected
analyzer reports null correlation for digital silence and finite JSON.

`evidence/reference/frontend-submenus32-pause-cues-20261025-b/` contains the
successful menu-exception capture and `pause-cue-analysis.json`. All eight
paused phases hold world tick942. There is no movement, life loss, save edit,
teleport or runtime state injection.

| Ordinary action | Original recorded output |
| --- | --- |
| Wait in Pause | Exact digital silence throughout2.019 seconds |
| Down / Up | Audible navigation cue;60658 /57640 nonzero channel samples in the observation windows, then exact silence |
| Open Options, initial Customize row | Transition cue tail, then exact silence |
| Select Music Volume (row3) | Sustained output; interior RMS0.141126 |
| Select Sound Volume (row4) | Music stops; sustained sound-test output, interior RMS0.057045 |
| Select Brightness (row5) | Navigation cue, then exact silence |
| Escape back to Pause | Transition cue, then exact silence |
| Continue | Music returns and world ticks advance958→1583 |

Waveform energy alone establishes audible output, not source identity. The
original call paths below identify the navigation and preview assets. The
selected Music screenshot was visually inspected. Interiors exclude0.65
seconds after phase entry and0.25 seconds before phase end, avoiding cue tails
and the approximate recording-launch time origin. Neither analysis measures
absolute display/speaker latency or perceptual mix equality.

The first cue attempt, `frontend-submenus32-pause-cues-20261025-a`, is preserved
as a helper failure: Down/Up succeeded, but the Options guard expected the main
menu table4d8a18 instead of the gameplay-pause table4d8bb8. It timed out safely;
no original malfunction is claimed. The corrected helper distinguishes those
pages. Both successful captures and that failed attempt closed only the owned
game, restored exact clone saves/INI/SET and four drive links, removed their
private sink, retained the user's default sink and verified all21 protected
original files unchanged. Cleanup errors are empty.

## Original instruction and retained pseudocode evidence

All addresses below refer to `kao.exe` SHA256
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
Retained generated pseudocode is inspection material, not recovered source.
Fresh Hopper instruction inspection confirms the pause/resume call chain;
`evidence/native/native-pause-audio32-provenance.json` hashes the retained files.

- `44bdd0`: ordinary gameplay pause calls timer-pause4a4d50 and49fde0, then
  opens page4d8078. Resume calls4a4dc0 and49fe00. This is distinct from the map
  menu path and does not imply that a map-backed menu must stop music.
- `49fde0` calls49e1d0 and406fb0. `49e1d0` iterates the32 DirectSound physical
  slots at5ccf98, stride0x24, stops existing allocated playing buffers and marks
  each stopped slot at+0x20. `49dd90` skips completion polling/freeing for those
  pause-marked slots. `49e250` plays marked buffers again and clears the marks.
  New menu cues can still allocate other slots in the same bounded pool.
- `406fb0` mutes and stops the music buffer(s), setting4e4c9c. `407040` plays
  those buffers and restores volume; it does not seek to the beginning.
  `49fe00` pairs49e250 with407040.
- `458740` loads `engine/mnu_move` into4d5d9c and `engine/mnu_entr` into4d5d98.
  `458a90` calls49e620 for the former on accepted Up/Down and for the latter
  on submenu transitions. These calls remain active while gameplay is paused.
- `449b50` callback row id0x15 selects/unselects the Music slider. In gameplay
  context (`55ace8==0`, `6473cc==0`) selection resumes music407040 when the
  sentinel4d2d60 is negative; unselection pauses406fb0 and restores sentinel-1.
- Callback row id0x16 creates the sound-test emitter via49e620 on selection
  and stops it via49e950 on unselection. `44c1e0` loads that sample from
  `engine/sfx_test` into4d2d64. These are selection previews, not gameplay
  resume, and the simulation tick stays constant throughout.

## Port integration boundary

The pre-fix browser observation is owned by the parent task:
`pause-audio-before-oonm.json` records music and logical audio advancing during
ordinary pause. The reference evidence requires pausing existing gameplay
buffers and music while retaining new menu/preview voices. Suspending the
whole AudioContext for ordinary menu pause would incorrectly silence these
cues. Focus loss may suspend the context separately as a browser safety policy.
The implementation and browser post-fix verification must be recorded by their
owner; this native report does not claim a port fix or browser pass.

This representative pause check does not establish every environmental effect's
sample-exact continuity, physical audio latency, device coverage, native moving
platform boarding or completion of every level. The genuine paused Level11
browser session was not accessed.
