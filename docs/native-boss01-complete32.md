# Complete native Boss1 reference in 32-bit color

One ordinary native fight now completes all three accepted punches, the original
death sequence, Kao's celebration and the world-map return. This is a bounded
Boss1 reference from the exact browser-earned Level6 save, installed only in the
writable Wine clone. It does not establish native-earned progression through
Levels1–6, matched-input audiovisual parity, or completion of the whole port.

## Run and observed results

`boss01-full32-20261024-a` uses the verified D7VK XP environment and ordinary
Continue, map selection and keyboard controls. Native globals remain640×480×32;
D7VK requestsX8R8G8B8 and usesB8G8R8A8_UNORM. The2560×1440 wrapper render override
remains separate from the4:3 logical view. No native process memory was written.

| Observed boundary | Native world tick | Health |
| --- | ---: | ---: |
| Settled entry / controller baseline |141|100|
| First accepted punch |1025|100|
| Second accepted punch |2758|100|
| Third accepted punch / boss death state72 |4395|100|
| Celebration flag |4591|100|
| World map, selected index7 / Level08 |4870|100|

The fight retains7,278 raw observations, including31 crossed-tick reads excluded
from steering. The7,247 stable reads cover1,022 distinct ticks with a maximum
gap of5. There are142 key-change events. All stable fight observations have
100health,2lives and zero fall/death counters. These are sampled observations,
not a claim of an atomic read or every internal transition tick.

All owned keys are released at hit3. The separate input-free tail contains426
rows,425 with matching outer and nested tick boundaries; the maximum stable
gap is5. The observer handoff leaves a29-tick gap after the third hit. The death
state at4395, later celebration and map return are separately confirmed.
The third-hit `winLock` is already0; it must not be used to reject this ordinary
completion. The map unlocks exactly the first eight of31 stages.

The resulting `current.sav` is1,244bytes, SHA-256
`fb91ee320ff81b191eec7b1f967e38398afd6df7d013144614fea040be538413`.
The analyzer compares the actual bytes with the retained browser-earned Boss1
current save, not just the expected digest. They match exactly, including the
246coins,2lives,0gloves and next-stage selection. The starting save digest is
`322bd96c2e869062b1d8f46ead134e384f61bdacb61261dbcf71621cd120e47b`.

## Retained video and audio

The owned640×480 window was recorded for60seconds as FFV1/bgr0 with game-only
PCM16 stereo48,000Hz audio. No microphone or shared desktop audio was recorded.
The private sink did not change the desktop default. This output capture rate
does not establish the source sample precision or impose a port sample-rate cap.

The477,535,767-byte recording has SHA-256
`9e2dbc3034896c1c6628f8bbe2715bd66b42e7c7ee9474f5899192f2df9451d5`.
FFmpeg reports1,798 frames,0duplicates and1drop; ffprobe reports60.000seconds.
Decoded audio contains2,880,159 stereo sample frames (60.0033125seconds).
RMS levels are−13.00/−12.50dBFS;399/528 left/right samples hit full scale.
These describe the captured mix only, not audio-equivalence or quality claims.

The six extracted frames were visually inspected. They show the original
three/two/one/zero boss heads, falling boss, Kao celebration and normal map.
Selections use recorded wall clocks with explicit0–0.2second display delays.
Capture, output-monitor and presentation latency remain unmeasured; these frames
are not exact simulation-tick screenshots or a pixel-error comparison.

## Preservation and tool scope

Wine exited through its ordinary menus. The12 backed-up INI/control/save paths
were restored to their exact prior bytes or absence, including the original
1,168-byte clone current save. All21 protected original installation/prefix/save
digests remain unchanged. BPP32 remains selected. No owned Wine process remained
before restoration; the private audio sink was removed and the desktop default
remained `debian_speakers`. The earned browser resumed at its unchanged frozen
Level09 state, tick9677.

The first cleanup attempt restored files but then failed with `KeyError:'index'`:
PipeWire's JSON module list omitted module indices. The retained pre-fix helper
documents this failed cleanup path. The helper now reads the short module list
and matches both the saved module ID and unique sink name before unloading.
The second cleanup passed. The fight was not repeated for this tool correction.

Only the capture guard's four focused checks were added/run; the subsequently
refined radial integration case was rerun alone. No full source test suite or
browser suite was repeated. Capture tooling extends the existing first-hit
observer with a declared target of1–3 hits while retaining its damage, identity,
display, gap, input-release and bounded-time guards. A separate wrapper observes
defeat/celebration/map; hit3 alone is not labeled a complete fight.

Product code is unchanged from archivedCRP2wjzP. These later capture tools and
evidence are retained separately under `boss01-full32-20261024-a-sources` and
the complete-reference manifest. The7 capture source hashes match their recorded
values; the final environment helper, focused tests and analyzer are also saved.

## Reproduction and evidence

The preserved native run is sufficient; do not rerun it for routine changes.
Read-only postprocessing uses:

```sh
python3 tools/analyze_boss01_complete_reference.py --label boss01-full32-20261024-a
```

The analyzer deliberately refuses to overwrite its existing analysis directory.
All artifacts use `evidence/reference/boss01-full32-20261024-a` as prefix:
`.json`, `.samples.jsonl`, `-wrapper.json`, `-exit-tail.jsonl`, `-result-current.sav`,
`-av.mkv`, `-av-recording.json`, `-av-ffmpeg.txt`, `-cleanup.json`, `-sources/`,
`-analysis/analysis.json`, `-analysis/stages.png`, and `-manifest.json`.

The earlier direct-route failure and first-hit radial captures remain intact.
The current-browser full-fight gap stated at this capture milestone was subsequently filled by the retained CRP comparison in `boss01-complete-browser-native-av.md`. Matched-input/pixel/mix comparison, other native bosses and real target devices remain separate limits. Full-campaign traversal is no longer required by the user's revised verification scope; no complete-campaign result is implied.
