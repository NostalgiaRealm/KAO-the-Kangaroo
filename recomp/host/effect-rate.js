// Sound effects at their own sample rate (the 1.x port's adaptation, PD172 here).
//
//   What the original does (read: kao.exe 0x49d800, 0x4a64e0, 0x49de80)
//   - The effect loader 0x49d800 converts every WAV it loads to the mixer rate, at most 22,050 Hz
//     (`if (0x5621 < rate) rate = 0x5622`), through 0x4a64e0, which takes for each output sample the nearest input
//     sample (no filter). kao.pak holds 302 effects at 22,050 Hz, 4 at 22,100, 14 at 44,100 and 3 at 96,000: those
//     above 22,050 lose everything above 11 kHz, with aliasing.
//   - The pitch arithmetic 0x49de80 sets frequencies for buffers at that loader rate.
//
//   What this module does (host.fullRateEffects)
//   Before 0x4a64e0 runs, it reads the WAV's header through the game's own pak functions (open 0x49ac00, read
//   0x49a830, close 0x49aa80, as 0x4a64e0 calls them) and, when the file's rate is higher than the one asked for, asks
//   for the file's rate: the conversion then copies every sample. The DirectSound buffer made from it next
//   (0x49c940) is marked with the ratio (dsound.js scale), so a frequency the game sets or reads stays the one it
//   means for a buffer at the loader's rate. Nothing else of the game changes.
// called as 0x4a64e0 calls them, through their incremental-linking thunks (the functions themselves are not entries)
const OPEN = 0x401a5a, READ = 0x402a54, CLOSE = 0x4015f5;   // 0x49ac00, 0x49a830, 0x49aa80
const SOURCE = 0x4dfb24;   // the file name 0x4a64e0 passes to the pak functions for their messages

export function installEffectRate(m, host) {
  if (!host.fullRateEffects || !m.meta.hooks || !m.meta.hooks.wavload) return;
  const header = m.lowAlloc(0x2c);
  m.wrap('wavload', (esp, ecx, edx, eax, next) => {
    const name = m.u32[(esp + 4) >> 2], tpl = m.u32[(esp + 12) >> 2];
    const want = m.u32[(tpl + 0x18) >> 2];
    let rate = 0;
    const h = m.call(OPEN, [name, 1, 0x20, SOURCE]);
    if (h) {
      m.u32.fill(0, header >> 2, (header + 0x2c) >> 2);
      m.call(READ, [header, 0x2c, h, 0x26, SOURCE]);
      m.call(CLOSE, [h, 0x35, SOURCE]);
      // 'RIFF' .... 'WAVE' 'fmt ': the rate at +0x18, as 0x4a64e0 reads it
      if (m.u32[header >> 2] === 0x46464952 && m.u32[(header + 8) >> 2] === 0x45564157) rate = m.u32[(header + 0x18) >> 2];
    }
    if (want && rate > want && rate <= 192000) {
      m.u32[(tpl + 0x18) >> 2] = rate;
      m.u32[(tpl + 0x1c) >> 2] = rate * (m.u16[(tpl + 0x20) >> 1] || 2);
      host.nextBufferScale = rate / want;
    }
    return next(esp, ecx, edx, eax);
  });
}
