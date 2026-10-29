# Native floating-point precision

The supplied disc executable uses x87 control word **0x007f during gameplay**: 24-bit significand precision, round to nearest/even, all exceptions masked. This was measured in the original executable under the validated Wine 11.15 / D7VK-XP reference environment on 2026-10-22.

GDB hardware breakpoints stopped the main thread at `0046a7b0` (player update, tick7843), `00423820` (collision, tick8943), and `00477270` (particle manager, tick8955). Every location reported `fctrl=0x007f` and “Single Precision (24-bits)”. A menu-loop timer breakpoint at `004a4c90`, called from `004496be`, reported the same setting. The full register/float output and machine-readable result are under `evidence/reference/fpu-*.txt` and `fpu-runtime.json`.

A plain attach while Wine was blocked in Linux `__kernel_vsyscall` instead reported0x037f. That was host execution state, not the original game's arithmetic environment. Native instruction breakpoints are necessary for this measurement. The debugger only read registers/memory; it used hardware execute breakpoints and detached after each sample. The stops perturb wall time, so these captures are not timing traces.

Initialization has a separate precision boundary. The live sine/cosine table at `00628c7c` was read from process memory:10240 float32 entries, SHA256 `9b7e3d537cafbc7e5e13d1484e337bcd9395f797c9069363d311e854f1ba3703`. Running the original initializer `004a56a0` under0x027f or0x037f reproduces all bytes exactly. Running it under0x007f differs in4906 entries, by at most0.0000002384185791. The measured table therefore supports higher precision initialization followed by24-bit gameplay; it does not distinguish53-bit from64-bit initialization. `native-sine-table.bin`, its metadata, and `native-sine-table-comparison.json` preserve this check.

Canonical instruction emulators must reproduce both phases: initialize the original trig table under0x027f, then set0x007f before executing gameplay kernels. An uninitialized Unicorn FPU, an assumed CRT control word throughout, or single-precision trig initialization does not reproduce the complete measured environment. Earlier vehicle/sliding0x027f results are retained as explicitly named sensitivity artifacts, not canonical parity evidence.

Both bounded reference runs used the copied prefix in a640×480 Wine desktop. All owned Wine processes were closed, clone `current.sav` was restored byte-for-byte, and all21 recorded original files/configuration hashes remain unchanged. See `fpu-runtime-cleanup.json` and `source-preservation.json`.
