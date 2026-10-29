# Ordinary pause audio correction

The native32 comparison in `native-pause-audio32.md` exposed a port defect:
ordinary gameplay pause stopped simulation but let music and existing effects
continue. On ooNM-ht5, the retained four-second paused observation advances
music4.019587seconds and the logical audio clock4016milliseconds. Its report
`pause-audio-before-oonm.json` passes the deliberately requested old-behavior
observation; it is evidence of the mismatch, not a fidelity pass.

## Correction

`NativeSoundRuntime.pauseBuffers()` marks only currently allocated physical
buffers, using the existing original pool's pause flags. Those buffers retain
their allocation, fade and playhead; new menu cues still use the same32-slot
pool. Resume clears the marks and presents those voices at their retained
positions. `GameAudio` removes the old output/history identity on pause, so a
late decode or old `onended` callback cannot resurrect or discard a replacement.
Web Audio recreates a stopped source at the retained position because its
buffer-source nodes cannot be resumed after Stop. Sample-exact device latency
is not claimed.

Ordinary game pause holds the existing HTML music position without suspending
the whole AudioContext. Options opening alone keeps music paused. Selecting
Music Volume previews that track; selecting another row, closing the submenu
or ending the dialog pauses it again. Sound Volume still plays/stops the
original sound-test sample. Resume retains the possibly advanced preview
position. Map-backed menus keep their distinct original music behavior.
Focus loss separately suspends all output until the explicit resume action.

The paused menu's fixed audio clock can advance to deliver new UI cues while
marked game buffers remain frozen. This refines the earlier blanket
"paused periods never advance audio" description. It preserves the existing
render-rate-independent audio scheduling adaptation.

## Focused verification

Build `index-xkOLjxtO.js`, SHA256
`77bb395ef603f03de315c3436860ac75bbd5bffcbdf38205ab7122896501cd1b`,
passes `pause-audio-xkoljxto-a.json` on isolated Linux Chromium:

- World tick561 and the entire player state stay fixed during ordinary pause.
  Music remains exactly at4.339001seconds throughout the four-second interior.
- Three existing game buffers retain phases3.48,.6,.408seconds and their
  allocated slots, with no active output source. Down/Up cues create separate
  unpaused outputs in the same pool.
- Opening Options keeps music held. Music-row preview advances it; Sound-row
  selection stops music and starts `sfx_test`; leaving that row removes the
  preview. Returning to Pause remains held. Resume restores the frozen game
  buffers and music without restarting either from the beginning.
- The labeled blur-event fixture suspends all audio and freezes the player,
  then resumes normally. It is not a physical OS/tab-suspension measurement.
- Browser/page errors and failed HTTP responses are empty; owned browser and
  server close. The preserved D7 Level11 run is never accessed by this check.

`pause-audio-focused-tests.txt` records34 relevant audio/backend checks, including
new pending-decode, stale-callback, shared-pool, retained-phase, paused-snapshot,
scene-reset and music-preview regressions. Independent source review found no
additional blocker. No unrelated gameplay, all-scene or full-suite rerun was
performed. The test's first invocation rejected an uppercase evidence tag
before launching anything; the corrected lowercase tag ran once successfully.

Native PCM measurements establish original audible behavior. Browser checks
observe actual built media/output sources and playheads; they do not claim a
sample-identical mixed recording or speaker latency. This is a port correction,
not an intentional correction to a defect in the original game.
