# Original music and effects volume audit

The music volume slider had a confirmed source discrepancy. `GameAudio.volumes` formerly used `masterVolume * musicVolume` as linear amplitude. Original `004070e0` converts the music slider to DirectSound hundredths of a decibel:

```
dB100 = trunc(-10000 * (1 - slider)^2.5)
amplitude = 10^(dB100 / 2000)
```

At slider0.5, the original requests−1767 hundredths of a dB: amplitude0.130767553892022. The old0.5 amplitude was about11.65dB louder. The original function applies the same volume to both music buffers when its music mode is2. The curve does not include the separate effects-slider remapping. At full volume both old and corrected port produce unity, so this correction does not explain or change any default-unity native/browser mix difference.

`src/audio.js` now exports `nativeMusicGain` and applies it once when assigning the HTML music element's volume. Application master volume remains a final amplitude multiplier. Existing explicit zero-volume mute is preserved, matching the port's effects mute policy; native's−100dB endpoint would instead be amplitude0.00001. Output device sample rate and audio data are unchanged.

## Original proof and focused checks

Binary: original `kao.exe`, SHA-256 `cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.

- `evidence/native/pseudocode/004070e0.c` identifies the music setter. `music-gain-disassembly.txt` retains exact original instructions4070e0–40714b; constants004c7050/004c7060/004c7070 are−10000/2.5/1.
- `tools/native/emulate_music_gain.py` executes that original function under PC24 control007f and captures both DirectSound SetVolume calls. Only COM outputs are stubbed. `evidence/native/music-gain-emulated.json` records101 slider values from0 through1, in0.01 steps.
- Unicorn's x87 log(0) case at unity is a known emulator limitation, also encountered in the effects audit. `tools/native/verify_music_gain_x87.c` copies the original arithmetic and integer-conversion sequence onto host x87 under007f. `evidence/native/music-gain-host-x87.json` records all101 results. All finite cases agree with the original-code emulator; at unity host FISTP produces integer-indefinite64 whose low32 bits sent to SetVolume are0, establishing unity gain. This is copied-instruction evidence, not execution of the complete native game or audio device.
- `tests/music-gain-native.test.js` compares all101 host results, compares both emulated buffer calls for the100 finite cases, distinguishes the music/effects/linear curves, and verifies one application of gain plus master/mute behavior. `tests/audio-cancellation.test.js` preserves the related music playback/pause contracts. These two focused files passed9 tests; no broad suite was rerun.

## Other findings and limits

Current `src/platform/settings.js` defaults are master1, music1, effects1, video1. Original004a4fd0 sets MusicVolume1 before optionally loading the user's `kao_set` value, then clamps to0..1. There was no0.8 master default to correct. The browser master control is an additional output control; the inspected native music setter takes the music slider directly.

Effects already use the separately verified0049fe20/0049df90 curve: slider below0.1 sets global0, otherwise global0.2+0.8*slider; the global is multiplied by spatial/per-voice volume before the nonlinear dB conversion. Existing native fixtures cover that path. No additional effects-gain change was justified in this pass.

Menu command21 calls004070e0 with the same global music value, so this correction covers both menu and gameplay music levels. Menu command22 drives the effects volume path and previews `engine/sfx_test`. Current pause/options routing is documented separately in `pause-audio-port.md` and `native-pause-audio32.md`.

This is a bounded source and original-instruction audit. Native32/browser captured loudness, audible menu balance, and the four selected ordinary-level/two-boss comparisons remain separate runtime work. No Wine/browser/capture was started for this audit; original files and the preserved campaign were not modified. Source hashes, fixture hashes and check commands are recorded in `evidence/native/music-gain-validation.json`.
