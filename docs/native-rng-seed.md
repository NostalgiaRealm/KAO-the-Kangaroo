# Native RNG seed source

The original seed function `00499190` calls `WINMM.dll!timeGetTime`, adds `0x12`, and stores the low32 bits at `005ccd24`. The source disk EXE hides this call behind `Kaodll32.dll!CallDLL`; inspecting only its import name cannot establish the clock.

The bounded reference process supplied `evidence/reference/Kaodll32-live.bin` and `rng-live-callsite.json`. Its decrypted resolver (`10001dad`) selects a nine-byte table entry by the caller return RVA, resolves the original IAT slot, then after its protection initialization patches the EXE callsite. At `00499190`, the observed bytes are `ff 15 08 a8 64 00 83 c0 12 a3 24 cd 5c 00`: indirect call through `0064a808`, add18, store seed. The unmodified EXE PE import table names `0064a808` as `WINMM.dll!timeGetTime`; the live pointer points inside Wine's winmm module. The remaining Kaodll import at `0064b088` still points to its trampoline, so the live callsite is the necessary evidence.

`timeGetTime` returns an unsigned32-bit millisecond uptime value. Reset therefore samples the current clock, including modulo2^32 wrapping, instead of restoring a previous seed. In the browser, truncating a supplied monotonic millisecond clock and adding18 modulo2^32 preserves the calculation; `performance.now()` has a different clock origin from Windows uptime. A deterministic fixture must inject its recorded clock or seed rather than claim identical native random sequences across separately launched processes.

This observation reads the reference process and does not modify the source executable. Source and runtime dump hashes remain in their respective evidence metadata. DLL protection logic is evidence for the original call resolution, not a new browser dependency.
