# Native32 audio sample capture

This follow-up uses the sample frozen before inspection in
`evidence/audio-parity-sample-20261025.json`: Level17,18,29,28 and Boss2,3,
plus the main-menu volume controls. It is representative audio verification,
not a campaign playthrough. The genuine stopped Level11 browser is never used.
Browser waveform comparison and any resulting product correction are recorded
separately by their owners; these native recordings alone do not prove parity.

## Isolated starts and recording

`tools/native/prepare_audio_sample_fixtures.mjs` writes six native-format Current
saves under `evidence/native/audio-parity-fixtures-20261025/`. Their manifest
records selection indices16,17,28,27,12,18, checksums and hashes. Each starts
with fresh Normal inventory:100health,0coins,1glove,3reserve lives and1 carried
checkpoint. Only Level1 and the selected scene are unlocked. These are explicit
synthetic fixtures, not earned progress or evidence that preceding levels were
completed. The browser can load identical bytes for its separate captures.

`tools/native/capture_audio_sample32.py` uses the validated640×480×32 D7VK XP
clone, a bounded640×480 desktop and30Hz presentation. It restores every clone
save, INI/SET and four disc mappings after closing the exact owned game. It
verifies all21 original installation/prefix/configuration hashes before/after.
Startup AVIs finish naturally; only the separate in-engine intro receives
Escape. Continue→selected map→Enter are ordinary menu inputs. All process
memory access is O_RDONLY; there are no native teleports, debug state assignments,
COM calls or simulation stepping. A300-second lifecycle bound and scene/focus/
process/health/life guards stop unexpected cases and retain their evidence.

Each WAV (`submenu-audio.wav`, retained filename across all capture types) is
PCM16 stereo48kHz from a newly-created private game-only monitor. There is no
microphone/shared desktop capture and no change to the user's default sink.
For all six scene captures, both the private sink and exact owned Wine streams
are explicitly normalized to100%, unmuted, and their complete properties are
retained before/after. The first menu run retains an unmuted100% owned stream;
its fresh null sink volume was not independently recorded before cleanup. This
is an explicit amplitude-comparison limit, not invented unity evidence.

The original launcher remains configured22050Hz/16-bit stereo for its effect
buffers. That source conversion setting and the private48kHz recording rate
are different facts. The port must retain its requested unrestricted source/
device output policy; this capture does not authorize a22050Hz browser cap.

## Phase protocol and observations

The menu records six seconds each at baseline1/1 and music-only full/half,
then a both-muted interval. With music muted, it records three seconds of the
original Sound Volume preview at full/half, plus four separated Down/Up
navigation cues at each level. Nominal half is the reachable float32 value
0.5000004768371582. The first helper stops nominal zero at6.705522537231445e-7;
this measured value is retained rather than relabeled exact zero. The later
scene helper holds until the original clamp reaches exactly0 or1.

Every sampled scene records10seconds stationary with music/effects1/1, then
uses ordinary Pause→Options→Music0→Continue and records10seconds effects-only.
Space is held0.24seconds then released for3seconds; left Control is held0.12
seconds then released for3seconds. Source animation and physical sound records,
not the attempted key alone, establish which jump/attack cues actually occur.
Menu time and independently seeded idle/actor choices mean that these are not
sample-synchronous simulation replays. No forward/turn input is sent.

`tools/native/audio_mixer_observer.py` retains original physical-slot allocation,
pause flags, raw volume, pitch ratio, pan and sample ID; active logical emitters,
source names/loop flags; listener and player pose; slider values and music state.
Before/after tick brackets mark asynchronous reads. There is no DirectSound
playhead query: source phase/latency must come from the waveform. Phase wall
origins use recorder-launch time and require alignment. Navigation windows
start after the ordinary key helper's release delay, so analyzers must use the
preceding `report.keys` timestamp and a padded search rather than trim away the
transient onset.

The observed physical buffers establish the original ambient auto-start at the
sampled spawn positions. This is stronger than merely finding a source zone
record. Original descriptor names are retained verbatim, including uppercase
names. The final phase/index report lists each observed sample and health range.

## Retained limitations and harness correction

The first Level17 attempt (`audio-sample32-level17-20261025-a`) correctly loaded
map selection16 but stopped before entry because the helper prematurely checked
player lives while still on the map. The player inventory initializes on actual
gameplay entry. The repaired guard checks lives3 after that entry; the unchanged
fixture succeeds in `level17-20261025-b`. The failed report, brief recording and
successful restoration remain. This was a harness defect, not a game defect.

At native Music Volume1, the original float field50bdd0 contains0xffc00000
(indefinite NaN). At the measured half setting it reads-1767.762939453125; at
exact zero it reads-10000. The unity float must not be treated as a measured
DirectSound gain. Actual recorded output and the original downstream conversion
are separate evidence. The first menu's raw Python JSON retains NaN literally;
`report-standard-json.json` replaces only nonfinite values with null and lists
the changed paths, preserving the original. Subsequent captures retain raw bits
and finite/null JSON values. The first imported observer was reconstructed
from its recorded edits after the run; its pre-execution hash was not captured.
Later runs retain both exact helper files before launching.

This is not physical speaker latency, sample-identical native/browser mixing,
full boss fights, level completion, or new device certification. RNG, asynchronous
sampling, original effect resampling and independently advancing menu/capture
clocks must remain visible in any comparison conclusions.


## Concrete capture status

Menu, all four normal stages and both boss starts use uniquely named folders
under `evidence/reference/audio-sample32-*`. The consolidated
`evidence/native/audio-sample32-index-20261025.json` binds the seven successful
reports, WAVs, screenshots, fixture bytes and exact helper versions by hash.

The four normal scenes retain100health throughout their sampled phases. Boss2
actually attacks the stationary hero: health100→80 during the mixed baseline,
80→40 during effects-only,40 through the jump interval and40→20 during the punch
interval. Lives remain3; no death or retry occurs. Its SEA2 ambient buffer and
kapstep/kapmach/capatack/ouch cues are directly observed, alongside the ordinary
jump/landing/punch samples. These are combat sounds from a stationary reference,
not evidence of completing the fight or identical cross-runtime hit timing.

Native physical ambient samples at the four normal spawns are A_LUNAPB,
A_GRECJA, GORABOK (plusLAVA) and A_TRZCIN (plusLAVA), in frozen sample order.
Source auto-start behavior is therefore observed in output buffers rather than
merely inferred from authored sound-zone data.

Boss3 retains100health during its mixed baseline, takes20 damage during the
sound-only interval and20 more during the jump interval, ending at60health.
Its punch key is recorded but no physical `charact/fist` sample appears in that
interval; the report must not call this an accepted/audible punch. Observed
samples include A_GRECJA, charact/fly, engine/deszcz, engine/prad,
engine/porazeni and charact/ouch, plus jump/landing cues. Neither boss loses a
life or retries. These dynamic sounds reinforce why whole mixed clips cannot
be compared as identical input/RNG trajectories.

All seven successful captures complete their checks and have empty cleanup
errors, exact clone file/drive restoration, unchanged default audio sink and
all21 protected originals unchanged. Native ownership is released. The menu
recording lasts58.05seconds and each scene recording35.55seconds, including
menu/loading/transition context. The aggregate index lists156 hashed retained
files. No product source was edited by this capture task.

## Targeted music-only follow-up

The original mixed Level29/Boss2 waveform fits were ambiguous or clipped, so
only those two music comparisons received additional native recordings. No
other scene/menu capture was repeated. `--music-only` sets Effects exactly0
through the ordinary main-menu slider before entering the same synthetic save,
keeps Music1 and records10 stationary seconds without jump/punch inputs.

- `audio-sample32-level29-music-20261025-a`: tick305→1555 over10.017131seconds,
  health100 throughout;386 of390 mixer reads retain the same tick bracket.
- `audio-sample32-boss02-music-20261025-a`: tick304→1558 over10.020091seconds,
  health100→80 from the original boss attack;391 of391 mixer reads retain the
  same tick bracket. Effects are muted, not disabled in gameplay.

Both complete recordings last19.05seconds including menu/loading context.
Every phase sample confirms Music1/Effects0. Both private sinks and owned game
streams are explicitly100%/unmuted. Cleanup, clone bytes/drive links, default
sink and all21 protected originals pass again. The lease is released.
`evidence/native/audio-music-only-followup-20261025.json` records phase bounds,
fixture identity, WAV properties and all new evidence hashes. These files are
additional evidence; the earlier seven-capture index and mixed records remain
unchanged. Waveform comparison conclusions belong to the separate analyzer.

## Final offline reference audit

`evidence/native/audio-reference-quality-final-20261025.json` consolidates all
nine successful recordings, their exact settings, fixtures, phase contexts,
source tracks and restoration results. The audit verifies187 retained hash
entries with no unexpected mismatch. The earlier index's workspace capture
helper hash differs only because the subsequent music-only option was added;
the retained per-capture helper copies still match their recorded hashes.

All recordings use the original's32-bit display mode, with640×480 logical
output and2560×1440 wrapper output. The reference effect setting is22050Hz,
the seven source music files are44100Hz stereo, and the private recordings are
48000Hz stereo16-bit PCM. These describe the reference capture configuration;
they do not impose a sample-rate limit on the port.

Every successful capture proves the private sink was absent after cleanup,
the default sink was unchanged, clone files and drive mappings were restored,
and all21 protected originals were unchanged. Native cleanup obtains module
IDs from `pactl list short modules`, checks the exact owned null-sink argument
before unloading, and checks sink absence separately. It does not depend on
an `index` field in PipeWire's JSON module objects.

The first menu capture still lacks independent private-sink volume proof,
although its owned game stream was unity. Its nominal half and zero settings
are the recorded native floats, and its unity mixer NaN is not a measured
output gain. The imported observer source for that first recording was
reconstructed afterward; later recordings preserve the exact pre-launch
observer. The failed first Level17 attempt remains a failed initialization
guard attempt with successful restoration. Boss3's punch input remains an
attempt with no observed fist buffer. The audit retains asynchronous-read and
unmatched combat-timing limits; none of these records establishes whole-game
or physical-device parity.
