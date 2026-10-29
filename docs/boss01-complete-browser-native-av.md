# Complete Boss1 captures: current browser and native32

One isolated full fight on archived `index-CRP2wjzP.js` now passes all three hits,
death/celebration and normal map return. It starts through ordinary Continue/map
from the exact earned Level6 storage in an empty ephemeral browser. The genuine
earned Level09 profile stays on BJ and was frozen at11816 throughout this check.

This extends the earlier current-build first-hit coverage to later cycles and
completion. No product change, build, full test suite or other scene test was
performed. The prior C4 audiovisual capture and CRP first-hit check remain intact.

| First observed boundary | Native32 | Browser CRP |
| --- | ---: | ---: |
| First hit |1025|981|
| Second hit |2758|2666|
| Third hit / defeat |4395|4401|
| Celebration |4591|4597|
| Normal map / Level08 |4870|4878|

Both runs retain100health,2lives and zero observed fall/death counters. Both
completion saves are exactly1,244bytes and equal byte for byte, SHA-256
`fb91ee320ff81b191eec7b1f967e38398afd6df7d013144614fea040be538413`.
The port has1,908 fight and221 tail observations with a maximum gap of5ticks,
no browser or network errors, and an ordinary next-stage map with246coins.
The3→2→1→0 head counter is recorded in HUD labels and visibly confirmed in
the selected frames. No state, timer, enemy or hit count is modified to win.

The shared radial controller is an external ordinary-keyboard strategy. Browser
and Wine observe and deliver inputs at different times, giving different paths,
camera poses and hit timestamps. Matching outcomes and saves do not imply
matched-input timing or numerical/visual/audio parity. The observed hit3-to-
celebration interval is196ticks in both; this is an observed interval, not a
per-instruction synchronization measurement. Map observations differ by2ticks
after accounting for the third-hit offsets.

The port recording contains2,290 lossless640×480 PNGs over38.73149seconds,
with median frame spacing16.617ms and a maximum376.642ms gap including pause
and map transitions. These capture timings do not certify a physical display.
The70-second game-only PCM recording has3,360,385 stereo frames at48,000Hz
(70.00802seconds), RMS−13.14/−12.73dBFS, and263/287 full-scale samples. Native
audio statistics and timing limits remain in `native-boss01-complete32.md`.
Different capture tails, music phases and listener/emitter paths prevent a
waveform/mix comparison. The port still requests no output sample-rate cap.

The six native/browser stage pairs were visually inspected. Scene geometry,
authored models, head-counter decrements, defeat, celebration and map are
present. The earlier missing boss-head HUD is resolved. The first browser
selection is still within its opening mask at tick125; native entry141 has
advanced beyond that mask. It is not a same-time rendering discrepancy. Browser
pause/fullscreen controls and the map action row remain visible adaptations.
No pixel-error score is justified by these independently controlled frames.

The temporary browser, recorder and recorded child processes are gone, the
private sink is removed, and the desktop default remains unchanged. The genuine
browser thawed at exactly11816 with25health,363coins,0gloves,1life and its existing
checkpoint2072. No live checkpoint migration occurred.

Reproduction tools are `tools/capture_browser_boss01_complete_av.mjs` and
`tools/analyze_boss01_complete_av.py`. The capture uses a fresh unique label;
the analyzer refuses to replace its output directory. Routine changes should
reuse these retained artifacts, not rerun the fight. Evidence is under
`evidence/browser/boss01-browser-full-CRP2wjzP-20261024-a/`, including
`capture.json`, `result-current.sav`, `audio.wav`, `frames/`,
`cleanup-verification.json`, `native-comparison/comparison.json`,
`native-comparison/stages.png` and `manifest.json`. Tool sources are retained.

This is an isolated current-build check from an earned fixture. The full earned
campaign, other bosses, complete optional content, matched-input comparisons
and real target-device coverage remain outstanding.
